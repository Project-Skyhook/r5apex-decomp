#pragma once

#include "tier0/memalloc.h"
#include <intrin.h>

namespace
{
namespace VGuiFontRanges
{
static FORCEINLINE IMemAlloc* Memory()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

struct Font
{
    struct Methods
    {
        void* slots[5];
        void (*GetABC)(Font*, int, int*, int*, int*);
        void* slot6;
        int (*Height)(Font*);
        void* slots8[2];
        int (*Width)(Font*);
    }* methods;
};

struct Range
{
    int low, high;
    Font* font;
};

struct FontList
{
    Range* data;
    s64 capacity;
    s64 grow;
    int count;
    int reserved;
    int width, height;
    int tall;

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            s64 prior = nNewSize - 1;
            nGrowSize -= prior % nGrowSize;
            unsigned __int64 val;
            _addcarry_u64(0, nGrowSize, prior, &val);
            nAllocationCount = val;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = 2;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (grow < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(capacity, grow, nAllocationRequested);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        capacity = nNew;
        Range*& storage = data;
        if (storage)
            data = static_cast<Range*>(Memory()->ReallocImpl(storage, capacity * sizeof(Range)));
        else
        {
            size_t bytes = nNew * sizeof(Range);
            data = static_cast<Range*>(Memory()->AllocImpl(bytes));
        }
    }
};
static_assert(sizeof(FontList) == 48, "Font list stride");
static_assert(offsetof(FontList, tall) == 0x28, "Font height offset");

static FORCEINLINE void AddRange(FontList* self, Font* font, int, int high)
{
    int index = self->count;
    s64 needed = index + 1;
    if (needed - self->capacity > 0)
        self->EnsureCapacity(needed);
    ++self->count;
    u64 slot = _mm_cvtsi128_si64(_mm_cvtsi64_si128(s64(index)));
    _ReadWriteBarrier();
    self->data[slot].font = font;
    self->data[slot].low = 0;
    self->data[slot].high = high;
    self->height = font->methods->Height(font) > self->height ? font->methods->Height(font) : self->height;
    self->width = font->methods->Width(font) > self->width ? font->methods->Width(font) : self->width;
}
}
}
