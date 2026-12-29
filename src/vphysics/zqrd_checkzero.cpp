// Qhull: verifies whether facets are clearly convex or require pre-merging.
#include <float.h>
// @decomp-flags /fp:precise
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
    byte pad[0x10];
    double offset;
    double* normal;
    double area;
    double* center;
    Facet* previous;
    Facet* next;
    Set* vertices;
    Set* ridges;
    Set* neighbors;
    byte pad2[0x14];
    int id;
    unsigned flags;
};
struct Vertex
{
    byte pad[0x10];
    double* point;
    Set* neighbors;
    unsigned visit, flags;
};
extern "C" int qh_IStracing, qh_exact_14D410B78, qh_zero_14D4115D0, qh_checks_14D4118C8;
extern "C" unsigned qh_vertex_visit_14D4115CC;
extern "C" Facet* qh_list_14D4114C8;
extern "C" Facet* qh_newfacet_14D4114E0;
extern "C" double qh_round_14D4111A8;
extern "C" void* qh_ferr;
extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" void DistPlane_14055B4F0(double*, Facet*, double*);
}

// @decomp va=0x1405733a0 symbol=qh_checkzero status=cleaned name=qh_checkzero subsys=physics
extern "C" DECOMP_NOINLINE int qh_checkzero(int all)
{
    Facet* list;
    if (all)
        list = qh_list_14D4114C8;
    else
    {
        list = qh_newfacet_14D4114E0;
        if (list) for (Facet* f = list; f && f->next; f = f->next)
        {
            Facet* first = static_cast<Facet*>(f->neighbors->entries[0]);
            if (!(first->flags & 0x1000) || (f->flags & 0x108000) || !f->normal)
            {
                qh_zero_14D4115D0 = 0;
                if (qh_IStracing >= 2)
                    qh_fprintf(qh_ferr, "qh_checkzero: facet f%d needs pre-merging\n", f->id);
                return 0;
            }
        }
        if (qh_exact_14D410B78 && qh_zero_14D4115D0)
        {
            if (qh_IStracing >= 2)
                qh_fprintf(qh_ferr, "qh_checkzero: skip convexity check until first pre-merge\n");
            return 1;
        }
    }
    Facet* f;
    Facet* n;
    Vertex* v;
    double distance;
    for (f = list; f && f->next; f = f->next)
    {
        ++qh_vertex_visit_14D4115CC;
        int i = 0;
        Facet* horizon = nullptr;
        n = nullptr;
        if (f->neighbors)
        {
            void** it = f->neighbors->entries;
            while ((n = static_cast<Facet*>(*it)) != nullptr)
            {
                ++it;
                if (!i && !all)
                {
                    horizon = n;
                    ++i;
                    continue;
                }
                v = static_cast<Vertex*>(f->vertices->entries[i++]);
                v->visit = qh_vertex_visit_14D4115CC;
                ++qh_checks_14D4118C8;
                DistPlane_14055B4F0(v->point, n, &distance);
                if (distance >= -qh_round_14D4111A8)
                {
                    qh_zero_14D4115D0 = 0;
                    if (!qh_exact_14D410B78 || all || distance > qh_round_14D4111A8)
                        goto fail;
                }
            }
        }
        if (!all && horizon->vertices)
        {
            void** it = horizon->vertices->entries;
            while ((v = static_cast<Vertex*>(*it)) != nullptr)
            {
                ++it;
                if (v->visit != qh_vertex_visit_14D4115CC)
                {
                    ++qh_checks_14D4118C8;
                    DistPlane_14055B4F0(v->point, f, &distance);
                    if (distance >= -qh_round_14D4111A8)
                    {
                        qh_zero_14D4115D0 = 0;
                        if (!qh_exact_14D410B78 || distance > qh_round_14D4111A8)
                            goto fail;
                    }
                    break;
                }
            }
        }
    }
    if (qh_IStracing >= 2)
        qh_fprintf(qh_ferr, "qh_checkzero: testall %d, facets are %s\n", all,
                   qh_exact_14D410B78 && !all ? "not concave, flipped, or duplicate ridged" : "clearly convex");
    return 1;
fail:
    if (qh_IStracing >= 2)
        qh_fprintf(qh_ferr, "qh_checkzero: facet f%d and f%d are not clearly convex.  v%d dist %.2g\n",
                   f->id, n->id, v->flags & 0xffffff, distance);
    return 0;
}

