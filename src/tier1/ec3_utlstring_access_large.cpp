// Source Engine tier1: StringInit, StringSet, and StringGet implementations.
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace
{
struct String;
extern "C" void Grow_1401C8320(String*, ptrdiff_t);

struct String
{
    char* data;
    ptrdiff_t capacity, grow, size;

    FORCEINLINE ptrdiff_t Length() const { return size ? size - 1 : 0; }

    FORCEINLINE void SetSize(ptrdiff_t total)
    {
        size = total;
        _ReadWriteBarrier();
        if (total > capacity)
        {
            Grow_1401C8320(this, total - capacity);
            if (total > capacity)
                size = capacity;
        }
    }

    FORCEINLINE char* Get()
    {
        if (!size)
        {
            SetSize(1);
            data[0] = 0;
        }
        return data;
    }
};
}

extern "C" void SetBytes_14047FA30(String*, const char*, ptrdiff_t);

// @decomp va=0x14047fac0 symbol=StringInit_14047FAC0 status=cleaned name=StringInit subsys=engine_core
extern "C" DECOMP_NOINLINE String* StringInit_14047FAC0(String* s, const char* text)
{
    s->data = nullptr;
    s->capacity = 0;
    s->grow = 0;
    s->size = 0;
    SetBytes_14047FA30(s, text, text ? strlen(text) + 1 : 0);
    return s;
}

// @decomp va=0x14047fb10 symbol=StringSet_14047FB10 status=cleaned name=StringSet subsys=engine_core
extern "C" DECOMP_NOINLINE void StringSet_14047FB10(String* s, const char* text)
{
    SetBytes_14047FA30(s, text, text ? strlen(text) + 1 : 0);
}

// @decomp va=0x14047fb40 symbol=StringGet_14047FB40 status=cleaned name=StringGet subsys=engine_core
extern "C" DECOMP_NOINLINE char* StringGet_14047FB40(String* s)
{
    return s->Get();
}
