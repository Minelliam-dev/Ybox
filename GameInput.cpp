#include "windows.h"
#include <cstdio>
#include <cstdint>

using GameInputKind = uint64_t;

//struct APP_LOCAL_DEVICE_ID {};
struct IGameInputDispatcher {};
struct IGameInputDevice {};
//struct LPCWSTR {};
struct IGameInputReading {};
struct GameInputDeviceCallback {};
struct GameInputCallbackToken {};

class UnknownCustom {
    private: int refCount = 0;
    
    public: virtual HRESULT QueryInterface(REFIID riid, void** ppv) {
        OutPutString("Called AddRef (xgameruntime.cpp)");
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
};

class IGameInput : UnknownCustom {
    
    public: virtual HRESULT CreateAggregateDevice(GameInputKind inputKind, APP_LOCAL_DEVICE_ID* deviceId) {
        OutPutString("Called CreateAggregateDevice (IGameInput)");

        return E_FAIL;
    };

    public: virtual HRESULT DisableAggregateDevice(const APP_LOCAL_DEVICE_ID* deviceId) {
        OutPutString("Called DisableAggregateDevice (IGameInput)");

        return E_FAIL;
    };

    public: virtual HRESULT CreateDispatcher(IGameInputDispatcher** dispatcher) {
        OutPutString("Called CreateDispatcher (IGameInput)");

        return E_FAIL;
    };

    public: virtual void EnableBackgroundInput(bool enable) {
        OutPutString("Called EnableBackgroundInput (IGameInput)");

        return;
    };

    public: virtual HRESULT FindDeviceFromId(const APP_LOCAL_DEVICE_ID* value, IGameInputDevice** device) {
        OutPutString("Called FindDeviceFromId (IGameInput)");

        return E_FAIL;
    };

    public: virtual HRESULT FindDeviceFromPlatformString(LPCWSTR value, IGameInputDevice** device) {
        OutPutString("Called FindDeviceFromPlatformString (IGameInput)");

        return E_FAIL;
    };

    public: virtual HRESULT GetCurrentReading(GameInputKind inputKind, IGameInputDevice* device, IGameInputReading** reading) {
        OutPutString("Called GetCurrentReading (IGameInput)");

        return E_FAIL;
    };

    public: virtual uint64_t GetCurrentTimestamp() {
        OutPutString("Called GetCurrentTimestamp (IGameInput)");

        return 0;
    };

    public: virtual HRESULT GetNextReading(IGameInputReading* referenceReading, GameInputKind inputKind, IGameInputDevice* device, IGameInputReading** reading) {
        OutPutString("Called GetNextReading (IGameInput)");

        return E_FAIL;
    };

    public: virtual HRESULT GetPreviousReading(IGameInputReading* referenceReading, GameInputKind inputKind, IGameInputDevice* device, IGameInputReading** reading) {
        OutPutString("Called GetPreviousReading (IGameInput)");

        return E_FAIL;
    };

    public: virtual HRESULT RegisterDeviceCallback(IGameInputDevice* device, GameInputKind inputKind, void* context, GameInputDeviceCallback callbackFunc, GameInputCallbackToken* callbackToken) {
        OutPutString("Called RegisterDeviceCallback (IGameInput)");

        return E_FAIL;
    };
    
    public: virtual bool UnregisterCallback(GameInputCallbackToken callbackToken) {
        OutPutString("Called UnregisterCallback (IGameInput)");

        return true;
    };

    public: virtual void OutPutString(const char* message)
    {
        OutputDebugStringA(message);
        printf("[Xbox DLL] %s\n", message);
    };
};

extern "C" {

    __declspec(dllexport)
    void OutPutString(const char* message)
    {
        OutputDebugStringA(message);
        printf("[Xbox DLL] %s\n", message);
    };
    
    __declspec(dllexport)
    HRESULT GameInputCreate(IGameInput** output) {
        *output = new IGameInput();
        OutPutString("Called GameInputCreate (GameInput.cpp)");

        return S_OK;
    };
}