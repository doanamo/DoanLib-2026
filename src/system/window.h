#include "dn/system.h"
#include "dn/memory.h"

// ──── WINDOW STRUCT ─────────────────────────────────────────────────────── //

#if DN_PLATFORM_LINUX
  typedef void* DnSysWindow_Handle;
#elif DN_PLATFORM_WINDOWS
  typedef HWND DnSysWindow_Handle;
#endif

typedef struct DnSysWindow {
  DnSysWindow_Handle handle;

  i32 width;
  i32 height;

  bool resizing;
  bool closing;

  DnSysWindowResizeCallback resizeCallback;
  void* resizeUserdata;

  DnSysWindowCloseCallback closeCallback;
  void* closeUserdata;
} DnSysWindow;

// ──── WINDOW INTERNAL ───────────────────────────────────────────────────── //

bool DnSysWindowInternal_Create(DnSysWindow* window);
void DnSysWindowInternal_Destroy(DnSysWindow* window);
void DnSysWindowInternal_Update(DnSysWindow* window);
void DnSysWindowInternal_Present(DnSysWindow* window, const u32* pixels, i32 width, i32 height);

void DnSysWindowInternal_OnSizeChange(DnSysWindow* window);

void DnSysWindowInternal_SetTitle(DnSysWindow* window, DnStrView title);
void DnSysWindowInternal_SetSize(DnSysWindow* window, i32 width, i32 height);
void DnSysWindowInternal_SetVisibility(DnSysWindow* window, bool visible);

i32 DnSysWindowInternal_GetWidth(DnSysWindow* window);
i32 DnSysWindowInternal_GetHeight(DnSysWindow* window);
