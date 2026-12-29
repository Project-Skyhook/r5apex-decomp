#include "tier0/platform.h"
#include <string.h>

namespace
{
struct String
{
    union
    {
        char local[16];
        char* heap;
    };
    size_t length;
    size_t capacity;
};
extern "C" char* AllocString_1401E1650(size_t);

static FORCEINLINE void Copy(String* dest, const String* source)
{
    const size_t length = source->length;
    const char* data = source->capacity < 16 ? source->local : source->heap;
    if (length < 16)
    {
        memcpy(dest->local, data, 16);
        dest->length = length;
        dest->capacity = 15;
        return;
    }
    size_t capacity = length | 15;
    if (capacity > INTPTR_MAX)
        capacity = INTPTR_MAX;
    char* heap = AllocString_1401E1650(capacity + 1);
    dest->heap = heap;
    memcpy(heap, data, length + 1);
    dest->length = length;
    dest->capacity = capacity;
}
}

// @decomp va=0x1401e1200 symbol=CopyString_1401E1200 status=matched name=sub_1401e1200 subsys=engine_core
extern "C" DECOMP_NOINLINE String* CopyString_1401E1200(String* dest, const String* source)
{
    dest->length = 0;
    dest->capacity = 0;
    Copy(dest, source);
    return dest;
}
