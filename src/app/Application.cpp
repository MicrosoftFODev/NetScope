#include "app/Application.hpp"

#include <Windows.h>

#include <cstdlib>

namespace netscope::app
{
    int Application::Run()
    {
        if (!main_window_.Create(L"NetScope"))
        {
            MessageBoxW(nullptr, L"Could not create the main window.",
                L"NetScope - Startup Error", MB_OK | MB_ICONERROR);
            return EXIT_FAILURE;
        }

        if (!renderer_.Initialize(main_window_.Handle()))
        {
            MessageBoxW(nullptr, L"Could not initialize Direct3D 11.",
                L"NetScope - Graphics Error", MB_OK | MB_ICONERROR);
            return EXIT_FAILURE;
        }

        if (!ui_.Initialize(
            main_window_.Handle(),
            renderer_.Device(),
            renderer_.Context()))
        {
            MessageBoxW(nullptr, L"Could not initialize the user interface.",
                L"NetScope - UI Error", MB_OK | MB_ICONERROR);
            return EXIT_FAILURE;
        }

        main_window_.SetMessageHandler(&ui::NetScopeUI::HandleWin32Message);
        main_window_.Show(SW_SHOWMAXIMIZED);

        MSG message{};

        while (message.message != WM_QUIT)
        {
            if (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE))
            {
                TranslateMessage(&message);
                DispatchMessageW(&message);
                continue;
            }

            if (IsIconic(main_window_.Handle()))
            {
                WaitMessage();
                continue;
            }

            RECT client{};
            if (!GetClientRect(main_window_.Handle(), &client))
            {
                break;
            }

            const UINT width = static_cast<UINT>(client.right - client.left);
            const UINT height = static_cast<UINT>(client.bottom - client.top);

            if (width == 0 || height == 0)
            {
                continue;
            }

            if (!renderer_.Resize(width, height))
            {
                MessageBoxW(nullptr, L"Could not resize the graphics buffers.",
                    L"NetScope - Graphics Error", MB_OK | MB_ICONERROR);
                break;
            }

            renderer_.BeginFrame();
            ui_.BeginFrame();
            ui_.Render();

            if (!renderer_.Present())
            {
                MessageBoxW(nullptr, L"Direct3D 11 presentation failed.",
                    L"NetScope - Graphics Error", MB_OK | MB_ICONERROR);
                break;
            }
        }

        ui_.Shutdown();
        renderer_.Shutdown();

        return static_cast<int>(message.wParam);
    }
}





