#include "window.h"

// ==== WINDOW X11 INTERNAL ================================================= //

bool DnSysWindowInternal_Create(DnSysWindow* window) {
  DN_ASSERT(window);

  bool success = false;
  // TODO
  success = true;

error:
  return success;
}

void DnSysWindowInternal_Destroy(DnSysWindow* window) {
  DN_ASSERT(window);

  // TODO
}

void DnSysWindowInternal_Update(DnSysWindow* window) {
  DN_ASSERT(window->handle);

  // TODO
}

void DnSysWindowInternal_Present(DnSysWindow* window, const u32* pixels, i32 width, i32 height) {
  DN_ASSERT(window->handle);
  DN_ASSERT(pixels);
  DN_ASSERT(width > 0);
  DN_ASSERT(height > 0);

  // TODO
}

// ==== WINDOW X11 SETTERS ================================================== //

void DnSysWindowInternal_SetTitle(DnSysWindow* window, DnStrView title) {
  DN_ASSERT(window->handle);

  DnMemTempScope memTempScope = DnMemTemp_PushScope();
  // TODO
  DnMemTemp_PopScope(&memTempScope);
}

void DnSysWindowInternal_SetSize(DnSysWindow* window, i32 width, i32 height) {
  DN_ASSERT(window->handle);
  DN_ASSERT(width > 0);
  DN_ASSERT(height > 0);

  // TODO
}

void DnSysWindowInternal_SetVisibility(DnSysWindow* window, bool visible) {
  DN_ASSERT(window->handle);

  // TODO
}

// ==== WINDOW X11 GETTERS ================================================== //

i32 DnSysWindowInternal_GetWidth(DnSysWindow* window) {
  // TODO
  return 0;
}

i32 DnSysWindowInternal_GetHeight(DnSysWindow* window) {
  // TODO
  return 0;
}
