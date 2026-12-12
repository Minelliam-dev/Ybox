#include "windows.h"
#include <d3d12.h>
#include <dxgi1_6.h>
#include <wrl.h>
#include <cstdio>
#include <new>
#include <cstddef>
#include <utility>
#include <cstdint>
#include <vector>
#include <dxgi1_4.h>

void OutPutString(const char* message)
{
    OutputDebugStringA(message);
    printf("[Xbox DLL] %s\n", message);
};

struct QueueX {
    void**                   vtbl;
    LONG                     refs;
    ID3D12CommandQueue*      real;
    void*                    device;
    D3D12_COMMAND_QUEUE_DESC desc;
};

static HWND                       g_wnd;
static ID3D12Device*              g_rdev;
static ID3D12CommandQueue*        g_pq;
static IDXGISwapChain3*           g_swap;
static ID3D12DescriptorHeap*      g_rtvHeap;
static UINT                       g_rtvInc;
static ID3D12CommandAllocator*    g_pAlloc;
static ID3D12GraphicsCommandList* g_pList;
static ID3D12Fence*               g_pFence;
static HANDLE                     g_pEvent;
static UINT64                     g_pVal;
static BOOL CALLBACK FindGameWindowCb(HWND h, LPARAM lp) {
    DWORD pid = 0; GetWindowThreadProcessId(h, &pid);
    if (pid != GetCurrentProcessId() || !IsWindowVisible(h) || GetWindow(h, GW_OWNER)) return TRUE;
    RECT rc; GetClientRect(h, &rc);
    if (rc.right - rc.left < 64 || rc.bottom - rc.top < 64) return TRUE;   // skip tiny helper windows
    *(HWND*)lp = h;
    return FALSE;
}

static HWND FindGameWindow() {
    HWND h = nullptr;
    EnumWindows(FindGameWindowCb, (LPARAM)&h);
    return h;
}

static UINT g_bbW, g_bbH;

static bool InitPresenter(QueueX* q) {
    g_wnd = FindGameWindow();
    if (!g_wnd) return false;                                  // not created yet, try again next present

    if (FAILED(q->real->GetDevice(IID_PPV_ARGS(&g_rdev)))) return false;

    D3D12_COMMAND_QUEUE_DESC qd = {}; qd.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
    g_rdev->CreateCommandQueue(&qd, IID_PPV_ARGS(&g_pq));

    RECT rc; GetClientRect(g_wnd, &rc);
    g_bbW = rc.right - rc.left; g_bbH = rc.bottom - rc.top;

    IDXGIFactory4* fac = nullptr;
    if (FAILED(CreateDXGIFactory2(0, IID_PPV_ARGS(&fac)))) return false;
    DXGI_SWAP_CHAIN_DESC1 sd = {};
    sd.Width = g_bbW; sd.Height = g_bbH; sd.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    sd.SampleDesc.Count = 1; sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.BufferCount = 2; sd.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
    IDXGISwapChain1* sc1 = nullptr;
    HRESULT hr = fac->CreateSwapChainForHwnd(g_pq, g_wnd, &sd, nullptr, nullptr, &sc1);
    fac->MakeWindowAssociation(g_wnd, DXGI_MWA_NO_ALT_ENTER);   // the game handles its own input
    fac->Release();
    if (FAILED(hr)) { printf("[Ybox] CreateSwapChainForHwnd failed hr=0x%08lX\n", (unsigned long)hr); return false; }
    sc1->QueryInterface(IID_PPV_ARGS(&g_swap)); sc1->Release();

    D3D12_DESCRIPTOR_HEAP_DESC hd = {}; hd.Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV; hd.NumDescriptors = 2;
    g_rdev->CreateDescriptorHeap(&hd, IID_PPV_ARGS(&g_rtvHeap));
    g_rtvInc = g_rdev->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);

    g_rdev->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(&g_pAlloc));
    g_rdev->CreateCommandList(0, D3D12_COMMAND_LIST_TYPE_DIRECT, g_pAlloc, nullptr, IID_PPV_ARGS(&g_pList));
    g_pList->Close();
    g_rdev->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&g_pFence));
    g_pEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    printf("[Ybox] presenter ready on game window %p (%ux%u)\n", (void*)g_wnd, g_bbW, g_bbH);
    return true;
}

static void Barrier(ID3D12Resource* res, D3D12_RESOURCE_STATES a, D3D12_RESOURCE_STATES b) {
    D3D12_RESOURCE_BARRIER br = {}; br.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
    br.Transition.pResource = res; br.Transition.StateBefore = a; br.Transition.StateAfter = b;
    br.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
    g_pList->ResourceBarrier(1, &br);
}

static void PresentFrame(QueueX* q) {
    static bool failed = false;
    if (failed) return;
    if (!g_swap) {
        if (!g_wnd && !FindGameWindow()) return;              // window not up yet, retry next frame
        if (!InitPresenter(q)) { failed = true; return; }
    }

    RECT rc; GetClientRect(g_wnd, &rc);
    UINT w = rc.right - rc.left, h = rc.bottom - rc.top;
    if (w && h && (w != g_bbW || h != g_bbH)) {               // window resized
        g_swap->ResizeBuffers(0, w, h, DXGI_FORMAT_UNKNOWN, 0);
        g_bbW = w; g_bbH = h;
    }

    UINT idx = g_swap->GetCurrentBackBufferIndex();
    ID3D12Resource* bb = nullptr; g_swap->GetBuffer(idx, IID_PPV_ARGS(&bb));
    D3D12_CPU_DESCRIPTOR_HANDLE rtv = g_rtvHeap->GetCPUDescriptorHandleForHeapStart();
    rtv.ptr += idx * g_rtvInc;
    g_rdev->CreateRenderTargetView(bb, nullptr, rtv);

    g_pAlloc->Reset(); g_pList->Reset(g_pAlloc, nullptr);
    Barrier(bb, D3D12_RESOURCE_STATE_PRESENT, D3D12_RESOURCE_STATE_RENDER_TARGET);
    float t = (float)(g_pVal % 60) / 60.0f;
    float col[4] = { 0.1f, t, 1.0f - t, 1.0f };
    g_pList->ClearRenderTargetView(rtv, col, 0, nullptr);
    Barrier(bb, D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PRESENT);
    g_pList->Close();
    ID3D12CommandList* l = g_pList; g_pq->ExecuteCommandLists(1, &l);
    g_swap->Present(1, 0);

    g_pq->Signal(g_pFence, ++g_pVal);
    if (g_pFence->GetCompletedValue() < g_pVal) { g_pFence->SetEventOnCompletion(g_pVal, g_pEvent); WaitForSingleObject(g_pEvent, 1000); }
    bb->Release();
}

struct ResourceX {
    void** vtbl;
    LONG refs;
    void* device;
    D3D12_RESOURCE_DESC desc;
    UINT64 gpuVA;
    void* cpuMem;
};

static UINT64  WINAPI Q_Nop() { return 0; }

static void* g_resVtbl[64];

static HRESULT WINAPI R_QI(ResourceX* r, REFIID, void** ppv) { if (!ppv) return E_POINTER; *ppv = r; InterlockedIncrement(&r->refs); return S_OK; }
static ULONG   WINAPI R_AddRef (ResourceX* r) { return InterlockedIncrement(&r->refs); }
static ULONG   WINAPI R_Release(ResourceX* r) { return InterlockedDecrement(&r->refs); }   // never freed
static HRESULT WINAPI R_GetDevice(ResourceX* r, REFIID, void** ppv) { if (ppv) *ppv = r->device; return S_OK; }

static HRESULT WINAPI R_Map(ResourceX* r, UINT, const D3D12_RANGE*, void** pData) {
    if (pData) *pData = r->cpuMem;
    return r->cpuMem ? S_OK : E_FAIL;
}

static D3D12_RESOURCE_DESC* WINAPI R_GetDesc(void* a, void* b) {
    ResourceX* r; D3D12_RESOURCE_DESC* out;
    if (*(void***)a == g_resVtbl) { r = (ResourceX*)a; out = (D3D12_RESOURCE_DESC*)b; }
    else                          { r = (ResourceX*)b; out = (D3D12_RESOURCE_DESC*)a; }
    *out = r->desc;
    return out;
}

static UINT64 WINAPI R_GetGPUVirtualAddress(ResourceX* r) { return r->gpuVA; }

static void InitResVtbl() {
    if (g_resVtbl[0]) return;
    for (auto& s : g_resVtbl) s = (void*)Q_Nop;
    g_resVtbl[0]  = (void*)R_QI;
    g_resVtbl[1]  = (void*)R_AddRef;
    g_resVtbl[2]  = (void*)R_Release;
    g_resVtbl[7]  = (void*)R_GetDevice;
    g_resVtbl[8]  = (void*)R_Map;
    g_resVtbl[10] = (void*)R_GetDesc;
    g_resVtbl[11] = (void*)R_GetGPUVirtualAddress;
}

static UINT64 EstimateResourceSize(const D3D12_RESOURCE_DESC* d) {
    if (d->Dimension == D3D12_RESOURCE_DIMENSION_BUFFER) return d->Width ? d->Width : 0x10000;
    UINT64 sz = d->Width * (UINT64)(d->Height ? d->Height : 1) * (d->DepthOrArraySize ? d->DepthOrArraySize : 1) * 16;
    return (sz + 0xFFFF) & ~0xFFFFull;
}

static void* MakeResource(void* device, const D3D12_RESOURCE_DESC* desc, UINT64 gpuVA) {
    InitResVtbl();
    auto* r   = new ResourceX{};
    r->vtbl   = g_resVtbl;
    r->refs   = 1;
    r->device = device;
    if (desc) r->desc = *desc;
    if (gpuVA) {
        r->gpuVA  = gpuVA;
        r->cpuMem = (void*)gpuVA;
    } else {
        UINT64 size = desc ? EstimateResourceSize(desc) : 0x10000;
        r->cpuMem = VirtualAlloc(nullptr, size, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
        r->gpuVA  = (UINT64)r->cpuMem;
    }
    return r;
}

class UnknownCustom {
    private: int refCount = 1;
    
    public: virtual HRESULT QueryInterface(REFIID riid, void** ppv) {
        OutPutString("Called QueryInterface (d3d12_xs.cpp)");
        if (!ppv) return E_POINTER;
        *ppv = this;
        AddRef();
        return S_OK;
    };
    public: virtual ULONG AddRef() {
        OutPutString("Called AddRef (d3d12_xs.cpp)");
        return ++refCount;
    };
    public: virtual ULONG Release() {
        OutPutString("Called Release (d3d12_xs.cpp)");
        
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

    alignas(16) unsigned char xboxPad[0x2000] = {};

    public: virtual HRESULT empty() {printf("Called empty (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty1() {printf("Called empty1 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty2() {printf("Called empty2 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty3() {printf("Called empty3 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty4() {printf("Called empty4 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty5() {printf("Called empty5 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty6() {printf("Called empty6 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual UINT64 empty7() {printf("Called empty7 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty8() {printf("Called empty8 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty9() {printf("Called empty9 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty10() {printf("Called empty10 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty11() {printf("Called empty11 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty12() {printf("Called empty12 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty13() {printf("Called empty13 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty14() {printf("Called empty14 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty15() {printf("Called empty15 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty16() {printf("Called empty16 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty17() {printf("Called empty17 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty18() {printf("Called empty18 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty19() {printf("Called empty19 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};

    public: virtual HRESULT empty20() {printf("Called empty20 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty21() {printf("Called empty21 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty22() {printf("Called empty22 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty23() {printf("Called empty23 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty24() {printf("Called empty24 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty25() {printf("Called empty25 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty26() {printf("Called empty26 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty27() {printf("Called empty27 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty28() {printf("Called empty28 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty29() {printf("Called empty29 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty30() {printf("Called empty30 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty31() {printf("Called empty31 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty32() {printf("Called empty32 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty33() {printf("Called empty33 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty34() {printf("Called empty34 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty35() {printf("Called empty35 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty36() {printf("Called empty36 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty37() {printf("Called empty37 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty38() {printf("Called empty38 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty39() {printf("Called empty39 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    
    public: virtual HRESULT empty40() {printf("Called empty40 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty41() {printf("Called empty41 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty42() {printf("Called empty42 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty43() {printf("Called empty43 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty44() {printf("Called empty44 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty45() {printf("Called empty45 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty46() {printf("Called empty46 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty47() {printf("Called empty47 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty48() {printf("Called empty48 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty49() {printf("Called empty49 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};

    public: virtual HRESULT empty50() {printf("Called empty50 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty51() {printf("Called empty51 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty52() {printf("Called empty52 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty53() {printf("Called empty53 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty54() {printf("Called empty54 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty55() {printf("Called empty55 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty56() {printf("Called empty56 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty57() {printf("Called empty57 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty58() {printf("Called empty58 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty59() {printf("Called empty59 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty60() {printf("Called empty60 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty61() {printf("Called empty61 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty62() {printf("Called empty62 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty63() {printf("Called empty63 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty64() {printf("Called empty64 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty65() {printf("Called empty65 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty66() {printf("Called empty66 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty67() {printf("Called empty67 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty68() {printf("Called empty68 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty69() {printf("Called empty69 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};

    public: virtual HRESULT empty70() {printf("Called empty70 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty71() {printf("Called empty71 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty72() {printf("Called empty72 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty73() {printf("Called empty73 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty74() {printf("Called empty74 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty75() {printf("Called empty75 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty76() {printf("Called empty76 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty77() {printf("Called empty77 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty78() {printf("Called empty78 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty79() {printf("Called empty79 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty80() {printf("Called empty80 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty81() {printf("Called empty81 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty82() {printf("Called empty82 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty83() {printf("Called empty83 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty84() {printf("Called empty84 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty85() {printf("Called empty85 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty86() {printf("Called empty86 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty87() {printf("Called empty87 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty88() {printf("Called empty88 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty89() {printf("Called empty89 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};

    public: virtual HRESULT empty90() {printf("Called empty90 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty91() {printf("Called empty91 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty92() {printf("Called empty92 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty93() {printf("Called empty93 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty94() {printf("Called empty94 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty95() {printf("Called empty95 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty96() {printf("Called empty96 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty97() {printf("Called empty97 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty98() {printf("Called empty98 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty99() {printf("Called empty99 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty100() {printf("Called empty100 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty101() {printf("Called empty101 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty102() {printf("Called empty102 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty103() {printf("Called empty103 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty104() {printf("Called empty104 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty105() {printf("Called empty105 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty106() {printf("Called empty106 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty107() {printf("Called empty107 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty108() {printf("Called empty108 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty109() {printf("Called empty109 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};

    public: virtual HRESULT empty110() {printf("Called empty110 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty111() {printf("Called empty111 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty112() {printf("Called empty112 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty113() {printf("Called empty113 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty114() {printf("Called empty114 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty115() {printf("Called empty115 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty116() {printf("Called empty116 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty117() {printf("Called empty117 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty118() {printf("Called empty118 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty119() {printf("Called empty119 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty120() {printf("Called empty120 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty121() {printf("Called empty121 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty122() {printf("Called empty122 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty123() {printf("Called empty123 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty124() {printf("Called empty124 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty125() {printf("Called empty125 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty126() {printf("Called empty126 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty127() {printf("Called empty127 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty128() {printf("Called empty128 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty129() {printf("Called empty129 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};

    public: virtual HRESULT empty130() {printf("Called empty130 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty131() {printf("Called empty131 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty132() {printf("Called empty132 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty133() {printf("Called empty133 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty134() {printf("Called empty134 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty135() {printf("Called empty135 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty136() {printf("Called empty136 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty137() {printf("Called empty137 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty138() {printf("Called empty138 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty139() {printf("Called empty139 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty140() {printf("Called empty140 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty141() {printf("Called empty141 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty142() {printf("Called empty142 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty143() {printf("Called empty143 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty144() {printf("Called empty144 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty145() {printf("Called empty145 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty146() {printf("Called empty146 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty147() {printf("Called empty147 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty148() {printf("Called empty148 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
    public: virtual HRESULT empty149() {printf("Called empty149 (d3d12_xs.cpp)\n"); PrintType(); return S_OK;};
};

class DescriptorHeapX : public Empty {
public:
    UINT64 cpuStart = 0;

    DescriptorHeapX(UINT64 gameAddr, UINT64 size) {
        cpuStart = gameAddr ? gameAddr : (UINT64)VirtualAlloc(nullptr, size ? size : 0x10000, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    }

    UINT64 empty6() override { printf("[Xbox DLL] Heap GetCPUStart -> %p\n", (void*)cpuStart); return cpuStart; } // slot 9
    UINT64 empty7() override { printf("[Xbox DLL] Heap GetGPUStart -> %p\n", (void*)cpuStart); return cpuStart; } // slot 10 (fake)
};

struct FenceX {
    void**                vtbl;
    LONG                  refs;
    void*                 device;
    volatile UINT64       value;
    CRITICAL_SECTION      lock;
    std::vector<std::pair<UINT64, HANDLE>> waits;   // SetEventOnCompletion requests
};

static void* g_fenceVtbl[64];

static void FenceSetValue(FenceX* f, UINT64 v) {
    EnterCriticalSection(&f->lock);
    if (v > f->value) f->value = v;
    for (size_t i = 0; i < f->waits.size(); ) {
        if (f->waits[i].first <= f->value) { SetEvent(f->waits[i].second); f->waits.erase(f->waits.begin() + i); }
        else ++i;
    }
    LeaveCriticalSection(&f->lock);
}

static UINT64  WINAPI F_Nop() { return 0; }
static HRESULT WINAPI F_QI(FenceX* f, REFIID, void** ppv) { if (!ppv) return E_POINTER; *ppv = f; InterlockedIncrement(&f->refs); return S_OK; }
static ULONG   WINAPI F_AddRef (FenceX* f) { return InterlockedIncrement(&f->refs); }
static ULONG   WINAPI F_Release(FenceX* f) { return InterlockedDecrement(&f->refs); }   // never freed
static HRESULT WINAPI F_GetDevice(FenceX* f, REFIID, void** ppv) { if (ppv) *ppv = f->device; return S_OK; }
static UINT64  WINAPI F_GetCompletedValue(FenceX* f) { return f->value; }

static HRESULT WINAPI F_SetEventOnCompletion(FenceX* f, UINT64 v, HANDLE ev) {
    EnterCriticalSection(&f->lock);
    bool done = v <= f->value;
    if (!done && ev) f->waits.push_back({ v, ev });
    LeaveCriticalSection(&f->lock);
    if (done && ev) SetEvent(ev);
    return S_OK;
}

static HRESULT WINAPI F_Signal(FenceX* f, UINT64 v) { FenceSetValue(f, v); return S_OK; }
static volatile UINT64* WINAPI F_GetValueAddress(FenceX* f) { return &f->value; }

static void InitFenceVtbl() {
    if (g_fenceVtbl[0]) return;
    for (auto& s : g_fenceVtbl) s = (void*)F_Nop;
    g_fenceVtbl[0]  = (void*)F_QI;
    g_fenceVtbl[1]  = (void*)F_AddRef;
    g_fenceVtbl[2]  = (void*)F_Release;
    g_fenceVtbl[7]  = (void*)F_GetDevice;
    g_fenceVtbl[8]  = (void*)F_GetCompletedValue;
    g_fenceVtbl[9]  = (void*)F_SetEventOnCompletion;
    g_fenceVtbl[10] = (void*)F_Signal;
    g_fenceVtbl[12] = (void*)F_GetValueAddress;
}

static void* MakeFence(void* device, UINT64 initial) {
    InitFenceVtbl();
    void* mem = VirtualAlloc(nullptr, 0x1000, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    auto* f   = new (mem) FenceX();
    f->vtbl   = g_fenceVtbl;
    f->refs   = 1;
    f->device = device;
    f->value  = initial;
    InitializeCriticalSection(&f->lock);
    return f;
}

static bool IsFenceX(void* p) { return p && *(void***)p == g_fenceVtbl; }

static void* g_queueVtbl[64];

static HRESULT WINAPI Q_QI(QueueX* q, REFIID riid, void** ppv) {
    if (!ppv) return E_POINTER;
    *ppv = q; InterlockedIncrement(&q->refs); return S_OK;
}
static ULONG   WINAPI Q_AddRef (QueueX* q) { return InterlockedIncrement(&q->refs); }
static ULONG   WINAPI Q_Release(QueueX* q) { return InterlockedDecrement(&q->refs); }

static HRESULT WINAPI Q_GetDevice(QueueX* q, REFIID, void** ppv) { if (ppv) *ppv = q->device; return S_OK; }

static HRESULT WINAPI Q_Submit(QueueX* q, UINT n, void** lists) {
    static int logged = 0;
    if (logged++ < 5) printf("[Xbox DLL] Queue submit (%u lists) -> ignored\n", n);
    return S_OK;
}

static HRESULT WINAPI Q_Signal(QueueX* q, ID3D12Fence* f, UINT64 v) {
    if (IsFenceX(f)) { FenceSetValue((FenceX*)f, v); return S_OK; }   // submits are ignored, so the "GPU" is done instantly
    return q->real->Signal(f, v);
}
static HRESULT WINAPI Q_Wait(QueueX* q, ID3D12Fence* f, UINT64 v) {
    if (IsFenceX(f)) return S_OK;
    return q->real->Wait(f, v);
}
static HRESULT WINAPI Q_GetTimestampFrequency(QueueX* q, UINT64* f) { return q->real->GetTimestampFrequency(f); }
static HRESULT WINAPI Q_GetClockCalibration(QueueX* q, UINT64* g, UINT64* c) { return q->real->GetClockCalibration(g, c); }

static D3D12_COMMAND_QUEUE_DESC* WINAPI Q_GetDesc(void* a, void* b) {
    QueueX* q; D3D12_COMMAND_QUEUE_DESC* out;
    if (*(void***)a == g_queueVtbl) { q = (QueueX*)a; out = (D3D12_COMMAND_QUEUE_DESC*)b; }
    else { q = (QueueX*)b; out = (D3D12_COMMAND_QUEUE_DESC*)a; }
    *out = q->desc;
    return out;
}

static HRESULT WINAPI Q_PresentX(QueueX* q, UINT planes, void** bufEntry, UINT64 token, UINT flags) {
    static int logged = 0;
    if (logged++ < 10) printf("[Ybox] PresentX planes=%u buf=%p token=%llu\n", planes, bufEntry ? *bufEntry : nullptr, (unsigned long long)token);
    PresentFrame(q);
    return S_OK;
}

static void InitQueueVtbl() {
    if (g_queueVtbl[0]) return;
    for (auto& slot : g_queueVtbl) slot = (void*)Q_Nop;
    g_queueVtbl[0]  = (void*)Q_QI;
    g_queueVtbl[1]  = (void*)Q_AddRef;
    g_queueVtbl[2]  = (void*)Q_Release;
    g_queueVtbl[7]  = (void*)Q_GetDevice;
    g_queueVtbl[12] = (void*)Q_Submit;
    g_queueVtbl[16] = (void*)Q_Signal;
    g_queueVtbl[17] = (void*)Q_Wait;
    g_queueVtbl[18] = (void*)Q_GetTimestampFrequency;
    g_queueVtbl[19] = (void*)Q_GetClockCalibration;
    g_queueVtbl[20] = (void*)Q_GetDesc;
    g_queueVtbl[35] = (void*)Q_PresentX;
}

static void* WrapQueue(ID3D12CommandQueue* real, const D3D12_COMMAND_QUEUE_DESC* d, void* xboxDevice) {
    InitQueueVtbl();
    auto* q = (QueueX*)VirtualAlloc(nullptr, 0x1000, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    q->vtbl   = g_queueVtbl;
    q->refs   = 1;
    q->real   = real;
    q->device = xboxDevice;
    if (d) q->desc = *d;
    return q;
}

static bool LooksLikeGameMemory(UINT64 p, UINT64 size) {
    if (!p || size == 0 || size > 0x40000000) return false;
    MEMORY_BASIC_INFORMATION mbi{};
    return VirtualQuery((void*)p, &mbi, sizeof(mbi)) && mbi.State == MEM_COMMIT;
}

class ID3D12XboxDevice : public ID3D12Device {
    private: ID3D12Device* realDevice;
    
    public: int refCount = 1;

    ID3D12XboxDevice(ID3D12Device* device) : realDevice(device), refCount(1)
    {
        //auto* wrapper = new (std::nothrow) ID3D12XboxDevice(realDevice);
        realDevice->AddRef();
        refCount = 1;
    }

    ~ID3D12XboxDevice()
    {
        realDevice->Release();
    }
    
    public: virtual HRESULT QueryInterface(REFIID riid, void** ppv) {
        if (!ppv) return E_POINTER;
        if (IsEqualIID(riid, __uuidof(IUnknown)) || IsEqualIID(riid, __uuidof(ID3D12Object)) || IsEqualIID(riid, __uuidof(ID3D12Device))) {
            *ppv = static_cast<ID3D12Device*>(this);
            AddRef();
            return S_OK;
        }
        printf("[Xbox DLL] Called QueryInterface (d3d12_xs.cpp)");
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    public: virtual ULONG AddRef() {
        OutPutString("Called AddRef (d3d12_xs.cpp)");
        return ++refCount;
    };
    public: virtual ULONG Release() {
        OutPutString("Called Release (d3d12_xs.cpp)");
        if (refCount - 1 == 0) {delete this; return 0;}
        return --refCount;
    };
    
    public: void OutPutString(const char* message)
    {
        OutputDebugStringA(message);
        printf("[Xbox DLL] %s\n", message);
    };
    
    public: HRESULT CreateCommandQueue(const D3D12_COMMAND_QUEUE_DESC* pDesc, REFIID riid, void** ppCommandQueue) override {
        OutPutString("Called CreateCommandQueue (d3d12_xs.cpp)");

        D3D12_COMMAND_QUEUE_DESC desc = *pDesc;
        desc.NodeMask = 0;
        ID3D12CommandQueue* realQ = nullptr;
        HRESULT hr = realDevice->CreateCommandQueue(&desc, __uuidof(ID3D12CommandQueue), (void**)&realQ);
        if (FAILED(hr)) { printf("[Xbox DLL] CreateCommandQueue failed hr=0x%08lX\n", (unsigned long)hr); return hr; }
        *ppCommandQueue = WrapQueue(realQ, &desc, this);
        return S_OK;
    }

    public: HRESULT STDMETHODCALLTYPE CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE type, REFIID riid, void** ppv)
    {
        printf("[Xbox DLL] CreateCommandAllocator type=%d (Empty)\n", type);
        *ppv = new Empty();
        return S_OK;
    }

    public: HRESULT CreateGraphicsPipelineState(const D3D12_GRAPHICS_PIPELINE_STATE_DESC *pDesc, REFIID riid, void** ppPipelineState) override {
        OutPutString("Called CreateGraphicsPipelineState (d3d12_xs.cpp)");

        return realDevice->CreateGraphicsPipelineState(pDesc, riid, ppPipelineState);
    };

    public: HRESULT CreateComputePipelineState(const D3D12_COMPUTE_PIPELINE_STATE_DESC *pDesc, REFIID riid, void** ppPipelineState) override {
        OutPutString("Called CreateComputePipelineState (d3d12_xs.cpp)");

        return realDevice->CreateComputePipelineState(pDesc, riid, ppPipelineState);
    };

    public: HRESULT CreateDescriptorHeap(const D3D12_DESCRIPTOR_HEAP_DESC* pDesc, REFIID riid, void** ppvHeap) override {
        const UINT64* ext = reinterpret_cast<const UINT64*>(reinterpret_cast<const char*>(pDesc) + 16);
        UINT64 size = (UINT64)pDesc->NumDescriptors * realDevice->GetDescriptorHandleIncrementSize(pDesc->Type);
        UINT64 addr = LooksLikeGameMemory(ext[0], ext[1]) ? ext[0] : 0;


        printf("[Xbox DLL] CreateDescriptorHeap (d3d12_xs)\n");
        *ppvHeap = new DescriptorHeapX(addr, size);
        return S_OK;
    }

    public: HRESULT CreateCommittedResource(const D3D12_HEAP_PROPERTIES *pHeapProperties, D3D12_HEAP_FLAGS HeapFlags, const D3D12_RESOURCE_DESC *pDesc, D3D12_RESOURCE_STATES InitialResourceState, const D3D12_CLEAR_VALUE *pOptimizedClearValue, REFIID riidResource, void **ppvResource) override {
        OutPutString("Called CreateCommittedResource (d3d12_xs.cpp)");

        return realDevice->CreateCommittedResource(pHeapProperties, HeapFlags, pDesc, InitialResourceState, pOptimizedClearValue, riidResource, ppvResource);
    };

    public:
    virtual LUID* GetAdapterLuid(LUID* result) override {OutPutString("Called GetAdapterLuid (d3d12_xs.cpp)"); *result = realDevice->GetAdapterLuid(); return result;};
    virtual void GetResourceTiling(ID3D12Resource*, UINT*, D3D12_PACKED_MIP_INFO*, D3D12_TILE_SHAPE*, UINT*, UINT, D3D12_SUBRESOURCE_TILING* ) override {OutPutString("Called GetResourceTiling (d3d12_xs.cpp)"); return;};
    virtual HRESULT CreateCommandSignature(const D3D12_COMMAND_SIGNATURE_DESC*, ID3D12RootSignature*, const IID&, void** ) override {OutPutString("Called CreateCommandSignature (d3d12_xs.cpp)"); return S_OK;};
    virtual HRESULT SetStablePowerState(WINBOOL ) override {OutPutString("Called SetStablePowerState (d3d12_xs.cpp)"); return S_OK;};
    virtual HRESULT CreateQueryHeap(const D3D12_QUERY_HEAP_DESC*, const IID&, void** ) override {OutPutString("Called CreateQueryHeap (d3d12_xs.cpp)"); return S_OK;};
    virtual void GetCopyableFootprints(const D3D12_RESOURCE_DESC*, UINT, UINT, UINT64, D3D12_PLACED_SUBRESOURCE_FOOTPRINT*, UINT*, UINT64*, UINT64* ) override {OutPutString("Called GetCopyableFootprints (d3d12_xs.cpp)"); return;};
    virtual HRESULT GetDeviceRemovedReason( ) override {OutPutString("Called GetDeviceRemovedReason (d3d12_xs.cpp)"); return S_OK;};
    HRESULT CreateFence(UINT64 initialValue, D3D12_FENCE_FLAGS flags, const IID& riid, void** ppFence) override {
        *ppFence = MakeFence(this, initialValue);
        char b[96]; sprintf(b, "[Xbox DLL] CreateFence -> FenceX %p (init %llu)", *ppFence, initialValue);
        OutPutString(b);
        return S_OK;
    }
    virtual HRESULT Evict(UINT, ID3D12Pageable* const* ) override {OutPutString("Called Evict (d3d12_xs.cpp)"); return S_OK;};
    virtual HRESULT MakeResident(UINT, ID3D12Pageable* const* ) override {OutPutString("Called MakeResident (d3d12_xs.cpp)"); return S_OK;};
    virtual HRESULT OpenSharedHandleByName(const WCHAR*, DWORD, void** ) override {OutPutString("Called OpenSharedHandleByName (d3d12_xs.cpp)"); return S_OK;};
    virtual HRESULT OpenSharedHandle(HANDLE, const IID&, void** ) override {OutPutString("Called OpenSharedHandle (d3d12_xs.cpp)"); return S_OK;};
    virtual HRESULT CreateSharedHandle(ID3D12DeviceChild*, const SECURITY_ATTRIBUTES*, DWORD, const WCHAR*, void** ) override {OutPutString("Called CreateSharedHandle (d3d12_xs.cpp)"); return S_OK;};
    virtual HRESULT CreateReservedResource(const D3D12_RESOURCE_DESC*, D3D12_RESOURCE_STATES, const D3D12_CLEAR_VALUE*, const IID&, void** ) override {OutPutString("Called CreateReservedResource (d3d12_xs.cpp)"); return S_OK;};
    virtual HRESULT CreatePlacedResource(ID3D12Heap*, UINT64, const D3D12_RESOURCE_DESC*, D3D12_RESOURCE_STATES, const D3D12_CLEAR_VALUE*, const IID&, void** ) override {OutPutString("Called CreatePlacedResource (d3d12_xs.cpp)"); return S_OK;};
    virtual HRESULT CreateHeap(const D3D12_HEAP_DESC*, const IID&, void** ) override {OutPutString("Called CreateHeap (d3d12_xs.cpp)"); return S_OK;};
    virtual D3D12_HEAP_PROPERTIES* GetCustomHeapProperties(D3D12_HEAP_PROPERTIES* idk, UINT nodeMask, D3D12_HEAP_TYPE heapType) override {
        OutPutString("Called GetCustomHeapProperties (d3d12_xs.cpp)"); 

        //*idk = realDevice->GetCustomHeapProperties(nodeMask, D3D12_HEAP_TYPE_DEFAULT);

        return idk;
    };
    virtual D3D12_RESOURCE_ALLOCATION_INFO* GetResourceAllocationInfo(D3D12_RESOURCE_ALLOCATION_INFO* result, UINT visibleMask, UINT numResourceDescs, const D3D12_RESOURCE_DESC* descs) override {
        auto* self = reinterpret_cast<ID3D12XboxDevice*>(result);
        auto* out  = reinterpret_cast<D3D12_RESOURCE_ALLOCATION_INFO*>(this);

        *out = self->realDevice->GetResourceAllocationInfo(visibleMask, numResourceDescs, descs);

        printf("[Xbox DLL] GetResourceAllocationInfo (d3d12_xs.cpp)");
        return out;
    }
    virtual void CopyDescriptorsSimple(UINT, D3D12_CPU_DESCRIPTOR_HANDLE, D3D12_CPU_DESCRIPTOR_HANDLE, D3D12_DESCRIPTOR_HEAP_TYPE ) override {OutPutString("Called CopyDescriptorsSimple (d3d12_xs.cpp)");};
    virtual void CopyDescriptors(UINT, const D3D12_CPU_DESCRIPTOR_HANDLE*, const UINT*, UINT, const D3D12_CPU_DESCRIPTOR_HANDLE*, const UINT*, D3D12_DESCRIPTOR_HEAP_TYPE ) override {OutPutString("Called CopyDescriptors (d3d12_xs.cpp)");};
    virtual void CreateSampler(const D3D12_SAMPLER_DESC*, D3D12_CPU_DESCRIPTOR_HANDLE ) override {OutPutString("Called CreateSampler (d3d12_xs.cpp)");};
    virtual void CreateDepthStencilView(ID3D12Resource*, const D3D12_DEPTH_STENCIL_VIEW_DESC*, D3D12_CPU_DESCRIPTOR_HANDLE ) override {OutPutString("Called CreateDepthStencilView (d3d12_xs.cpp)");};
    virtual void CreateRenderTargetView(ID3D12Resource*, const D3D12_RENDER_TARGET_VIEW_DESC*, D3D12_CPU_DESCRIPTOR_HANDLE ) override {OutPutString("Called CreateRenderTargetView (d3d12_xs.cpp)");};
    virtual void CreateUnorderedAccessView(ID3D12Resource*, ID3D12Resource*, const D3D12_UNORDERED_ACCESS_VIEW_DESC*, D3D12_CPU_DESCRIPTOR_HANDLE ) override {OutPutString("Called CreateUnorderedAccessView (d3d12_xs.cpp)");};
    virtual void CreateShaderResourceView(ID3D12Resource*, const D3D12_SHADER_RESOURCE_VIEW_DESC*, D3D12_CPU_DESCRIPTOR_HANDLE ) override {OutPutString("Called CreateShaderResourceView (d3d12_xs.cpp)");};
    virtual void CreateConstantBufferView(const D3D12_CONSTANT_BUFFER_VIEW_DESC*, D3D12_CPU_DESCRIPTOR_HANDLE ) override {OutPutString("Called CreateConstantBufferView (d3d12_xs.cpp)");};
    virtual HRESULT CreateRootSignature(UINT nodeMask, const void* blob, SIZE_T blobSize, const IID& riid, void** ppvRootSignature) override
    {
        HRESULT hr = realDevice->CreateRootSignature(0, blob, blobSize, riid, ppvRootSignature);
        printf("[Xbox DLL] CreateRootSignature size=%llu hr=0x%08lX -> %p\n",
               (unsigned long long)blobSize, (unsigned long)hr, ppvRootSignature ? *ppvRootSignature : nullptr);
        return hr;
    }
    virtual UINT GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE type) override {
        OutPutString("Called GetDescriptorHandleIncrementSize (d3d12_xs.cpp)"); 
        
        HRESULT out = realDevice->GetDescriptorHandleIncrementSize(type);
        printf("Result: %x\n", out);
        return out;
    };
    virtual HRESULT CheckFeatureSupport(D3D12_FEATURE, void*, UINT ) override {OutPutString("Called CheckFeatureSupport (d3d12_xs.cpp)"); return S_OK;};
    virtual HRESULT CreateCommandList(UINT, D3D12_COMMAND_LIST_TYPE, ID3D12CommandAllocator*, ID3D12PipelineState*, const IID&, void** ) override {OutPutString("Called CreateCommandList (d3d12_xs.cpp)"); return S_OK;};
    virtual UINT GetNodeCount( ) override {OutPutString("Called GetNodeCount (d3d12_xs.cpp)"); return 0;};
    virtual HRESULT SetName(const WCHAR* ) override {OutPutString("Called SetName (d3d12_xs.cpp)"); return S_OK;};
    virtual HRESULT SetPrivateDataInterface(const GUID&, const IUnknown* ) override {OutPutString("Called SetPrivateDataInterface (d3d12_xs.cpp)"); return S_OK;};
    virtual HRESULT SetPrivateData(const GUID&, UINT, const void* ) override {OutPutString("Called SetPrivateData (d3d12_xs.cpp)"); return S_OK;};
    virtual HRESULT GetPrivateData(const GUID&, UINT*, void* ) override {OutPutString("Called GetPrivateData (d3d12_xs.cpp)"); return S_OK;};

    public:

    static UINT64 HashBytes(const void* p, size_t n) {
        UINT64 h = 1469598103934665603ull;
        for (size_t i = 0; i < n; i++) { h ^= ((const unsigned char*)p)[i]; h *= 1099511628211ull; }
        return h;
    }

    static bool Readable(UINT64 v, size_t n) {
        if (v < 0x10000 || v > 0x7fffffffffffull) return false;
        MEMORY_BASIC_INFORMATION mbi;
        if (!VirtualQuery((void*)v, &mbi, sizeof mbi) || mbi.State != MEM_COMMIT) return false;
        if (mbi.Protect & (PAGE_NOACCESS | PAGE_GUARD)) return false;
        return v + n <= (UINT64)mbi.BaseAddress + mbi.RegionSize;
    }

    static void TryDumpBlob(UINT64 v, const char* tag) {
        static std::vector<UINT64> seen;
        static int fileNo = 0;
        if (fileNo >= 300 || !Readable(v, 32) || memcmp((void*)v, "DXBC", 4) != 0) return;
        UINT32 size = *(UINT32*)(v + 24);
        if (size < 32 || size > 16 * 1024 * 1024 || !Readable(v, size)) return;
        // skip Microsoft's BVH builder shaders
        for (UINT32 i = 0; i + 14 < size; i++)
            if (!memcmp((char*)v + i, "XboxBvhBuilder", 14)) return;
        UINT64 h = HashBytes((void*)v, size);
        for (UINT64 s : seen) if (s == h) return;
        seen.push_back(h);
        char name[64]; sprintf(name, "ybox_%s_%04d.dxbc", tag, fileNo++);
        if (FILE* f = fopen(name, "wb")) { fwrite((void*)v, 1, size, f); fclose(f); }
    }

    static void DumpShadersNear(const void* p, const char* tag, int depth = 2) {
        if (!Readable((UINT64)p, 64 * 8)) return;
        const UINT64* q = (const UINT64*)p;
        for (int i = 0; i < 64; i++) {
            TryDumpBlob(q[i], tag);
            if (depth > 1 && Readable(q[i], 64 * 8)) DumpShadersNear((const void*)q[i], tag, depth - 1);
        }
    }

    virtual HRESULT d3d12_EMPTY1() {OutPutString("Called d3d12_EMPTY1"); return S_OK;};
    virtual HRESULT d3d12_EMPTY2() {OutPutString("Called d3d12_EMPTY2"); return S_OK;};
    virtual HRESULT d3d12_EMPTY3() {OutPutString("Called d3d12_EMPTY3"); return S_OK;};
    virtual HRESULT d3d12_EMPTY4() {OutPutString("Called d3d12_EMPTY4"); return S_OK;};
    virtual HRESULT CreateCommandXboxQueue(const D3D12_COMMAND_QUEUE_DESC* pDesc, REFIID riid, void** ppCommandQueue) {
        OutPutString("Called CreateCommandXboxQueue (d3d12_xs.cpp)");
        D3D12_COMMAND_QUEUE_DESC desc = *pDesc;
        desc.Flags &= D3D12_COMMAND_QUEUE_FLAG_DISABLE_GPU_TIMEOUT;
        desc.NodeMask = 0;
        ID3D12CommandQueue* realQ = nullptr;
        HRESULT hr = realDevice->CreateCommandQueue(&desc, __uuidof(ID3D12CommandQueue), (void**)&realQ);
        if (FAILED(hr)) { printf("[Xbox DLL] CreateCommandXboxQueue failed hr=0x%08lX\n", (unsigned long)hr); return hr; }
        *ppCommandQueue = WrapQueue(realQ, &desc, this);
        return S_OK;
    }
    virtual HRESULT d3d12_EMPTY6() {OutPutString("Called d3d12_EMPTY6"); return S_OK;};
    virtual HRESULT d3d12_EMPTY7() {OutPutString("Called d3d12_EMPTY7"); return S_OK;};
    virtual HRESULT d3d12_EMPTY8() {OutPutString("Called d3d12_EMPTY8"); return S_OK;};
    virtual HRESULT d3d12_EMPTY9() {OutPutString("Called d3d12_EMPTY9"); return S_OK;};
    virtual HRESULT d3d12_EMPTY10() {OutPutString("Called d3d12_EMPTY10"); return S_OK;};
    virtual HRESULT d3d12_EMPTY11() {OutPutString("Called d3d12_EMPTY11"); return S_OK;};
    virtual HRESULT d3d12_EMPTY12(void* entry, UINT count, const void* descs, REFIID riid, void** ppv) {
        DumpShadersNear(descs, "s55");
        DumpShadersNear(entry, "s55");
        if (ppv) *ppv = new Empty();
        return S_OK;
    }
    virtual HRESULT d3d12_EMPTY13() {OutPutString("Called d3d12_EMPTY13"); return S_OK;};
    virtual HRESULT d3d12_EMPTY14(const void* desc, REFIID riid, void** ppv) {
        if (ppv) *ppv = new Empty();
        return S_OK;
    }
    virtual HRESULT d3d12_EMPTY15() {OutPutString("Called d3d12_EMPTY15"); return S_OK;};
    virtual HRESULT d3d12_EMPTY16() {OutPutString("Called d3d12_EMPTY16"); return S_OK;};
    virtual HRESULT d3d12_EMPTY17() {OutPutString("Called d3d12_EMPTY17"); return S_OK;};
    virtual HRESULT d3d12_EMPTY18() {OutPutString("Called d3d12_EMPTY18"); return S_OK;};
    virtual HRESULT d3d12_EMPTY19(const void* desc, void* a2, void* a3, REFIID riid, void** ppv) {
        DumpShadersNear(desc, "s62");
        if (ppv) *ppv = new Empty();
        return S_OK;
    }
    virtual HRESULT d3d12_EMPTY20() {OutPutString("Called d3d12_EMPTY20"); return S_OK;};

    virtual HRESULT d3d12_EMPTY21() {OutPutString("Called d3d12_EMPTY21"); return S_OK;};
    virtual HRESULT d3d12_EMPTY22() {OutPutString("Called d3d12_EMPTY22"); return S_OK;};
    virtual HRESULT d3d12_EMPTY23() {OutPutString("Called d3d12_EMPTY23"); return S_OK;};
    virtual HRESULT d3d12_EMPTY24(const void* desc, REFIID riid, void** ppv) {
        if (ppv) *ppv = new Empty();
        return S_OK;
    }
    virtual HRESULT d3d12_EMPTY25() {OutPutString("Called d3d12_EMPTY25"); return S_OK;};
    virtual HRESULT d3d12_EMPTY26() {OutPutString("Called d3d12_EMPTY26"); return S_OK;};
    virtual HRESULT d3d12_EMPTY27() {OutPutString("Called d3d12_EMPTY27"); return S_OK;};
    virtual HRESULT d3d12_EMPTY28() {OutPutString("Called d3d12_EMPTY28"); return S_OK;};
    virtual HRESULT d3d12_EMPTY29() {OutPutString("Called d3d12_EMPTY29"); return S_OK;};
    virtual HRESULT XboxCreateCommandList(const UINT* desc, ID3D12CommandAllocator* alloc, ID3D12PipelineState* pso, REFIID riid, void** ppv) {
        OutPutString("Called XboxCreateCommandList (d3d12_xs)");

        *ppv = new Empty();
        
        return S_OK;
    };

    virtual HRESULT d3d12_EMPTY31() {OutPutString("Called d3d12_EMPTY31"); return S_OK;};
    virtual HRESULT d3d12_EMPTY32() {OutPutString("Called d3d12_EMPTY32"); return S_OK;};
    virtual HRESULT d3d12_EMPTY33() {OutPutString("Called d3d12_EMPTY33"); return S_OK;};
    virtual HRESULT d3d12_EMPTY34() {OutPutString("Called d3d12_EMPTY34"); return S_OK;};
    virtual HRESULT d3d12_EMPTY35() {OutPutString("Called d3d12_EMPTY35"); return S_OK;};
    virtual HRESULT d3d12_EMPTY36() {OutPutString("Called d3d12_EMPTY36"); return S_OK;};
    virtual HRESULT d3d12_EMPTY37(UINT type, UINT timeoutMs, const UINT64* prevToken, UINT flags, UINT64* token) {
        static volatile LONG64 frameToken = 0;
        static LARGE_INTEGER freq, last;
        if (!freq.QuadPart) { QueryPerformanceFrequency(&freq); QueryPerformanceCounter(&last); }

        if (timeoutMs != 0) {                                   // real wait: pace to ~60 Hz
            LARGE_INTEGER now; QueryPerformanceCounter(&now);
            LONGLONG target = last.QuadPart + freq.QuadPart / 60;
            if (now.QuadPart < target) Sleep((DWORD)((target - now.QuadPart) * 1000 / freq.QuadPart));
            QueryPerformanceCounter(&last);
        }
        if (token) *token = (UINT64)InterlockedIncrement64(&frameToken);
        return S_OK;
    }
    virtual HRESULT d3d12_EMPTY38() {OutPutString("Called d3d12_EMPTY38"); return S_OK;};
    virtual HRESULT d3d12_EMPTY39() {OutPutString("Called d3d12_EMPTY39"); return S_OK;};
    virtual HRESULT d3d12_EMPTY40() {OutPutString("Called d3d12_EMPTY40"); return S_OK;};
    virtual HRESULT d3d12_EMPTY41() {OutPutString("Called d3d12_EMPTY41"); return S_OK;};
    virtual HRESULT d3d12_EMPTY42() {OutPutString("Called d3d12_EMPTY42"); return S_OK;};
    virtual HRESULT d3d12_EMPTY43() {OutPutString("Called d3d12_EMPTY43"); return S_OK;};
    virtual HRESULT d3d12_EMPTY44() {OutPutString("Called d3d12_EMPTY44"); return S_OK;};
    virtual HRESULT d3d12_EMPTY45() {OutPutString("Called d3d12_EMPTY45"); return S_OK;};
    virtual HRESULT d3d12_EMPTY46() {OutPutString("Called d3d12_EMPTY46"); return S_OK;};
    virtual HRESULT d3d12_EMPTY47() {OutPutString("Called d3d12_EMPTY47"); return S_OK;};
    virtual HRESULT d3d12_EMPTY48() {OutPutString("Called d3d12_EMPTY48"); return S_OK;};
    virtual HRESULT d3d12_EMPTY49() {OutPutString("Called d3d12_EMPTY49"); return S_OK;};
    virtual HRESULT d3d12_EMPTY50() {OutPutString("Called d3d12_EMPTY50"); return S_OK;};

    virtual HRESULT d3d12_EMPTY61() {OutPutString("Called d3d12_EMPTY61"); return S_OK;};
    virtual HRESULT d3d12_EMPTY62() {OutPutString("Called d3d12_EMPTY62"); return S_OK;};
    virtual HRESULT d3d12_EMPTY63() {OutPutString("Called d3d12_EMPTY63"); return S_OK;};
    virtual HRESULT d3d12_EMPTY64() {OutPutString("Called d3d12_EMPTY64"); return S_OK;};
    virtual HRESULT d3d12_EMPTY65() {OutPutString("Called d3d12_EMPTY65"); return S_OK;};
    virtual HRESULT d3d12_EMPTY66() {OutPutString("Called d3d12_EMPTY66"); return S_OK;};
    virtual HRESULT d3d12_EMPTY67() {OutPutString("Called d3d12_EMPTY67"); return S_OK;};
    virtual HRESULT d3d12_EMPTY68() {OutPutString("Called d3d12_EMPTY68"); return S_OK;};
    virtual HRESULT d3d12_EMPTY69() {OutPutString("Called d3d12_EMPTY69"); return S_OK;};
    virtual HRESULT d3d12_EMPTY70() {OutPutString("Called d3d12_EMPTY70"); return S_OK;};
    virtual HRESULT d3d12_EMPTY71() {OutPutString("Called d3d12_EMPTY71"); return S_OK;};
    virtual HRESULT d3d12_EMPTY72() {OutPutString("Called d3d12_EMPTY72"); return S_OK;};
    virtual HRESULT d3d12_EMPTY73() {OutPutString("Called d3d12_EMPTY73"); return S_OK;};
    virtual HRESULT d3d12_EMPTY74() {OutPutString("Called d3d12_EMPTY74"); return S_OK;};
    virtual D3D12_RESOURCE_ALLOCATION_INFO* STDMETHODCALLTYPE GetResourceAllocationInfo1_X(void* selfPtr, UINT visibleMask, UINT numDescs, const D3D12_RESOURCE_DESC* descs, D3D12_RESOURCE_ALLOCATION_INFO1* info1)
    {
        auto* self = reinterpret_cast<ID3D12XboxDevice*>(selfPtr);
        auto* out  = reinterpret_cast<D3D12_RESOURCE_ALLOCATION_INFO*>(this);

        std::vector<D3D12_RESOURCE_DESC> pc(descs, descs + numDescs);
        for (auto& d : pc) {
            if (d.Dimension == D3D12_RESOURCE_DIMENSION_BUFFER) d.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
            else if ((UINT)d.Layout > 3) d.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN;
            d.Flags = (D3D12_RESOURCE_FLAGS)(d.Flags & 0x7F);
            if (d.Alignment != 0 && d.Alignment != 0x1000 && d.Alignment != 0x10000 && d.Alignment != 0x400000)
                d.Alignment = 0;
        }

        typedef D3D12_RESOURCE_ALLOCATION_INFO* (STDMETHODCALLTYPE *Fn)(
            void*, D3D12_RESOURCE_ALLOCATION_INFO*, UINT, UINT,
            const D3D12_RESOURCE_DESC*, D3D12_RESOURCE_ALLOCATION_INFO1*);
        void* real = self->realDevice;
        Fn fn = (Fn)(*(void***)real)[56];

        D3D12_RESOURCE_ALLOCATION_INFO r{};
        fn(real, &r, 0, numDescs, pc.data(), info1);

        if (r.SizeInBytes == UINT64_MAX) {
            for (auto& d : pc) if (d.Alignment == 0x1000) d.Alignment = 0;
            fn(real, &r, 0, numDescs, pc.data(), info1);
        }

        if (r.SizeInBytes == UINT64_MAX || r.SizeInBytes == 0) {
            const auto& d = descs[0];
            UINT64 sz = d.Width * (UINT64)(d.Height ? d.Height : 1) * (d.DepthOrArraySize ? d.DepthOrArraySize : 1) * 16;
            r.SizeInBytes = (sz + 0xFFFF) & ~0xFFFFull;
            r.Alignment   = 0x10000;
            printf("[Xbox DLL] GetResourceAllocationInfo1: real call failed, estimating %llu bytes\n", r.SizeInBytes);
        }

        *out = r;
        return out;
    }
    virtual HRESULT d3d12_EMPTY76() {OutPutString("Called d3d12_EMPTY76"); return S_OK;};
    virtual HRESULT d3d12_EMPTY77() {OutPutString("Called d3d12_EMPTY77"); return S_OK;};
    virtual HRESULT d3d12_EMPTY78() {OutPutString("Called d3d12_EMPTY78"); return S_OK;};
    virtual HRESULT d3d12_EMPTY79() {OutPutString("Called d3d12_EMPTY79"); return S_OK;};
    virtual HRESULT d3d12_EMPTY80() {OutPutString("Called d3d12_EMPTY80"); return S_OK;};

    virtual HRESULT d3d12_EMPTY91() {OutPutString("Called d3d12_EMPTY91"); return S_OK;};
    virtual HRESULT d3d12_EMPTY92() {OutPutString("Called d3d12_EMPTY92"); return S_OK;};
    virtual HRESULT d3d12_EMPTY93() {OutPutString("Called d3d12_EMPTY93"); return S_OK;};
    virtual HRESULT d3d12_EMPTY94() {OutPutString("Called d3d12_EMPTY94"); return S_OK;};
    virtual HRESULT d3d12_EMPTY95() {OutPutString("Called d3d12_EMPTY95"); return S_OK;};
    virtual HRESULT d3d12_EMPTY96() {OutPutString("Called d3d12_EMPTY96"); return S_OK;};
    virtual HRESULT d3d12_EMPTY97() {OutPutString("Called d3d12_EMPTY97"); return S_OK;};
    virtual HRESULT d3d12_EMPTY98() {OutPutString("Called d3d12_EMPTY98"); return S_OK;};
    virtual HRESULT d3d12_EMPTY99() {OutPutString("Called d3d12_EMPTY99"); return S_OK;};
    virtual HRESULT d3d12_EMPTY100() {OutPutString("Called d3d12_EMPTY100"); return S_OK;};
    virtual HRESULT d3d12_EMPTY101() {OutPutString("Called d3d12_EMPTY101"); return S_OK;};
    virtual HRESULT d3d12_EMPTY102() {OutPutString("Called d3d12_EMPTY102"); return S_OK;};
    virtual HRESULT d3d12_EMPTY103() {OutPutString("Called d3d12_EMPTY103"); return S_OK;};
    virtual HRESULT d3d12_EMPTY104(const D3D12_HEAP_PROPERTIES* heap, UINT heapFlags, const D3D12_RESOURCE_DESC* desc, UINT state, const void* clear, void* a6, void* a7, void* a8, REFIID riid, void** ppv) {
        if (ppv) *ppv = MakeResource(this, desc, 0);
        return S_OK;
    }
    virtual HRESULT d3d12_EMPTY105() {OutPutString("Called d3d12_EMPTY105"); return S_OK;};
    virtual HRESULT d3d12_EMPTY106() {OutPutString("Called d3d12_EMPTY106"); return S_OK;};
    virtual HRESULT d3d12_EMPTY107() {OutPutString("Called d3d12_EMPTY107"); return S_OK;};
    virtual HRESULT d3d12_EMPTY108() {OutPutString("Called d3d12_EMPTY108"); return S_OK;};
    virtual HRESULT d3d12_EMPTY109() {OutPutString("Called d3d12_EMPTY109"); return S_OK;};
    virtual HRESULT d3d12_EMPTY110(UINT64 gpuVA, const D3D12_RESOURCE_DESC* desc, UINT state, const void* clear, REFIID riid, void** ppv) {
        if (ppv) *ppv = MakeResource(this, desc, gpuVA);
        return S_OK;
    }

    virtual HRESULT d3d12_EMPTY111() {OutPutString("Called d3d12_EMPTY111"); return S_OK;};
    virtual HRESULT d3d12_EMPTY112() {OutPutString("Called d3d12_EMPTY112"); return S_OK;};
    virtual HRESULT d3d12_EMPTY113() {OutPutString("Called d3d12_EMPTY113"); return S_OK;};
    virtual HRESULT d3d12_EMPTY114() {OutPutString("Called d3d12_EMPTY114"); return S_OK;};
    virtual HRESULT d3d12_EMPTY115() {OutPutString("Called d3d12_EMPTY115"); return S_OK;};
    virtual HRESULT d3d12_EMPTY116() {OutPutString("Called d3d12_EMPTY116"); return S_OK;};
    virtual HRESULT d3d12_EMPTY117() {OutPutString("Called d3d12_EMPTY117"); return S_OK;};
    virtual HRESULT d3d12_EMPTY118() {OutPutString("Called d3d12_EMPTY118"); return S_OK;};
    virtual HRESULT d3d12_EMPTY119() {OutPutString("Called d3d12_EMPTY119"); return S_OK;};
    virtual HRESULT d3d12_EMPTY120() {OutPutString("Called d3d12_EMPTY120"); return S_OK;};
    virtual HRESULT d3d12_EMPTY121() {OutPutString("Called d3d12_EMPTY121"); return S_OK;};
    virtual HRESULT d3d12_EMPTY122() {OutPutString("Called d3d12_EMPTY122"); return S_OK;};
    virtual HRESULT d3d12_EMPTY123() {OutPutString("Called d3d12_EMPTY123"); return S_OK;};
    virtual HRESULT d3d12_EMPTY124() {OutPutString("Called d3d12_EMPTY124"); return S_OK;};
    virtual HRESULT d3d12_EMPTY125() {OutPutString("Called d3d12_EMPTY125"); return S_OK;};
    virtual HRESULT d3d12_EMPTY126() {OutPutString("Called d3d12_EMPTY126"); return S_OK;};
    virtual HRESULT d3d12_EMPTY127() {OutPutString("Called d3d12_EMPTY127"); return S_OK;};
    virtual HRESULT d3d12_EMPTY128() {OutPutString("Called d3d12_EMPTY128"); return S_OK;};
    virtual HRESULT d3d12_EMPTY129() {OutPutString("Called d3d12_EMPTY129"); return S_OK;};
    virtual HRESULT d3d12_EMPTY130() {OutPutString("Called d3d12_EMPTY130"); return S_OK;};

    virtual HRESULT d3d12_EMPTY131() {OutPutString("Called d3d12_EMPTY131"); return S_OK;};
    virtual HRESULT d3d12_EMPTY132() {OutPutString("Called d3d12_EMPTY132"); return S_OK;};
};

extern "C" {

    static LONG CALLBACK SkipGameAsserts(EXCEPTION_POINTERS* e)
    {
        if (e->ExceptionRecord->ExceptionCode == EXCEPTION_BREAKPOINT) {
            ULONG_PTR rip = e->ContextRecord->Rip;
            if (rip >= 0x140000000 && rip < 0x14B06D000) {          // inside game_scarlett_master
                printf("[Ybox] skipped game int3 at %p\n", (void*)rip);
                e->ContextRecord->Rip += 1;                          // step over the 1-byte int3
                return EXCEPTION_CONTINUE_EXECUTION;
            }
        }
        return EXCEPTION_CONTINUE_SEARCH;
    }

    BOOL WINAPI DllMain(HINSTANCE, DWORD reason, LPVOID)
    {
        if (reason == DLL_PROCESS_ATTACH)
            AddVectoredExceptionHandler(1, SkipGameAsserts);
        return TRUE;
    }
    
    __declspec(dllexport)
    HRESULT D3D12XboxCreateDevice(IUnknown* adapter, D3D_FEATURE_LEVEL featureLevel, REFIID uuid, void** ptr)
    {
        OutPutString("Called D3D12XboxCreateDevice (d3d12_xs.cpp)");

        ID3D12Device* pointer = nullptr;
        HRESULT r = D3D12CreateDevice(nullptr, D3D_FEATURE_LEVEL_11_0, __uuidof(ID3D12Device), reinterpret_cast<void**>(&pointer));

        *ptr = new ID3D12XboxDevice(pointer);

        printf("uuid: %p\n", uuid);
        printf("Feature Level: %p\n", featureLevel);
        printf("Success: %p\n", r);

        return S_OK;
    }

    typedef HRESULT (WINAPI* PFN_SerializeVRS)(const D3D12_VERSIONED_ROOT_SIGNATURE_DESC*, ID3DBlob**, ID3DBlob**);

    HRESULT FakeSerializeVersionedRootSignature(const D3D12_VERSIONED_ROOT_SIGNATURE_DESC* pRootSignature, ID3DBlob** ppBlob, ID3DBlob** ppErrorBlob)
    {
        static PFN_SerializeVRS real =
            (PFN_SerializeVRS)GetProcAddress(LoadLibraryA("d3d12.dll"), "D3D12SerializeVersionedRootSignature");
        if (!real) { printf("[Xbox DLL] real D3D12SerializeVersionedRootSignature not found\n"); return E_FAIL; }
        return real(pRootSignature, ppBlob, ppErrorBlob);
    }
    
    __declspec(dllexport)
    HRESULT D3D12SerializeVersionedRootSignature(const D3D12_VERSIONED_ROOT_SIGNATURE_DESC* pRootSignature, ID3DBlob** ppBlob, ID3DBlob** ppErrorBlob)
    {
        OutPutString("Called D3D12SerializeVersionedRootSignature (d3d12_xs.cpp)");
        
        return FakeSerializeVersionedRootSignature(pRootSignature, ppBlob, ppErrorBlob);
    }

    __declspec(dllexport)
    HRESULT D3D12ConfigureVirtualMemoryX()
    {
        OutPutString("Called D3D12ConfigureVirtualMemoryX (d3d12_xs.cpp)");
        
        return S_OK;
    }
}
