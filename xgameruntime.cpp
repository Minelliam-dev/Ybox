#include "windows.h"
#include <cstdio>

static bool initialized = false;

class XGameRuntimeOptions {};

extern "C" {

    __declspec(dllexport)
    void OutPutString(const char* message)
    {
        OutputDebugStringA(message);
        printf("[Xbox DLL] %s\n", message);
    }

    __declspec(dllexport)
    HRESULT WINAPI XGameRuntimeInitialize()
    {
        OutPutString("Called XGameRuntimeInitialize (xgameruntime.cpp)");
        
        initialized = true;
        return S_OK;
    }

    __declspec(dllexport)
    void WINAPI XGameRuntimeUninitialize()
    {
        OutPutString("Called XGameRuntimeUninitialize (xgameruntime.cpp)");

        initialized = false;
    }

    __declspec(dllexport)
    HRESULT XGameRuntimeInitializeWithOptions(const XGameRuntimeOptions* options) {
        OutPutString("Called XGameRuntimeInitializeWithOptions (xgameruntime.cpp)");
        
        initialized = true;
        return S_OK;
    }  

}