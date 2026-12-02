#include "windows.h"
#include <cstdio>
#include <cstdint>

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

    __declspec(dllexport)
    HRESULT QueryApiImpl(uint64_t param1, uint64_t param2, uint64_t param3) {
        OutPutString("Called QueryApiImpl (xgameruntime.cpp)");
        
        return E_NOTIMPL;
    };
    
    __declspec(dllexport)
    HRESULT InitializeApiImpl(uint32_t api1, uint32_t api2) {
        OutPutString("Called InitializeApiImpl (xgameruntime.cpp)");

        return S_OK;
    };
    
    __declspec(dllexport)
    HRESULT InitializeApiImplEx(uint64_t api1, uint64_t api2, uint64_t flags) {
        OutPutString("Called InitializeApiImplEx (xgameruntime.cpp)");

        return S_OK;
    };
    
    __declspec(dllexport)
    HRESULT InitializeApiImplEx2(uint64_t api1, uint64_t api2, uint64_t flags, void* param4) {
        OutPutString("Called InitializeApiImplEx2 (xgameruntime.cpp)");

        return S_OK;
    };
    
    __declspec(dllexport)
    bool XErrorReport(HRESULT error, const char* message) {
        OutPutString("Called XErrorReport (xgameruntime.cpp)");

        return false;
    };
    
    __declspec(dllexport)
    bool UninitializeApiImpl() {
        OutPutString("Called UninitializeApiImpl (xgameruntime.cpp)");

        return false;
    };

}