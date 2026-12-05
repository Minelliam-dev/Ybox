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
        OutPutString("Called XMemMapPhysicalPages (xmem.cpp)");

        if (!MapUserPhysicalPages(VirtualAddress, NumberOfPages, PageArray))
        {
            OutPutString("MapUserPhysicalPages failed");
            return nullptr;
        }

        return VirtualAddress;
    }

    __declspec(dllexport)
    BOOL XMemAllocatePhysicalPages(ULONG_PTR Flags, PULONG_PTR NumberOfPages, PULONG_PTR PageArray)
    {
        OutPutString("Called XMemAllocatePhysicalPages (xmem.cpp)");

        if (!NumberOfPages || !PageArray)
            return FALSE;

        const ULONG_PTR requested = *NumberOfPages;
        printf("Flags: 0x%llX\n", (unsigned long long)Flags);
        printf("Requested pages: %llu\n",
            (unsigned long long)requested);

        std::lock_guard<std::mutex> lock(PhysicalPagesMutex);

        for (ULONG_PTR i = 0; i < requested; i++)
        {
            void* memory = VirtualAlloc(
                nullptr,
                65536,
                MEM_RESERVE | MEM_COMMIT,
                PAGE_READWRITE
            );

            if (!memory)
            {
                printf("[XMem] VirtualAlloc failed: %lu\n",
                    GetLastError());

                return FALSE;
            }

            ULONG_PTR id = NextPageID++;

            PhysicalPages[id] = memory;
            PageArray[i] = id;
        }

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
    BOOL XMemMapPhysicalPagesScatter(PVOID *VirtualAddressArray, ULONG_PTR NumberOfPages, PULONG_PTR PageArray)
    {
        OutPutString("Called XMemMapPhysicalPagesScatter (xmem.cpp)");
        
        return false;
    }

    __declspec(dllexport)
    int XMemTransferMemory(int value)
    {
        OutPutString("Called XMemTransferMemory (xmem.cpp)");
        
        return value * 2;
    }

    DWORD GetWindowsTypeX(DWORD XboxType) {
        DWORD out = XboxType;
        
        if (out == 0x20402000) {
            out = MEM_RESERVE;
        }
        else if (out == 0x20003000) {
            out = MEM_RESERVE | MEM_COMMIT;
        }
        else if (out == 0x20403000 || out == 0x20401000) {
            out = MEM_RESERVE | MEM_COMMIT;
        }
        else if (out == 0x20402000 || out == 0x20003000 || out == 0x20403000) {
            out = MEM_RESERVE;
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
        type = GetWindowsTypeX(type);

        printf("Called XMemVirtualAlloc (xmem.cpp) Allocation size: 0x%X\n", size);

        PVOID result = VirtualAlloc(address, size, type, GetWindowsProtectX(protect));

        printf(
            "[XMem] VirtualAlloc: size=%llX, type=%08X, protection=%08X, result=%p\n",
            (unsigned long long)size,
            type,
            protect,
            result
        );
        
        return result;
    }

}