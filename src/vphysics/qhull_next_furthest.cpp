// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <float.h>
#include <stddef.h>
#include "tier0/pointer_bits.h"
#include "tier0/index_bits.h"

namespace HullOutside
{
union Entry
{
    double* point;
    int size;
};
struct Set
{
    int capacity, pad;
    Entry entries[];
};
struct Facet
{
    double furthest;
    byte pad[0x28];
    Facet *previous, *next;
    byte lists[0x18];
    Set* outside;
    byte pad2[12];
    int id;
    unsigned flags;
};
extern "C"
{
    extern Facet *cursor_14D4114D8, *tail_14D4114D0, *head_14D4114C8;
    extern int narrow_14D4111F8, trace_14D410B54, distances_14D4117A8;
    extern int randomOutside_14D410CA0, virtualMemory_14D410CFC, good_14D410BB8;
    extern int seed_14171D11C, total_14D411530;
    extern double threshold_14D410AF0;
    extern void* errors_14D4114A8;
    void FreeSet_140584010(Set**);
    void DistPlane_14055B4F0(double*, Facet*, double*);
    int PointId_14057D980(double*);
    int Print_1401DBCB0(void*, const char*, ...);
    void Remove_14057DA10(Facet*);
    void Prepend_1405833F0(Facet*, Facet**);
    void Select_140581390();
    int Size_1405845C0(Set*);
    double Floor_141201798(double);
    double* Erase_140583EF0(Set*, int);
    void Error_14058A1C0(const char*, ...);
    __declspec(noreturn) void Stop_140588280(int, Facet*, void*);
}
static_assert(offsetof(Facet, outside) == 0x58, "outside set offset");
static_assert(offsetof(Facet, flags) == 0x70, "facet flags offset");

// A full set uses its final null pointer as a zero size tag.
// Otherwise the last slot records the live entry count plus one.
static FORCEINLINE int Count(Set* s)
{
    int n = s->entries[s->capacity].size;
    return n ? n - 1 : s->capacity;
}

static FORCEINLINE double* Pop(Set* s)
{
    if (!s || !s->entries[0].point)
        return nullptr;
    int capacity = s->capacity;
    Entry* last = &s->entries[capacity];
    int count = last->size;
    Entry* e;
    double* result;
    if (count)
    {
        e = s->entries + count - 2;
        result = e->point;
        e->point = nullptr;
        --last->size;
        return result;
    }
    e = s->entries + s->capacity - 1;
    result = e->point;
    e->point = nullptr;
    last->size = capacity;
    return result;
}

static FORCEINLINE void RemovePoint(Set* outside, double* target)
{
    if (!outside)
        return;
    Entry* end = outside->entries;
    while (auto* p = PointerOps::ThroughCarry(end->point))
    {
        if (p == target)
        {
            Erase_140583EF0(outside, int(end - outside->entries));
            break;
        }
        ++end;
    }
}

static FORCEINLINE void Furthest(Facet* f)
{
    double distance;
    double* farthest = nullptr;
    double best = -DBL_MAX;
    double* point;
    Entry* entry = f->outside->entries;
    while ((point = entry++->point) != nullptr)
    {
        DistPlane_14055B4F0(point, f, &distance);
        ++distances_14D4117A8;
        if (distance > best)
        {
            farthest = point;
            best = distance;
        }
    }
    Set* outside = f->outside;
    if (farthest)
    {
        // The scan ends on the null sentinel. The deletion search leaves the set in order.
        RemovePoint(outside, point);
        f->furthest = best;
    }
    f->flags &= ~0x20000u;
    // The diagnostic uses the terminating point, for which PointId returns -3.
    if (trace_14D410B54 >= 3)
        Print_1401DBCB0(errors_14D4114A8, "qh_furthestout: p%d is furthest outside point of f%d\n",
                        PointId_14057D980(point), f->id);
}

static FORCEINLINE double RandomFraction()
{
    // Compute the Park-Miller recurrence with unsigned intermediate products.
    int seed = seed_14171D11C;
    int value = int(unsigned(seed) * 16807u - unsigned(seed / 127773) * 2147483647u);
    if (value > 0)
        seed_14171D11C = value;
    else
        seed_14171D11C = value + 2147483647;
    return double(seed_14171D11C) / 2147483647.;
}

// @decomp va=0x140559740 symbol=HullOutside_140559740 status=cleaned name=qh_nextfurthest subsys=physics
extern "C" DECOMP_NOINLINE double* HullOutside_140559740(Facet** out)
{
    Facet* f;
    while ((f = cursor_14D4114D8) != tail_14D4114D0)
    {
        if (!f->outside)
        {
            cursor_14D4114D8 = f->next;
            continue;
        }
        if (!Count(f->outside))
        {
            FreeSet_140584010(&f->outside);
            cursor_14D4114D8 = f->next;
            continue;
        }
        if (narrow_14D4111F8)
        {
            if (f->flags & 0x20000)
                Furthest(f);
            if (f->furthest < threshold_14D410AF0)
            {
                cursor_14D4114D8 = f->next;
                continue;
            }
        }
        if (randomOutside_14D410CA0)
        {
            int excluded = IndexOps::ThroughCarry(0);
            if (narrow_14D4111F8)
                for (f = head_14D4114C8; f && f->next; f = f->next)
                {
                    if (f == cursor_14D4114D8)
                        break;
                    if (f->outside)
                        excluded += Size_1405845C0(f->outside);
                }
            int total = total_14D411530;
            double fraction = RandomFraction();
            int index = int(Floor_141201798((total - excluded) * fraction));
            if ((f = cursor_14D4114D8) != nullptr)
            {
                for (; f && f->next; f = f->next)
                {
                    Set* set = f->outside;
                    if (!set)
                        continue;
                    int size = Count(set);
                    if (!size)
                        FreeSet_140584010(&f->outside);
                    else if (size > index)
                    {
                        *out = f;
                        return Erase_140583EF0(set, index);
                    }
                    else
                        index -= size;
                }
                total = total_14D411530;
            }
            Error_14058A1C0("qhull internal error (qh_nextfurthest): num_outside %d is too low\nby at least "
                            "%d, or a random real %g >= 1.0\n",
                            total, index + 1, fraction);
            Stop_140588280(5, nullptr, nullptr);
        }
        if (!virtualMemory_14D410CFC)
        {
            if (good_14D410BB8)
            {
                Select_140581390();
                f = cursor_14D4114D8;
            }
            Set* next = f->outside;
            *out = f;
            return Pop(next);
        }
        f = tail_14D4114D0->previous;
        if (double* point = Pop(f->outside))
        {
            *out = f;
            return point;
        }
        if (f->outside)
            FreeSet_140584010(&f->outside);
        Remove_14057DA10(f);
        Prepend_1405833F0(f, &head_14D4114C8);
    }
    return nullptr;
}
} // namespace HullOutside
