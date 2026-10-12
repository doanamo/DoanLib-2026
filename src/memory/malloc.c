#include "dn/memory.h"
#include "dn/math.h"
#include <stdlib.h>
#include <malloc.h>
#include <string.h>

// ==== MALLOC ALLOCATOR ==================================================== //

static void* DnMemMalloc_Alloc(const DnMemAllocator* allocator, u64 size, u64 alignment) {
  DN_ASSERT(allocator);
  DN_UNUSED(allocator);
  DN_ASSERT(alignment > 0);

#if DN_PLATFORM_LINUX
  void* allocation;
  if (posix_memalign(&allocation, DnAlignUp(alignment, sizeof(void*)), size) != 0) {
    allocation = nullptr;
  }
#elif DN_PLATFORM_WINDOWS
  void* allocation = _aligned_malloc(size, alignment);
#else
  #error "Unsupported platform"
#endif

  if (size > 0) {
    DN_ASSERT_ALWAYS(allocation);
  }

  return allocation;
}

static void DnMemMalloc_Free(const DnMemAllocator* allocator, void* allocation) {
  DN_ASSERT(allocator);
  DN_UNUSED(allocator);

#if DN_PLATFORM_LINUX
  free(allocation);
#elif DN_PLATFORM_WINDOWS
  _aligned_free(allocation);
#else
  #error "Unsupported platform"
#endif
}

static void* DnMemMalloc_Realloc(const DnMemAllocator* allocator, void* allocation, u64 size, u64 alignment) {
  DN_ASSERT(allocator);
  DN_UNUSED(allocator);

  if (size == 0) {
    DnMemMalloc_Free(allocator, allocation);
    return nullptr;
  }

  DN_ASSERT(alignment > 0);

#if DN_PLATFORM_LINUX
  void* reallocation = nullptr;
  if (allocation == nullptr) {
    reallocation = DnMemMalloc_Alloc(allocator, size, alignment);
  }
  else if (alignment <= DnMem_DefaultAlignment) {
    reallocation = realloc(allocation, size);
    DN_ASSERT_ALWAYS(reallocation);
  }
  else {
    reallocation = DnMemMalloc_Alloc(allocator, size, alignment);
    memcpy(reallocation, allocation, DnMin(malloc_usable_size(allocation), size));
    free(allocation);
  }
#elif DN_PLATFORM_WINDOWS
  void* reallocation = _aligned_realloc(allocation, size, alignment);
#else
  #error "Unsupported platform"
#endif

  return reallocation;
}

static DnMemAllocator g_dnMemMallocAllocator = {
  .alloc = &DnMemMalloc_Alloc,
  .realloc = &DnMemMalloc_Realloc,
  .free = &DnMemMalloc_Free,
  .context = nullptr,
};

const DnMemAllocator* DnMem_MallocAllocator() {
  return &g_dnMemMallocAllocator;
}
