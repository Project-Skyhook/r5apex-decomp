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

struct Ridge
{
    Set* vertices;
    Facet* top;
    Facet* bottom;
    unsigned flags;
};
extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" int qh_hull_dim, qh_deleted_14D411588;
extern "C" int SetSize_1405845C0(Set*);
extern "C" void PrintRidge_140570CB0(void*, Ridge*);

__forceinline void PrintIds(void* fp, Set* set)
{
    if (set)
    {
        void** it = set->entries;
        while (Ridge* r = static_cast<Ridge*>(*it))
        {
            ++it;
            qh_fprintf(fp, " r%d", r->flags & 0xffffff);
        }
    }
    qh_fprintf(fp, "\n");
}

__forceinline Ridge* Next(Facet* f, Ridge* current)
{
    void* vertex = current->top == f ? current->vertices->entries[1] : current->vertices->entries[0];
    if (f->ridges)
    {
        void** it = f->ridges->entries;
        while (Ridge* r = static_cast<Ridge*>(*it))
        {
            ++it;
            if (r != current && (r->top == f ? r->vertices->entries[0] : r->vertices->entries[1]) == vertex)
                return r;
        }
    }
    return nullptr;
}
}

// @decomp va=0x14056e9b0 symbol=PrintRidges_14056E9B0 status=cleaned name=PrintRidges subsys=physics
extern "C" DECOMP_NOINLINE void PrintRidges_14056E9B0(void* fp, Facet* f)
{
    int count = 0;
    if (!fp)
        return;
    if ((f->flags & 0x400) && qh_deleted_14D411588)
    {
        qh_fprintf(fp, "    - ridges (ids may be garbage):");
        PrintIds(fp, f->ridges);
        return;
    }
    qh_fprintf(fp, "    - ridges:\n");
    if (f->ridges)
    {
        void** it = f->ridges->entries;
        while (Ridge* r = static_cast<Ridge*>(*it))
        {
            ++it;
            r->flags &= ~0x1000000;
        }
    }
    if (qh_hull_dim == 3)
    {
        Ridge* r = static_cast<Ridge*>(f->ridges->entries[0]);
        while (r && !(r->flags & 0x1000000))
        {
            r->flags |= 0x1000000;
            PrintRidge_140570CB0(fp, r);
            ++count;
            r = Next(f, r);
        }
    }
    else if (f->neighbors)
    {
        void** next = f->neighbors->entries;
        while (Facet* n = static_cast<Facet*>(*next))
        {
            ++next;
            if (f->ridges)
            {
                void** it = f->ridges->entries;
                while (Ridge* r = static_cast<Ridge*>(*it))
                {
                    ++it;
                    if ((r->top == f ? r->bottom : r->top) == n)
                    {
                        r->flags |= 0x1000000;
                        PrintRidge_140570CB0(fp, r);
                        ++count;
                    }
                }
            }
        }
    }
    if (count != SetSize_1405845C0(f->ridges))
    {
        qh_fprintf(fp, "     - all ridges:");
        PrintIds(fp, f->ridges);
    }
    if (f->ridges)
    {
        void** it = f->ridges->entries;
        while (Ridge* r = static_cast<Ridge*>(*it))
        {
            ++it;
            if (!(r->flags & 0x1000000))
                PrintRidge_140570CB0(fp, r);
        }
    }
}
