#include <dn/memory.h>
#include <dn/string.h>
#include <dn/main.h>

void DnTest_StringCreate() {
  DnStr string = DN_STR_LITERAL(DnMem_DefaultAllocator(), "DnLib");
  DN_ASSERT(string.data != nullptr);
  DN_ASSERT(string.capacity = 5);
  DN_ASSERT(string.length == 5);

  DnStr_Destroy(DnMem_DefaultAllocator(), &string);
}

void DnTest_StringViewCreate() {
  DnStrView view = {};
  DN_ASSERT(DnStrView_IsEmpty(view));

  view = DnStrView_Empty;
  DN_ASSERT(DnStrView_IsEmpty(view));

  view = DN_STR_VIEW_LITERAL("DnLib");
  DN_ASSERT(!DnStrView_IsEmpty(view));
  DN_ASSERT(view.data != nullptr);
  DN_ASSERT(view.length == 5);

  view = DnStrView_FromCStr("DnLib");
  DN_ASSERT(!DnStrView_IsEmpty(view));
  DN_ASSERT(view.data != nullptr);
  DN_ASSERT(view.length == 5);

  view = DnStrView_FromCStrLength("DnLibrary", 5);
  DN_ASSERT(!DnStrView_IsEmpty(view));
  DN_ASSERT(view.data != nullptr);
  DN_ASSERT(view.length == 5);

  char* string = DnStrView_ToCStr(DnMem_DefaultAllocator(), view);
  DN_ASSERT(string[0] == 'D');
  DN_ASSERT(string[1] == 'n');
  DN_ASSERT(string[2] == 'L');
  DN_ASSERT(string[3] == 'i');
  DN_ASSERT(string[4] == 'b');
  DN_ASSERT(string[5] == '\0');

  DN_MEM_FREE(DnMem_DefaultAllocator(), string);
}

void DnTest_StringViewMethods() {
  DnStrView view = DN_STR_VIEW_LITERAL("Hello");

  DN_ASSERT(DnStrView_Compare(view, DN_STR_VIEW_LITERAL("Hello")));
  DN_ASSERT(DnStrView_Compare(DnStrView_SubStr(view, DN_RANGE(1, 4)), DN_STR_VIEW_LITERAL("Hell")));
  DN_ASSERT(DnStrView_Find(view, DN_STR_VIEW_LITERAL("l")) == 3);
  DN_ASSERT(DnStrView_FindReverse(view, DN_STR_VIEW_LITERAL("l")) == 4);

}

void DnTest_String() {
  if (!DnCmdLine_HasArgument(DnCmdLine_GetMain(), DN_STR_VIEW_LITERAL("-string"))) {
    return;
  }

  DnTest_StringCreate();
  DnTest_StringViewCreate();
  DnTest_StringViewMethods();
}
