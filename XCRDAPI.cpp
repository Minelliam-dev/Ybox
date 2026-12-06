#include "windows.h"
#include <cstdio>

class UnknownCustom {
    private: int refCount = 1;
    
    public: virtual HRESULT QueryInterface(REFIID riid, void** ppv) {
        OutPutString("Called AddRef (XCRDAPI.cpp)");

        *ppv = nullptr;

        return E_FAIL;
    };
    public: virtual ULONG AddRef() {
        OutPutString("Called AddRef (XCRDAPI.cpp)");
        return ++refCount;
    };
    public: virtual ULONG Release() {
        OutPutString("Called Release (XCRDAPI.cpp)");
        
        refCount -= 1;
        if (refCount == 0) delete this;
        
        return refCount;
    };

    public: void OutPutString(const char* message)
    {
        OutputDebugStringA(message);
        printf("[Xbox DLL] %s\n", message);
    };
};

class IDStorageStatusArrayX : public UnknownCustom {
    public: virtual HRESULT GetHResult(UINT32 index) {
        OutPutString("Called GetHResult (XCRDAPI.cpp)");

        return E_PENDING;
    }
    
    public: virtual bool IsComplete(UINT32 index) {
        OutPutString("Called IsComplete (XCRDAPI.cpp)");
        
        return true;
    }
};

class IDStorageFactoryX : public UnknownCustom {
    public: virtual HRESULT empty1() {OutPutString("Called empty1 (XCRDAPI.cpp)"); return S_OK;};
    public: virtual HRESULT CreateStatusArray(void* arg1, const char* arg2, void** arg3) {
        OutPutString("Called CreateStatusArray (XCRDAPI.cpp)"); 

        //*arg3 = new IDStorageStatusArrayX();

        printf("Return address: %p\n", __builtin_return_address(0));

        auto array = new IDStorageStatusArrayX();
        *arg3 = array;
        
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