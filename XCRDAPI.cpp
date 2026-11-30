#include "windows.h"
#include "d3d12.h"

extern "C" {

    __declspec(dllexport)
    HRESULT DStorageGetFactory(  
        REFIID riid,  
        void **ppv  
    );
}