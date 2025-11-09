#include "../draw/draw.h"
#include "../Dwm/dwm.h"
#include "../imgui/direct10/imgui_impl_dx10.h"
#include <d3d10_1.h>
#include "../vehHook.h"


#define hr_fail_ret(ret) if(hr != S_OK){return ret;}
#define hr_fail_break if(hr != S_OK) {\
ERO_LOG("hr fail 0x%x",hr);\
break;\
}

namespace dwm {
    namespace win7 {


        int hook_success;

        PVOID  m_parameter;
        PVOID  hook_fun_address;
        PVOID  hook_fun_address1;
        PVOID  hook_fun_address2;

        PVOID  ohook_fun_address;
        PVOID  ohook_fun_address1;
        PVOID  ohook_fun_address2;

        UCHAR hook_fun_memory_Code[20];
        UCHAR hook_fun_memory_Code1[20];
        UCHAR hook_fun_memory_Code2[20];
        UCHAR hook_fun_memory_Set_Code[20];
        UCHAR hook_fun_memory_Set_Code1[20];
        UCHAR hook_fun_memory_Set_Code2[20];

        namespace dx10 {
            IDXGISwapChain* g_dxgiSwapChain;
            ID3D10Texture2D* g_back_buffer;
            ID3D10Device1* g_d3dDevice;
            D3D10_TEXTURE2D_DESC back_buffer_desc;
            ID3D10Texture2D* g_AnitCaptureTexture2D;
            ID3D10RenderTargetView* g_mainRenderTargetView;
            int SetHook(BOOL kaiguan)
            {
                if (hook_fun_address)
                {
                    if (kaiguan == 1)
                    {
                        //查询属性
                        DWORD proct = 0;
                        ULONG64 RegionSize = 0x100;
                        if (VirtualProtect((LPVOID)((ULONG64)hook_fun_address - 0x50), RegionSize, 64, &proct) == 1)
                        {
                            memcpy((void*)hook_fun_address, hook_fun_memory_Set_Code, sizeof(hook_fun_memory_Set_Code));
                            VirtualProtect((LPVOID)((ULONG64)hook_fun_address - 0x50), RegionSize, proct, &proct);


                            if (VirtualProtect((LPVOID)((ULONG64)hook_fun_address1 - 0x50), RegionSize, 64, &proct) == 1)
                            {
                                memcpy((void*)hook_fun_address1, hook_fun_memory_Set_Code1, sizeof(hook_fun_memory_Set_Code1));
                                VirtualProtect((LPVOID)((ULONG64)hook_fun_address1 - 0x50), RegionSize, proct, &proct);



                                if (VirtualProtect((LPVOID)((ULONG64)hook_fun_address2 - 0x50), RegionSize, 64, &proct) == 1)
                                {
                                    memcpy((void*)hook_fun_address2, hook_fun_memory_Set_Code2, sizeof(hook_fun_memory_Set_Code2));
                                    VirtualProtect((LPVOID)((ULONG64)hook_fun_address2 - 0x50), RegionSize, proct, &proct);
                                    return 1;
                                }
                            }
                        }
                    }
                    else
                    {
                        DWORD proct = 0;
                        ULONG64 RegionSize = 0x100;
                        if (VirtualProtect((LPVOID)((ULONG64)hook_fun_address - 0x50), RegionSize, 64, &proct) == 1)
                        {
                            memcpy((void*)hook_fun_address, hook_fun_memory_Code, sizeof(hook_fun_memory_Code));
                            VirtualProtect((LPVOID)((ULONG64)hook_fun_address - 0x50), RegionSize, proct, &proct);



                            if (VirtualProtect((LPVOID)((ULONG64)hook_fun_address1 - 0x50), RegionSize, 64, &proct) == 1)
                            {
                                memcpy((void*)hook_fun_address1, hook_fun_memory_Code1, sizeof(hook_fun_memory_Code1));
                                VirtualProtect((LPVOID)((ULONG64)hook_fun_address1 - 0x50), RegionSize, proct, &proct);



                                if (VirtualProtect((LPVOID)((ULONG64)hook_fun_address2 - 0x50), RegionSize, 64, &proct) == 1)
                                {
                                    memcpy((void*)hook_fun_address2, hook_fun_memory_Code2, sizeof(hook_fun_memory_Code2));
                                    VirtualProtect((LPVOID)((ULONG64)hook_fun_address2 - 0x50), RegionSize, proct, &proct);
                                    return 1;
                                }
                            }
                        }

                    }
                }
                return 0;
            };


            UINT GetAddr3(ULONG64 Addr)
            {
                ULONG64 nBuff2;
                ULONG64 nBuff;
                nBuff = 0;
                nBuff2 = Addr % 16;
                nBuff = Addr / 16;
                nBuff = nBuff % 16;
                nBuff = (nBuff * 16);
                nBuff2 = (nBuff2 + nBuff);
                nBuff = (Addr / 256);
                nBuff = nBuff % 16;
                nBuff = (nBuff * 256);
                nBuff2 = (nBuff2 + nBuff);
                return (UINT)nBuff2;
            }

            ULONG64 GetRandom(ULONG64  a, ULONG64  b)//取随机数
            {
                ULONG64 t1 = __rdtsc();
                ULONG64  v = (((((t1 * (a ^ t1) + t1 * (b * a)) * 0x17) / 7) % (b - a + 1)) + a);
                return v;
            }

            int _fastcall myDx10Draw(__int64 a1);


            __int64 __fastcall my_present_hook(__int64 a1, __int64 a2, __int64 a3, __int64 a4, __int64 a5, __int64 a6, __int64 a7, __int64 a8, __int64 a9, __int64 a10, __int64 a11, __int64 a12, __int64 a13, __int64 a14, __int64 a15, __int64 a16, __int64 a17, __int64 a18, __int64 a19, __int64 a20) {
                __int64  ret_val_1 = myDx10Draw(a1);
                __int64 ret_val = ((decltype(my_present_hook)*)ohook_fun_address)(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20);
                if (ret_val_1 == 1)
                {
                    g_d3dDevice->CopyResource(g_back_buffer, g_AnitCaptureTexture2D);
                }
                return ret_val;
            }

            __int64 __fastcall my_present_hook1(__int64 a1, __int64 a2, __int64 a3, __int64 a4, __int64 a5, __int64 a6, __int64 a7, __int64 a8, __int64 a9, __int64 a10, __int64 a11, __int64 a12, __int64 a13, __int64 a14, __int64 a15, __int64 a16, __int64 a17, __int64 a18, __int64 a19, __int64 a20) {
              
                __int64  ret_val_1 = myDx10Draw(a1);
                __int64 ret_val = ((decltype(my_present_hook1)*)ohook_fun_address1)(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20);
                if (ret_val_1 == 1)
                {
                    g_d3dDevice->CopyResource(g_back_buffer, g_AnitCaptureTexture2D);
                }
                return ret_val;
            }


            __int64 __fastcall my_present_hook2(__int64 a1, __int64 a2, __int64 a3, __int64 a4, __int64 a5, __int64 a6, __int64 a7, __int64 a8, __int64 a9, __int64 a10, __int64 a11, __int64 a12, __int64 a13, __int64 a14, __int64 a15, __int64 a16, __int64 a17, __int64 a18, __int64 a19, __int64 a20) {
                __int64  ret_val_1 = myDx10Draw(a1);
                __int64 ret_val = ((decltype(my_present_hook2)*)ohook_fun_address2)(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20);
                if (ret_val_1 == 1)
                {
                    g_d3dDevice->CopyResource(g_back_buffer, g_AnitCaptureTexture2D);
                }
                return ret_val;
            }

            int _fastcall myDx10Draw(__int64 a1)
            {
                HRESULT hr = 0;
                if (hook_success == 0) {
                    do
                    {
                        MSG_LOG("0 %d行", __LINE__);
                        MSG_LOG("IDXGISwapChain* %I64X", a1);
                        IDXGISwapChain* swap_chain = (IDXGISwapChain*)a1;
                        ID3D10Device1* d3dDevice;
                        TEMP_GUID(IID_ID3D10Device1, 0x9B7E4C8F, 0x342C, 0x4106, 0xA1, 0x9F, 0x4F, 0x27, 0x04, 0xF6, 0x89, 0xF0);
                        hr = swap_chain->GetDevice(IID_ID3D10Device1, (void**)&d3dDevice);
                        hr_fail_break;
                        g_dxgiSwapChain = swap_chain;
                        g_d3dDevice = d3dDevice;


                        TEMP_GUID(IID_ID3D10Texture2D, 0x9B7E4C04, 0x342C, 0x4106, 0xA1, 0x9F, 0x4F, 0x27, 0x04, 0xF6, 0x89, 0xF0);
                        hr = g_dxgiSwapChain->GetBuffer(0, IID_ID3D10Texture2D, (void**)&g_back_buffer);
                        hr_fail_break;
                        g_back_buffer->GetDesc(&back_buffer_desc);
                        MSG_LOG("Width %d , Height %d", back_buffer_desc.Width, back_buffer_desc.Height);

                        hr = d3dDevice->CreateRenderTargetView(g_back_buffer, NULL, &g_mainRenderTargetView);
                        hr_fail_break;

                        ImGui::CreateContext();
                        ImGuiIO& io = ImGui::GetIO();
                        io.DisplaySize.x = (float)(back_buffer_desc.Width);
                        io.DisplaySize.y = (float)(back_buffer_desc.Height);
                        MSG_LOG("Width %d , Height %d", (int)(io.DisplaySize.x), (int)(io.DisplaySize.y));
                        if (!ImGui_ImplDX10_Init(g_d3dDevice)) {
                            break;
                        }
                        MSG_LOG("1 %d行", __LINE__);
                        if (!draw::init(1)) {
                            break;
                        }
                        //反截图
                        {
                            //创建欺骗纹理
                            D3D10_TEXTURE2D_DESC desc;
                            memset(&desc, 0x00, sizeof(desc));
                            g_back_buffer->GetDesc(&desc);
                            hr = d3dDevice->CreateTexture2D(&desc, 0, &g_AnitCaptureTexture2D);
                            hr_fail_break;
                        }
                      //  g_back_buffer->Release();
                      //  d3dDevice->Release();
                        hook_success = 1;
                        //======设置指针Hook==================
                        //size_t nSize = 0x10000 + dx10::GetRandom(1, 255) * 4096;
                        //PVOID Table = (PVOID)VirtualAlloc(NULL, nSize, MEM_COMMIT, PAGE_READWRITE);
                        //if (Table == 0)
                        //    hr_fail_break;
                        //ULONG64 Addr = *(ULONG64*)a1;
                        //ULONG64 Addr2 = (ULONG64)Table;
                        //ULONG64 Addr3 = GetAddr3(Addr);
                        //if (Addr == 0)
                        //    hr_fail_break;
                        //Addr = Addr - Addr3;
                        //for (int i = 0; i < nSize; i++)
                        //{
                        //    if (IsBadReadPtr((void*)(Addr + i), 0x1) == NULL)
                        //    {
                        //        *(CHAR*)(Addr2 + i) = *(CHAR*)(Addr + i);
                        //    }
                        //}
                        //MSG_LOG("3 %d行", __LINE__);
                        //Addr2 = Addr2 + Addr3;
                        //for (int i = 0; i < nSize; i++)
                        //{

                        //    if (IsBadReadPtr((void*)(Addr2 + i), 0x8) == NULL)
                        //    {
                        //        if (*(ULONG64*)(Addr2 + i) == (ULONG64)hook_fun_address)
                        //        {
                        //            if (*(ULONG64*)(Addr2 + i) != (ULONG64)m_parameter)
                        //            {
                        //                *(ULONG64*)(Addr2 + i) = (ULONG64)&my_present_hook;
                        //            }
                        //        }
                        //        if (*(ULONG64*)(Addr2 + i) == (ULONG64)hook_fun_address1)
                        //        {
                        //            if (*(ULONG64*)(Addr2 + i) != (ULONG64)m_parameter)
                        //            {
                        //                *(ULONG64*)(Addr2 + i) = (ULONG64)&my_present_hook1;
                        //            }
                        //        }
                        //        if (*(ULONG64*)(Addr2 + i) == (ULONG64)hook_fun_address2)
                        //        {
                        //            if (*(ULONG64*)(Addr2 + i) != (ULONG64)m_parameter)
                        //            {
                        //                *(ULONG64*)(Addr2 + i) = (ULONG64)&my_present_hook2;
                        //            }
                        //        }
                        //    }
                        //}
                        //MSG_LOG("4 %d行", __LINE__);
                        //*(ULONG64*)a1 = Addr2;
                        //MSG_LOG("5 %d行", __LINE__);
                        //dx10::SetHook(0);
                        ////======设置指针Hook==================
                        //MSG_LOG("IsBadReadPtr init success");
                        //MSG_LOG("dx10 init success");
                        break;
                    } while (false);
                }
                if (hook_success == 1)
                {
                    g_back_buffer->GetDesc(&back_buffer_desc);
                    ImGuiIO& io = ImGui::GetIO();
                    io.DisplaySize.x = (float)(back_buffer_desc.Width);
                    io.DisplaySize.y = (float)(back_buffer_desc.Height);
                    g_d3dDevice->CopyResource(g_AnitCaptureTexture2D, g_back_buffer);
                    ImGui_ImplDX10_NewFrame();
                    ImGui::NewFrame();
                    draw::m_pDrawRecord->tick2 = GetTickCount64();
                    int Hook = (draw::m_pDrawRecord->tick2 - draw::m_pDrawRecord->Tick > 2048 ? 0 : 1);
                    if (Hook == 1)
                    {
                        draw::draw_call();
                    }
                    ImGui::Render();

                    g_d3dDevice->OMSetRenderTargets(1, &g_mainRenderTargetView, NULL);
                    ImGui_ImplDX10_RenderDrawData(ImGui::GetDrawData());
                }
                return 1;
            }
        };
        DWORD init(LPVOID parameter) {

            m_parameter = parameter;
            MSG_LOG("dx10 ");
            ULONG64 NtdllModule = (ULONG64)GetModuleHandleW(L"NTDLL.DLL");
            if (NtdllModule == 0x00) return 0x00;
            NtdllModule ^= 1515130599;
            char  MappingName[255];

            int (*strlen)(char* s);
            int  (*sprintf_s)(char* buffer, size_t sizeOfBuffer, const char* format, ...);
            HMODULE NTDLL = GetModuleHandleW(L"ntdll.dll\0");
            if (NTDLL == 0) return 0;
            *(PVOID*)&sprintf_s = (PVOID)GetProcAddress(NTDLL, "sprintf_s\0");
            if (*(PVOID*)&sprintf_s == 0) return 0;
            *(PVOID*)&strlen = (PVOID)GetProcAddress(NTDLL, "strlen\0");
            if (*(PVOID*)&strlen == 0) return 0;
            sprintf_s(MappingName, 255, "%I64d\0\0", NtdllModule);

            HANDLE hFileMapping = OpenFileMappingA(FILE_MAP_WRITE | FILE_MAP_READ, FALSE, MappingName);
            if (hFileMapping == NULL)
            {
                MSG_LOG("OpenFileMappingA:%d\n", GetLastError());
                return 0;
            }
            draw::m_pDrawRecord = (PDRWARR)MapViewOfFile(hFileMapping, FILE_MAP_ALL_ACCESS, 0, 0, 0);
            if (draw::m_pDrawRecord == NULL)
            {
                return 0;
            }
            draw::m_pDrawAll = (PDRWARR)VirtualAlloc(0, MAX_DRAW_MEN + dx10::GetRandom(1, 255) * 4096, MEM_COMMIT, PAGE_EXECUTE_READWRITE);
            if (draw::m_pDrawAll == NULL)
            {
                return 0;
            }
            hook_success = 0;

            MSG_LOG("hook_success %d", hook_success);
            uintptr_t present_address = (draw::m_pDrawRecord->hook_fun_address);
            uintptr_t present_address1 = (draw::m_pDrawRecord->hook_fun_address1);
            uintptr_t present_address2 = (draw::m_pDrawRecord->hook_fun_address2);
            if (present_address < 0x100 || present_address>0x1FFFFFF)
            {
                present_address = 0;
            }
            if (present_address1 < 0x100 || present_address1>0x1FFFFFF)
            {
                present_address1 = 0;
            }
            if (present_address2 < 0x100 || present_address2>0x1FFFFFF)
            {
                present_address2 = 0;
            }
            hook_fun_address = (PVOID)((ULONG64)parameter + present_address);
            hook_fun_address1 = (PVOID)((ULONG64)parameter + present_address1);
            hook_fun_address2 = (PVOID)((ULONG64)parameter + present_address2);
            MSG_LOG("hook address %p", present_address);
            MSG_LOG("hook address1 %p", present_address1);
            MSG_LOG("hook address2 %p", present_address2);
            if (!hook_fun_address) return 0;
            if (!hook_fun_address1) return 0;
            if (!hook_fun_address2) return 0;


            VEH_Initialize();
            VEH_CreateHook(hook_fun_address, &dx10::my_present_hook, &ohook_fun_address);
            VEH_EnableHook();
            VEH_Initialize();
            VEH_CreateHook(hook_fun_address1, &dx10::my_present_hook1, &ohook_fun_address1);
            VEH_EnableHook();
            VEH_Initialize();
            VEH_CreateHook(hook_fun_address2, &dx10::my_present_hook2, &ohook_fun_address2);
            VEH_EnableHook();



            /*
            memset(hook_fun_memory_Set_Code, 0, sizeof(hook_fun_memory_Set_Code));
            memset(hook_fun_memory_Code, 0, sizeof(hook_fun_memory_Code));
            memcpy(hook_fun_memory_Code, hook_fun_address, sizeof(hook_fun_memory_Code));

            memset(hook_fun_memory_Set_Code1, 0, sizeof(hook_fun_memory_Set_Code1));
            memset(hook_fun_memory_Code1, 0, sizeof(hook_fun_memory_Code1));
            memcpy(hook_fun_memory_Code1, hook_fun_address1, sizeof(hook_fun_memory_Code1));

            memset(hook_fun_memory_Set_Code2, 0, sizeof(hook_fun_memory_Set_Code2));
            memset(hook_fun_memory_Code2, 0, sizeof(hook_fun_memory_Code2));
            memcpy(hook_fun_memory_Code2, hook_fun_address2, sizeof(hook_fun_memory_Code2));

            hook_fun_memory_Set_Code[0] = 0xFF;
            hook_fun_memory_Set_Code[1] = 0x25;
            hook_fun_memory_Set_Code[2] = 0x00;
            hook_fun_memory_Set_Code[3] = 0x00;
            hook_fun_memory_Set_Code[4] = 0x00;
            hook_fun_memory_Set_Code[5] = 0x00;

            hook_fun_memory_Set_Code1[0] = 0xFF;
            hook_fun_memory_Set_Code1[1] = 0x25;
            hook_fun_memory_Set_Code1[2] = 0x00;
            hook_fun_memory_Set_Code1[3] = 0x00;
            hook_fun_memory_Set_Code1[4] = 0x00;
            hook_fun_memory_Set_Code1[5] = 0x00;

            hook_fun_memory_Set_Code2[0] = 0xFF;
            hook_fun_memory_Set_Code2[1] = 0x25;
            hook_fun_memory_Set_Code2[2] = 0x00;
            hook_fun_memory_Set_Code2[3] = 0x00;
            hook_fun_memory_Set_Code2[4] = 0x00;
            hook_fun_memory_Set_Code2[5] = 0x00;
            *(ULONG64*)&hook_fun_memory_Set_Code[6] = (ULONG64)&dx10::my_present_hook;
            *(ULONG64*)&hook_fun_memory_Set_Code1[6] = (ULONG64)&dx10::my_present_hook1;
            *(ULONG64*)&hook_fun_memory_Set_Code2[6] = (ULONG64)&dx10::my_present_hook2;
            MSG_LOG("dx10 goto 6 1  %I64X!", (ULONG64)&hook_fun_memory_Set_Code[0]);
            MSG_LOG("dx10 goto 6 2  %I64X!", (ULONG64)&hook_fun_memory_Set_Code1[0]);
            MSG_LOG("dx10 goto 6 3  %I64X!", (ULONG64)&hook_fun_memory_Set_Code2[0]);
            if (dx10::SetHook(1) == 1)
            {
                for (size_t i = 0; i < 100; i++)
                {
                    if (hook_success == 1)
                    {
                        MSG_LOG("dx10 goto hook_success !");
                        return 1;
                    }
                    Sleep(15);
                }
                MSG_LOG("dx10 goto error !");
                UnmapViewOfFile((PVOID)draw::m_pDrawRecord);
                CloseHandle(hFileMapping);
                dx10::SetHook(0);
                return 0;
            }       */
           return 1;
        }

    };

};