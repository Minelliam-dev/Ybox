#include "windows.h"
#include <cstdio>

class IGameInput {};

extern "C" {

    __declspec(dllexport)
    void OutPutString(const char* message)
    {
        OutputDebugStringA(message);
        printf("[Xbox DLL] %s\n", message);
    };
    
    __declspec(dllexport)
    HRESULT GameInputCreate(IGameInput** output) {
        *output = new IGameInput();
        OutPutString("Called GameInputCreate (GameInput.cpp)");

        return S_OK;
    };
}