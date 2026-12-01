#include "windows.h"
#include <d3d12.h>
#include <dxgi1_6.h>
#include <wrl.h>
#include <cstdio>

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
        
        return D3D12CreateDevice(adapter, featureLevel, uuid, ptr);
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