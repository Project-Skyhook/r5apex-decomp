#pragma once
#include "tier0/platform.h"
#include <intrin.h>

namespace UtlBufferRead
{
struct Buffer
{
    char* data;
    s64 capacity, grow;
    s64 get, put;
    u8 error, flags;
    s64 limit, offset;
    bool (*overflow)(Buffer*, s64);
};

extern "C" bool CheckGet_14047E850(Buffer*, s64);
extern "C" s32 ParseSigned_1411ADE3C(const char*, char**, int);

static FORCEINLINE s64 PeekNumber(Buffer* b)
{
    s64 size = 128;
    if (b->get >= b->limit)
        return 0;
    if (b->get + size > b->limit)
        size = b->limit - b->get;
    if (!(b->error & 2))
    {
        CheckGet_14047E850(b, size);
        b->error &= ~2;
    }
    const s64 remaining = b->limit - b->get;
    return remaining >= size ? size : remaining;
}

template<class T, class R, R (*Parse)(const char*, char**, int)>
static FORCEINLINE bool ReadNumber(Buffer* b, T* out, char*& end)
{
    if (!PeekNumber(b))
    {
        *out = 0;
        return false;
    }
    u64 address;
    _addcarry_u64(0, b->get - b->offset, reinterpret_cast<u64>(b->data), &address);
    char* start = reinterpret_cast<char*>(address);
    end = start;
    *out = static_cast<T>(Parse(start, &end, 10));
    const s64 consumed = end - start;
    if (consumed == 0)
        return false;
    b->get += consumed;
    return true;
}

static FORCEINLINE bool CanRead(Buffer* b, ptrdiff_t size)
{
    if (b->error & 2)
        return false;
    if (b->limit < b->get + size)
    {
        b->error |= 2;
        return false;
    }
    if (b->get < b->offset || b->capacity < b->get - b->offset + size)
    {
        if (!b->overflow(b, size))
        {
            b->error |= 2;
            return false;
        }
    }
    return true;
}

static FORCEINLINE int ReadCount(Buffer* b, char*& end)
{
    if (!(b->flags & 1))
    {
        if (!CanRead(b, 4))
            return 0;
        int result = *reinterpret_cast<int*>(b->data + (b->get - b->offset));
        b->get += 4;
        return result;
    }
    int result;
    ReadNumber<s32, s32, ParseSigned_1411ADE3C>(b, &result, end);
    return result;
}
}
