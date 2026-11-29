#include "D3d12.h"
#include "windows.h"


extern "C" {

    __declspec(dllexport)
    HRESULT D3D12XboxCreateDevice(IUnknown* adapter, D3D_FEATURE_LEVEL featureLevel, REFIID uuid, void** ptr)
    {
        return D3D12CreateDevice(adapter, featureLevel, uuid, ptr);
    }

    __declspec(dllexport)
    HRESULT D3D12SerializeVersionedRootSignature(const D3D12_VERSIONED_ROOT_SIGNATURE_DESC* pRootSignature, ID3DBlob** ppBlob, ID3DBlob** ppErrorBlob)
    {
        return D3D12SerializeVersionedRootSignature(pRootSignature, ppBlob, ppErrorBlob);
    }

    __declspec(dllexport)
    HRESULT D3D12ConfigureVirtualMemoryX()
    {
        return nullptr;
    }
}