#include "windows.h"
#include <cstdint>
#include <cstdio>


class XApuResult {};
class XApuCommandId {};
class XApuConnectInputParameters {};
class XApuConnectOutputParameters {};
class XApuHandle {};


extern "C" {

    __declspec(dllexport)
    void OutPutString(const char* message)
    {
        OutputDebugStringA(message);
        printf("[Xbox DLL] %s\n", message);
    };
    
    __declspec(dllexport)
    uint32_t XApuGetResultCount(XApuHandle handle, uint32_t* totalResultCount) {
        OutPutString("Called XApuGetResultCount (xapu.cpp)");

        return E_FAIL;
    };

    __declspec(dllexport)
    HRESULT XApuDequeueResult(XApuHandle handle, XApuResult* commandResult) {
        OutPutString("Called XApuDequeueResult (xapu.cpp)");

        return E_FAIL;
    };

    __declspec(dllexport)
    HRESULT XApuEnqueueCommand(XApuHandle handle, XApuCommandId* command, uint32_t* totalCommandCount) {
        OutPutString("Called XApuEnqueueCommand (xapu.cpp)");

        return E_FAIL;
    };

    __declspec(dllexport)
    HRESULT XApuConnect(XApuConnectInputParameters* params, XApuConnectOutputParameters* data, XApuHandle* handle) {
        OutPutString("Called XApuConnect (xapu.cpp)");

        return E_FAIL;
    };

    __declspec(dllexport)
    HRESULT XApuDisconnect(XApuHandle handle) {
        OutPutString("Called XApuDisconnect (xapu.cpp)");

        return E_FAIL;
    };
}