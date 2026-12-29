#include "tier0/platform.h"
#include <new>
#include <intrin.h>
#include <wchar.h>

namespace
{
struct Allocator
{
    struct Methods
    {
        void* slot0;
        void* (*Alloc)(Allocator*, size_t);
        void* slot2;
        void* (*Realloc)(Allocator*, void*, size_t);
    }* methods;
};

// Surface allocator cache at 0x14D40B538.
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}

struct Entry
{
    void* key;
    wchar_t text[128];

    Entry() : key(nullptr) { text[0] = 0; }
};

struct Surface
{
    byte reserved[0x101b0];
    Entry* entries;
    s64 capacity, grow;
    int count;

    FORCEINLINE int Find(void* key)
    {
        int i = 0;
        if (count <= 0) return -1;
        for (s64 pos = 0; pos < count; ++i, ++pos)
            if (entries[pos].key == key)
                return i;
        return -1;
    }

    FORCEINLINE size_t AllocationBytes() const
    {
        return _mm_cvtsi128_si64(_mm_cvtsi64_si128(capacity)) * sizeof(Entry);
    }

    FORCEINLINE void Grow(s64 required)
    {
        if (required - capacity <= 0 || grow < 0)
            return;
        s64 n = capacity;
        if (grow)
        {
            s64 last = required - 1;
            n = last + (grow - last % grow);
        }
        else
        {
            if (!n) n = 1;
            if (n < required)
            {
                do { n *= 2; } while (n < required);
                _ReadWriteBarrier();
            }
        }
        if (n < required)
        {
            if (!n && required < 0)
                --n;
            else
                while (n < required)
                    n = (n + required) / 2;
        }

        Allocator* cached = g_Allocator_14D40B538;
        new (&capacity) s64(n);
        if (entries)
        {
            auto mem = cached ? cached : Memory();
            entries = static_cast<Entry*>(mem->methods->Realloc(mem, entries, AllocationBytes()));
        }
        else
        {
            size_t bytes = AllocationBytes();
            auto mem = cached ? cached : Memory();
            entries = static_cast<Entry*>(mem->methods->Alloc(mem, bytes));
        }
    }

    FORCEINLINE int Add()
    {
        _ReadWriteBarrier();
        int i = count;
        Grow(count + 1);
        ++count;
        new (&entries[i]) Entry;
        return i;
    }
};
}

// @decomp va=0x140545d80 symbol=SetPanelText_140545D80 status=cleaned name=CMatSystemSurface::vfunc_62 subsys=physics
extern "C" DECOMP_NOINLINE void SetPanelText_140545D80(Surface* surface, void* key, const wchar_t* text)
{
    int index = surface->Find(key);
    if (index == -1)
        index = surface->Add();
    auto& entry = surface->entries[index];
    wcsncpy(entry.text, text, 128);
    entry.key = key;
}
