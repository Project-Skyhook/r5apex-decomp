// Physics (QHull): qh_mergecycle_all — merges all cycle facets detected during hull construction.
#include "tier0/platform.h"

namespace
{
struct Set
{
    int capacity, pad;
    void* entries[1];
};
struct Vertex
{
    byte pad[0x24];
    unsigned flags;
};
struct Facet
{
    byte pad[0x18];
    double* normal;
    Facet* cycle;
    byte pad28[0x10];
    Facet* next;
    Set* vertices;
    Set* ridges;
    Set* neighbors;
    byte pad58[0x14];
    unsigned id;
    union
    {
        unsigned flags;
        unsigned merges : 9;
    };
};
extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" int qh_IStracing;
extern "C" void* qh_ferr;
extern "C" int qh_single_14D411B70, qh_max_14D411828, qh_total_14D411830, qh_cycles_14D411838;
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" __declspec(noreturn) void QHullError_140588280(int, void*, void*);
extern "C" __declspec(noreturn) void CycleError_140581430(Facet*);
extern "C" void MergeFacet_140577B50(Facet*, Facet*, void*, void*, int);
extern "C" void MergeCycle_140576830(Facet*, Facet*);
}

// @decomp va=0x140576bf0 symbol=qh_mergecycle_all status=cleaned name=qh_mergecycle_all subsys=physics
extern "C" DECOMP_NOINLINE void qh_mergecycle_all(Facet* list, int* merged)
{
    int cycles = 0, total = 0;
    if (qh_IStracing >= 2)
        qh_fprintf(qh_ferr, "qh_mergecycle_all: begin\n");
    Facet* next;
    for (Facet* f = list; f && f->next; f = next)
    {
        next = f->next;
        if (f->normal)
            continue;
        if (!(f->flags & 0x1000000))
        {
            QHullPrint_14058a1c0("qh_mergecycle_all: f%d without normal\n", f->id);
            QHullError_140588280(5, f, nullptr);
        }
        Facet* horizon = static_cast<Facet*>(f->neighbors->entries[0]);
        if (f->cycle == f)
        {
            ++qh_single_14D411B70;
            void* apex = f->vertices->entries[0];
            if (f->vertices)
            {
                void** it = f->vertices->entries;
                while (Vertex* v = static_cast<Vertex*>(*it))
                {
                    ++it;
                    if (v != apex)
                        v->flags |= 0x4000000;
                }
            }
            horizon->cycle = nullptr;
            MergeFacet_140577B50(f, horizon, nullptr, nullptr, 1);
        }
        else
        {
            int n = 0;
            Facet* prev = f;
            for (Facet* cur = f->cycle; cur; )
            {
                Facet* after = cur->cycle;
                if (cur->flags & 0x2000400)
                    CycleError_140581430(cur);
                cur->flags |= 0x2000000;
                if (cur->normal)
                {
                    prev->cycle = after;
                    cur->cycle = nullptr;
                }
                else
                {
                    prev = cur;
                    ++n;
                }
                cur = cur == f ? nullptr : after;
            }
            do
            {
                if (!(next->flags & 0x2000000))
                    break;
                next = next->next;
            } while (next);
            horizon->cycle = nullptr;
            MergeCycle_140576830(f, horizon);
            int count = horizon->merges + n;
            if (count > 511)
                horizon->merges = 511;
            else
                horizon->merges = count;
            total += n;
            ++qh_cycles_14D411838;
            qh_total_14D411830 += n;
            if (qh_max_14D411828 < n)
                qh_max_14D411828 = n;
        }
        ++cycles;
    }
    if (cycles)
        *merged = 1;
    if (qh_IStracing >= 1)
        qh_fprintf(qh_ferr, "qh_mergecycle_all: merged %d same cycles or facets into coplanar horizons\n", cycles);
}
