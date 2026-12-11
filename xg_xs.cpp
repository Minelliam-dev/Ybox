#include "windows.h"
#include <cstdio>

class UnknownCustom {
    private: int refCount = 1;
    
    public: virtual HRESULT QueryInterface(REFIID riid, void** ppv) {
        OutPutString("Called AddRef (xg_xs.cpp)");

        //*ppv = nullptr;

        return S_OK;
    };
    public: virtual HRESULT AddRef() {
        OutPutString("Called AddRef (xg_xs.cpp)");
        return ++refCount;
    };
    public: virtual HRESULT Release() {
        OutPutString("Called Release (xg_xs.cpp)");
        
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

    public: virtual UINT64 empty() {printf("Called empty (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty1() {printf("Called empty1 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty2() {printf("Called empty2 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty3() {printf("Called empty3 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty4() {printf("Called empty4 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty5() {printf("Called empty5 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty6() {printf("Called empty6 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty7() {printf("Called empty7 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty8() {printf("Called empty8 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty9() {printf("Called empty9 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty10() {printf("Called empty10 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty11() {printf("Called empty11 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty12() {printf("Called empty12 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty13() {printf("Called empty13 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty14() {printf("Called empty14 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty15() {printf("Called empty15 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty16() {printf("Called empty16 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty17() {printf("Called empty17 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty18() {printf("Called empty18 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty19() {printf("Called empty19 (xg_xs.cpp)\n"); PrintType(); return S_OK;};

    public: virtual UINT64 empty20() {printf("Called empty20 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty21() {printf("Called empty21 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty22() {printf("Called empty22 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty23() {printf("Called empty23 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty24() {printf("Called empty24 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty25() {printf("Called empty25 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty26() {printf("Called empty26 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty27() {printf("Called empty27 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty28() {printf("Called empty28 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty29() {printf("Called empty29 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty30() {printf("Called empty30 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty31() {printf("Called empty31 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty32() {printf("Called empty32 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty33() {printf("Called empty33 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty34() {printf("Called empty34 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty35() {printf("Called empty35 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty36() {printf("Called empty36 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty37() {printf("Called empty37 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty38() {printf("Called empty38 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty39() {printf("Called empty39 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    
    public: virtual UINT64 empty40() {printf("Called empty40 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty41() {printf("Called empty41 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty42() {printf("Called empty42 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty43() {printf("Called empty43 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty44() {printf("Called empty44 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty45() {printf("Called empty45 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty46() {printf("Called empty46 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty47() {printf("Called empty47 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty48() {printf("Called empty48 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty49() {printf("Called empty49 (xg_xs.cpp)\n"); PrintType(); return S_OK;};

    public: virtual UINT64 empty50() {printf("Called empty50 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty51() {printf("Called empty51 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty52() {printf("Called empty52 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty53() {printf("Called empty53 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty54() {printf("Called empty54 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty55() {printf("Called empty55 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty56() {printf("Called empty56 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty57() {printf("Called empty57 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty58() {printf("Called empty58 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty59() {printf("Called empty59 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty60() {printf("Called empty60 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty61() {printf("Called empty61 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty62() {printf("Called empty62 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty63() {printf("Called empty63 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty64() {printf("Called empty64 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty65() {printf("Called empty65 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty66() {printf("Called empty66 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty67() {printf("Called empty67 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty68() {printf("Called empty68 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty69() {printf("Called empty69 (xg_xs.cpp)\n"); PrintType(); return S_OK;};

    public: virtual UINT64 empty70() {printf("Called empty70 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty71() {printf("Called empty71 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty72() {printf("Called empty72 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty73() {printf("Called empty73 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty74() {printf("Called empty74 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty75() {printf("Called empty75 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty76() {printf("Called empty76 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty77() {printf("Called empty77 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty78() {printf("Called empty78 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty79() {printf("Called empty79 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty80() {printf("Called empty80 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty81() {printf("Called empty81 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty82() {printf("Called empty82 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty83() {printf("Called empty83 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty84() {printf("Called empty84 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty85() {printf("Called empty85 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty86() {printf("Called empty86 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty87() {printf("Called empty87 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty88() {printf("Called empty88 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty89() {printf("Called empty89 (xg_xs.cpp)\n"); PrintType(); return S_OK;};

    public: virtual UINT64 empty90() {printf("Called empty90 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty91() {printf("Called empty91 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty92() {printf("Called empty92 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty93() {printf("Called empty93 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty94() {printf("Called empty94 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty95() {printf("Called empty95 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty96() {printf("Called empty96 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty97() {printf("Called empty97 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty98() {printf("Called empty98 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty99() {printf("Called empty99 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty100() {printf("Called empty100 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty101() {printf("Called empty101 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty102() {printf("Called empty102 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty103() {printf("Called empty103 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty104() {printf("Called empty104 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty105() {printf("Called empty105 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty106() {printf("Called empty106 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty107() {printf("Called empty107 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty108() {printf("Called empty108 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty109() {printf("Called empty109 (xg_xs.cpp)\n"); PrintType(); return S_OK;};

    public: virtual UINT64 empty110() {printf("Called empty110 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty111() {printf("Called empty111 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty112() {printf("Called empty112 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty113() {printf("Called empty113 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty114() {printf("Called empty114 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty115() {printf("Called empty115 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty116() {printf("Called empty116 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty117() {printf("Called empty117 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty118() {printf("Called empty118 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty119() {printf("Called empty119 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty120() {printf("Called empty120 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty121() {printf("Called empty121 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty122() {printf("Called empty122 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty123() {printf("Called empty123 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty124() {printf("Called empty124 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty125() {printf("Called empty125 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty126() {printf("Called empty126 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty127() {printf("Called empty127 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty128() {printf("Called empty128 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty129() {printf("Called empty129 (xg_xs.cpp)\n"); PrintType(); return S_OK;};

    public: virtual UINT64 empty130() {printf("Called empty130 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty131() {printf("Called empty131 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty132() {printf("Called empty132 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty133() {printf("Called empty133 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty134() {printf("Called empty134 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty135() {printf("Called empty135 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty136() {printf("Called empty136 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty137() {printf("Called empty137 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty138() {printf("Called empty138 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty139() {printf("Called empty139 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty140() {printf("Called empty140 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty141() {printf("Called empty141 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty142() {printf("Called empty142 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty143() {printf("Called empty143 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty144() {printf("Called empty144 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty145() {printf("Called empty145 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty146() {printf("Called empty146 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty147() {printf("Called empty147 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty148() {printf("Called empty148 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty149() {printf("Called empty149 (xg_xs.cpp)\n"); PrintType(); return S_OK;};
};

extern "C" {

    __declspec(dllexport)
    void OutPutString(const char* message)
    {
        OutputDebugStringA(message);
        printf("[Xbox DLL] %s\n", message);
    }
    
    __declspec(dllexport)
    bool XGSuggestSwizzleMode() {
        OutPutString("Did not suggest swizzle mode (xg_xs.cpp)");
        
        return true;
    }

    __declspec(dllexport)
    void XGCreateTextureComputer(const void* pDesc, void** ppComputer) {
        OutPutString("Called XGCreateTextureComputer (xg_xs.cpp)");

        *ppComputer = new Empty();
    }
}