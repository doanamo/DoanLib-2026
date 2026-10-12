#include "dn/memory.h"
#include "dn/system.h"
#include "dn/math.h"

#if DN_PLATFORM_LINUX
  #include <sys/mman.h>
  #include <unistd.h>
#endif

// ==== VIRTUAL MEMORY ====================================================== //

static bool DnMemVirtualInternal_Init();

static u64 g_dnMemVirtual_PageGranularity;
static u64 g_dnMemVirtual_ReserveGranularity;

bool DnMemVirtual_Init() {
  if (!DnMemVirtualInternal_Init())
    return false;

  DN_LOG_INFO("System memory page granularity: %llu bytes", DnMemVirtual_GetPageGranularity());
  DN_LOG_INFO("System memory reserve granularity: %llu bytes", DnMemVirtual_GetReserveGranularity());

  return true;
}

void DnMemVirtual_Deinit() {
  // #todo: Implement debug checks for virtual memory page integrity (e.g.
  // whether all virtual pages have been decommitted and released).
}

u64 DnMemVirtual_GetPageGranularity() {
  DN_ASSERT(g_dnMemVirtual_PageGranularity);
  return g_dnMemVirtual_PageGranularity;
}

u64 DnMemVirtual_GetReserveGranularity() {
  DN_ASSERT(g_dnMemVirtual_ReserveGranularity);
  return g_dnMemVirtual_ReserveGranularity;
}

// ==== VIRTUAL MEMORY WIN32 ================================================ //

#if DN_PLATFORM_WINDOWS

static bool DnMemVirtualInternal_Init() {
  SYSTEM_INFO systemInfo = {};
  GetSystemInfo(&systemInfo);

  g_dnMemVirtual_PageGranularity = systemInfo.dwPageSize;
  g_dnMemVirtual_ReserveGranularity = systemInfo.dwAllocationGranularity;

  return true;
}

void* DnMemVirtual_Reserve(u64 size) {
  DN_ASSERT(size != 0);
  DN_ASSERT(DnIsAligned(size, DnMemVirtual_GetReserveGranularity()));

  void* page = VirtualAlloc(nullptr, size, MEM_RESERVE, PAGE_NOACCESS);
  if (DN_UNLIKELY(page == nullptr)) {
    DN_LOG_ERROR("Failed to reserve virtual memory");
    DnSys_LogLastError();
  }

  return page;
}

void* DnMemVirtual_Commit(void* page, u64 size) {
  DN_ASSERT(page == nullptr || DnIsAligned((u64)page, DnMemVirtual_GetPageGranularity()));
  DN_ASSERT(size != 0 && DnIsAligned(size, DnMemVirtual_GetPageGranularity()));

  DWORD flags = MEM_COMMIT;
  if (page == nullptr) {
    flags |= MEM_RESERVE;
  }

  page = VirtualAlloc(page, size, flags, PAGE_READWRITE);
  if (DN_UNLIKELY(page == nullptr)) {
    DN_LOG_ERROR("Failed to commit virtual memory");
    DnSys_LogLastError();
  }

  return page;
}

void DnMemVirtual_Decommit(void* page, u64 size) {
  DN_ASSERT(page != nullptr);
  DN_ASSERT(DnIsAligned((u64)page, DnMemVirtual_GetPageGranularity()));
  DN_ASSERT(DnIsAligned(size, DnMemVirtual_GetPageGranularity()));

  if (DN_UNLIKELY(VirtualFree(page, size, MEM_DECOMMIT) == 0)) {
    DN_LOG_ERROR("Failed to decommit virtual memory");
    DnSys_LogLastError();
  }
}

void DnMemVirtual_Release(void* page, u64 size) {
  DN_ASSERT(page != nullptr);
  DN_ASSERT(size != 0);
  DN_UNUSED(size);

  // Note: VirtualFree requires zero size when releasing whole reservation.
  if (DN_UNLIKELY(VirtualFree(page, 0, MEM_RELEASE) == 0)) {
    DN_LOG_ERROR("Failed to release virtual memory");
    DnSys_LogLastError();
  }
}

#endif // DN_PLATFORM_WINDOWS

// ==== VIRTUAL MEMORY LINUX ================================================ //

#if DN_PLATFORM_LINUX

static bool DnMemVirtualInternal_Init() {
  DnSys_ClearLastError();

  long pageSize = sysconf(_SC_PAGESIZE);
  if (DN_UNLIKELY(pageSize <= 0)) {
    DN_LOG_ERROR("Failed to query system memory page size");
    DnSys_LogLastError();
    return false;
  }

  g_dnMemVirtual_PageGranularity = (u64)pageSize;
  g_dnMemVirtual_ReserveGranularity = g_dnMemVirtual_PageGranularity;

  return true;
}

void* DnMemVirtual_Reserve(u64 size) {
  DN_ASSERT(size != 0);
  DN_ASSERT(DnIsAligned(size, DnMemVirtual_GetReserveGranularity()));

  void* page = mmap(nullptr, size, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  if (DN_UNLIKELY(page == MAP_FAILED)) {
    DN_LOG_ERROR("Failed to reserve virtual memory");
    DnSys_LogLastError();
    return nullptr;
  }

  return page;
}

void* DnMemVirtual_Commit(void* page, u64 size) {
  DN_ASSERT(page == nullptr || DnIsAligned((u64)page, DnMemVirtual_GetPageGranularity()));
  DN_ASSERT(size != 0 && DnIsAligned(size, DnMemVirtual_GetPageGranularity()));

  if (page == nullptr) {
    page = mmap(nullptr, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  }
  else {
    if (mprotect(page, size, PROT_READ | PROT_WRITE) != 0) {
      page = MAP_FAILED;
    }
  }

  if (DN_UNLIKELY(page == MAP_FAILED)) {
    DN_LOG_ERROR("Failed to commit virtual memory");
    DnSys_LogLastError();
    return nullptr;
  }

  return page;
}

void DnMemVirtual_Decommit(void* page, u64 size) {
  DN_ASSERT(page != nullptr);
  DN_ASSERT(DnIsAligned((u64)page, DnMemVirtual_GetPageGranularity()));
  DN_ASSERT(DnIsAligned(size, DnMemVirtual_GetPageGranularity()));

  page = mmap(page, size, PROT_NONE, MAP_FIXED | MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  if (DN_UNLIKELY(page == MAP_FAILED)) {
    DN_LOG_ERROR("Failed to decommit virtual memory");
    DnSys_LogLastError();
  }
}

void DnMemVirtual_Release(void* page, u64 size) {
  DN_ASSERT(page != nullptr);
  DN_ASSERT(size != 0);

  if (DN_UNLIKELY(munmap(page, size) != 0)) {
    DN_LOG_ERROR("Failed to release virtual memory");
    DnSys_LogLastError();
  }
}

#endif // DN_PLATFORM_LINUX
