#pragma once

#include <Windows.h>
#include <d3d11.h>
#include <dxgi.h>
#include <wrl/client.h>

namespace netscope::platform::windows
{
    class D3D11Renderer final
    {
    public:
        D3D11Renderer() = default;
        ~D3D11Renderer();

        D3D11Renderer(const D3D11Renderer&) = delete;
        D3D11Renderer& operator=(const D3D11Renderer&) = delete;

        [[nodiscard]] bool Initialize(HWND window);
        [[nodiscard]] bool Resize(UINT width, UINT height);

        void BeginFrame() noexcept;
        [[nodiscard]] bool Present() noexcept;
        void Shutdown() noexcept;

        [[nodiscard]] ID3D11Device* Device() const noexcept;
        [[nodiscard]] ID3D11DeviceContext* Context() const noexcept;

    private:
        [[nodiscard]] bool CreateRenderTarget();

        Microsoft::WRL::ComPtr<ID3D11Device> device_;
        Microsoft::WRL::ComPtr<ID3D11DeviceContext> context_;
        Microsoft::WRL::ComPtr<IDXGISwapChain> swap_chain_;
        Microsoft::WRL::ComPtr<ID3D11RenderTargetView> render_target_;

        HWND window_{nullptr};
        UINT width_{0};
        UINT height_{0};
        bool initialized_{false};
    };
}
