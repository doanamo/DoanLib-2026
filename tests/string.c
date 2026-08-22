#include <dn/memory.h>
#include <dn/string.h>
#include <dn/main.h>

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
  DN_ASSERT(DnStrView_Find(view, DN_STR_VIEW_LITERAL("ll")) == 3);
  DN_ASSERT(DnStrView_FindReverse(view, DN_STR_VIEW_LITERAL("lo")) == 4);
}

void DnTest_StringCreate() {
  DnStr empty = DnStr_Empty();
  DN_ASSERT(DnStr_IsEmpty(&empty));
  DN_ASSERT(DnStr_IsValid(&empty));

  DnStr_Destroy(DnMem_DefaultAllocator(), &empty);

  DnStr string = DN_STR_LITERAL(DnMem_DefaultAllocator(), "DnLib");
  DN_ASSERT(!DnStr_IsEmpty(&string));
  DN_ASSERT(DnStr_IsValid(&string));
  DN_ASSERT(string.data != nullptr);
  DN_ASSERT(string.capacity == 6);
  DN_ASSERT(string.length == 5);

  DnStr clone = DnStr_Clone(DnMem_DefaultAllocator(), &string);
  DN_ASSERT(!DnStr_IsEmpty(&clone));
  DN_ASSERT(DnStr_IsValid(&clone));
  DN_ASSERT(clone.data != nullptr);
  DN_ASSERT(clone.capacity == 6);
  DN_ASSERT(clone.length == 5);

  const char* cstring = DnStr_AsCStr(&string);
  DN_ASSERT(cstring == string.data);

  DnStr_Destroy(DnMem_DefaultAllocator(), &string);
  DnStr_Destroy(DnMem_DefaultAllocator(), &clone);

  string = DnStr_FromView(DnMem_DefaultAllocator(), DN_STR_VIEW_LITERAL("DnLibrary"));
  DN_ASSERT(!DnStr_IsEmpty(&string));
  DN_ASSERT(DnStr_IsValid(&string));
  DN_ASSERT(string.data != nullptr);
  DN_ASSERT(string.capacity == 10);
  DN_ASSERT(string.length == 9);

  DnStr_Destroy(DnMem_DefaultAllocator(), &string);

  string = DnStr_FromCStr(DnMem_DefaultAllocator(), "DnLibrary");
  DN_ASSERT(!DnStr_IsEmpty(&string));
  DN_ASSERT(DnStr_IsValid(&string));
  DN_ASSERT(string.data != nullptr);
  DN_ASSERT(string.capacity == 10);
  DN_ASSERT(string.length == 9);

  DnStr_Destroy(DnMem_DefaultAllocator(), &string);

  string = DnStr_FromCStrLength(DnMem_DefaultAllocator(), "DnLibrary", 5);
  DN_ASSERT(!DnStr_IsEmpty(&string));
  DN_ASSERT(DnStr_IsValid(&string));
  DN_ASSERT(string.data != nullptr);
  DN_ASSERT(string.capacity == 6);
  DN_ASSERT(string.length == 5);

  DnStr_Destroy(DnMem_DefaultAllocator(), &string);
}

void DnTest_StringMethods() {
  DnStr string = DnStr_Empty();
  DnStr_Reserve(DnMem_DefaultAllocator(), &string, 10);
  DN_ASSERT(string.capacity == 11);

  DnStr_Append(DnMem_DefaultAllocator(), &string, DN_STR_VIEW_LITERAL("Hello "));
  DN_ASSERT(!DnStr_IsEmpty(&string));
  DN_ASSERT(DnStr_IsValid(&string));
  DN_ASSERT(string.data != nullptr);
  DN_ASSERT(string.capacity == 11);
  DN_ASSERT(string.length == 6);

  DnStr_Append(DnMem_DefaultAllocator(), &string, DN_STR_VIEW_LITERAL("world!"));
  DN_ASSERT(!DnStr_IsEmpty(&string));
  DN_ASSERT(DnStr_IsValid(&string));
  DN_ASSERT(string.data != nullptr);
  DN_ASSERT(string.capacity >= 13);
  DN_ASSERT(string.length == 12);

  // TODO: Fix crashing DnStr_Concat() because of missing argument count.

  DnStr_Map(&string, DN_RANGE_ALL, DN_STR_VIEW_LITERAL("Helowrd!"), DN_STR_VIEW_LITERAL("Fletohr?"));
  DN_ASSERT(DnStrView_Compare(DnStr_AsView(&string), DN_STR_VIEW_LITERAL("Fleet other?")));
  DN_ASSERT(!DnStr_IsEmpty(&string));
  DN_ASSERT(DnStr_IsValid(&string));
  DN_ASSERT(string.data != nullptr);
  DN_ASSERT(string.capacity >= 13);
  DN_ASSERT(string.length == 12);

  DnStr_Clear(&string);
  DN_ASSERT(DnStr_IsEmpty(&string));
  DN_ASSERT(DnStr_IsValid(&string));
  DN_ASSERT(string.length == 0);

  DnStr_Destroy(DnMem_DefaultAllocator(), &string);
}

void DnTest_String() {
  if (!DnCmdLine_HasArgument(DnCmdLine_GetMain(), DN_STR_VIEW_LITERAL("-string"))) {
    return;
  }

  DnTest_StringViewCreate();
  DnTest_StringViewMethods();
  DnTest_StringCreate();
  DnTest_StringMethods();
}
