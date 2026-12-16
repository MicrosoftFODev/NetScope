#pragma once

#include "platform/windows/Win32Window.hpp"
#include "platform/windows/D3D11Renderer.hpp"
#include "ui/NetScopeUI.hpp"

namespace netscope::app
{
    class Application final
    {
    public:
        int Run();

    private:
        platform::windows::Win32Window main_window_;
        platform::windows::D3D11Renderer renderer_;
        ui::NetScopeUI ui_;
    };
}
