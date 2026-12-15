/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#include <windows.h>
#include <d3d11.h>
#include <dxgi.h>
#include <stdint.h>
#include <string.h>

namespace {
template<class T>
class Interface {
public:
    Interface() = default;
    Interface(const Interface &) = delete;
    Interface &operator=(const Interface &) = delete;
    ~Interface() { if (pointer) pointer->Release(); }
    T *operator->() const { return pointer; }
    T *get() const { return pointer; }
    T **out() { return &pointer; }
private:
    T *pointer = nullptr;
};


constexpr UINT edge = 16;
constexpr unsigned matched = 7;

enum Failure : unsigned {
    d3d11_entry_unavailable = 110,
    hardware_device_refused,
    adapter_unverified,
    target_unavailable,
    readback_unavailable,
    first_color_mismatch,
    second_color_mismatch,
};

int clear_and_check(ID3D11DeviceContext *context, ID3D11RenderTargetView *view,
                    ID3D11Texture2D *target, ID3D11Texture2D *staging,
                    const FLOAT (&color)[4], const uint8_t (&expected)[4], unsigned mismatch) {
    context->ClearRenderTargetView(view, color);
    context->CopyResource(staging, target);
    context->Flush();

    D3D11_MAPPED_SUBRESOURCE mapped{};
    const ULONGLONG started = GetTickCount64();
    HRESULT result;
    do {
        result = context->Map(staging, 0, D3D11_MAP_READ, D3D11_MAP_FLAG_DO_NOT_WAIT, &mapped);
        if (result != DXGI_ERROR_WAS_STILL_DRAWING) break;
        Sleep(10);
    } while (GetTickCount64() - started < 1500);
    if (FAILED(result)) return readback_unavailable;

    bool valid = mapped.pData && mapped.RowPitch >= edge * sizeof expected &&
                 mapped.RowPitch < 65536;
    const auto *row = static_cast<const uint8_t *>(mapped.pData);
    for (UINT y = 0; valid && y < edge; ++y) {
        for (UINT x = 0; valid && x < edge; ++x)
            valid = memcmp(row + y * mapped.RowPitch + x * sizeof expected,
                                expected, sizeof expected) == 0;
    }
    context->Unmap(staging, 0);
    return valid ? matched : mismatch;
}
}

// Owned Windows fixture only. Its exit status is read through the existing
// Wine parent handle. It never starts Steam or asserts title authorization.
int ideck_owned_d3d11_readback() {
    const struct Library {
        HMODULE handle;
        ~Library() { if (handle) FreeLibrary(handle); }
    } module = {LoadLibraryExW(L"d3d11.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32)};
    FARPROC entry = module.handle ? GetProcAddress(module.handle, "D3D11CreateDevice") : nullptr;
    if (!entry) return d3d11_entry_unavailable;
    decltype(&D3D11CreateDevice) create_device;
    static_assert(sizeof create_device == sizeof entry);
    memcpy(&create_device, &entry, sizeof entry);

    constexpr D3D_FEATURE_LEVEL requested = D3D_FEATURE_LEVEL_11_0;
    D3D_FEATURE_LEVEL obtained{};
    Interface<ID3D11Device> device;
    Interface<ID3D11DeviceContext> context;
    if (FAILED(create_device(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0,
                                 &requested, 1, D3D11_SDK_VERSION,
                                 device.out(), &obtained, context.out())) ||
        !device.get() || !context.get() || obtained != requested)
        return hardware_device_refused;

    Interface<IDXGIDevice> dxgi;
    Interface<IDXGIAdapter> adapter;
    Interface<IDXGIAdapter1> adapter1;
    DXGI_ADAPTER_DESC1 info{};
    if (FAILED(device->QueryInterface(IID_PPV_ARGS(dxgi.out()))) || FAILED(dxgi->GetAdapter(adapter.out())) ||
        FAILED(adapter->QueryInterface(IID_PPV_ARGS(adapter1.out()))) || FAILED(adapter1->GetDesc1(&info)) ||
        (info.Flags & DXGI_ADAPTER_FLAG_SOFTWARE))
        return adapter_unverified;

    D3D11_TEXTURE2D_DESC description{};
    description.Width = description.Height = edge;
    description.MipLevels = description.ArraySize = description.SampleDesc.Count = 1;
    description.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    description.Usage = D3D11_USAGE_DEFAULT;
    description.BindFlags = D3D11_BIND_RENDER_TARGET;
    Interface<ID3D11Texture2D> target;
    Interface<ID3D11RenderTargetView> view;
    if (FAILED(device->CreateTexture2D(&description, nullptr, target.out())) ||
        FAILED(device->CreateRenderTargetView(target.get(), nullptr, view.out())))
        return target_unavailable;

    description.Usage = D3D11_USAGE_STAGING;
    description.BindFlags = 0;
    description.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    Interface<ID3D11Texture2D> staging;
    if (FAILED(device->CreateTexture2D(&description, nullptr, staging.out())))
        return readback_unavailable;

    int first = clear_and_check(context.get(), view.get(), target.get(), staging.get(),
                                {0, 0, 1, 1}, {0, 0, 255, 255}, first_color_mismatch);
    if (first != matched) return first;
    return clear_and_check(context.get(), view.get(), target.get(), staging.get(),
                           {0, 1, 0, 1}, {0, 255, 0, 255}, second_color_mismatch);
}
