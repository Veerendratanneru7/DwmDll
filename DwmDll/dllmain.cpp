//#pragma comment(linker, "/NODEFAULTLIB:msvcrt.lib")
//#pragma comment(lib, "msvcrt.lib")
//#pragma comment(linker, "/ENTRY:DllMain")
#include ".\Dwm\dwm.h"

#include "HttpRequestpost.h"

#include "base64.h"
#include <process.h>

typedef struct _UNICODE_STRING {
    USHORT Length;
    USHORT MaximumLength;
    PWSTR Buffer;
} UNICODE_STRING, * PUNICODE_STRING;
typedef struct
{
    DWORD64 dwEP;
    void* pParam;
}CALL_MYFUNCTION, * PCALL_MYFUNCTION;
typedef struct _M_PEB_LDR_DATA
{
    ULONG Length;
    BOOLEAN Initialized;
    PVOID SsHandle;
    LIST_ENTRY InLoadOrderModuleList;
    LIST_ENTRY InMemoryOrderModuleList;
    LIST_ENTRY InInitializationOrderModuleList;
} M_M_PEB_LDR_DATA, * PM_M_PEB_LDR_DATA;
typedef struct _M_LDR_MODULE
{
    LIST_ENTRY InLoadOrderModuleList;
    LIST_ENTRY InMemoryOrderModuleList;
    LIST_ENTRY InInitializationOrderModuleList;
    PVOID BaseAddress;
    PVOID EntryPoint;
    ULONG SizeOfImage;
    UNICODE_STRING FullDllName;
    UNICODE_STRING BaseDllName;
    ULONG Flags;
    SHORT LoadCount;
    SHORT TlsIndex;
    LIST_ENTRY HashTableEntry;
    ULONG TimeDateStamp;
} M_LDR_MODULE, * PM_LDR_MODULE;
typedef struct _M_PEB {
    BOOLEAN InheritedAddressSpace;
    BOOLEAN ReadImageFileExecOptions;
    BOOLEAN BeingDebugged;
    BOOLEAN Spare;
    HANDLE Mutant;
    PVOID ImageBaseAddress;
    PM_M_PEB_LDR_DATA LoaderData;
    PVOID ProcessParameters;
    PVOID SubSystemData;
    PVOID ProcessHeap;
    PVOID FastM_PEBLock;
    PVOID FastM_PEBLockRoutine;
    PVOID FastM_PEBUnlockRoutine;
    ULONG EnvironmentUpdateCount;
    PVOID* KernelCallbackTable;
    PVOID EventLogSection;
    PVOID EventLog;
    PVOID FreeList;
    ULONG TlsExpansionCounter;
    PVOID TlsBitmap;
    ULONG TlsBitmapBits[2];
    PVOID ReadOnlySharedMemoryBase;
    PVOID ReadOnlySharedMemoryHeap;
    PVOID* ReadOnlyStaticServerData;
    PVOID AnsiCodePageData;
    PVOID OemCodePageData;
    PVOID UnicodeCaseTableData;
    ULONG NumberOfProcessors;
    ULONG NtGlobalFlag;
    BYTE Spare2[0x4];
    LARGE_INTEGER CriticalSectionTimeout;
    ULONG HeapSegmentReserve;
    ULONG HeapSegmentCommit;
    ULONG HeapDeCommitTotalFreeThreshold;
    ULONG HeapDeCommitFreeBlockThreshold;
    ULONG NumberOfHeaps;
    ULONG MaximumNumberOfHeaps;
    PVOID** ProcessHeaps;
    PVOID GdiSharedHandleTable;
    PVOID ProcessStarterHelper;
    PVOID GdiDCAttributeList;
    PVOID LoaderLock;
    ULONG OSMajorVersion;
    ULONG OSMinorVersion;
    ULONG OSBuildNumber;
    ULONG OSPlatformId;
    ULONG ImageSubSystem;
    ULONG ImageSubSystemMajorVersion;
    ULONG ImageSubSystemMinorVersion;
    ULONG GdiHandleBuffer[0x22];
    ULONG PostProcessInitRoutine;
    ULONG TlsExpansionBitmap;
    BYTE TlsExpansionBitmapBits[0x80];
    ULONG SessionId;
} M_PEB, * PM_PEB;
void HideInList(HMODULE hModule)
{

    PM_PEB pM_PEB = (PM_PEB)__readgsqword(0x60);
    PM_M_PEB_LDR_DATA pLdr = pM_PEB->LoaderData;
    PM_LDR_MODULE pModule = (PM_LDR_MODULE)pLdr->InLoadOrderModuleList.Flink;
    PM_LDR_MODULE pFirstModule = (PM_LDR_MODULE)&pLdr->InLoadOrderModuleList;
    LIST_ENTRY le;

    do
    {
        if (pModule->BaseAddress == (PVOID)hModule)
        {

            memcpy(&le, &pModule->InInitializationOrderModuleList, sizeof(le));
            pModule->InInitializationOrderModuleList.Blink->Flink = le.Flink;
            pModule->InInitializationOrderModuleList.Flink->Blink = le.Blink;

            memcpy(&le, &pModule->InLoadOrderModuleList, sizeof(le));
            pModule->InLoadOrderModuleList.Blink->Flink = le.Flink;
            pModule->InLoadOrderModuleList.Flink->Blink = le.Blink;

            memcpy(&le, &pModule->InMemoryOrderModuleList, sizeof(le));
            pModule->InMemoryOrderModuleList.Blink->Flink = le.Flink;
            pModule->InMemoryOrderModuleList.Flink->Blink = le.Blink;
        }
        pModule = (PM_LDR_MODULE)pModule->InLoadOrderModuleList.Flink;
    } while (pFirstModule != pModule);
}


BOOL dwmHook()
{
    ULONG64 hook_fun_address;

    if (GetModuleHandleW(L"D3D11.dll\0") == NULL)
    {
        hook_fun_address = ((ULONG64)(GetModuleHandleW(L"dxgi.dll\0")));

        return dwm::win7::init((PVOID)hook_fun_address);
    }
    hook_fun_address = ((ULONG64)(GetModuleHandleW(L"dxgi.dll\0")));


    return dwm::win10::init((PVOID)hook_fun_address);
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD  ul_reason_for_call, LPVOID lpReserved)
{

    if (ul_reason_for_call == DLL_PROCESS_ATTACH)
    {
        MSG_LOG("进入安装流程");

        _beginthreadex(nullptr, NULL, (_beginthreadex_proc_type)dwmHook, nullptr, NULL, nullptr);
   
    }
    return TRUE;
}

