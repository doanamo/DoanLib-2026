#include "dn/memory.h"
#include "dn/string.h"
#include "dn/utility.h"
#include <stdio.h>

// == FILE UTILITY ========================================================== //

bool DnUtil_ReadFileInternal(const DnMemAllocator* allocator, DnStrView path, u8** data, u64* size, bool nullTerminate) {
  DN_ASSERT(allocator);
  DN_ASSERT(data);
  DN_ASSERT(size);

  bool success = false;
  FILE* file = nullptr;
  u8* fileData = nullptr;
  i64 fileSize = 0;

  DnMemTempScope tempScope = DnMemTemp_PushScope();

  const char* pathStr = DnStrView_ToCStr(DnMem_TempAllocator(), path);
  file = fopen(pathStr, "rb");
  if (!file) {
    goto error;
  }

  fseek(file, 0, SEEK_END);
  fileSize = ftell(file);
  fseek(file, 0, SEEK_SET);

  if (fileSize < 0) {
    goto error;
  }

  fileData = DN_MEM_ALLOC(allocator, (u64)fileSize, DnMem_DefaultAlignment);
  u64 read = fread(fileData, 1, (u64)fileSize + (u64)nullTerminate, file);

  if (read != (u64)fileSize) {
    goto error;
  }

  if (nullTerminate) {
    fileData[fileSize] = (u8)'\0';
    fileSize += 1;
  }

  success = true;
  *data = fileData;
  *size = (u64)fileSize;

error:
  if (file) {
    fclose(file);
  }

  if (!success) {
    DN_MEM_FREE(allocator, fileData);
  }

  DnMemTemp_PopScope(&tempScope);

  return success;
}

bool DnUtil_ReadTextFile(const DnMemAllocator* allocator, DnStrView path, DnStr* string) {
  DN_ASSERT(allocator);
  DN_ASSERT(string);

  u8* data;
  u64 size;
  if (!DnUtil_ReadFileInternal(allocator, path, &data, &size, true)) {
    return false;
  }

  DN_ASSERT(!DnStr_IsAllocated(*string));
  *string = DnStr_TakeData((char*)data, (u32)size);

  return true;
}

bool DnUtil_ReadBinaryFile(const DnMemAllocator* allocator, DnStrView path, DnArray(u8)* array) {
  DN_ASSERT(allocator);
  DN_ASSERT(array);

  u8* data;
  u64 size;
  if (!DnUtil_ReadFileInternal(allocator, path, &data, &size, false)) {
    return false;
  }

  DN_ASSERT(!DnArray_IsOwning(array));
  *array = DnArray_Own(u8, data, size);

  return true;
}
