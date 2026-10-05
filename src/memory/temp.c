#include "dn/memory.h"

// ──── TEMPORARY MEMORY ──────────────────────────────────────────────────── //

static DnMemArena* g_dnMemArenaTemp;

bool DnMemTemp_Init() {
  // #todo: Create a config variable system when global variables can be
  // registered and serialized from/to configuration INI files.
  u64 tempChunkSize = DnMem_FromMB(64);
  DN_LOG_INFO("Temporary memory chunk size: %.2f MB", DnMem_ToMB(tempChunkSize));

  DN_ASSERT(g_dnMemArenaTemp == nullptr);
  g_dnMemArenaTemp = DnMemArena_Create(tempChunkSize);
  if (!g_dnMemArenaTemp) {
    return false;
  }

  return true;
}

void DnMemTemp_Deinit() {
  if (g_dnMemArenaTemp) {
    DnMemArena_Destroy(g_dnMemArenaTemp);
    g_dnMemArenaTemp = nullptr;
  }
}

const DnMemAllocator* DnMem_TempAllocator() {
  return DnMemArena_GetAllocator(g_dnMemArenaTemp);
}

// ──── TEMPORARY MEMORY SCOPE ────────────────────────────────────────────── //

DnMemTempScope DnMemTemp_PushScope() {
  DN_ASSERT(g_dnMemArenaTemp);
  return DnMemArena_PushScope(g_dnMemArenaTemp);
}

void DnMemTemp_PopScope(DnMemTempScope* scope) {
  DN_ASSERT(g_dnMemArenaTemp);
  DnMemArena_PopScope(scope);
}
