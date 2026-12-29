// Source Engine tier1: CUtlString::Append implementation.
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

// @decomp va=0x14047fcb0 symbol=Append_14047FCB0 status=cleaned name=CUtlString::Append subsys=engine_core
extern "C" DECOMP_NOINLINE String* Append_14047FCB0(String* s, const char* text)
{
    ptrdiff_t old = s->Length();
    ptrdiff_t count = strlen(text);
    ptrdiff_t length = old + count;
    s->SetSize(length > 0 ? length + 1 : 0);
    length = s->Length();
    if (length - old < count)
        count = length - old;
    memcpy(s->Get() + old, text, count);
    s->data[length] = 0;
    return s;
}
