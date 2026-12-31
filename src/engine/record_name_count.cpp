#include "tier1/stricmp.h"
#include "tier0/memalloc.h"
#include "tier0/pointer_bits.h"
#include <new>
#include <intrin.h>

namespace
{
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}

struct NameCount
{
    const char* name;
    int count;
};

static_assert(sizeof(NameCount) == 16, "Name counter stride");

struct Counts
{
    NameCount* entries;
    ptrdiff_t capacity;
    ptrdiff_t grow;
    int count;

    FORCEINLINE size_t AllocationBytes() const
    {
        return capacity * sizeof(NameCount);
    }

    FORCEINLINE void Grow(s64 required)
    {
        if ((required - capacity) <= 0 || grow < 0)
            return;
        s64 n = capacity;
        if (grow)
        {
            s64 last = required - 1;
            n = last + (grow - last % grow);
        }
        else
        {
            if (!n) n = 2;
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

        new (&capacity) s64(n);
        if (entries)
        {
            auto mem = MemAlloc_Get();
            entries = static_cast<NameCount*>(mem->ReallocImpl(entries, AllocationBytes()));
        }
        else
        {
            size_t bytes = AllocationBytes();
            auto mem = MemAlloc_Get();
            entries = static_cast<NameCount*>(mem->AllocImpl(bytes));
        }
    }
};
}

// @decomp-ltcg
// @decomp va=0x14027a770 symbol=RecordNameCount_14027A770 status=cleaned name=RecordNameCount subsys=engine_core
extern "C" DECOMP_NOINLINE void RecordNameCount_14027A770(const char* name, Counts* counts)
{
    int count = counts->count;
    int index = 0;
    if (count > 0)
    {
        NameCount* entries = counts->entries;
        s64 pos = 0;
        for (; index < count; ++index, ++pos)
        {
            if (!Compare_140466D30(entries[pos].name, name))
            {
                ++entries[index].count;
                for (ptrdiff_t position = pos; position > 0; --position)
                {
                    NameCount* previous = PointerOps::ThroughSimd(counts->entries) + position - 1;
                    NameCount* current = PointerOps::ThroughSimd(counts->entries) + position;
                    if (current->count <= previous->count)
                        break;
                    auto a = _mm_loadu_ps(reinterpret_cast<float*>(previous));
                    auto b = _mm_loadu_ps(reinterpret_cast<float*>(current));
                    _mm_storeu_ps(reinterpret_cast<float*>(current), a);
                    _mm_storeu_ps(reinterpret_cast<float*>(previous), b);
                }
                return;
            }
        }
    }

    NameCount entry;
    entry.name = name;
    entry.count = 1;
    counts->Grow(count + 1);
    ++counts->count;
    counts->entries[count] = entry;
}
