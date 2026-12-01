#include "windows.h"
#include <cstdio>

extern "C" {

    __declspec(dllexport)
    void OutPutString(const char* message)
    {
        OutputDebugStringA(message);
        printf("[Xbox DLL] %s\n", message);
    }
    
    __declspec(dllexport)
    bool XGSuggestSwizzleMode() {
        OutPutString("Did not suggest swizzle mode (xg_xs.cpp)");
        
        return false;
    }

    __declspec(dllexport)
    void XGCreateTextureComputer() {
        OutPutString("XGCreateTextureComputer failed to create (xg_xs.cpp)");
    }
}