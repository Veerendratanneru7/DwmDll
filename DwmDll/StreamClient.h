#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>

#pragma comment(lib, "ws2_32.lib")

#include <atomic>
#include <condition_variable>
#include <cstdint>
#include <cstring>
#include <deque>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

class StreamClient
{
public:
    struct FrameHeader
    {
        uint32_t width;
        uint32_t height;
        uint32_t format;    // DXGI_FORMAT (e.g. 87 = DXGI_FORMAT_B8G8R8A8_UNORM)
        uint32_t dataSize;  // Byte size of pixel payload (width * height * 4)
    };

    static StreamClient& Instance()
    {
        static StreamClient instance;
        return instance;
    }

    ~StreamClient()
    {
        Stop();
    }

    void Start(const char* host = "127.0.0.1", uint16_t port = 9000)
    {
        std::lock_guard<std::mutex> lock(mutex_);
        if (running_.load())
        {
            return;
        }
        host_ = host ? host : "127.0.0.1";
        port_ = port;
        running_.store(true);
        worker_ = std::thread(&StreamClient::WorkerLoop, this);
    }

    void Stop()
    {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            if (!running_.load())
            {
                return;
            }
            running_.store(false);
        }
        cv_.notify_all();
        if (worker_.joinable())
        {
            worker_.join();
        }
        CloseSocket();
    }

    // Copies pixel data out of mapped GPU staging memory into a newly allocated
    // buffer before returning, so the caller can safely call Unmap() immediately.
    void EnqueueFrame(const void* pPixelData, uint32_t width, uint32_t height, uint32_t rowPitch, uint32_t format = 87)
    {
        if (!pPixelData || width == 0 || height == 0)
        {
            return;
        }

        const uint32_t rowBytes = width * 4;
        if (rowPitch < rowBytes)
        {
            return;
        }

        if (!running_.load())
        {
            Start();
        }

        FrameBuffer frame;
        frame.width = width;
        frame.height = height;
        frame.format = format;
        frame.pixels.resize(static_cast<size_t>(rowBytes) * height);

        const uint8_t* src = static_cast<const uint8_t*>(pPixelData);
        uint8_t* dst = frame.pixels.data();
        if (rowPitch == rowBytes)
        {
            std::memcpy(dst, src, frame.pixels.size());
        }
        else
        {
            for (uint32_t y = 0; y < height; ++y)
            {
                std::memcpy(dst + static_cast<size_t>(y) * rowBytes,
                            src + static_cast<size_t>(y) * rowPitch,
                            rowBytes);
            }
        }

        {
            std::lock_guard<std::mutex> lock(mutex_);
            if (queue_.size() >= kMaxQueuedFrames)
            {
                // Drop oldest frame to prevent unbounded memory growth and stale latency
                queue_.pop_front();
            }
            queue_.push_back(std::move(frame));
        }
        cv_.notify_one();
    }

private:
    struct FrameBuffer
    {
        uint32_t width;
        uint32_t height;
        uint32_t format;
        std::vector<uint8_t> pixels;
    };

    static constexpr size_t kMaxQueuedFrames = 2;

    StreamClient() = default;
    StreamClient(const StreamClient&) = delete;
    StreamClient& operator=(const StreamClient&) = delete;

    void CloseSocket()
    {
        if (sock_ != INVALID_SOCKET)
        {
            closesocket(sock_);
            sock_ = INVALID_SOCKET;
        }
    }

    bool ConnectIfNeeded()
    {
        if (sock_ != INVALID_SOCKET)
        {
            return true;
        }

        SOCKET s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (s == INVALID_SOCKET)
        {
            return false;
        }

        sockaddr_in addr{};
        addr.sin_family = AF_INET;
        addr.sin_port = htons(port_);
        if (inet_pton(AF_INET, host_.c_str(), &addr.sin_addr) != 1)
        {
            closesocket(s);
            return false;
        }

        if (connect(s, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) == SOCKET_ERROR)
        {
            closesocket(s);
            return false;
        }

        sock_ = s;
        return true;
    }

    bool SendAll(const void* data, size_t size)
    {
        const char* ptr = static_cast<const char*>(data);
        size_t remaining = size;
        while (remaining > 0)
        {
            int sent = send(sock_, ptr, static_cast<int>(remaining), 0);
            if (sent <= 0)
            {
                return false;
            }
            ptr += sent;
            remaining -= static_cast<size_t>(sent);
        }
        return true;
    }

    void WorkerLoop()
    {
        WSADATA wsaData{};
        bool wsaInitialized = (WSAStartup(MAKEWORD(2, 2), &wsaData) == 0);

        while (running_.load())
        {
            FrameBuffer frame;
            {
                std::unique_lock<std::mutex> lock(mutex_);
                cv_.wait(lock, [this]() { return !running_.load() || !queue_.empty(); });
                if (!running_.load())
                {
                    break;
                }
                frame = std::move(queue_.front());
                queue_.pop_front();
            }

            if (!wsaInitialized)
            {
                continue;
            }

            if (!ConnectIfNeeded())
            {
                Sleep(250);
                continue;
            }

            FrameHeader header{};
            header.width = frame.width;
            header.height = frame.height;
            header.format = frame.format;
            header.dataSize = static_cast<uint32_t>(frame.pixels.size());

            if (!SendAll(&header, sizeof(header)) ||
                !SendAll(frame.pixels.data(), frame.pixels.size()))
            {
                CloseSocket();
            }
        }

        CloseSocket();
        if (wsaInitialized)
        {
            WSACleanup();
        }
    }

    std::string host_ = "127.0.0.1";
    uint16_t port_ = 9000;
    SOCKET sock_ = INVALID_SOCKET;

    std::atomic<bool> running_{false};
    std::mutex mutex_;
    std::condition_variable cv_;
    std::deque<FrameBuffer> queue_;
    std::thread worker_;
};
