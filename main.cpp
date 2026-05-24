#include <tchar.h>
#include <d3d11.h>
#include <dwmapi.h>
#include <Windows.h>

#include "imgui/imgui.h"
#include "imgui/imfont.h"
#include "imgui/imgui_impl_dx11.h"
#include "imgui/imgui_impl_win32.h"

#include "xyeta.hpp"
#include "sdk/Game.hpp"

ID3D11Device* deviceD3D = nullptr;
ID3D11DeviceContext* deviceContext = nullptr;
IDXGISwapChain* swapChain = nullptr;
ID3D11RenderTargetView* renderView = nullptr;

extern LRESULT ImGui_ImplWin32_WndProcHandler(HWND, UINT, WPARAM, LPARAM);

void CreateRender()
{
  ID3D11Texture2D* backBuffer;
  swapChain->GetBuffer(0, IID_PPV_ARGS(&backBuffer));
  if (backBuffer != nullptr) {
    deviceD3D->CreateRenderTargetView(backBuffer, nullptr, &renderView);
    backBuffer->Release();
  }
}

bool CreateDevice(HWND hwnd)
{
  DXGI_SWAP_CHAIN_DESC sd;
  ZeroMemory(&sd, sizeof(sd));

  sd.BufferCount = 2;
  sd.BufferDesc.Width = 0;
  sd.BufferDesc.Height = 0;
  sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
  sd.BufferDesc.RefreshRate.Numerator = 60;
  sd.BufferDesc.RefreshRate.Denominator = 1;
  sd.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
  sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
  sd.OutputWindow = hwnd;
  sd.SampleDesc.Count = 1;
  sd.SampleDesc.Quality = 0;
  sd.Windowed = TRUE;
  sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

  D3D_FEATURE_LEVEL level;
  const D3D_FEATURE_LEVEL levels[2] = {
    D3D_FEATURE_LEVEL_11_0,
    D3D_FEATURE_LEVEL_10_0,
  };

  HRESULT ret = D3D11CreateDeviceAndSwapChain(
    nullptr,
    D3D_DRIVER_TYPE_HARDWARE,
    nullptr,
    0,
    levels,
    2,
    D3D11_SDK_VERSION,
    &sd,
    &swapChain,
    &deviceD3D,
    &level,
    &deviceContext
  );

  if (ret == DXGI_ERROR_UNSUPPORTED) {
    ret = D3D11CreateDeviceAndSwapChain(
    nullptr,
    D3D_DRIVER_TYPE_WARP,
    nullptr,
    0,
    levels,
    2,
    D3D11_SDK_VERSION,
    &sd,
    &swapChain,
    &deviceD3D,
    &level,
    &deviceContext
    );
  }

  if (ret != S_OK) return false;
  CreateRender();
  return true;
}

void CleanupRender()
{
  if (renderView) {
    renderView->Release();
    renderView = nullptr;
  }
}

void CleanupDevice()
{
  CleanupRender();

  if (swapChain) {
    swapChain->Release();
    swapChain = nullptr;
  }

  if (deviceContext) {
    deviceContext->Release();
    deviceContext = nullptr;
  }

  if (deviceD3D) {
    deviceD3D->Release();
    deviceD3D = nullptr;
  }
}

LRESULT WINAPI WndProc(HWND hwnd, UINT msg, WPARAM w, LPARAM l)
{
  if (ImGui_ImplWin32_WndProcHandler(hwnd, msg, w, l)) return true;

  switch (msg) {
    case WM_SIZE:
      if (deviceD3D != nullptr && w != SIZE_MINIMIZED) {
        CleanupRender();
        swapChain->ResizeBuffers(0, (UINT)LOWORD(l), (UINT)HIWORD(l), DXGI_FORMAT_UNKNOWN, 0);
        CreateRender();
      }
      return 0;

    case WM_SYSCOMMAND:
      if ((w & 0xfff0) == SC_KEYMENU) return 0;
      break;

    case WM_DESTROY:
      PostQuitMessage(0);
      return 0;

    default:
      break;
  }

  return DefWindowProcA(hwnd, msg, w, l);
}

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
  ImGui_ImplWin32_EnableDpiAwareness();
  const std::string windowName = Protection::WindowName();

  WNDCLASSEXA wc;
  wc.cbClsExtra = NULL;
  wc.cbSize = sizeof(WNDCLASSEX);
  wc.cbWndExtra = NULL;
  wc.hbrBackground = (HBRUSH)CreateSolidBrush(RGB(0, 0, 0));
  wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
  wc.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
  wc.hIconSm = LoadIcon(nullptr, IDI_APPLICATION);
  wc.hInstance = GetModuleHandle(nullptr);
  wc.lpfnWndProc = WndProc;
  wc.lpszClassName = windowName.c_str();
  wc.lpszMenuName = nullptr;
  wc.style = CS_VREDRAW | CS_HREDRAW;

  RegisterClassExA(&wc);
  const HWND hwnd = CreateWindowExA(
    WS_EX_TOPMOST | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE,
    windowName.c_str(),
    windowName.c_str(),
    WS_POPUP,
    0,
    0,
    GetSystemMetrics(SM_CXSCREEN),
    GetSystemMetrics(SM_CYSCREEN),
    nullptr,
    nullptr,
    wc.hInstance,
    nullptr
  );

  SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA);
  const MARGINS margin = {-1, 0, 0, 0};
  DwmExtendFrameIntoClientArea(hwnd, &margin);

  if (!CreateDevice(hwnd)) {
    CleanupDevice();
    UnregisterClassA(wc.lpszClassName, wc.hInstance);
    return 0;
  }

  ShowWindow(hwnd, SW_SHOWDEFAULT);
  UpdateWindow(hwnd);

  IMGUI_CHECKVERSION();
  ImGui::CreateContext();
  ImGui::StyleColorsDark();

  ImGuiIO& io = ImGui::GetIO();
  io.IniFilename = nullptr;

  ImFontConfig fontConfig;
  fontConfig.FontDataOwnedByAtlas = false;
  io.FontDefault = io.Fonts->AddFontFromMemoryTTF(IMGUI_FONT, sizeof(IMGUI_FONT), 16.0f, &fontConfig);

  ImGui::GetStyle().WindowBorderSize = 0.0f;

  Protection::AntiDebug();
  ImGui_ImplWin32_Init(hwnd);
  ImGui_ImplDX11_Init(deviceD3D, deviceContext);

  const ImVec4 clearColor = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
  const float clearColorAlpha[4] = {
    clearColor.x * clearColor.w,
    clearColor.y * clearColor.w,
    clearColor.z * clearColor.w,
    clearColor.w
  };
  
  bool done = false;
  while (!done)
  {
    MSG msg;
    while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
      TranslateMessage(&msg);
      DispatchMessage(&msg);
      if (msg.message == WM_QUIT) done = true;
    }

    if (done) break;
    if (GetAsyncKeyState(VK_INSERT) & 1) {
      xyeta->showMenu ^= 1;
    }

    ImGui_ImplDX11_NewFrame();
    ImGui_ImplWin32_NewFrame();

    ImGui::NewFrame();
    xyeta->HackMain();
    ImGui::EndFrame();

    if (xyeta->showMenu) {
      SetWindowLong(hwnd, GWL_EXSTYLE, WS_EX_TOPMOST | WS_EX_LAYERED | WS_EX_TOOLWINDOW);
    } else {
      SetWindowLong(hwnd, GWL_EXSTYLE, WS_EX_TOPMOST | WS_EX_TRANSPARENT | WS_EX_LAYERED | WS_EX_TOOLWINDOW);
    }
    
    ImGui::Render();
    deviceContext->OMSetRenderTargets(1, &renderView, nullptr);
    deviceContext->ClearRenderTargetView(renderView, clearColorAlpha);
    ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
    swapChain->Present(1, 0);
  }

  ImGui_ImplDX11_Shutdown();
  ImGui_ImplWin32_Shutdown();
  ImGui::DestroyContext();

  CleanupDevice();
  DestroyWindow(hwnd);
  UnregisterClassA(wc.lpszClassName, wc.hInstance);
  return 0;
}