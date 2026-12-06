#include "windows.h"
#include <cstdio>
#include <cstdint>

static bool initialized = false;

class XGameRuntimeOptions {};

class UnknownCustom {
    private: int refCount = 1;
    
    public: virtual HRESULT QueryInterface(REFIID riid, void** ppv) {
        OutPutString("Called AddRef (xgameruntime.cpp)");

        //*ppv = nullptr;

        return S_OK;
    };
    public: virtual ULONG AddRef() {
        OutPutString("Called AddRef (xgameruntime.cpp)");
        return ++refCount;
    };
    public: virtual ULONG Release() {
        OutPutString("Called Release (xgameruntime.cpp)");
        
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
    
    public: virtual HRESULT empty40() {printf("Called empty40 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty41() {printf("Called empty41 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty42() {printf("Called empty42 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty43() {printf("Called empty43 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty44() {printf("Called empty44 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty45() {printf("Called empty45 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty46() {printf("Called empty46 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty47() {printf("Called empty47 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty48() {printf("Called empty48 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty49() {printf("Called empty49 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};

    public: virtual HRESULT empty50() {printf("Called empty50 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty51() {printf("Called empty51 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty52() {printf("Called empty52 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty53() {printf("Called empty53 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty54() {printf("Called empty54 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty55() {printf("Called empty55 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty56() {printf("Called empty56 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty57() {printf("Called empty57 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty58() {printf("Called empty58 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty59() {printf("Called empty59 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty60() {printf("Called empty60 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty61() {printf("Called empty61 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty62() {printf("Called empty62 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty63() {printf("Called empty63 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty64() {printf("Called empty64 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty65() {printf("Called empty65 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty66() {printf("Called empty66 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty67() {printf("Called empty67 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty68() {printf("Called empty68 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty69() {printf("Called empty69 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};

    public: virtual HRESULT empty70() {printf("Called empty70 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty71() {printf("Called empty71 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty72() {printf("Called empty72 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty73() {printf("Called empty73 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty74() {printf("Called empty74 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty75() {printf("Called empty75 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty76() {printf("Called empty76 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty77() {printf("Called empty77 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty78() {printf("Called empty78 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty79() {printf("Called empty79 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty80() {printf("Called empty80 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty81() {printf("Called empty81 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty82() {printf("Called empty82 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty83() {printf("Called empty83 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty84() {printf("Called empty84 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty85() {printf("Called empty85 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty86() {printf("Called empty86 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty87() {printf("Called empty87 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty88() {printf("Called empty88 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty89() {printf("Called empty89 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};

    public: virtual HRESULT empty90() {printf("Called empty90 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty91() {printf("Called empty91 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty92() {printf("Called empty92 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty93() {printf("Called empty93 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty94() {printf("Called empty94 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty95() {printf("Called empty95 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty96() {printf("Called empty96 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty97() {printf("Called empty97 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty98() {printf("Called empty98 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty99() {printf("Called empty99 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty100() {printf("Called empty100 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty101() {printf("Called empty101 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty102() {printf("Called empty102 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty103() {printf("Called empty103 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty104() {printf("Called empty104 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty105() {printf("Called empty105 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty106() {printf("Called empty106 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty107() {printf("Called empty107 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty108() {printf("Called empty108 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty109() {printf("Called empty109 (xgameruntime.cpp)\n"); PrintType(); return S_OK;};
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