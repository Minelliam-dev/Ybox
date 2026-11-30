#include "windows.h"
#include "d3d12.h"
#include <cstdint>

class APU_ADDRESS {};
class XDspStreamHandle {};
class XDspCommand {};
class commandSequence {};
class XDspClientHandle {};


extern "C" {

    __declspec(dllexport)
    APU_ADDRESS ApuMapVirtualAddress(  
        const void* virtualAddress  
    );

    __declspec(dllexport)
    HRESULT XDspConnectWithMaximumStreamLimit(  
        float* baseBuffer,  
        uint32_t baseBufferLength,  
        uint32_t aggregateImpulseResponseInSeconds,
        uint32_t maximumStreamCount,
        uint32_t maximumChannelCount,  
        XDspClientHandle* handle  
    );

    __declspec(dllexport)
    HRESULT XDspDeactivate(  
        XDspStreamHandle handle
    );

    __declspec(dllexport)
    HRESULT XDspDisconnect(  
        XDspClientHandle handle  
    );

    __declspec(dllexport)
    HRESULT XDspSubmitCommand(  
        XDspStreamHandle handle,  
        XDspCommand* command,  
        uint32_t* commandSequence  
    );
}