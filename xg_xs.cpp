#include "windows.h"

extern "C" {

    __declspec(dllexport)
    bool XGSuggestSwizzleMode() {
        OutputDebugStringW(L"Did not suggest swizzle mode (xg_xs.cpp)");
        
        return false;
    }

    __declspec(dllexport)
    void XGCreateTextureComputer() {
        OutputDebugStringW(L"XGCreateTextureComputer failed to create (xg_xs.cpp)");
    }
}