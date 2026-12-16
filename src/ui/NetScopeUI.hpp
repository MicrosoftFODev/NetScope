#pragma once

#include <Windows.h>
#include <d3d11.h>

namespace netscope::ui
{
    class NetScopeUI final
    {
    public:
        NetScopeUI() = default;
        ~NetScopeUI();

        NetScopeUI(const NetScopeUI&) = delete;
        NetScopeUI& operator=(const NetScopeUI&) = delete;

        [[nodiscard]] bool Initialize(
            HWND window,
            ID3D11Device* device,
            ID3D11DeviceContext* context);

        void BeginFrame();
        void Render();
        void Shutdown() noexcept;

        [[nodiscard]] static bool HandleWin32Message(
            HWND window,
            UINT message,
            WPARAM w_param,
            LPARAM l_param);

    private:
        void DrawMainInterface();
        void DrawApplicationHeader();

        bool initialized_{false};
    };
}
