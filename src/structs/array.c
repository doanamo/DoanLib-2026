#include <dn/structs.h>

// == ARRAY INTERNAL ======================================================== //

void DnArrayInternal_Own(DnArrayInternal* array, void* data, u64 elementCount, u64 typeSize, u64 typeAlignment) {
  DN_ASSERT(array);
  DN_ASSERT(data);

  if (data == nullptr || elementCount == 0)
    return;

  *array->data = data;
  *array->capacity = elementCount;
  *array->length = elementCount;
  array->typeSize = typeSize;
  array->typeAlignment = typeAlignment;
}

void DnArrayInternal_Init(const DnMemAllocator* allocator, DnArrayInternal* array, u64 initialCapacity) {
  DN_ASSERT(allocator);
  DN_ASSERT(array);

  *array->data = DN_MEM_ALLOC(allocator, initialCapacity * array->typeSize, array->typeAlignment);
  *array->capacity = initialCapacity;
  *array->length = 0;
}

void DnArrayInternal_Deinit(const DnMemAllocator* allocator, DnArrayInternal* array) {
  DN_ASSERT(allocator);
  DN_ASSERT(array);

  DN_MEM_FREE(allocator, *array->data);
  *array->data = nullptr;
  *array->capacity = 0;
  *array->length = 0;
}

void DnArrayInternal_Reserve(const DnMemAllocator* allocator, DnArrayInternal* array, u64 exactCapacity) {
  DN_ASSERT(allocator);
  DN_ASSERT(array);

  if (*array->capacity < exactCapacity) {
    *array->data = DN_MEM_REALLOC(allocator, *array->data, exactCapacity * array->typeSize, array->typeAlignment);
    *array->capacity = exactCapacity;
  }
}

void DnArrayInternal_Resize(const DnMemAllocator* allocator, DnArrayInternal* array, u64 elementCount) {
  DN_ASSERT(allocator);
  DN_ASSERT(array);

  if (elementCount > *array->length) {
    DnArrayInternal_Reserve(allocator, array, elementCount);
    memset((u8*)*array->data + (*array->length * array->typeSize), 0, elementCount - *array->length);
  }

  *array->length = elementCount;
}

void DnArrayInternal_Append(const DnMemAllocator* allocator, DnArrayInternal* array, const void* element) {
  DN_ASSERT(allocator);
  DN_ASSERT(array);

  DnArrayInternal_Reserve(allocator, array, *array->length + 1);
  memcpy((u8*)*array->data + (*array->length * array->typeSize), element, array->typeSize);
  *array->length += 1;
}

void DnArrayInternal_Clear(DnArrayInternal* array) {
  DN_ASSERT(array);
  *array->length = 0;
}
