#pragma once

#include "internal/structs.h"

// ──── ARRAY ─────────────────────────────────────────────────────────────── //

#define DnArray(Type) \
  struct DnArray_##Type { \
    Type* data; \
    u64 capacity; \
    u64 length; \
  } 

// #todo: Create/Destroy/From interface similar to DnStr?

// Creates an array by owning existing memory. The length of data pointer must
// match the actual capacity of the memory block. Must be destroyed with
// DnArray_Deinit() to free memory.
#define DnArray_Own(type, data, length) (({ \
    auto _data = data; \
    auto _length = length; \
    DN_ASSERT_TYPES_EQUAL(type, *_data); \
    DnArray(type) array = {}; \
    auto _internal = DN_ARRAY_TO_INTERNAL(&array); \
    DnArrayInternal_Own(&_internal, (void*)_data, _length, sizeof(type), alignof(type)); \
    array; \
  }))

#define DnArray_Init(allocator, array, initialCapacity) ({ \
    auto _internal = DN_ARRAY_TO_INTERNAL(array); \
    DnArrayInternal_Init(allocator, &_internal, initialCapacity); \
  })

#define DnArray_Deinit(allocator, array) ({ \
    auto _internal = DN_ARRAY_TO_INTERNAL(array); \
    DnArrayInternal_Deinit(allocator, &_internal); \
  })

#define DnArray_Reserve(allocator, array, exactCapacity) ({ \
    auto _internal = DN_ARRAY_TO_INTERNAL(array); \
    DnArrayInternal_Reserve(allocator, &_internal, exactCapacity); \
  })

#define DnArray_Resize(allocator, array, elementCount) ({ \
    auto _internal = DN_ARRAY_TO_INTERNAL(array); \
    DnArrayInternal_Resize(allocator, &_internal, elementCount); \
  })

#define DnArray_Append(allocator, array, element) ({ \
    auto _array = array; \
    auto _element = element; \
    auto _internal = DN_ARRAY_TO_INTERNAL(_array); \
    DN_ASSERT_TYPES_EQUAL_UNQUAL(_array->data, &_element); \
    DnArrayInternal_Append(allocator, &_internal, (const void*)&_element); \
  })

#define DnArray_Clear(array) ({ \
    auto _internal = DN_ARRAY_TO_INTERNAL(array); \
    DnArrayInternal_Clear(&_internal); \
  })

#define DnArray_IsOwning(array) ({ \
    array->data != nullptr; \
  })

#define DnArray_IsEmpty(array) ({ \
    array->length == 0; \
  })
