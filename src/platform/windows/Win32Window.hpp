#pragma once

#include <Windows.h>
#include <string_view>

namespace netscope::platform::windows
{
    class Win32Window final
    {
    public:
        using MessageHandler = bool (*)(HWND, UINT, WPARAM, LPARAM);

        Win32Window() = default;
        ~Win32Window();

        Win32Window(const Win32Window&) = delete;
        Win32Window& operator=(const Win32Window&) = delete;

        Win32Window(Win32Window&&) = delete;
        Win32Window& operator=(Win32Window&&) = delete;

        [[nodiscard]] bool Create(std::wstring_view title);

        void Show(int show_command) const noexcept;
        void SetMessageHandler(MessageHandler handler) noexcept;

        [[nodiscard]] HWND Handle() const noexcept;

    private:
        static LRESULT CALLBACK WindowProcedure(
            HWND window,
            UINT message,
            WPARAM w_param,
            LPARAM l_param);

        static constexpr wchar_t ClassName[] = L"NetScopeMainWindow";

        HWND handle_{nullptr};
        HINSTANCE instance_{nullptr};
        MessageHandler message_handler_{nullptr};
    };
}
