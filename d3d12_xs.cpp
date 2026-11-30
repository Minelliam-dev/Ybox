#include "windows.h"
#include <d3d12.h>
#include <dxgi1_6.h>
#include <wrl.h>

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
    void D3D12ConfigureVirtualMemoryX() //used to be HRESULT but thats coming soon
    {
        return;
    }
}