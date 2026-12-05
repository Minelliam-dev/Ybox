#include "windows.h"
#include <d3d12.h>
#include <dxgi1_6.h>
#include <wrl.h>
#include <cstdio>

class ID3D12XboxDevice : public ID3D12Device {
    private: ID3D12Device* realDevice;

    public:
    ID3D12XboxDevice(ID3D12Device* device)
        : realDevice(device)
    {
        realDevice->AddRef();
        OutPutString("Xbox device wrapper created");
    }

    ~ID3D12XboxDevice()
    {
        realDevice->Release();
    }
    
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

    //public: HRESULT CreateRootSignatureDeserializer(LPCVOID pSrcData, SIZE_T SrcDataSizeInBytes, REFIID pRootSignatureDeserializerInterface, void **ppRootSignatureDeserializer) override {
    //    OutPutString("Called CreateRootSignatureDeserializer (d3d12_xs.cpp)");
//
    //    return realDevice->CreateRootSignatureDeserializer(pSrcData, SrcDataSizeInBytes, pRootSignatureDeserializerInterface, ppRootSignatureDeserializer);
    //};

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

        HRESULT r = D3D12CreateDevice(adapter, D3D_FEATURE_LEVEL_12_0, uuid, ptr);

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