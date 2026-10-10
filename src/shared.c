#include "dn/shared.h"
#include <stdio.h>

// ==== STATIC ASSERTIONS =================================================== //

static_assert(sizeof(i8) == 1);
static_assert(sizeof(i16) == 2);
static_assert(sizeof(i32) == 4);
static_assert(sizeof(i64) == 8);
static_assert(sizeof(u8) == 1);
static_assert(sizeof(u16) == 2);
static_assert(sizeof(u32) == 4);
static_assert(sizeof(u64) == 8);
static_assert(sizeof(f32) == 4);
static_assert(sizeof(f64) == 8);

// ==== LOGGING ============================================================= //

void DnLog_Epilogue(FILE* stream, const char* file, u32 line) {
#if DN_LOG_WITH_SOURCE_LINE
  fprintf(stream, " [%s:%u]\n", file, line);
#else
  DN_UNUSED(file);
  DN_UNUSED(line);
  fprintf(stream, "\n");
#endif
}

void DnLog_Info(const char* format, const char* file, u32 line, ...) {
  va_list args;
  va_start(args, line);
  vfprintf(stdout, format, args);
  DnLog_Epilogue(stdout, file, line);
  fflush(stdout);
  va_end(args);
}

void DnLog_Error(const char* format, const char* file, u32 line, ...) {
  va_list args;
  va_start(args, line);
  vfprintf(stderr, format, args);
  DnLog_Epilogue(stdout, file, line);
  fflush(stdout);
  fflush(stderr);
  va_end(args);
}

// ==== ASSERTION =========================================================== //

void DnAssert_Internal(const char* expression, const char* file, u32 line) {
  DN_UNUSED(expression);
  DN_UNUSED(file);
  DN_UNUSED(line);
  DN_LOG_ALWAYS_ERROR("Assertion failed: %s [%s:%u]", expression, file, line); \
  DN_ABORT();
}

// ==== POSITIONAL INDEXING ================================================= //

void DnRange_ToIndex(i32* i, u32 length) {
  DN_ASSERT(i != nullptr);
  DN_ASSERT(length <= INT32_MAX);
  *i = *i <= 0 ? *i + (i32)length : *i - 1;
  DN_ASSERT(*i >= 0 && *i <= (i32)length);
}

void DnRange_FromIndex(i32* i) {
  DN_ASSERT(i != nullptr);
  DN_ASSERT(*i <= INT32_MAX);
  *i = *i + 1;
}

void DnRange_ToIndices(DnRange* range, u32 length) {
  DN_ASSERT(range != nullptr);
  DnRange_ToIndex(&range->start, length);
  DnRange_ToIndex(&range->end, length);

  if (range->start > range->end) {
    DN_SWAP(range->start, range->end);
  }
}

u32 DnRange_GetLength(DnRange range, u32 length) {
  DnRange_ToIndices(&range, length);
  return (u32)(range.end - range.start);
}
