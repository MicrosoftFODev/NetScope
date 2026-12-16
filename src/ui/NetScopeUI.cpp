#include "ui/NetScopeUI.hpp"

#include "imgui.h"
#include "implot.h"
#include "backends/imgui_impl_dx11.h"
#include "backends/imgui_impl_win32.h"

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(
    HWND window,
    UINT message,
    WPARAM w_param,
    LPARAM l_param);

namespace netscope::ui
{
    NetScopeUI::~NetScopeUI()
    {
        Shutdown();
    }

    bool NetScopeUI::Initialize(
        const HWND window,
        ID3D11Device* device,
        ID3D11DeviceContext* context)
    {
        if (initialized_ ||
            window == nullptr ||
            device == nullptr ||
            context == nullptr)
        {
            return false;
        }

        IMGUI_CHECKVERSION();

        ImGui::CreateContext();
        ImPlot::CreateContext();

        ImGuiIO& io = ImGui::GetIO();
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

        ImGui::StyleColorsDark();

        ImGuiStyle& style = ImGui::GetStyle();
        style.WindowRounding = 0.0f;
        style.ChildRounding = 6.0f;
        style.FrameRounding = 4.0f;
        style.PopupRounding = 5.0f;
        style.ScrollbarRounding = 6.0f;
        style.WindowPadding = ImVec2(18.0f, 16.0f);
        style.FramePadding = ImVec2(10.0f, 7.0f);
        style.ItemSpacing = ImVec2(10.0f, 9.0f);

        if (!ImGui_ImplWin32_Init(window))
        {
            Shutdown();
            return false;
        }

        if (!ImGui_ImplDX11_Init(device, context))
        {
            ImGui_ImplWin32_Shutdown();
            Shutdown();
            return false;
        }

        initialized_ = true;
        return true;
    }

    void NetScopeUI::BeginFrame()
    {
        if (!initialized_)
        {
            return;
        }

        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();
    }

    void NetScopeUI::Render()
    {
        if (!initialized_)
        {
            return;
        }

        DrawMainInterface();

        ImGui::Render();
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
    }

    void NetScopeUI::DrawApplicationHeader()
    {
        ImGui::PushStyleColor(
            ImGuiCol_ChildBg,
            ImVec4(0.075f, 0.086f, 0.110f, 1.0f));

        ImGui::BeginChild(
            "ApplicationHeader",
            ImVec2(0.0f, 52.0f),
            ImGuiChildFlags_None,
            ImGuiWindowFlags_NoScrollbar |
            ImGuiWindowFlags_NoScrollWithMouse);

        ImGui::SetCursorPos(ImVec2(18.0f, 16.0f));

        ImGui::TextColored(
            ImVec4(0.35f, 0.72f, 1.0f, 1.0f),
            "NETSCOPE");

        ImGui::SameLine(0.0f, 12.0f);
        ImGui::TextDisabled("NETWORK INTELLIGENCE");

        ImGui::EndChild();
        ImGui::PopStyleColor();
    }

    void NetScopeUI::DrawMainInterface()
    {
        const ImGuiViewport* viewport = ImGui::GetMainViewport();

        ImGui::SetNextWindowPos(viewport->WorkPos);
        ImGui::SetNextWindowSize(viewport->WorkSize);

        constexpr ImGuiWindowFlags flags =
            ImGuiWindowFlags_NoTitleBar |
            ImGuiWindowFlags_NoResize |
            ImGuiWindowFlags_NoMove |
            ImGuiWindowFlags_NoCollapse |
            ImGuiWindowFlags_NoBringToFrontOnFocus |
            ImGuiWindowFlags_NoNavFocus;

        ImGui::Begin("NetScope Workspace", nullptr, flags);

        DrawApplicationHeader();

        ImGui::Separator();
        ImGui::Spacing();

        ImGui::Text("Overview");
        ImGui::TextDisabled(
            "Network monitoring and diagnostics workspace");

        ImGui::Spacing();
        ImGui::Separator();

        if (ImGui::BeginTabBar("MainNavigation"))
        {
            if (ImGui::BeginTabItem("Overview"))
            {
                ImGui::Spacing();
                ImGui::Text("Network overview");
                ImGui::TextDisabled(
                    "Network data collection has not been configured yet.");
                ImGui::EndTabItem();
            }

            if (ImGui::BeginTabItem("Wi-Fi Analyzer"))
            {
                ImGui::Spacing();
                ImGui::Text("Wi-Fi analysis");
                ImGui::TextDisabled(
                    "Wireless adapter integration is not initialized.");
                ImGui::EndTabItem();
            }

            if (ImGui::BeginTabItem("Performance"))
            {
                ImGui::Spacing();
                ImGui::Text("Connection performance");
                ImGui::TextDisabled(
                    "Throughput and latency measurements are not initialized.");
                ImGui::EndTabItem();
            }

            if (ImGui::BeginTabItem("Monitoring"))
            {
                ImGui::Spacing();
                ImGui::Text("Continuous monitoring");
                ImGui::TextDisabled(
                    "Monitoring services are not initialized.");
                ImGui::EndTabItem();
            }

            if (ImGui::BeginTabItem("Analytics"))
            {
                ImGui::Spacing();
                ImGui::Text("Network analytics");
                ImGui::TextDisabled(
                    "Historical measurements are not available yet.");
                ImGui::EndTabItem();
            }

            if (ImGui::BeginTabItem("Reports"))
            {
                ImGui::Spacing();
                ImGui::Text("Reports");
                ImGui::TextDisabled(
                    "Reporting functionality is not initialized.");
                ImGui::EndTabItem();
            }

            ImGui::EndTabBar();
        }

        ImGui::End();
    }

    bool NetScopeUI::HandleWin32Message(
        const HWND window,
        const UINT message,
        const WPARAM w_param,
        const LPARAM l_param)
    {
        return ImGui_ImplWin32_WndProcHandler(
            window,
            message,
            w_param,
            l_param) != 0;
    }

    void NetScopeUI::Shutdown() noexcept
    {
        if (!ImGui::GetCurrentContext())
        {
            initialized_ = false;
            return;
        }

        if (initialized_)
        {
            ImGui_ImplDX11_Shutdown();
            ImGui_ImplWin32_Shutdown();
        }

        ImPlot::DestroyContext();
        ImGui::DestroyContext();

        initialized_ = false;
    }
}
