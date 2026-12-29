// @decomp-ltcg
#include <intrin.h>
#include "tier0/platform.h"

namespace {
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Slot2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_MemAlloc_14D40B538;
}
struct Range {
    u16 alias, name;
    u16 size : 15;
    u16 bold : 1;
};
struct Surface {
    struct Methods {
        void* slots[8];
        int (*Size)(Surface*);
    }* methods;
};
struct Manager {
    struct Methods {
        void* slots[18];
        Surface* (*Get)(Manager*);
    }* methods;
};
extern "C" Manager manager_141F0ACB0;
extern "C" const char empty_141324120[];
struct Scheme;
extern "C" const char* Alias_140526F20(Scheme*, const char*, const char*, bool);
extern "C" void Assign_14047FE40(u16*, const char*);
struct Scheme {
    byte pad[0x30];
    const char* prefix;
    byte pad2[16];
    s64 length;
    byte pad3[0x58];
    Range* data;
    s64 capacity;
    s64 grow;
    int count;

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
                nAllocationCount = 6;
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
            data = static_cast<Range*>(Memory()->Reallocate(storage, capacity * sizeof(Range)));
        else
        {
            size_t bytes = nNew * sizeof(Range);
            data = static_cast<Range*>(Memory()->Allocate(bytes));
        }
    }
};
}

// @decomp va=0x140525170 symbol=Scheme_AddFont_140525170 status=cleaned name=vgui::Scheme::AddFont subsys=vgui_and_input
extern "C" void Scheme_AddFont_140525170(Scheme* self, const char* name, bool bold)
{
    auto alias = Alias_140526F20(self, name, !self->length ? empty_141324120 : self->prefix, bold);
    auto surface = manager_141F0ACB0.methods->Get(&manager_141F0ACB0);
    auto size = surface->methods->Size(surface);
    int index = self->count;
    s64 needed = index + 1;
    if (needed - self->capacity > 0)
        self->EnsureCapacity(needed);
    ++self->count;
    union { u64 slot; s64 signedSlot; };
    slot = _mm_cvtsi128_si64(_mm_cvtsi64_si128(s64(index)));

    Range*& storage = self->data;
    *reinterpret_cast<int*>(&storage[slot]) = -1;
    Assign_14047FE40(&self->data[slot].alias, alias);
    Assign_14047FE40(&self->data[slot].name, name);
    self->data[slot].size = size;
    self->data[slot].bold = bold;
}
