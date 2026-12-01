#include "windows.h"
#include <cstdio>

extern "C" {

    __declspec(dllexport)
    void OutPutString(const char* message)
    {
        OutputDebugStringA(message);
        printf("[Xbox DLL] %s\n", message);
    };
    
    __declspec(dllexport)
    HRESULT DStorageGetFactory(  
        REFIID riid,  
        void **ppv  
    ) {
        OutPutString("Called DStorageGetFactory (XCRDAPI.cpp)");

        return E_FAIL;
    };
}