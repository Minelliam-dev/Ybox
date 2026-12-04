#include "windows.h"
#include <cstdio>
#include <cstdint>

static bool initialized = false;

class XGameRuntimeOptions {};

class UnknownCustom {
    public: virtual HRESULT QueryInterface(REFIID riid, void** ppv) {
        OutPutString("Called AddRef (xgameruntime.cpp)");
        return E_FAIL;
    };
    public: virtual ULONG AddRef() {
        OutPutString("Called AddRef (xgameruntime.cpp)");
        return 0;
    };
    public: virtual ULONG Release() {
        OutPutString("Called AddRef (xgameruntime.cpp)");
        return 0;
    };

    public: void OutPutString(const char* message)
    {
        OutputDebugStringA(message);
        printf("[Xbox DLL] %s\n", message);
    };
};

class Empty : public UnknownCustom {
    public: const GUID* Type;

    public: Empty(const GUID* type) {
        Type = type;
    }

    void PrintType() {
        printf("class type: 0x%X\n", Type);
        printf(
    "Class ID: {%08lX-%04X-%04X-%02X%02X-%02X%02X%02X%02X}\n",
    Type->Data1,
    Type->Data2,
    Type->Data3,
    Type->Data4[0],
    Type->Data4[1],
    Type->Data4[2],
    Type->Data4[3],
    Type->Data4[4],
    Type->Data4[5],
    Type->Data4[6],
    Type->Data4[7]
);
    };

    public: virtual HRESULT empty() {printf("Called empty (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty1() {printf("Called empty1 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty2() {printf("Called empty2 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty3() {printf("Called empty3 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty4() {printf("Called empty4 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty5() {printf("Called empty5 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty6() {printf("Called empty6 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty7() {printf("Called empty7 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty8() {printf("Called empty8 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty9() {printf("Called empty9 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty10() {printf("Called empty10 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty11() {printf("Called empty11 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty12() {printf("Called empty12 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty13() {printf("Called empty13 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty14() {printf("Called empty14 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty15() {printf("Called empty15 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty16() {printf("Called empty16 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty17() {printf("Called empty17 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty18() {printf("Called empty18 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty19() {printf("Called empty19 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};

    public: virtual HRESULT empty20() {printf("Called empty20 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty21() {printf("Called empty21 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty22() {printf("Called empty22 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty23() {printf("Called empty23 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty24() {printf("Called empty24 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty25() {printf("Called empty25 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty26() {printf("Called empty26 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty27() {printf("Called empty27 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty28() {printf("Called empty28 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty29() {printf("Called empty29 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty30() {printf("Called empty30 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty31() {printf("Called empty31 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty32() {printf("Called empty32 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty33() {printf("Called empty33 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty34() {printf("Called empty34 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty35() {printf("Called empty35 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty36() {printf("Called empty36 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty37() {printf("Called empty37 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty38() {printf("Called empty38 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty39() {printf("Called empty39 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
};

extern "C" {

    __declspec(dllexport)
    void OutPutString(const char* message, const char* msg2 = "")
    {
        OutputDebugStringA(message);
        printf("[Xbox DLL] %s\n", message, msg2);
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
    HRESULT QueryApiImpl(const GUID* classId, const GUID* interfaceId, void** output) {
        OutPutString("Called QueryApiImpl (xgameruntime.cpp)");

        *output = new Empty(classId);

        return S_OK;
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
        OutPutString("Called XErrorReport (xgameruntime.cpp): ", message);

        return false;
    };
    
    __declspec(dllexport)
    bool UninitializeApiImpl() {
        OutPutString("Called UninitializeApiImpl (xgameruntime.cpp)");

        return false;
    };

}