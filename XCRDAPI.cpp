#include "windows.h"
#include <cstdio>

class UnknownCustom {
    private: int refCount = 1;
    
    public: virtual HRESULT QueryInterface(REFIID riid, void** ppv) {
        OutPutString("Called AddRef (XCRDAPI.cpp)");

        //*ppv = nullptr;

        return S_OK;
    };
    public: virtual HRESULT AddRef() {
        OutPutString("Called AddRef (XCRDAPI.cpp)");
        return ++refCount;
    };
    public: virtual HRESULT Release() {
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

class Empty : public UnknownCustom {

    void PrintType() {};

    public: virtual UINT64 empty() {printf("Called empty (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty1() {printf("Called empty1 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty2() {printf("Called empty2 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty3() {printf("Called empty3 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty4() {printf("Called empty4 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty5() {printf("Called empty5 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty6() {printf("Called empty6 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty7() {printf("Called empty7 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty8() {printf("Called empty8 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty9() {printf("Called empty9 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty10() {printf("Called empty10 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty11() {printf("Called empty11 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty12() {printf("Called empty12 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty13() {printf("Called empty13 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty14() {printf("Called empty14 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty15() {printf("Called empty15 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty16() {printf("Called empty16 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty17() {printf("Called empty17 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty18() {printf("Called empty18 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty19() {printf("Called empty19 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};

    public: virtual UINT64 empty20() {printf("Called empty20 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty21() {printf("Called empty21 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty22() {printf("Called empty22 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty23() {printf("Called empty23 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty24() {printf("Called empty24 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty25() {printf("Called empty25 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty26() {printf("Called empty26 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty27() {printf("Called empty27 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty28() {printf("Called empty28 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty29() {printf("Called empty29 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty30() {printf("Called empty30 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty31() {printf("Called empty31 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty32() {printf("Called empty32 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty33() {printf("Called empty33 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty34() {printf("Called empty34 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty35() {printf("Called empty35 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty36() {printf("Called empty36 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty37() {printf("Called empty37 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty38() {printf("Called empty38 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty39() {printf("Called empty39 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    
    public: virtual UINT64 empty40() {printf("Called empty40 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty41() {printf("Called empty41 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty42() {printf("Called empty42 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty43() {printf("Called empty43 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty44() {printf("Called empty44 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty45() {printf("Called empty45 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty46() {printf("Called empty46 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty47() {printf("Called empty47 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty48() {printf("Called empty48 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty49() {printf("Called empty49 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};

    public: virtual UINT64 empty50() {printf("Called empty50 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty51() {printf("Called empty51 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty52() {printf("Called empty52 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty53() {printf("Called empty53 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty54() {printf("Called empty54 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty55() {printf("Called empty55 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty56() {printf("Called empty56 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty57() {printf("Called empty57 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty58() {printf("Called empty58 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty59() {printf("Called empty59 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty60() {printf("Called empty60 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty61() {printf("Called empty61 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty62() {printf("Called empty62 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty63() {printf("Called empty63 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty64() {printf("Called empty64 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty65() {printf("Called empty65 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty66() {printf("Called empty66 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty67() {printf("Called empty67 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty68() {printf("Called empty68 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty69() {printf("Called empty69 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};

    public: virtual UINT64 empty70() {printf("Called empty70 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty71() {printf("Called empty71 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty72() {printf("Called empty72 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty73() {printf("Called empty73 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty74() {printf("Called empty74 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty75() {printf("Called empty75 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty76() {printf("Called empty76 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty77() {printf("Called empty77 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty78() {printf("Called empty78 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty79() {printf("Called empty79 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty80() {printf("Called empty80 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty81() {printf("Called empty81 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty82() {printf("Called empty82 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty83() {printf("Called empty83 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty84() {printf("Called empty84 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty85() {printf("Called empty85 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty86() {printf("Called empty86 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty87() {printf("Called empty87 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty88() {printf("Called empty88 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty89() {printf("Called empty89 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};

    public: virtual UINT64 empty90() {printf("Called empty90 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty91() {printf("Called empty91 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty92() {printf("Called empty92 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty93() {printf("Called empty93 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty94() {printf("Called empty94 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty95() {printf("Called empty95 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty96() {printf("Called empty96 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty97() {printf("Called empty97 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty98() {printf("Called empty98 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty99() {printf("Called empty99 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty100() {printf("Called empty100 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty101() {printf("Called empty101 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty102() {printf("Called empty102 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty103() {printf("Called empty103 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty104() {printf("Called empty104 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty105() {printf("Called empty105 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty106() {printf("Called empty106 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty107() {printf("Called empty107 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty108() {printf("Called empty108 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty109() {printf("Called empty109 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};

    public: virtual UINT64 empty110() {printf("Called empty110 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty111() {printf("Called empty111 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty112() {printf("Called empty112 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty113() {printf("Called empty113 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty114() {printf("Called empty114 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty115() {printf("Called empty115 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty116() {printf("Called empty116 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty117() {printf("Called empty117 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty118() {printf("Called empty118 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty119() {printf("Called empty119 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty120() {printf("Called empty120 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty121() {printf("Called empty121 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty122() {printf("Called empty122 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty123() {printf("Called empty123 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty124() {printf("Called empty124 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty125() {printf("Called empty125 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty126() {printf("Called empty126 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty127() {printf("Called empty127 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty128() {printf("Called empty128 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty129() {printf("Called empty129 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};

    public: virtual UINT64 empty130() {printf("Called empty130 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty131() {printf("Called empty131 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty132() {printf("Called empty132 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty133() {printf("Called empty133 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty134() {printf("Called empty134 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty135() {printf("Called empty135 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty136() {printf("Called empty136 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty137() {printf("Called empty137 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty138() {printf("Called empty138 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty139() {printf("Called empty139 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty140() {printf("Called empty140 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty141() {printf("Called empty141 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty142() {printf("Called empty142 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty143() {printf("Called empty143 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty144() {printf("Called empty144 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty145() {printf("Called empty145 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty146() {printf("Called empty146 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty147() {printf("Called empty147 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty148() {printf("Called empty148 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty149() {printf("Called empty149 (XCRDAPI.cpp)\n"); PrintType(); return S_OK;};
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
    public: virtual HRESULT OpenFile(const wchar_t* path, REFIID riid, void** ppv) {
        printf("[Xbox DLL] OpenFile %ls (XCRDAPI.cpp)\n", path);
        *ppv = new Empty();
        return S_OK;
    }
    public: virtual HRESULT CreateStatusArray(UINT32 capacity, const char* name, REFIID riid, void** ppv) {
        printf("[Xbox DLL] CreateStatusArray capacity=%u name=%s (XCRDAPI.cpp)\n", capacity, name ? name : "(null)");
        *ppv = new IDStorageStatusArrayX();
        return S_OK;
    }
    public: virtual HRESULT empty6() {OutPutString("Called empty6 (XCRDAPI.cpp)"); return S_OK;};
    public: virtual HRESULT empty7() {OutPutString("Called empty7 (XCRDAPI.cpp)"); return S_OK;};
    public: virtual HRESULT SetStagingBufferSize(DWORD sizeInBytes) {
        OutPutString("Called SetStagingBufferSize (XCRDAPI.cpp)");
        printf("SizeInBytes: %p\n", sizeInBytes);

        return S_OK;
    }

    public: virtual HRESULT empty9() { OutPutString("Called empty9 / slot 9 (XCRDAPI.cpp)"); return S_OK; }

    public: virtual HRESULT CreateQueue(const void* desc, REFIID riid, void** ppv) {
        const char* name = *reinterpret_cast<const char* const*>(reinterpret_cast<const char*>(desc) + 0x10);
        printf("[Xbox DLL] CreateQueue name=%s (XCRDAPI.cpp)\n", name ? name : "(null)");
        *ppv = new Empty();
        return S_OK;
    }

    public: virtual HRESULT empty11() {OutPutString("Called empty11 (XCRDAPI.cpp)"); return S_OK;};
    public: virtual HRESULT empty12() {OutPutString("Called empty12 (XCRDAPI.cpp)"); return S_OK;};
    public: virtual HRESULT empty13() {OutPutString("Called empty13 (XCRDAPI.cpp)"); return S_OK;};
    public: virtual HRESULT empty14() {OutPutString("Called empty14 (XCRDAPI.cpp)"); return S_OK;};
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
