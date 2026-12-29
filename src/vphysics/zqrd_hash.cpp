// Physics (QHull): qh_printhashtable — prints entries in the QHull ridge/facet hash table.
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
    unsigned visit, id;
    unsigned flags;
};

struct Vertex
{
    byte pad[0x24];
    unsigned flags;
};

extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" int SetSize_1405845C0(Set*);
extern "C" Set* qh_hash_table;
}

// @decomp va=0x140583490 symbol=qh_printhashtable status=cleaned name=qh_printhashtable subsys=physics
extern "C" DECOMP_NOINLINE void qh_printhashtable(void* fp)
{
    int j = 0, count = 0;
    if (!qh_hash_table)
        return;
    Facet* facet = static_cast<Facet*>(qh_hash_table->entries[0]);
    int size = SetSize_1405845C0(qh_hash_table);
    for (int i = 0; i < size; facet = static_cast<Facet*>(qh_hash_table->entries[++i]))
    {
        if (!facet)
            continue;
        if (facet->neighbors)
        {
            Facet* n = static_cast<Facet*>(facet->neighbors->entries[0]);
            j = 0;
            count = SetSize_1405845C0(facet->neighbors);
            for (; j < count; n = static_cast<Facet*>(facet->neighbors->entries[++j]))
                if (reinterpret_cast<size_t>(n) < 3)
                    break;
        }
        if (j == count)
            continue;
        qh_fprintf(fp, "hash %d f%d ", i, facet->id);
        if (facet->vertices)
        {
            void** it = facet->vertices->entries;
            while (Vertex* v = static_cast<Vertex*>(*it))
            {
                ++it;
                qh_fprintf(fp, "v%d ", v->flags & 0xffffff);
            }
        }
        qh_fprintf(fp, "\n neighbors:");
        if (facet->neighbors)
        {
            Facet* n = static_cast<Facet*>(facet->neighbors->entries[0]);
            j = 0;
            count = SetSize_1405845C0(facet->neighbors);
            for (; j < count; n = static_cast<Facet*>(facet->neighbors->entries[++j]))
            {
                int id = n == reinterpret_cast<Facet*>(2) ? -3 : n == reinterpret_cast<Facet*>(1) ? -2 : n ? int(n->id) : -1;
                qh_fprintf(fp, " %d", id);
            }
        }
        qh_fprintf(fp, "\n");
    }
}
