cmake_minimum_required(VERSION 3.25)

cmake_policy(SET CMP0091 NEW)

project(
    NetScope
    VERSION 0.1.0
    DESCRIPTION "Network intelligence and diagnostics application"
    LANGUAGES CXX
)

if(NOT WIN32)
    message(FATAL_ERROR "NetScope currently targets Windows.")
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_MSVC_RUNTIME_LIBRARY
    "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL"
)

set(IMGUI_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/imgui")
set(IMPLOT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/implot")

add_library(imgui STATIC
    "${IMGUI_DIR}/imgui.cpp"
    "${IMGUI_DIR}/imgui_draw.cpp"
    "${IMGUI_DIR}/imgui_tables.cpp"
    "${IMGUI_DIR}/imgui_widgets.cpp"
    "${IMGUI_DIR}/backends/imgui_impl_win32.cpp"
    "${IMGUI_DIR}/backends/imgui_impl_dx11.cpp"
)

target_include_directories(imgui PUBLIC "${IMGUI_DIR}")

target_compile_definitions(imgui PUBLIC
    UNICODE
    _UNICODE
    WIN32_LEAN_AND_MEAN
    NOMINMAX
)

add_library(implot STATIC
    "${IMPLOT_DIR}/implot.cpp"
    "${IMPLOT_DIR}/implot_items.cpp"
)

target_include_directories(implot PUBLIC "${IMPLOT_DIR}")
target_link_libraries(implot PUBLIC imgui)

add_executable(NetScope WIN32
    src/main.cpp
    src/app/Application.cpp
    src/app/Application.hpp
    src/platform/windows/Win32Window.cpp
    src/platform/windows/Win32Window.hpp
    src/platform/windows/D3D11Renderer.cpp
    src/platform/windows/D3D11Renderer.hpp
    src/ui/NetScopeUI.cpp
    src/ui/NetScopeUI.hpp
)

target_include_directories(NetScope PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")

target_compile_definitions(NetScope PRIVATE
    UNICODE
    _UNICODE
    WIN32_LEAN_AND_MEAN
    NOMINMAX
)

if(MSVC)
    foreach(target NetScope imgui implot)
        target_compile_options(${target} PRIVATE
            /W4
            /permissive-
            /Zc:__cplusplus
            /utf-8
            /EHsc
        )
    endforeach()
endif()

target_link_libraries(NetScope PRIVATE
    imgui
    implot
    d3d11
    dxgi
    d3dcompiler
    user32
    gdi32
    imm32
    dwmapi
)

