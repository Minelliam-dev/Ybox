#include "windows.h"
#include <cstdio>

class SHAPE_CONTEXTS {};
class IAcpHal {};
class APU_ADDRESS {};
int APU_ALLOC_CACHED = 0;

extern "C" {

    __declspec(dllexport)
    void OutPutString(const char* message)
    {
        OutputDebugStringA(message);
        printf("[Xbox DLL] %s\n", message);
    };
    
    __declspec(dllexport)
    HRESULT AcpHalAllocateShapeContexts(SHAPE_CONTEXTS* contextArrays) {
        OutPutString("Called AcpHalAllocateShapeContexts (AcpHal.cpp)");

        return E_FAIL;
    };

    __declspec(dllexport)
    HRESULT AcpHalCreate(IAcpHal** acp) {
        OutPutString("Called AcpHalCreate (AcpHal.cpp)");

        return E_FAIL;
    };

    __declspec(dllexport)
    HRESULT AcpHalReleaseShapeContexts() {
        OutPutString("Called AcpHalReleaseShapeContexts (AcpHal.cpp)");

        return E_FAIL;
    };

    __declspec(dllexport)
    HRESULT ApuAlloc(void** virtualAddress, APU_ADDRESS* physicalAddress, UINT32 sizeInBytes, UINT32 alignmentInBytes = 4, UINT32 flags = APU_ALLOC_CACHED) {
        OutPutString("Called ApuAlloc (AcpHal.cpp)");

        return E_FAIL;
    };

    __declspec(dllexport)
    HRESULT ApuCreateHeap(UINT32 cachedSizeInBytes, UINT32 nonCachedSizeInBytes = 0) {
        OutPutString("Called ApuCreateHeap (AcpHal.cpp)");

        return E_FAIL;
    };

    __declspec(dllexport)
    void ApuFree(void* virtualAddress) {
        OutPutString("Called ApuFree (AcpHal.cpp)");

        return;
    };

    __declspec(dllexport)
    bool ApuIsVirtualAddressValid(const void* virtualAddress, UINT32 physicalAlignmentInBytes) {
        OutPutString("Called ApuIsVirtualAddressValid (AcpHal.cpp)");

        return false;
    };

    __declspec(dllexport)
    void* ApuMapApuAddress(APU_ADDRESS apuPhysicalAddress) {
        OutPutString("Called ApuMapApuAddress (AcpHal.cpp)");
    
        return nullptr;
    };

    __declspec(dllexport)
    APU_ADDRESS ApuMapVirtualAddress(const void* virtualAddress) {
        OutPutString("Called ApuMapVirtualAddress (AcpHal.cpp)");

        return APU_ADDRESS();
    };

}