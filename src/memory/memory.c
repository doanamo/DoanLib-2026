#include "dn/memory.h"

// ==== MEMORY INITIALIZATION =============================================== //

bool DnMemVirtual_Init();
void DnMemVirtual_Deinit();

bool DnMemLarge_Init();
void DnMemLarge_Deinit();

bool DnMemTemp_Init();
void DnMemTemp_Deinit();

bool DnMem_Init() {
  DN_LOG_INFO("Default memory alignment: %llu bytes", DnMem_DefaultAlignment);

  if (!DnMemVirtual_Init()) {
    return false;
  }

  if (!DnMemLarge_Init()) {
    return false;
  }

  if (!DnMemTemp_Init()) {
    return false;
  }

  return true;
}

void DnMem_Deinit() {
  DnMemTemp_Deinit();
  DnMemLarge_Deinit();
  DnMemVirtual_Deinit();
}

const DnMemAllocator* DnMem_DefaultAllocator() {
  return DnMem_MallocAllocator();
}
