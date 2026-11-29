#include <windows.h>

typedef struct XMEM_WORKING_SET_STATISTICS XMEM_WORKING_SET_STATISTICS;
typedef XMEM_WORKING_SET_STATISTICS* PXMEM_WORKING_SET_STATISTICS;

extern "C" {

    __declspec(dllexport)
    PVOID XMemAlloc(SIZE_T Size, ULONGLONG Attributes)
    {
        return HeapAlloc(GetProcessHeap(), 0, Size);
    }

    __declspec(dllexport)
    PVOID XMemAllocDefault(SIZE_T Size, ULONGLONG Attributes)
    {
        return XMemAlloc(Size, Attributes);
    }

    __declspec(dllexport)
    PVOID XMemMapPhysicalPages(PVOID VirtualAddress, ULONG_PTR NumberOfPages, PULONG_PTR PageArray)
    {
        return nullptr;
    }

    __declspec(dllexport)
    void XMemFree(PVOID Address, ULONGLONG Attributes)
    {
        if (Address) HeapFree(GetProcessHeap(), 0, Address);
    }

    __declspec(dllexport)
    void XMemFreeDefault(PVOID Address, ULONGLONG Attributes)
    {
        XMemFree(Address, Attributes);
    }

    __declspec(dllexport)
    BOOL XMemFreePhysicalPages(ULONG_PTR NumberOfPages, PULONG_PTR PageArray)
    {
        return false;
    }

    __declspec(dllexport)
    BOOL XMemGetWorkingSetStatistics(_In_ DWORD WorkingSetFlags, PXMEM_WORKING_SET_STATISTICS Statistics)
    {
        return false;
    }

    __declspec(dllexport)
    bool XMemIsToolsMemAvailable()
    {
        return false;
    }

    __declspec(dllexport)
    BOOL XMemMapPhysicalPagesScatter(PVOID *VirtualAddressArray, ULONG_PTR NumberOfPages, PULONG_PTR PageArray)
    {
        return false;
    }

    __declspec(dllexport)
    int XMemTransferMemory(int value)
    {
        return value * 2;
    }

    __declspec(dllexport)
    void* WINAPI XMemVirtualAlloc(void* address, SIZE_T size, DWORD allocType, DWORD protect)
    {
        // Strip or translate console-only bits before passing through
        DWORD pcAllocType = allocType & (MEM_COMMIT | MEM_RESERVE | MEM_RESET | MEM_TOP_DOWN);
        DWORD pcProtect   = protect & 0xFF;   // keep standard PAGE_* values only

        void* p = VirtualAlloc(address, size, pcAllocType, pcProtect);
        if (!p) {
            // log it — you'll want a trace of every call while bringing this up
            OutputDebugStringA("XMemVirtualAlloc failed\n");
        }
        return p;
    }

}