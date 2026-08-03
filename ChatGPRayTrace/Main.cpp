#include "Camera.h"
#include "FrameBuffer.h"
#include "RayTracer.h"

#include <chrono>
#include <format>
#include <memory>
#include <windows.h>

namespace {
constexpr int kRenderWidth = 960;
constexpr int kRenderHeight = 540;
constexpr double kMoveStep = 0.32;

struct AppState {
    Camera camera;
    FrameBuffer frameBuffer{kRenderWidth, kRenderHeight};
    RayTracer rayTracer;
    int lastRenderMs = 0;
};

std::unique_ptr<AppState> g_app;

void RenderScene(HWND hwnd) {
    const auto start = std::chrono::steady_clock::now();
    g_app->rayTracer.Render(g_app->camera, g_app->frameBuffer);
    const auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - start);
    g_app->lastRenderMs = static_cast<int>(elapsed.count());

    const Vec3& pos = g_app->camera.Position();
    const std::wstring title = std::format(L"ChatGPRayTrace - {} ms, {} threads - camera ({:.1f}, {:.1f}, {:.1f})",
                                           g_app->lastRenderMs, g_app->rayTracer.LastThreadCount(), pos.x, pos.y, pos.z);
    SetWindowTextW(hwnd, title.c_str());
    InvalidateRect(hwnd, nullptr, FALSE);
}

void MoveCamera(HWND hwnd, WPARAM key) {
    switch (key) {
    case 'W': g_app->camera.MoveForward(kMoveStep); break;
    case 'S': g_app->camera.MoveForward(-kMoveStep); break;
    case 'A': g_app->camera.MoveRight(-kMoveStep); break;
    case 'D': g_app->camera.MoveRight(kMoveStep); break;
    default: return;
    }
    RenderScene(hwnd);
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_CREATE:
        g_app = std::make_unique<AppState>();
        RenderScene(hwnd);
        return 0;
    case WM_KEYDOWN:
        MoveCamera(hwnd, wParam);
        return 0;
    case WM_PAINT: {
        PAINTSTRUCT paint{};
        HDC dc = BeginPaint(hwnd, &paint);
        RECT client{};
        GetClientRect(hwnd, &client);
        g_app->frameBuffer.Present(dc, client);

        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, RGB(235, 245, 255));
        RECT helpRect = client;
        helpRect.left += 18;
        helpRect.bottom -= 18;
        helpRect.top = helpRect.bottom - 28;
        DrawTextW(dc, L"WASD: kamera mozgatasa  |  A kep CPU-n, tobb szalon renderelodik", -1, &helpRect, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

        EndPaint(hwnd, &paint);
        return 0;
    }
    case WM_DESTROY:
        g_app.reset();
        PostQuitMessage(0);
        return 0;
    default:
        return DefWindowProcW(hwnd, message, wParam, lParam);
    }
}
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int showCommand) {
    const wchar_t className[] = L"ChatGPRayTraceWindow";
    WNDCLASSW windowClass{};
    windowClass.lpfnWndProc = WindowProc;
    windowClass.hInstance = instance;
    windowClass.lpszClassName = className;
    windowClass.hCursor = LoadCursor(nullptr, IDC_ARROW);

    RegisterClassW(&windowClass);

    HWND hwnd = CreateWindowExW(0, className, L"ChatGPRayTrace", WS_OVERLAPPEDWINDOW,
                                CW_USEDEFAULT, CW_USEDEFAULT, 1120, 720,
                                nullptr, nullptr, instance, nullptr);
    if (!hwnd) return 0;

    ShowWindow(hwnd, showCommand);

    MSG message{};
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    return 0;
}
