// @decomp-ltcg
#include <intrin.h>
#include "tier0/platform.h"

namespace {
template<class T> static FORCEINLINE T* Address(T* ptr)
{
    u64 address;
    _addcarry_u64(0, 0, u64(ptr), &address);
    return reinterpret_cast<T*>(address);
}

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
    u16 symbol;
    int low, high;
};
extern "C" void InitSymbols_14047FDC0();
extern "C" void* symbols_14D40E7D0;
extern "C" const char* String_14033D690(void*, u16*);
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" void Assign_14047FE40(u16*, const char*);
struct Ranges {
    byte pad[0xe0];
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
                nAllocationCount = 3;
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

// @decomp va=0x1405248f0 symbol=Ranges_Set_1405248F0 status=cleaned name=vgui::Ranges::SetRange subsys=vgui_and_input
extern "C" void Ranges_Set_1405248F0(Ranges* self, const char* name, int low, int high)
{
    for (int i = 0; i < self->count; ++i)
    {
        auto symbol = self->data[i].symbol;
        InitSymbols_14047FDC0();
        if (!Compare_140466D30(Address(String_14033D690(symbols_14D40E7D0, &symbol)), name))
        {
            self->data[i].low = low;
            self->data[i].high = high;
            return;
        }
    }
    _ReadWriteBarrier();
    int index = self->count;
    s64 needed = index + 1;
    if (needed - self->capacity > 0)
        self->EnsureCapacity(needed);
    ++self->count;
    union { u64 slot; s64 signedSlot; };
    slot = _mm_cvtsi128_si64(_mm_cvtsi64_si128(s64(index)));
    Range*& storage = self->data;
    storage[slot].symbol = 0xffff;
    Assign_14047FE40(&self->data[slot].symbol, name);
    self->data[slot].low = low;
    self->data[slot].high = high;
}
