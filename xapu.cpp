#include "windows.h"
#include "d3d12.h"
#include <cstdint>

class XApuResult {};
class XApuCommandId {};
class XApuConnectInputParameters {};
class XApuConnectOutputParameters {};
class XApuHandle {};


extern "C" {

    __declspec(dllexport)
    uint32_t XApuGetResultCount(  
        XApuHandle handle,  
        uint32_t* totalResultCount  
    );

    __declspec(dllexport)
    HRESULT XApuDequeueResult(  
        XApuHandle handle,  
        XApuResult* commandResult  
    );

    __declspec(dllexport)
    HRESULT XApuEnqueueCommand(  
        XApuHandle handle,  
        XApuCommandId* command,  
        uint32_t* totalCommandCount  
    );

    __declspec(dllexport)
    HRESULT XApuConnect(  
        XApuConnectInputParameters* params,  
        XApuConnectOutputParameters* data,  
        XApuHandle* handle  
    );

    __declspec(dllexport)
    HRESULT XApuDisconnect(  
        XApuHandle handle  
    );
}