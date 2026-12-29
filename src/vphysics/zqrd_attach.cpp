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
    byte pad[0x20];
    Facet* cycle;
    byte pad2[0x10];
    Facet* next;
    Set* vertices;
    Set* ridges;
    Set* neighbors;
    Set* outside;
    Set* coplanar;
    unsigned visit;
    int id;
    unsigned flags;
};

extern "C" void SetLarger_1405840D0(Set**);

__forceinline void Append(Set*& result, void* vertex)
{
    if (!vertex)
        return;
    int* size;
    if (!result || !*(size = reinterpret_cast<int*>(&result->entries[result->capacity])))
    {
        SetLarger_1405840D0(&result);
        size = reinterpret_cast<int*>(&result->entries[result->capacity]);
    }
    void** slot = result->entries + *size - 1;
    *slot = vertex;
    ++*size;
    slot[1] = nullptr;
}


struct Ridge
{
    Set* vertices;
    Facet* top;
    Facet* bottom;
    unsigned flags;
};
extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" int qh_IStracing;
extern "C" void* qh_ferr;
extern "C" unsigned qh_visit_id;
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" void* qhmem_ferr_14D4116D0;
extern "C" void PrintSet_140584480(void*, const char*, Set*);
extern "C" __declspec(noreturn) void QHullError_140588280(int, void*, void*);
__forceinline void Replace(Set* set, Facet* old, Facet* replacement)
{
    void** it = set->entries;
    while (*it != old && *it)
        ++it;
    if (!*it)
    {
        QHullPrint_14058a1c0("qhull internal error (qh_setreplace): elem %p not found in set\n", old);
        PrintSet_140584480(qhmem_ferr_14D4116D0, "", set);
        QHullError_140588280(5, nullptr, nullptr);
    }
    *it = replacement;
}
extern "C" Facet* qh_newfacet_14D4114E0;
extern "C" Facet* qh_visible_14D4114E8;
extern "C" int qh_post_14D411588, qh_stats_14D410C68, qh_missing_14D4119C0;
extern "C" void Delete_140583E30(Set*, void*);
extern "C" void DeleteIndex_140583EF0(Set*, int);
extern "C" void FreeSet_140584010(Set**);
extern "C" void qh_memfree(void*, int);
extern "C" void PrintError_140588570(const char*, void*, void*, void*, void*);

static FORCEINLINE bool Match(Set* a, Set* b, int index)
{
    void** i = a->entries;
    void** j = b->entries;
    void** skip = b->entries + index;
    for (;;)
    {
        if (i == a->entries)
            ++i;
        if (j == skip)
            ++j;
        if (!*i)
            return !*j;
        if (*i++ != *j++)
            return false;
    }
}
}

// @decomp va=0x14057b870 symbol=qh_attachnewfacets status=cleaned name=qh_attachnewfacets subsys=physics
extern "C" DECOMP_NOINLINE void qh_attachnewfacets()
{
    qh_post_14D411588 = 1;
    if (qh_IStracing >= 3)
        qh_fprintf(qh_ferr, "qh_attachnewfacets: delete interior ridges\n");
    ++qh_visit_id;
    for (Facet* f = qh_visible_14D4114E8; f && (f->flags & 0x400); f = f->next)
    {
        f->visit = qh_visit_id;
        if (f->ridges)
        {
            void** it = f->ridges->entries;
            while (Ridge* r = static_cast<Ridge*>(*it))
            {
                ++it;
                Facet* n = r->top == f ? r->bottom : r->top;
                if (n->visit == qh_visit_id || (!(n->flags & 0x400) && (n->flags & 0x1000)))
                {
                    if (!(n->flags & 0x400))
                        Delete_140583E30(n->ridges, r);
                    FreeSet_140584010(&r->vertices);
                    qh_memfree(r, 32);
                }
            }
            f->ridges->entries[0] = nullptr;
        }
        f->neighbors->entries[0] = nullptr;
    }
    if (qh_IStracing >= 1)
        qh_fprintf(qh_ferr, "qh_attachnewfacets: attach horizon facets to new facets\n");
    for (Facet* f = qh_newfacet_14D4114E0; f && f->next; f = f->next)
    {
        Facet* h = static_cast<Facet*>(f->neighbors->entries[0]);
        if (h->flags & 0x1000)
        {
            Facet* visible = nullptr;
            if (h->neighbors)
            {
                void** it = h->neighbors->entries;
                while (Facet* n = static_cast<Facet*>(*it))
                {
                    ++it;
                    if (n->flags & 0x400)
                    {
                        if (visible)
                        {
                            if (Match(f->vertices, h->vertices, int(it - 1 - h->neighbors->entries)))
                            {
                                visible = n;
                                break;
                            }
                        }
                        else
                            visible = n;
                    }
                }
            }
            if (!visible)
            {
                QHullPrint_14058a1c0("qhull internal error (qh_attachnewfacets): couldn't find visible facet for horizon f%d of newfacet f%d\n", h->id, f->id);
                PrintError_140588570("ERRONEOUS", h, f, nullptr, nullptr);
                QHullError_140588280(5, nullptr, nullptr);
            }
            visible->cycle = f;
            Replace(h->neighbors, visible, f);
        }
        else
        {
            if (h->neighbors)
            {
                void** it = h->neighbors->entries;
                while (Facet* n = static_cast<Facet*>(*it))
                {
                    ++it;
                    if (n->flags & 0x400)
                    {
                        n->cycle = f;
                        DeleteIndex_140583EF0(h->neighbors, int(it - 1 - h->neighbors->entries));
                        --it;
                    }
                }
            }
            Append(h->neighbors, f);
            Ridge* r = static_cast<Ridge*>(f->ridges->entries[0]);
            if (r->top == h)
                r->bottom = f;
            else
                r->top = f;
        }
    }
    if (qh_stats_14D410C68)
        for (Facet* f = qh_visible_14D4114E8; f && (f->flags & 0x400); f = f->next)
            if (!f->cycle)
                ++qh_missing_14D4119C0;
}
