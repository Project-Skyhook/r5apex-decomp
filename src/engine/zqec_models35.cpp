// Reads model path entries from a buffer and loads each into the pool array with progress ticks.
#include <string.h>
#include <intrin.h>
#include "tier0/platform.h"

namespace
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
}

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

namespace
{
struct Pool { void* (*alloc)(Pool*, size_t, size_t); };
struct Progress
{
    struct Methods { void* pad[11]; void (*Tick)(Progress*, int, bool); }* methods;
};
struct Models
{
    struct Methods { void* pad[8]; void* (*Load)(Models*, const char*); }* methods;
};
}

extern "C" Pool g_Pool_14171C180;
extern "C" Progress g_Progress_141741310;
extern "C" Models g_Index_14173B210;

// @decomp va=0x14028ff40 symbol=ReadModels_14028FF40 status=cleaned name=Mod_ReadModels subsys=engine_core
extern "C" void** ReadModels_14028FF40(char* end, Buffer* b)
{
    int count = ReadCount(b, end);
    void** result = (void**)g_Pool_14171C180.alloc(&g_Pool_14171C180, count * sizeof(void*), 8);
    for (int i = 0; i < count; ++i)
    {
        if (!(i % 10))
            g_Progress_141741310.methods->Tick(&g_Progress_141741310, -1, false);
        char name[128];
        if (CanRead(b, sizeof(name)))
        {
            u64 address;
            _addcarry_u64(0, b->get - b->offset, reinterpret_cast<u64>(b->data), &address);
            memcpy(name, reinterpret_cast<char*>(address), 64);
            _mm_storeu_ps((float*)(name + 64), _mm_loadu_ps((const float*)(address + 64)));
            _mm_storeu_ps((float*)(name + 80), _mm_loadu_ps((const float*)(address + 80)));
            _mm_storeu_ps((float*)(name + 96), _mm_loadu_ps((const float*)(address + 96)));
            _mm_storeu_ps((float*)(name + 112), _mm_loadu_ps((const float*)(address + 112)));
            b->get += sizeof(name);
        }
        result[i] = g_Index_14173B210.methods->Load(&g_Index_14173B210, name);
    }
    return result;
}
