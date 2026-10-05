#pragma once

#include "memory.h"
#include "string.h"
#include "structs.h"

// ──── FILE UTILITY ──────────────────────────────────────────────────────── //

// Reads the contents of a text file and returns an string.
bool DnUtil_ReadTextFile(const DnMemAllocator* allocator, DnStrView path, DnStr* string);

// Reads the contents of a binary file and returns an array.
bool DnUtil_ReadBinaryFile(const DnMemAllocator* allocator, DnStrView path, DnArray(u8)* array);
