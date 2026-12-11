#include <windows.h>
#include <cstdio>
#include <unordered_map>
#include <vector>
#include <cstdint>
#include <mutex>

static std::unordered_map<ULONG_PTR, void*> PhysicalPages;
static ULONG_PTR NextPageID = 1;
static std::mutex PhysicalPagesMutex;


typedef struct XMEM_WORKING_SET_STATISTICS XMEM_WORKING_SET_STATISTICS;
typedef XMEM_WORKING_SET_STATISTICS* PXMEM_WORKING_SET_STATISTICS;

extern "C" {

    __declspec(dllexport)
    void OutPutString(const char* message)
    {
        OutputDebugStringA(message);
        printf("[Xbox DLL] %s\n", message);
    }
    
    __declspec(dllexport)
    PVOID XMemAlloc(SIZE_T Size, ULONGLONG Attributes)
    {
        OutPutString("Called XMemAlloc (xmem.cpp)");
        
        return HeapAlloc(GetProcessHeap(), 0, Size);
    }

    __declspec(dllexport)
    PVOID XMemAllocDefault(SIZE_T Size, ULONGLONG Attributes)
    {
        OutPutString("Called XMemAllocDefault (xmem.cpp)");
        
        return XMemAlloc(Size, Attributes);
    }

    __declspec(dllexport)
    PVOID XMemMapPhysicalPages(PVOID VirtualAddress, ULONG_PTR NumberOfPages, PULONG_PTR PageArray)
    {
        SIZE_T bytes = (SIZE_T)NumberOfPages * 0x10000;
        PVOID r = VirtualAlloc(VirtualAddress, bytes, MEM_COMMIT, PAGE_READWRITE);
        printf("[XMem] MapPhysicalPages: addr=%p pages=%llu -> %p err=%lu\n",
               VirtualAddress, (unsigned long long)NumberOfPages, r, r ? 0UL : GetLastError());
        return r ? VirtualAddress : nullptr;
    }

    __declspec(dllexport)
    BOOL XMemAllocatePhysicalPages(ULONG_PTR Flags, PULONG_PTR NumberOfPages, PULONG_PTR PageArray)
    {
        if (!NumberOfPages || !PageArray) return FALSE;
        std::lock_guard<std::mutex> lock(PhysicalPagesMutex);
        for (ULONG_PTR i = 0; i < *NumberOfPages; i++) PageArray[i] = NextPageID++;
        printf("[XMem] AllocatePhysicalPages: flags=0x%llX pages=%llu\n",
               (unsigned long long)Flags, (unsigned long long)*NumberOfPages);
        return TRUE;
    }

    __declspec(dllexport)
    void XMemFree(PVOID Address, ULONGLONG Attributes)
    {
        OutPutString("Called XMemFree (xmem.cpp)");
        
        if (Address) HeapFree(GetProcessHeap(), 0, Address);
    }

    __declspec(dllexport)
    void XMemFreeDefault(PVOID Address, ULONGLONG Attributes)
    {
        OutPutString("Called XMemFreeDefault (xmem.cpp)");
        
        XMemFree(Address, Attributes);
    }

    __declspec(dllexport)
    BOOL XMemFreePhysicalPages(ULONG_PTR NumberOfPages, PULONG_PTR PageArray)
    {
        OutPutString("Called XMemFreePhysicalPages (xmem.cpp)");
        
        return true;
    }

    __declspec(dllexport)
    BOOL XMemGetWorkingSetStatistics(_In_ DWORD WorkingSetFlags, PXMEM_WORKING_SET_STATISTICS Statistics)
    {
        OutPutString("Called XMemGetWorkingSetStatistics (xmem.cpp)");
        
        return false;
    }

    __declspec(dllexport)
    bool XMemIsToolsMemAvailable()
    {
        OutPutString("Called XMemIsToolsMemAvailable (xmem.cpp)");
        
        return false;
    }

    __declspec(dllexport)
    BOOL XMemMapPhysicalPagesScatter(PVOID* VirtualAddressArray, ULONG_PTR NumberOfPages, PULONG_PTR PageArray)
    {
        for (ULONG_PTR i = 0; i < NumberOfPages; i++)
            if (VirtualAddressArray[i] && !VirtualAlloc(VirtualAddressArray[i], 0x10000, MEM_COMMIT, PAGE_READWRITE)) {
                printf("[XMem] Scatter: page %llu at %p failed err=%lu\n",
                       (unsigned long long)i, VirtualAddressArray[i], GetLastError());
                return FALSE;
            }
        printf("[XMem] Scatter: %llu pages mapped\n", (unsigned long long)NumberOfPages);
        return TRUE;
    }

    __declspec(dllexport)
    int XMemTransferMemory(int value)
    {
        OutPutString("Called XMemTransferMemory (xmem.cpp)");
        
        return value * 2;
    }

    DWORD GetWindowsTypeX(DWORD XboxType, bool* requiresAlloc2) {
        DWORD out = XboxType;
        
        if (out == 0x20402000 || out == 0x00002000 || out == 0x00003000) {
            out = MEM_RESERVE;
        }
        else if (out == 0x00042000 || out == 0x00000001) {
            out = MEM_RESERVE | 0x00040000;

            *requiresAlloc2 = true;
        }
        else if (out == 0x20406000) {
            out = MEM_RESERVE | 0x00004000;   // = 0x6000, replace placeholder with a normal reservation
            *requiresAlloc2 = true;
        }
        else if (out == 0x20003000) {
            out = MEM_RESERVE | MEM_COMMIT;
        }
        else if (out == 0x20403000 || out == 0x20401000) {
            out = MEM_RESERVE | MEM_COMMIT;
        }
        else printf("[XMem WARNING] Unknown protection: 0x%08lX\n", XboxType);

        return out;
    }

    DWORD GetWindowsProtectX(DWORD XboxProtect) {
        DWORD out = XboxProtect;

        if (out == 0x4) {
            out = PAGE_READWRITE;
        }
        else if (out == 0x801) {
             out = PAGE_NOACCESS;
        }
        else if (out == 0x22004) {
             out = PAGE_READWRITE;
        }
        else if (out == 0x2404 || out == 0x00042404) {
             out = PAGE_READWRITE | PAGE_WRITECOMBINE;
        }
        else if (out == 0x2004) {
             out = PAGE_READWRITE;
        }
        else printf("[XMem WARNING] Unknown protection: 0x%08lX\n", XboxProtect);

        return out;
    }
    
    __declspec(dllexport)
    PVOID WINAPI XMemVirtualAlloc(PVOID address, SIZE_T size, DWORD type, DWORD attributes, DWORD protect)
    {
        printf("Called XMemVirtualAlloc (xmem.cpp) Allocation size: 0x%llX\n", (unsigned long long)size);

        bool rqV2 = false;

        type = GetWindowsTypeX(type, &rqV2);
        protect = GetWindowsProtectX(protect);

        PVOID result;
        
        if (!rqV2) result = VirtualAlloc(address, size, type, protect);
        if (rqV2) {
            // VirtualAlloc2 isn't in MinGW's kernel32 import lib, so look it up at runtime.
            typedef PVOID (WINAPI *VirtualAlloc2_t)(HANDLE, PVOID, SIZE_T, ULONG, ULONG, void*, ULONG);
            static VirtualAlloc2_t pVirtualAlloc2 = (VirtualAlloc2_t)GetProcAddress(
                GetModuleHandleA("kernelbase.dll"), "VirtualAlloc2");
            if (!pVirtualAlloc2)
                pVirtualAlloc2 = (VirtualAlloc2_t)GetProcAddress(GetModuleHandleA("kernel32.dll"), "VirtualAlloc2");
            if (pVirtualAlloc2)
                result = pVirtualAlloc2(GetCurrentProcess(), address, size, type, PAGE_NOACCESS, nullptr, 0);
            else
                printf("[XMem] VirtualAlloc2 not found!\n");
        }

        printf("[XMem] VirtualAlloc: size=%llX, type=%08X, protection=%08X, result=%p\n", (unsigned long long)size, type, protect, result);
        
        return result;
    }

}