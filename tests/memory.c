#include <dn/memory.h>
#include <dn/main.h>
#include <dn/math.h>

typedef struct DnTest_MemoryStruct {
  alignas(32)
  u64 value;
  u64 padding[4];
} DnTest_MemoryStruct;

static_assert(sizeof(DnTest_MemoryStruct) == 64);
static_assert(alignof(DnTest_MemoryStruct) == 32);

void DnTest_MemoryMacros() {
  DN_ASSERT(DnMem_FromKB(1) == 1024);
  DN_ASSERT(DnMem_FromMB(1) == 1024 * 1024);
  DN_ASSERT(DnMem_FromGB(1) == 1024 * 1024 * 1024);

  DN_ASSERT(DnNearEqual(DnMem_ToKB(1024), 1.0, 1e-9));
  DN_ASSERT(DnNearEqual(DnMem_ToMB(1024 * 1024), 1.0, 1e-9));
  DN_ASSERT(DnNearEqual(DnMem_ToGB(1024 * 1024 * 1024), 1.0, 1e-9));

  DN_ASSERT(DnIsAligned(256, 64));
  DN_ASSERT(!DnIsAligned(255, 64));
  DN_ASSERT(DnAlignUp(255, 64) == 256);
}

void DnTest_MemoryVirtual() {
  u64 size = DnMemVirtual_GetPageGranularity() * 2;
  void* reserved = DnMemVirtual_Reserve(size);
  DN_ASSERT(reserved != nullptr);

  void* committed = DnMemVirtual_Commit(reserved, size);
  DN_ASSERT(committed == reserved);
  memset(committed, 0xAB, size);

  DnMemVirtual_Decommit(committed, size);
  DnMemVirtual_Release(reserved, size);
}

static u8 DnTest_MemoryPattern(u64 index) {
  // Prime period avoids pattern repeating on page boundaries.
  // This is useful for testing integrity of memory data before/after.
  return (u8)(index % 251);
}

void DnTest_MemoryAllocate(const DnMemAllocator* allocator, u64 size) {
  void* allocation = DnMem_Alloc(allocator, size, 16);
  DN_ASSERT(allocation != nullptr);
  DN_ASSERT(DnIsAligned(allocation, 16));

  DnMem_Free(allocator, allocation);
}

void DnTest_MemoryReallocate(const DnMemAllocator* allocator, u64 size) {
  void* allocation = nullptr;
  allocation = DnMem_Realloc(allocator, allocation, size, 32);
  DN_ASSERT(allocation != nullptr);
  DN_ASSERT(DnIsAligned(allocation, 32));

  for (u64 i = 0; i < size; ++i) {
    ((u8*)allocation)[i] = DnTest_MemoryPattern(i);
  }

  allocation = DnMem_Realloc(allocator, allocation, size * 2, 32);
  DN_ASSERT(allocation != nullptr);

  for (u64 i = 0; i < size; ++i) {
    DN_ASSERT(((u8*)allocation)[i] == DnTest_MemoryPattern(i));
  }

  allocation = DnMem_Realloc(allocator, allocation, size / 2, 32);
  DN_ASSERT(allocation != nullptr);

  for (u64 i = 0; i < size / 2; ++i) {
    DN_ASSERT(((u8*)allocation)[i] == DnTest_MemoryPattern(i));
  }

  allocation = DnMem_Realloc(allocator, allocation, 0, 0);
  DN_ASSERT(allocation == nullptr);
}

void DnTest_MemoryAllocateType(const DnMemAllocator* allocator) {
  DnTest_MemoryStruct* allocation = DnMem_AllocType(allocator, DnTest_MemoryStruct);
  DN_ASSERT(allocation != nullptr);
  DN_ASSERT(DnIsAligned(allocation, alignof(DnTest_MemoryStruct)));

  DnMem_Free(allocator, allocation);
}

void DnTest_MemoryAllocateTypes(const DnMemAllocator* allocator, u64 count) {
  DnTest_MemoryStruct* allocation = DnMem_AllocTypes(allocator, DnTest_MemoryStruct, count);
  DN_ASSERT(allocation != nullptr);
  DN_ASSERT(DnIsAligned(allocation, alignof(DnTest_MemoryStruct)));

  DnMem_Free(allocator, allocation);
}

void DnTest_MemoryReallocateTypes(const DnMemAllocator* allocator, u64 count) {
  DnTest_MemoryStruct* allocation = nullptr;
  allocation = DnMem_ReallocTypes(allocator, allocation, DnTest_MemoryStruct, count);
  DN_ASSERT(allocation != nullptr);
  DN_ASSERT(DnIsAligned(allocation, alignof(DnTest_MemoryStruct)));

  for (u64 i = 0; i < count; ++i) {
    allocation[i].value = i;
  }

  allocation = DnMem_ReallocTypes(allocator, allocation, DnTest_MemoryStruct, count * 2);
  DN_ASSERT(allocation != nullptr);

  for (u64 i = 0; i < count; ++i) {
    DN_ASSERT(allocation[i].value == i);
  }

  allocation = DnMem_ReallocTypes(allocator, allocation, DnTest_MemoryStruct, count / 2);
  DN_ASSERT(allocation != nullptr);

  for (u64 i = 0; i < count / 2; ++i) {
    DN_ASSERT(allocation[i].value == i);
  }

  allocation = DnMem_ReallocTypes(allocator, allocation, DnTest_MemoryStruct, 0);
  DN_ASSERT(allocation == nullptr);
}

void DnTest_MemoryAllocationSuite(const DnMemAllocator* allocator) {
  DnTest_MemoryAllocateType(allocator);

  // Exercise both small sizes and sizes spanning many pages, so allocators
  // with page granularity (e.g. large allocator) actually move on realloc.
  const u64 sizes[] = { 256, DnMem_LargeSizeThreshold };
  for (u64 i = 0; i < DN_ARRAY_LENGTH(sizes); ++i) {
    u64 size = sizes[i];
    u64 count = size / sizeof(DnTest_MemoryStruct);

    DnTest_MemoryAllocate(allocator, size);
    DnTest_MemoryReallocate(allocator, size);
    DnTest_MemoryAllocateTypes(allocator, count);
    DnTest_MemoryReallocateTypes(allocator, count);
  }
}

void DnTest_MemoryDefault() {
  const DnMemAllocator* allocator = DnMem_DefaultAllocator();
  DN_ASSERT(allocator != nullptr);

  for (u64 i = 0; i < 128; ++i) {
    DnTest_MemoryAllocationSuite(allocator);
  }
}

void DnTest_MemoryMalloc() {
  const DnMemAllocator* allocator = DnMem_MallocAllocator();
  DN_ASSERT(allocator != nullptr);

  for (u64 i = 0; i < 128; ++i) {
    DnTest_MemoryAllocationSuite(allocator);
  }
}

void DnTest_MemoryLarge() {
  const DnMemAllocator* allocator = DnMem_LargeAllocator();
  DN_ASSERT(allocator != nullptr);

  for (u64 i = 0; i < 32; ++i) {
    DnTest_MemoryAllocationSuite(allocator);
  }
}

void DnTest_MemoryTemp() {
  const DnMemAllocator* allocator = DnMem_TempAllocator();
  DN_ASSERT(allocator != nullptr);

  for (u64 i = 0; i < 16; ++i) {
    DnMemTempScope scope = DnMemTemp_PushScope();
    for (u64 j = 0; j < 32; ++j) {
      DnTest_MemoryAllocationSuite(allocator);
    }
    DnMemTemp_PopScope(&scope);
  }
}

void DnTest_MemoryArena() {
  DnMemArena* arena = DnMemArena_Create(DnMemVirtual_GetPageGranularity());
  DN_ASSERT(arena != nullptr);

  const DnMemAllocator* allocator = DnMemArena_GetAllocator(arena);
  DN_ASSERT(allocator != nullptr);

  for (u64 j = 0; j < 128; ++j) {
    DnTest_MemoryAllocationSuite(allocator);
  }

  DnMemArena_Destroy(arena);
}

void DnTest_Memory() {
  if (!DnCmdLine_HasArgument(DnCmdLine_GetMain(), DN_STR_VIEW("-memory"))) {
    return;
  }

  DnTest_MemoryMacros();
  DnTest_MemoryVirtual();
  DnTest_MemoryDefault();
  DnTest_MemoryMalloc();
  DnTest_MemoryLarge();
  DnTest_MemoryTemp();
  DnTest_MemoryArena();
}
