#include "platform/windows/D3D11Renderer.hpp"

#include <array>

namespace netscope::platform::windows
{
    D3D11Renderer::~D3D11Renderer()
    {
        Shutdown();
    }

    bool D3D11Renderer::Initialize(const HWND window)
    {
        if (initialized_ || window == nullptr)
        {
            return false;
        }

        RECT client{};
        if (!GetClientRect(window, &client))
        {
            return false;
        }

        width_ = static_cast<UINT>(client.right - client.left);
        height_ = static_cast<UINT>(client.bottom - client.top);

        if (width_ == 0 || height_ == 0)
        {
            return false;
        }

        DXGI_SWAP_CHAIN_DESC swap_desc{};
        swap_desc.BufferDesc.Width = width_;
        swap_desc.BufferDesc.Height = height_;
        swap_desc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        swap_desc.BufferDesc.RefreshRate.Numerator = 0;
        swap_desc.BufferDesc.RefreshRate.Denominator = 0;
        swap_desc.SampleDesc.Count = 1;
        swap_desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
        swap_desc.BufferCount = 2;
        swap_desc.OutputWindow = window;
        swap_desc.Windowed = TRUE;
        swap_desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;

        constexpr std::array feature_levels{
            D3D_FEATURE_LEVEL_11_1,
            D3D_FEATURE_LEVEL_11_0,
            D3D_FEATURE_LEVEL_10_1,
            D3D_FEATURE_LEVEL_10_0
        };

        D3D_FEATURE_LEVEL selected_level{};

        const HRESULT result = D3D11CreateDeviceAndSwapChain(
            nullptr,
            D3D_DRIVER_TYPE_HARDWARE,
            nullptr,
            0,
            feature_levels.data(),
            static_cast<UINT>(feature_levels.size()),
            D3D11_SDK_VERSION,
            &swap_desc,
            swap_chain_.GetAddressOf(),
            device_.GetAddressOf(),
            &selected_level,
            context_.GetAddressOf());

        if (FAILED(result))
        {
            Shutdown();
            return false;
        }

        window_ = window;

        if (!CreateRenderTarget())
        {
            Shutdown();
            return false;
        }

        initialized_ = true;
        return true;
    }

    bool D3D11Renderer::CreateRenderTarget()
    {
        Microsoft::WRL::ComPtr<ID3D11Texture2D> back_buffer;

        const HRESULT result = swap_chain_->GetBuffer(
            0,
            IID_PPV_ARGS(back_buffer.GetAddressOf()));

        if (FAILED(result))
        {
            return false;
        }

        return SUCCEEDED(device_->CreateRenderTargetView(
            back_buffer.Get(),
            nullptr,
            render_target_.GetAddressOf()));
    }

    bool D3D11Renderer::Resize(const UINT width, const UINT height)
    {
        if (!initialized_ || width == 0 || height == 0)
        {
            return false;
        }

        if (width == width_ && height == height_)
        {
            return true;
        }

        context_->OMSetRenderTargets(0, nullptr, nullptr);
        render_target_.Reset();

        const HRESULT result = swap_chain_->ResizeBuffers(
            0,
            width,
            height,
            DXGI_FORMAT_UNKNOWN,
            0);

        if (FAILED(result))
        {
            return false;
        }

        width_ = width;
        height_ = height;

        return CreateRenderTarget();
    }

    void D3D11Renderer::BeginFrame() noexcept
    {
        if (!initialized_ || !render_target_)
        {
            return;
        }

        constexpr float background[]{0.035f, 0.047f, 0.067f, 1.0f};

        context_->OMSetRenderTargets(
            1,
            render_target_.GetAddressOf(),
            nullptr);

        context_->ClearRenderTargetView(
            render_target_.Get(),
            background);

        D3D11_VIEWPORT viewport{};
        viewport.Width = static_cast<float>(width_);
        viewport.Height = static_cast<float>(height_);
        viewport.MinDepth = 0.0f;
        viewport.MaxDepth = 1.0f;

        context_->RSSetViewports(1, &viewport);
    }

    bool D3D11Renderer::Present() noexcept
    {
        if (!initialized_)
        {
            return false;
        }

        return SUCCEEDED(swap_chain_->Present(1, 0));
    }

    void D3D11Renderer::Shutdown() noexcept
    {
        if (context_)
        {
            context_->ClearState();
            context_->Flush();
        }

        render_target_.Reset();
        swap_chain_.Reset();
        context_.Reset();
        device_.Reset();

        window_ = nullptr;
        width_ = 0;
        height_ = 0;
        initialized_ = false;
    }

    ID3D11Device* D3D11Renderer::Device() const noexcept
    {
        return device_.Get();
    }

    ID3D11DeviceContext* D3D11Renderer::Context() const noexcept
    {
        return context_.Get();
    }
}
