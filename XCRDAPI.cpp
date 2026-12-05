#include "windows.h"
#include <cstdio>

class UnknownCustom {
    private: int refCount = 0;
    
    public: virtual HRESULT QueryInterface(REFIID riid, void** ppv) {
        OutPutString("Called AddRef (xgameruntime.cpp)");
        return E_FAIL;
    };
    public: virtual ULONG AddRef() {
        OutPutString("Called AddRef (xgameruntime.cpp)");
        return ++refCount;
    };
    public: virtual ULONG Release() {
        OutPutString("Called AddRef (xgameruntime.cpp)");
        return --refCount;
    };

    public: void OutPutString(const char* message)
    {
        OutputDebugStringA(message);
        printf("[Xbox DLL] %s\n", message);
    };
};

class IDStorageFactoryX : public UnknownCustom {
    public: virtual HRESULT empty1() {OutPutString("Called empty1 (XCRDAPI.cpp)"); return S_OK;};
    public: virtual HRESULT CreateStatusArray(UINT32 capacity, PCSTR name, REFIID riid, void **ppv) {
        OutPutString("Called CreateStatusArray (XCRDAPI.cpp)"); 

        //*ppv = nullptr;

        return S_OK;
    };
    public: virtual HRESULT empty3() {OutPutString("Called empty3 (XCRDAPI.cpp)"); return S_OK;};
    public: virtual HRESULT empty4() {OutPutString("Called empty4 (XCRDAPI.cpp)"); return S_OK;};
    public: virtual HRESULT empty5() {OutPutString("Called empty5 (XCRDAPI.cpp)"); return S_OK;};

    public: virtual HRESULT SetStagingBufferSize(DWORD sizeInBytes) {
        OutPutString("Called SetStagingBufferSize (XCRDAPI.cpp)");
        printf("SizeInBytes: %p\n", sizeInBytes);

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

        *ppv = new IDStorageFactoryX;

        return S_OK;
    };
}