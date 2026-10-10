#include "window.h"

// ──── WINDOW METHODS ────────────────────────────────────────────────────── //

DnSysWindow* DnSysWindow_Create() {
  DN_LOG_INFO("Creating system window");
  bool success = false;

  DnSysWindow* window = DnMem_AllocType(DnMem_DefaultAllocator(), DnSysWindow);
  *window = (DnSysWindow) {
    .width = 1024,
    .height = 576,
    .resizing = false,
    .closing = false,
  };

  if (!DnSysWindowInternal_Create(window)) {
    goto error;
  }

  window->width = DnSysWindowInternal_GetWidth(window);
  window->height = DnSysWindowInternal_GetHeight(window);

  success = true;

error:
  if (!success) {
    DnSysWindow_Destroy(window);
    window = nullptr;
  }

  return window;
}

void DnSysWindow_Destroy(DnSysWindow* window) {
  DN_ASSERT(window);

  DnSysWindowInternal_Destroy(window);
  DnMem_Free(DnMem_DefaultAllocator(), window);
}

void DnSysWindow_Update(DnSysWindow* window) {
  DN_ASSERT(window);

  DnSysWindowInternal_Update(window);
}

void DnSysWindow_Present(DnSysWindow* window, const u32* pixels, i32 width, i32 height) {
  DN_ASSERT(window);
  DN_ASSERT(pixels);
  DN_ASSERT(width > 0);
  DN_ASSERT(height > 0);

  DnSysWindowInternal_Present(window, pixels, width, height);
}

// ──── WINDOW SETTERS ────────────────────────────────────────────────────── //

void DnSysWindow_SetTitle(DnSysWindow* window, DnStrView title) {
  DN_ASSERT(window);
  DnSysWindowInternal_SetTitle(window, title);
}

void DnSysWindow_SetSize(DnSysWindow* window, i32 width, i32 height) {
  DN_ASSERT(window);

  if (width != window->width || height != window->height) {
    DnSysWindowInternal_SetSize(window, width, height);
  }
}

void DnSysWindow_SetVisibility(DnSysWindow* window, bool visible) {
  DN_ASSERT(window);
  DnSysWindowInternal_SetVisibility(window, visible);
}

void DnSysWindow_SetResizeCallback(DnSysWindow* window, DnSysWindowResizeCallback callback, void* userdata) {
  DN_ASSERT(window->handle);
  window->resizeCallback = callback;
  window->resizeUserdata = userdata;
}

void DnSysWindow_SetCloseCallback(DnSysWindow* window, DnSysWindowCloseCallback callback, void* userdata) {
  DN_ASSERT(window->handle);
  window->closeCallback = callback;
  window->closeUserdata = userdata;
}

// ──── WINDOW GETTERS ────────────────────────────────────────────────────── //

bool DnSysWindow_IsClosing(DnSysWindow* window) {
  return window->closing;
}

i32 DnSysWindow_GetWidth(DnSysWindow* window) {
  return window->width;
}

i32 DnSysWindow_GetHeight(DnSysWindow* window) {
  return window->height;
}

// ──── WINDOW INTERNAL ───────────────────────────────────────────────────── //

void DnSysWindowInternal_OnSizeChange(DnSysWindow* window) {
  DN_ASSERT(window);

  i32 width = DnSysWindowInternal_GetWidth(window);
  i32 height = DnSysWindowInternal_GetHeight(window);

  if (width == 0 || height == 0)
    return;

  if (width == window->width && height == window->height)
    return;

  DN_LOG_INFO("Window resized from %ix%i to %ix%i", window->width, window->height, width, height);
  window->width = width;
  window->height = height;

  if (window->resizeCallback) {
    window->resizeCallback(width, height, window->resizeUserdata);
  }
}
