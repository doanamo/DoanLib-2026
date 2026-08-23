#pragma once

// == LOGGING MACROS ======================================================== //

// Internal logging function.
void DnLog_Info(const char* format, const char* file, u32 line, ...);
void DnLog_Error(const char* format, const char* file, u32 line, ...);

// == ASSERTION MACROS ====================================================== //

// Internal assert implementation function.
void DnAssert_Internal(const char* expression, const char* file, u32 line);
