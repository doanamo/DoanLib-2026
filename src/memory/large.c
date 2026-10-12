#include "dn/memory.h"
#include "dn/math.h"

// ==== LARGE TRACKING ====================================================== //

// #todo: This is temporary way of tracking allocations so we know original size
// that we need to pass back to the system when freeing large allocations. We
// should probably change memory allocation interface to require current size
// argument for Realloc/Free (if it makes sense at all). Later, we can keep this
// large tracking for debug purposes only.

constexpr u64 DnMemLarge_TrackedCapacityMax = 64 * 1024;
constexpr u64 DnMemLarge_TrackedReserveSize = DnMemLarge_TrackedCapacityMax * sizeof(u64);
static_assert(sizeof(void*) == sizeof(u64));

static const void** g_dnMemLarge_TrackedPages = nullptr;
static u64* g_dnMemLarge_TrackedSizes = nullptr;
static u64 g_dnMemLarge_TrackedCount = 0;
static u64 g_dnMemLarge_TrackedCapacity = 0;

bool DnMemLarge_Init() {
  DN_ASSERT(g_dnMemLarge_TrackedPages == nullptr);
  DN_ASSERT(g_dnMemLarge_TrackedSizes == nullptr);
  DN_ASSERT(g_dnMemLarge_TrackedCount == 0);
  DN_ASSERT(g_dnMemLarge_TrackedCapacity == 0);

  g_dnMemLarge_TrackedPages = DnMemVirtual_Reserve(DnMemLarge_TrackedReserveSize);
  g_dnMemLarge_TrackedSizes = DnMemVirtual_Reserve(DnMemLarge_TrackedReserveSize);
  if (!g_dnMemLarge_TrackedPages || !g_dnMemLarge_TrackedSizes)
    return false;

  return true;
}

void DnMemLarge_Deinit() {
  if (g_dnMemLarge_TrackedCount != 0) {
    DN_LOG_ERROR("Leaked %llu large allocations", g_dnMemLarge_TrackedCount);
  }

  if (g_dnMemLarge_TrackedPages) {
    DnMemVirtual_Release(g_dnMemLarge_TrackedPages, DnMemLarge_TrackedReserveSize);
    g_dnMemLarge_TrackedPages = nullptr;
  }

  if (g_dnMemLarge_TrackedSizes) {
    DnMemVirtual_Release(g_dnMemLarge_TrackedSizes, DnMemLarge_TrackedReserveSize);
    g_dnMemLarge_TrackedSizes = nullptr;
  }

  g_dnMemLarge_TrackedCount = 0;
  g_dnMemLarge_TrackedCapacity = 0;
}

static u64 DnMemLarge_FindTrackedPage(const void* page) {
  // #todo: Replace with hash table for better performance.
  for (u64 i = 0; i < g_dnMemLarge_TrackedCount; ++i) {
    if (g_dnMemLarge_TrackedPages[i] == page) {
      return i;
    }
  }

  DN_ASSERT(false);
  return UINT64_MAX;
}

static u64 DnMemLarge_FindTrackedSize(u64 index) {
  DN_ASSERT(index < g_dnMemLarge_TrackedCount);
  u64 size = g_dnMemLarge_TrackedSizes[index];
  DN_ASSERT(size > 0);
  return size;
}

static void DnMemLarge_TrackAlloc(const void* page, u64 size) {
  DN_ASSERT(page != nullptr);
  DN_ASSERT(size > 0);

  DN_ASSERT(g_dnMemLarge_TrackedPages);
  DN_ASSERT(g_dnMemLarge_TrackedSizes);

  if (g_dnMemLarge_TrackedCount == g_dnMemLarge_TrackedCapacity) {
    DN_ASSERT_ALWAYS(g_dnMemLarge_TrackedCapacity < DnMemLarge_TrackedCapacityMax);

    u64 pageSize = DnMemVirtual_GetPageGranularity();
    DN_ASSERT(pageSize % sizeof(u64) == 0);

    void* pagesCommit = DnMemVirtual_Commit(g_dnMemLarge_TrackedPages + g_dnMemLarge_TrackedCapacity, pageSize);
    void* sizesCommit = DnMemVirtual_Commit(g_dnMemLarge_TrackedSizes + g_dnMemLarge_TrackedCapacity, pageSize);
    DN_ASSERT_ALWAYS(pagesCommit && sizesCommit);

    g_dnMemLarge_TrackedCapacity += pageSize / sizeof(u64);
  }

  g_dnMemLarge_TrackedPages[g_dnMemLarge_TrackedCount] = page;
  g_dnMemLarge_TrackedSizes[g_dnMemLarge_TrackedCount] = size;
  g_dnMemLarge_TrackedCount += 1;
}

static void DnMemLarge_TrackFree(const void* page, u64 index) {
  DN_ASSERT(page != nullptr);
  DN_ASSERT(index < g_dnMemLarge_TrackedCount);
  DN_ASSERT(page == g_dnMemLarge_TrackedPages[index]);

  g_dnMemLarge_TrackedCount -= 1;
  g_dnMemLarge_TrackedPages[index] = g_dnMemLarge_TrackedPages[g_dnMemLarge_TrackedCount];
  g_dnMemLarge_TrackedSizes[index] = g_dnMemLarge_TrackedSizes[g_dnMemLarge_TrackedCount];
}

// ==== LARGE ALLOCATOR ===================================================== //

// #todo: Introduce page allocator that could reserve a very large range of
// virtual memory and then commit pages on demand to avoid expensive system
// calls for each allocation. This would also allow for caching decommitted
// pages for reuse. Make such page allocator utilized by e.g. memory arena.
// #todo: Missing memory debug pattern fills.

static void* DnMemLarge_Alloc(const DnMemAllocator* allocator, u64 size, u64 alignment) {
  DN_ASSERT(allocator);
  DN_UNUSED(allocator);

  DN_ASSERT(alignment <= DnMemVirtual_GetReserveGranularity());
  size = DnAlignUp(size, DnMemVirtual_GetPageGranularity());
  void* allocation = DnMemVirtual_Commit(nullptr, size);
  DN_ASSERT_ALWAYS(allocation != nullptr);

  DN_ASSERT(DnIsAligned((u64)allocation, DnMemVirtual_GetReserveGranularity()));
  DnMemLarge_TrackAlloc(allocation, size);

  return allocation;
}

static void DnMemLarge_Free(const DnMemAllocator* allocator, void* allocation) {
  DN_ASSERT(allocator);
  DN_UNUSED(allocator);

  if (allocation) {
    u64 index = DnMemLarge_FindTrackedPage(allocation);
    u64 size = DnMemLarge_FindTrackedSize(index);
    DnMemVirtual_Release(allocation, size);
    DnMemLarge_TrackFree(allocation, index);
  }
}

static void* DnMemLarge_Realloc(const DnMemAllocator* allocator, void* allocation, u64 newSize, u64 alignment) {
  DN_ASSERT(allocator);
  DN_UNUSED(allocator);

  if (newSize == 0) {
    DnMemLarge_Free(allocator, allocation);
    return nullptr;
  }

  if (allocation == nullptr) {
    return DnMemLarge_Alloc(allocator, newSize, alignment);
  }

  u64 index = DnMemLarge_FindTrackedPage(allocation);
  u64 size = DnMemLarge_FindTrackedSize(index);

  newSize = DnAlignUp(newSize, DnMemVirtual_GetPageGranularity());

  if (newSize == size) {
    return allocation;
  }

  if (newSize < size) {
    // #todo: Implement fast path that uncommits shrunk memory instead of
    // performing allocation/deallocation with memcpy().
  }

  DN_ASSERT(alignment <= DnMemVirtual_GetReserveGranularity());
  void* reallocation = DnMemVirtual_Commit(nullptr, newSize);
  DN_ASSERT_ALWAYS(reallocation);

  DN_ASSERT(DnIsAligned((u64)reallocation, DnMemVirtual_GetReserveGranularity()));
  DnMemLarge_TrackAlloc(reallocation, newSize);

  memcpy(reallocation, allocation, DnMin(size, newSize));
  DnMemVirtual_Release(allocation, size);
  DnMemLarge_TrackFree(allocation, index);

  return reallocation;
}

static DnMemAllocator g_dnMemLargeAllocator = {
  .alloc = &DnMemLarge_Alloc,
  .realloc = &DnMemLarge_Realloc,
  .free = &DnMemLarge_Free,
  .context = nullptr,
};

const DnMemAllocator* DnMem_LargeAllocator() {
  return &g_dnMemLargeAllocator;
}
