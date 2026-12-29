// Physics (QHull): counts facets and simple facets across a hull facet set.
#include <emmintrin.h>
#include "tier0/platform.h"

namespace
{
struct Set
{
    int capacity, pad;
    void* entries[1];
};
struct Facet
{
    byte pad[0x38];
    Facet* next;
    Set* vertices;
    Set* ridges;
    Set* neighbors;
    Set* outside;
    Set* coplanar;
    int visit, id;
    unsigned flags;
};

extern "C" int qh_visible_14D411588;
extern "C" unsigned qh_visit_id;
extern "C" int SkipFacet_1405726D0(Facet*);
extern "C" int SetSize_1405845C0(Set*);

__forceinline void CountFacet(Facet* f, int all, int& count, int& simple, int& ridges, int& neighbors, int& coplanar)
{
    if (((f->flags & 0x400) && qh_visible_14D411588) || (!all && SkipFacet_1405726D0(f)))
    {
        f->visit = 0;
        return;
    }
    f->visit = ++count;
    neighbors += SetSize_1405845C0(f->neighbors);
    if (f->flags & 0x1000)
        ++simple;
    else
        ridges += SetSize_1405845C0(f->ridges);
    if (f->coplanar)
        coplanar += SetSize_1405845C0(f->coplanar);
}
}

// @decomp va=0x140567660 symbol=CountFacets_140567660 status=cleaned name=CountFacets subsys=physics
extern "C" DECOMP_NOINLINE void CountFacets_140567660(Facet* list, Set* facets, int all, int* volatile outCount, int* volatile outSimple, int* outNeighbors, int* outRidges, int* outCoplanar)
{
    int count = 0, simple = 0, ridges = 0, neighbors = 0, coplanar = 0;
    for (Facet* f = list; f && f->next; f = f->next)
        CountFacet(f, all, count, simple, ridges, neighbors, coplanar);
    if (facets)
    {
        void** it = facets->entries;
        while (Facet* f = static_cast<Facet*>(*it))
        {
            ++it;
            CountFacet(f, all, count, simple, ridges, neighbors, coplanar);
        }
    }

    // Keep the first output pointer live across the visit counter update.
    const __m128i address = _mm_cvtsi64_si128(reinterpret_cast<__int64>(outCount));
    volatile int* result = reinterpret_cast<int*>(_mm_cvtsi128_si64(address));
    unsigned visit = qh_visit_id + count + 1;
    *result = count;
    qh_visit_id = visit;
    *outSimple = simple;
    *outNeighbors = neighbors;
    *outRidges = ridges;
    *outCoplanar = coplanar;
}
