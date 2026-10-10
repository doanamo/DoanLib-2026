#include "window.h"

// ──── WINDOW WIN32 PROCEDURE ────────────────────────────────────────────── //

static LRESULT CALLBACK DnSysWindowInternal_Procedure(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
  DnSysWindow* window = (DnSysWindow*)GetWindowLongPtr(hWnd, GWLP_USERDATA);

  switch (uMsg) {
  case WM_CREATE: {
      LPCREATESTRUCT createStruct = (LPCREATESTRUCT)lParam;
      window = (DnSysWindow*)createStruct->lpCreateParams;
      SetWindowLongPtr(hWnd, GWLP_USERDATA, (LONG_PTR)window);
    }
    break;

  case WM_CLOSE:
    if (window->closeCallback) {
      window->closing = true;
      window->closeCallback(&window->closing, window->closeUserdata);
      return 0;
    }
    break;

  case WM_SIZE:
    if (!window->resizing) {
      DnSysWindowInternal_OnSizeChange(window);
    }
    break;

  case WM_ENTERSIZEMOVE:
    window->resizing = true;
    break;

  case WM_EXITSIZEMOVE:
    window->resizing = false;
    DnSysWindowInternal_OnSizeChange(window);
    break;
  }

  return DefWindowProc(hWnd, uMsg, wParam, lParam);
}

// ──── WINDOW WIN32 INTERNAL ─────────────────────────────────────────────── //

bool DnSysWindowInternal_Create(DnSysWindow* window) {
  DN_ASSERT(window);

  bool success = false;

  HINSTANCE instance = GetModuleHandle(nullptr);
  if (!instance) {
    DN_LOG_ERROR("Failed to retrieve Win32 instance");
    DnSysWin32_LogLastError();
    goto error;
  }

  WNDCLASSEX windowClass = {
    .cbSize = sizeof(WNDCLASSEX),
    .hInstance = instance,
    .lpfnWndProc = DnSysWindowInternal_Procedure,
    .lpszClassName = "DefaultWindowClass",
    .style = CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS,
    .hCursor = LoadCursor(nullptr, IDC_ARROW),
    .hIcon = LoadIcon(nullptr, IDI_APPLICATION),
    .hIconSm = LoadIcon(nullptr, IDI_APPLICATION),
  };

  if (RegisterClassEx(&windowClass) == 0) {
    if (GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
      DN_LOG_ERROR("Failed to register Win32 window class");
      DnSysWin32_LogLastError();
      goto error;
    }
  }

  DWORD windowStyle = WS_OVERLAPPEDWINDOW;
  DWORD windowStyleEx = WS_EX_OVERLAPPEDWINDOW;

  RECT clientSize = { 0, 0, (LONG)window->width, (LONG)window->height };
  AdjustWindowRectEx(&clientSize, windowStyle, false, windowStyleEx);

  DN_ASSERT(!window->handle);
  window->handle = CreateWindowEx(windowStyleEx, windowClass.lpszClassName,
    "DoanLib Window", windowStyle, CW_USEDEFAULT, CW_USEDEFAULT,
    clientSize.right - clientSize.left, clientSize.bottom - clientSize.top,
    nullptr, nullptr, instance, window);

  if (!window->handle) {
    DN_LOG_ERROR("Failed to create Win32 window");
    DnSysWin32_LogLastError();
    goto error;
  }

  success = true;

error:
  return success;
}

void DnSysWindowInternal_Destroy(DnSysWindow* window) {
  DN_ASSERT(window);

  if (window->handle) {
    DestroyWindow(window->handle);
  }
}

void DnSysWindowInternal_Update(DnSysWindow* window) {
  DN_ASSERT(window->handle);

  MSG message;
  while (PeekMessage(&message, window->handle, 0, 0, PM_REMOVE)) {
    TranslateMessage(&message);
    DispatchMessage(&message);
  }
}

void DnSysWindowInternal_Present(DnSysWindow* window, const u32* pixels, i32 width, i32 height) {
  DN_ASSERT(window->handle);
  DN_ASSERT(pixels);
  DN_ASSERT(width > 0);
  DN_ASSERT(height > 0);

  BITMAPV4HEADER bitmapHeader = {0};
  bitmapHeader.bV4Size = sizeof(BITMAPV4HEADER);
  bitmapHeader.bV4Width = (LONG)width;
  bitmapHeader.bV4Height = -(LONG)height;
  bitmapHeader.bV4Planes = 1;
  bitmapHeader.bV4BitCount = 32;
  bitmapHeader.bV4V4Compression = BI_BITFIELDS;
  bitmapHeader.bV4RedMask = 0x000000FF;
  bitmapHeader.bV4GreenMask = 0x0000FF00;
  bitmapHeader.bV4BlueMask = 0x00FF0000;
  bitmapHeader.bV4AlphaMask = 0xFF000000;

  HDC deviceContext = GetDC(window->handle);
  StretchDIBits(deviceContext, 0, 0, (int)window->width, (int)window->height,
    0, 0, width, height, pixels, (BITMAPINFO*)&bitmapHeader,
    DIB_RGB_COLORS, SRCCOPY);
  ReleaseDC(window->handle, deviceContext);
}

// ──── WINDOW WIN32 SETTERS ──────────────────────────────────────────────── //

void DnSysWindowInternal_SetTitle(DnSysWindow* window, DnStrView title) {
  DN_ASSERT(window->handle);

  DnMemTempScope memTempScope = DnMemTemp_PushScope();
  const char* titleStr = DnStrView_ToCStr(DnMem_TempAllocator(), title);
  SetWindowText(window->handle, titleStr);
  DnMemTemp_PopScope(&memTempScope);
}

void DnSysWindowInternal_SetSize(DnSysWindow* window, i32 width, i32 height) {
  DN_ASSERT(window->handle);
  DN_ASSERT(width > 0);
  DN_ASSERT(height > 0);

  DWORD windowStyle = (DWORD)GetWindowLong(window->handle, GWL_STYLE);
  DWORD windowStyleEx = (DWORD)GetWindowLong(window->handle, GWL_EXSTYLE);

  RECT clientSize = { 0, 0, (LONG)width, (LONG)height };
  AdjustWindowRectEx(&clientSize, windowStyle, false, windowStyleEx);

  SetWindowPos(window->handle, nullptr, 0, 0, clientSize.right - clientSize.left, clientSize.bottom - clientSize.top, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
}

void DnSysWindowInternal_SetVisibility(DnSysWindow* window, bool visible) {
  DN_ASSERT(window->handle);
  ShowWindow(window->handle, visible ? SW_SHOW : SW_HIDE);
}

// ──── WINDOW WIN32 GETTERS ──────────────────────────────────────────────── //

i32 DnSysWindowInternal_GetWidth(DnSysWindow* window) {
  RECT clientSize;
  GetClientRect(window->handle, &clientSize);
  return clientSize.right;
}

i32 DnSysWindowInternal_GetHeight(DnSysWindow* window) {
  RECT clientSize;
  GetClientRect(window->handle, &clientSize);
  return clientSize.bottom;
}

// ──── WINDOW WIN32 SPECIFIC ────────────────────────────────────────────────────── //

HWND DnSysWin32_GetHandle(DnSysWindow* window) {
  DN_ASSERT(window->handle);
  return window->handle;
}
