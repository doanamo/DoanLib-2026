#include "dn/system.h"

#if DN_PLATFORM_WINDOWS
  #include <winerror.h>
  #include <winnt.h>
#elif DN_PLATFORM_LINUX
  #include <errno.h>
  #include <string.h>
#endif

// ==== SYSTEM ERROR ======================================================== //

#if DN_PLATFORM_WINDOWS

void DnSys_LogLastError() {
  DWORD error = GetLastError();
  if (error == ERROR_SUCCESS) {
    return;
  }

  // Note: Temporary allocator is not used here instead, because it may not be
  // initialized yet or it may have already been destroyed.

  LPSTR buffer = nullptr;
  DWORD length = FormatMessage(
    FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
    nullptr, error, MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_US), (LPTSTR)&buffer, 0, nullptr);

  if (length != 0) {
    // Remove trailing newline character.
    char* lastCharacter = &buffer[length - 1];
    if (*lastCharacter == '\n') {
      *lastCharacter = '\0';
    }

    DN_LOG_ERROR("System Error: 0x%08lX - %s", error, buffer);
    LocalFree(buffer);
  }
  else {
    DN_LOG_ERROR("System Error: 0x%08lX - Unknown.", error);
  }
}

void DnSys_ClearLastError() {
  SetLastError(ERROR_SUCCESS);
}

#endif // DN_PLATFORM_WINDOWS

#if DN_PLATFORM_LINUX
void DnSys_LogLastError() {
  int error = errno;
  if (error == 0) {
    return;
  }

  DN_LOG_ERROR("System Error: %d - %s", error, strerror(error));
}

void DnSys_ClearLastError() {
  errno = 0;
}

#endif // DN_PLATFORM_LINUX
