#include "windows.h"
#include "d3d12.h"

class SHAPE_CONTEXTS {};
class IAcpHal {};
class APU_ADDRESS {};
int APU_ALLOC_CACHED = 0;

extern "C" {

    __declspec(dllexport)
    HRESULT AcpHalAllocateShapeContexts(  
        SHAPE_CONTEXTS* contextArrays  
    );

    __declspec(dllexport)
    HRESULT AcpHalCreate(  
        IAcpHal** acp  
    );

    __declspec(dllexport)
    HRESULT AcpHalReleaseShapeContexts();

    __declspec(dllexport)
    HRESULT ApuAlloc(  
        void** virtualAddress,  
        APU_ADDRESS* physicalAddress,  
        UINT32 sizeInBytes,  
        UINT32 alignmentInBytes = 4,  
        UINT32 flags = APU_ALLOC_CACHED);

    __declspec(dllexport)
    HRESULT ApuCreateHeap(  
        UINT32 cachedSizeInBytes,  
        UINT32 nonCachedSizeInBytes = 0  
    );

    __declspec(dllexport)
    void ApuFree(  
        void* virtualAddress  
    );

    __declspec(dllexport)
    bool ApuIsVirtualAddressValid(  
        const void* virtualAddress,  
        UINT32 physicalAlignmentInBytes  
    );

    __declspec(dllexport)
    void* ApuMapApuAddress(  
        APU_ADDRESS apuPhysicalAddress  
    );

    __declspec(dllexport)
    APU_ADDRESS ApuMapVirtualAddress(  
        const void* virtualAddress  
    );

}