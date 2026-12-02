#include "windows.h"
#include <cstdio>

class UnknownCustom {
    public: virtual HRESULT QueryInterface(REFIID riid, void** ppv) {
        OutPutString("Called AddRef (IGameInput)");
        return E_FAIL;
    };
    public: virtual ULONG AddRef() {
        OutPutString("Called AddRef (IGameInput)");
        return 0;
    };
    public: virtual ULONG Release() {
        OutPutString("Called AddRef (IGameInput)");
        return 0;
    };

    public: void OutPutString(const char* message)
    {
        OutputDebugStringA(message);
        printf("[Xbox DLL] %s\n", message);
    };
};

class Factory : public UnknownCustom {
    public: virtual HRESULT empty1() {return S_OK;};
    public: virtual HRESULT empty2() {return S_OK;};
    public: virtual HRESULT empty3() {return S_OK;};
    public: virtual HRESULT empty4() {return S_OK;};
    public: virtual HRESULT empty5() {return S_OK;};

    public: virtual HRESULT Func(DWORD flags) {
        OutPutString("Called Func (XCRDAPI.cpp)");
        
        char buffer[128];

    sprintf_s(buffer, "Called DirectStorage factory method. Flags: 0x%X", flags);

    OutPutString(buffer);

        return S_OK;
    }
};

extern "C" {

    __declspec(dllexport)
    void OutPutString(const char* message)
    {
        OutputDebugStringA(message);
        printf("[Xbox DLL] %s\n", message);
    };

    __declspec(dllexport)
    HRESULT DStorageGetFactory(REFIID riid, void **ppv) {
        OutPutString("Called DStorageGetFactory (XCRDAPI.cpp)");

        *ppv = new Factory;

        return S_OK;
    };
}