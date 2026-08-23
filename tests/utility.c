#include "dn/memory.h"
#include "dn/string.h"
#include "dn/structs.h"
#include <dn/utility.h>
#include <dn/main.h>

void DnTest_UtilityReadTextFile() {
  DnStrView filePath = DN_STR_VIEW(DN_BUILD_SOURCE_DIR "data/short.txt");
  DnStr fileText = DnStr_Empty();

  bool result = DnUtil_ReadTextFile(DnMem_DefaultAllocator(), filePath, &fileText);
  DN_ASSERT(result);
  DN_ASSERT(DnStrView_Compare(DnStr_AsView(&fileText), DN_STR_VIEW("DnLib")));

  DnStr_Destroy(DnMem_DefaultAllocator(), &fileText);
}

void DnTest_UtilityReadBinaryFile() {
  DnStrView filePath = DN_STR_VIEW(DN_BUILD_SOURCE_DIR "data/short.txt");
  DnArray(u8) fileData = {};

  bool result = DnUtil_ReadBinaryFile(DnMem_DefaultAllocator(), filePath, &fileData);
  DN_ASSERT(result);

  DN_ASSERT(fileData.data != nullptr);
  DN_ASSERT(fileData.capacity == 5);
  DN_ASSERT(fileData.length == 5);
  DN_ASSERT(fileData.data[0] == 'D');
  DN_ASSERT(fileData.data[1] == 'n');
  DN_ASSERT(fileData.data[2] == 'L');
  DN_ASSERT(fileData.data[3] == 'i');
  DN_ASSERT(fileData.data[4] == 'b');

  DnArray_Deinit(DnMem_DefaultAllocator(), &fileData);
}

void DnTest_Utility() {
  if (!DnCmdLine_HasArgument(DnCmdLine_GetMain(), DN_STR_VIEW("-utility"))) {
    return;
  }

  DnTest_UtilityReadTextFile();
  DnTest_UtilityReadBinaryFile();
}
