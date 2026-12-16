#include "platform/windows/Win32Window.hpp"

#include <dwmapi.h>

#include <algorithm>
#include <string>

namespace netscope::platform::windows
{
    namespace
    {
        void ApplyNativeWindowTheme(HWND window) noexcept
        {
            constexpr BOOL dark_mode = TRUE;

            constexpr COLORREF caption_color = RGB(24, 27, 34);
            constexpr COLORREF text_color = RGB(235, 238, 245);
            constexpr COLORREF border_color = RGB(45, 50, 60);

            constexpr DWM_WINDOW_CORNER_PREFERENCE corners =
                DWMWCP_ROUND;

            (void)DwmSetWindowAttribute(
                window,
                DWMWA_USE_IMMERSIVE_DARK_MODE,
                &dark_mode,
                sizeof(dark_mode));

            (void)DwmSetWindowAttribute(
                window,
                DWMWA_CAPTION_COLOR,
                &caption_color,
                sizeof(caption_color));

            (void)DwmSetWindowAttribute(
                window,
                DWMWA_TEXT_COLOR,
                &text_color,
                sizeof(text_color));

            (void)DwmSetWindowAttribute(
                window,
                DWMWA_BORDER_COLOR,
                &border_color,
                sizeof(border_color));

            (void)DwmSetWindowAttribute(
                window,
                DWMWA_WINDOW_CORNER_PREFERENCE,
                &corners,
                sizeof(corners));
        }
    }

    Win32Window::~Win32Window()
    {
        if (handle_ != nullptr)
        {
            DestroyWindow(handle_);
        }
    }

    bool Win32Window::Create(const std::wstring_view title)
    {
        if (handle_ != nullptr)
        {
            return false;
        }

        instance_ = GetModuleHandleW(nullptr);

        WNDCLASSEXW window_class{};
        window_class.cbSize = sizeof(WNDCLASSEXW);
        window_class.style = CS_HREDRAW | CS_VREDRAW;
        window_class.lpfnWndProc = WindowProcedure;
        window_class.hInstance = instance_;
        window_class.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        window_class.hbrBackground = nullptr;
        window_class.lpszClassName = ClassName;

        if (RegisterClassExW(&window_class) == 0 &&
            GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
        {
            return false;
        }

        const HMONITOR monitor = MonitorFromPoint(
            POINT{0, 0},
            MONITOR_DEFAULTTOPRIMARY);

        MONITORINFO monitor_info{};
        monitor_info.cbSize = sizeof(MONITORINFO);

        if (monitor == nullptr ||
            !GetMonitorInfoW(monitor, &monitor_info))
        {
            return false;
        }

        constexpr DWORD window_style = WS_OVERLAPPEDWINDOW;
        constexpr DWORD extended_style = WS_EX_APPWINDOW;

        const RECT& work_area = monitor_info.rcWork;

        const int available_width =
            work_area.right - work_area.left;

        const int available_height =
            work_area.bottom - work_area.top;

        const int client_width = std::min(
            1440,
            std::max(640, available_width - 80));

        const int client_height = std::min(
            900,
            std::max(480, available_height - 80));

        RECT bounds{
            0,
            0,
            client_width,
            client_height
        };

        if (!AdjustWindowRectEx(
            &bounds,
            window_style,
            FALSE,
            extended_style))
        {
            return false;
        }

        const int width = bounds.right - bounds.left;
        const int height = bounds.bottom - bounds.top;

        const int left =
            work_area.left + (available_width - width) / 2;

        const int top =
            work_area.top + (available_height - height) / 2;

        const std::wstring window_title{title};

        handle_ = CreateWindowExW(
            extended_style,
            ClassName,
            window_title.c_str(),
            window_style,
            left,
            top,
            width,
            height,
            nullptr,
            nullptr,
            instance_,
            this);

        if (handle_ == nullptr)
        {
            return false;
        }

        ApplyNativeWindowTheme(handle_);

        return true;
    }

    void Win32Window::Show(const int show_command) const noexcept
    {
        if (handle_ != nullptr)
        {
            ShowWindow(handle_, show_command);
            UpdateWindow(handle_);
        }
    }

    void Win32Window::SetMessageHandler(
        const MessageHandler handler) noexcept
    {
        message_handler_ = handler;
    }

    HWND Win32Window::Handle() const noexcept
    {
        return handle_;
    }

    LRESULT CALLBACK Win32Window::WindowProcedure(
        const HWND window,
        const UINT message,
        const WPARAM w_param,
        const LPARAM l_param)
    {
        if (message == WM_NCCREATE)
        {
            const auto* creation =
                reinterpret_cast<const CREATESTRUCTW*>(l_param);

            auto* instance =
                static_cast<Win32Window*>(creation->lpCreateParams);

            if (instance == nullptr)
            {
                return FALSE;
            }

            SetWindowLongPtrW(
                window,
                GWLP_USERDATA,
                reinterpret_cast<LONG_PTR>(instance));

            instance->handle_ = window;

            return TRUE;
        }

        auto* instance = reinterpret_cast<Win32Window*>(
            GetWindowLongPtrW(window, GWLP_USERDATA));

        if (message == WM_GETMINMAXINFO)
        {
            auto* limits =
                reinterpret_cast<MINMAXINFO*>(l_param);

            const HMONITOR monitor = MonitorFromWindow(
                window,
                MONITOR_DEFAULTTONEAREST);

            MONITORINFO info{};
            info.cbSize = sizeof(MONITORINFO);

            if (monitor != nullptr &&
                GetMonitorInfoW(monitor, &info))
            {
                const RECT& bounds = info.rcMonitor;

                limits->ptMaxPosition.x = 0;
                limits->ptMaxPosition.y = 0;

                limits->ptMaxSize.x =
                    bounds.right - bounds.left;

                limits->ptMaxSize.y =
                    bounds.bottom - bounds.top;
            }

            return 0;
        }

        if (message == WM_DPICHANGED)
        {
            const auto* suggested_bounds =
                reinterpret_cast<const RECT*>(l_param);

            if (suggested_bounds != nullptr)
            {
                SetWindowPos(
                    window,
                    nullptr,
                    suggested_bounds->left,
                    suggested_bounds->top,
                    suggested_bounds->right - suggested_bounds->left,
                    suggested_bounds->bottom - suggested_bounds->top,
                    SWP_NOZORDER | SWP_NOACTIVATE);
            }

            return 0;
        }

        if (instance != nullptr &&
            instance->message_handler_ != nullptr &&
            instance->message_handler_(
                window,
                message,
                w_param,
                l_param))
        {
            return 1;
        }

        switch (message)
        {
        case WM_CLOSE:
            DestroyWindow(window);
            return 0;

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;

        case WM_NCDESTROY:
            if (instance != nullptr)
            {
                instance->handle_ = nullptr;
            }

            SetWindowLongPtrW(window, GWLP_USERDATA, 0);
            break;

        default:
            break;
        }

        return DefWindowProcW(
            window,
            message,
            w_param,
            l_param);
    }
}
