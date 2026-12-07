#include "windows.h"
#include <d3d12.h>
#include <dxgi1_6.h>
#include <wrl.h>
#include <cstdio>
#include <new>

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
        OutPutString("Called QueryInterface (d3d12_xs.cpp)");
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
    
    public: HRESULT CreateCommandQueue(const D3D12_COMMAND_QUEUE_DESC* pDesc, REFIID riid, void** ppCommandQueue) override {
        OutPutString("Called CreateCommandQueue (d3d12_xs.cpp)");

        return realDevice->CreateCommandQueue(pDesc, riid, ppCommandQueue);
    }

    public: HRESULT CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE type, REFIID riid, void** ppCommandAllocator) override {
        OutPutString("Called CreateCommandAllocator (d3d12_xs.cpp)");

        return realDevice->CreateCommandAllocator(type, riid, ppCommandAllocator);
    };

    public: HRESULT CreateGraphicsPipelineState(const D3D12_GRAPHICS_PIPELINE_STATE_DESC *pDesc, REFIID riid, void** ppPipelineState) override {
        OutPutString("Called CreateGraphicsPipelineState (d3d12_xs.cpp)");

        return realDevice->CreateGraphicsPipelineState(pDesc, riid, ppPipelineState);
    };

    public: HRESULT CreateComputePipelineState(const D3D12_COMPUTE_PIPELINE_STATE_DESC *pDesc, REFIID riid, void** ppPipelineState) override {
        OutPutString("Called CreateComputePipelineState (d3d12_xs.cpp)");

        return realDevice->CreateComputePipelineState(pDesc, riid, ppPipelineState);
    };

    //public: HRESULT CreateCommandList(UINT nodeMask, D3D12_COMMAND_LIST_TYPE type, ID3D12CommandAllocator* pCommandAllocator, ID3D12PipelineState* pInitialState, REFIID riid, void** ppCommandList) override {
    //    OutPutString("Called CreateCommandList (d3d12_xs.cpp)");
//
    //    return realDevice->CreateCommandList(type, pCommandAllocator, pInitialState, riid, ppCommandList);
    //};

    public: HRESULT CreateDescriptorHeap(const D3D12_DESCRIPTOR_HEAP_DESC *pDescriptorHeapDesc, REFIID riid, void** ppvHeap) override {
        OutPutString("Called CreateDescriptorHeap (d3d12_xs.cpp)");

        return realDevice->CreateDescriptorHeap(pDescriptorHeapDesc, riid, ppvHeap);
    };

    public: HRESULT CreateCommittedResource(const D3D12_HEAP_PROPERTIES *pHeapProperties, D3D12_HEAP_FLAGS HeapFlags, const D3D12_RESOURCE_DESC *pDesc, D3D12_RESOURCE_STATES InitialResourceState, const D3D12_CLEAR_VALUE *pOptimizedClearValue, REFIID riidResource, void **ppvResource) override {
        OutPutString("Called CreateCommittedResource (d3d12_xs.cpp)");

        return realDevice->CreateCommittedResource(pHeapProperties, HeapFlags, pDesc, InitialResourceState, pOptimizedClearValue, riidResource, ppvResource);
    };

    public:
    virtual LUID* GetAdapterLuid(LUID* ) override {OutPutString("Called GetAdapterLuid (d3d12_xs.cpp)");};
    virtual void GetResourceTiling(ID3D12Resource*, UINT*, D3D12_PACKED_MIP_INFO*, D3D12_TILE_SHAPE*, UINT*, UINT, D3D12_SUBRESOURCE_TILING* ) override {OutPutString("Called GetResourceTiling (d3d12_xs.cpp)"); return;};
    virtual HRESULT CreateCommandSignature(const D3D12_COMMAND_SIGNATURE_DESC*, ID3D12RootSignature*, const IID&, void** ) override {OutPutString("Called CreateCommandSignature (d3d12_xs.cpp)"); return S_OK;};
    virtual HRESULT SetStablePowerState(WINBOOL ) override {OutPutString("Called SetStablePowerState (d3d12_xs.cpp)"); return S_OK;};
    virtual HRESULT CreateQueryHeap(const D3D12_QUERY_HEAP_DESC*, const IID&, void** ) override {OutPutString("Called CreateQueryHeap (d3d12_xs.cpp)"); return S_OK;};
    virtual void GetCopyableFootprints(const D3D12_RESOURCE_DESC*, UINT, UINT, UINT64, D3D12_PLACED_SUBRESOURCE_FOOTPRINT*, UINT*, UINT64*, UINT64* ) override {OutPutString("Called GetCopyableFootprints (d3d12_xs.cpp)"); return;};
    virtual HRESULT GetDeviceRemovedReason( ) override {OutPutString("Called GetDeviceRemovedReason (d3d12_xs.cpp)"); return S_OK;};
    virtual HRESULT CreateFence(UINT64, D3D12_FENCE_FLAGS, const IID&, void** ) override {OutPutString("Called CreateFence (d3d12_xs.cpp)"); return S_OK;};
    virtual HRESULT Evict(UINT, ID3D12Pageable* const* ) override {OutPutString("Called Evict (d3d12_xs.cpp)"); return S_OK;};
    virtual HRESULT MakeResident(UINT, ID3D12Pageable* const* ) override {OutPutString("Called MakeResident (d3d12_xs.cpp)"); return S_OK;};
    virtual HRESULT OpenSharedHandleByName(const WCHAR*, DWORD, void** ) override {OutPutString("Called OpenSharedHandleByName (d3d12_xs.cpp)"); return S_OK;};
    virtual HRESULT OpenSharedHandle(HANDLE, const IID&, void** ) override {OutPutString("Called OpenSharedHandle (d3d12_xs.cpp)"); return S_OK;};
    virtual HRESULT CreateSharedHandle(ID3D12DeviceChild*, const SECURITY_ATTRIBUTES*, DWORD, const WCHAR*, void** ) override {OutPutString("Called CreateSharedHandle (d3d12_xs.cpp)"); return S_OK;};
    virtual HRESULT CreateReservedResource(const D3D12_RESOURCE_DESC*, D3D12_RESOURCE_STATES, const D3D12_CLEAR_VALUE*, const IID&, void** ) override {OutPutString("Called CreateReservedResource (d3d12_xs.cpp)"); return S_OK;};
    virtual HRESULT CreatePlacedResource(ID3D12Heap*, UINT64, const D3D12_RESOURCE_DESC*, D3D12_RESOURCE_STATES, const D3D12_CLEAR_VALUE*, const IID&, void** ) override {OutPutString("Called CreatePlacedResource (d3d12_xs.cpp)"); return S_OK;};
    virtual HRESULT CreateHeap(const D3D12_HEAP_DESC*, const IID&, void** ) override {OutPutString("Called CreateHeap (d3d12_xs.cpp)"); return S_OK;};
    virtual D3D12_HEAP_PROPERTIES* GetCustomHeapProperties(D3D12_HEAP_PROPERTIES*, UINT, D3D12_HEAP_TYPE ) override {OutPutString("Called GetCustomHeapProperties (d3d12_xs.cpp)");};
    virtual D3D12_RESOURCE_ALLOCATION_INFO* GetResourceAllocationInfo(D3D12_RESOURCE_ALLOCATION_INFO*, UINT, UINT, const D3D12_RESOURCE_DESC* ) override {OutPutString("Called GetResourceAllocationInfo (d3d12_xs.cpp)");};
    virtual void CopyDescriptorsSimple(UINT, D3D12_CPU_DESCRIPTOR_HANDLE, D3D12_CPU_DESCRIPTOR_HANDLE, D3D12_DESCRIPTOR_HEAP_TYPE ) override {OutPutString("Called CopyDescriptorsSimple (d3d12_xs.cpp)");};
    virtual void CopyDescriptors(UINT, const D3D12_CPU_DESCRIPTOR_HANDLE*, const UINT*, UINT, const D3D12_CPU_DESCRIPTOR_HANDLE*, const UINT*, D3D12_DESCRIPTOR_HEAP_TYPE ) override {OutPutString("Called CopyDescriptors (d3d12_xs.cpp)");};
    virtual void CreateSampler(const D3D12_SAMPLER_DESC*, D3D12_CPU_DESCRIPTOR_HANDLE ) override {OutPutString("Called CreateSampler (d3d12_xs.cpp)");};
    virtual void CreateDepthStencilView(ID3D12Resource*, const D3D12_DEPTH_STENCIL_VIEW_DESC*, D3D12_CPU_DESCRIPTOR_HANDLE ) override {OutPutString("Called CreateDepthStencilView (d3d12_xs.cpp)");};
    virtual void CreateRenderTargetView(ID3D12Resource*, const D3D12_RENDER_TARGET_VIEW_DESC*, D3D12_CPU_DESCRIPTOR_HANDLE ) override {OutPutString("Called CreateRenderTargetView (d3d12_xs.cpp)");};
    virtual void CreateUnorderedAccessView(ID3D12Resource*, ID3D12Resource*, const D3D12_UNORDERED_ACCESS_VIEW_DESC*, D3D12_CPU_DESCRIPTOR_HANDLE ) override {OutPutString("Called CreateUnorderedAccessView (d3d12_xs.cpp)");};
    virtual void CreateShaderResourceView(ID3D12Resource*, const D3D12_SHADER_RESOURCE_VIEW_DESC*, D3D12_CPU_DESCRIPTOR_HANDLE ) override {OutPutString("Called CreateShaderResourceView (d3d12_xs.cpp)");};
    virtual void CreateConstantBufferView(const D3D12_CONSTANT_BUFFER_VIEW_DESC*, D3D12_CPU_DESCRIPTOR_HANDLE ) override {OutPutString("Called CreateConstantBufferView (d3d12_xs.cpp)");};
    virtual HRESULT CreateRootSignature(UINT, const void*, SIZE_T, const IID&, void** ) override {OutPutString("Called CreateRootSignature (d3d12_xs.cpp)"); return S_OK;};
    virtual UINT GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE ) override {OutPutString("Called GetDescriptorHandleIncrementSize (d3d12_xs.cpp)"); return 0;};
    virtual HRESULT CheckFeatureSupport(D3D12_FEATURE, void*, UINT ) override {OutPutString("Called CheckFeatureSupport (d3d12_xs.cpp)"); return S_OK;};
    virtual HRESULT CreateCommandList(UINT, D3D12_COMMAND_LIST_TYPE, ID3D12CommandAllocator*, ID3D12PipelineState*, const IID&, void** ) override {OutPutString("Called CreateCommandList (d3d12_xs.cpp)"); return S_OK;};
    virtual UINT GetNodeCount( ) override {OutPutString("Called GetNodeCount (d3d12_xs.cpp)"); return 0;};
    virtual HRESULT SetName(const WCHAR* ) override {OutPutString("Called SetName (d3d12_xs.cpp)"); return S_OK;};
    virtual HRESULT SetPrivateDataInterface(const GUID&, const IUnknown* ) override {OutPutString("Called SetPrivateDataInterface (d3d12_xs.cpp)"); return S_OK;};
    virtual HRESULT SetPrivateData(const GUID&, UINT, const void* ) override {OutPutString("Called SetPrivateData (d3d12_xs.cpp)"); return S_OK;};
    virtual HRESULT GetPrivateData(const GUID&, UINT*, void* ) override {OutPutString("Called GetPrivateData (d3d12_xs.cpp)"); return S_OK;};
};

extern "C" {

    __declspec(dllexport)
    void OutPutString(const char* message)
    {
        OutputDebugStringA(message);
        printf("[Xbox DLL] %s\n", message);
    };
    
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

    __declspec(dllexport)
    HRESULT D3D12SerializeVersionedRootSignature(const D3D12_VERSIONED_ROOT_SIGNATURE_DESC* pRootSignature, ID3DBlob** ppBlob, ID3DBlob** ppErrorBlob)
    {
        OutPutString("Called D3D12SerializeVersionedRootSignature (d3d12_xs.cpp)");
        
        return D3D12SerializeVersionedRootSignature(pRootSignature, ppBlob, ppErrorBlob);
    }

    __declspec(dllexport)
    HRESULT D3D12ConfigureVirtualMemoryX()
    {
        OutPutString("Called D3D12ConfigureVirtualMemoryX (d3d12_xs.cpp)");
        
        return S_OK;
    }
}
