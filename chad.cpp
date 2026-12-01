#include "windows.h"
#include <cstdint>
#include <cstdio>

class APU_ADDRESS {};
class XDspStreamHandle {};
class XDspCommand {};
class commandSequence {};
class XDspClientHandle {};


extern "C" {

    __declspec(dllexport)
    void OutPutString(const char* message)
    {
        OutputDebugStringA(message);
        printf("[Xbox DLL] %s\n", message);
    };
    
    __declspec(dllexport)
    APU_ADDRESS ApuMapVirtualAddress(const void* virtualAddress) {
        OutPutString("Called ApuMapVirtualAddress (chad.cpp)");

        return APU_ADDRESS();
    };

    __declspec(dllexport)
    HRESULT XDspConnectWithMaximumStreamLimit(float* baseBuffer, uint32_t baseBufferLength, uint32_t aggregateImpulseResponseInSecond, uint32_t maximumStreamCoun, uint32_t maximumChannelCount, XDspClientHandle* handle) {
        OutPutString("Called XDspConnectWithMaximumStreamLimit (chad.cpp)");

        return E_FAIL;
    };

    __declspec(dllexport)
    HRESULT XDspDeactivate(XDspStreamHandle handle) {
        OutPutString("Called XDspDeactivate (chad.cpp)");

        return E_FAIL;
    };

    __declspec(dllexport)
    HRESULT XDspDisconnect(XDspClientHandle handle) {
        OutPutString("Called XDspDisconnect (chad.cpp)");

        return E_FAIL;
    };

    __declspec(dllexport)
    HRESULT XDspSubmitCommand(XDspStreamHandle handle, XDspCommand* command, uint32_t* commandSequence) {
        OutPutString("Called XDspSubmitCommand (chad.cpp)");

        return E_FAIL;
    };
}