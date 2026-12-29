// Qhull: replaces a vertex reference in a ridge, deleting the ridge if both endpoints match.
#include <intrin.h>
#include <stdlib.h>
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

struct Vertex
{
    Vertex* next;
    byte pad[24];
    unsigned visit;
    unsigned flags;
};
extern "C" Set* SetTemp_140584640(int);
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
extern "C" int qh_deleted_14D411870;
extern "C" void* qhmem_ferr;
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" __declspec(noreturn) void QHullError_140588280(int, void*, void*);
extern "C" void PrintSet_140584480(void*, const char*, Set*);
extern "C" void Insert_140583AB0(Set**, int, void*);
extern "C" void DeleteRidge_140580430(Ridge*);

__forceinline int Find(Set* set, Vertex* v)
{
    int size = *reinterpret_cast<int*>(&set->entries[set->capacity]);
    int count = size ? size - 1 : set->capacity;
    if (count <= set->capacity)
    {
        void** it = set->entries;
        for (int i = 0; i < count; ++i)
            if (*it++ == v)
                return i;
    }
    return -1;
}

__forceinline void RemoveNth(Set* set, int index)
{
    int* size = reinterpret_cast<int*>(&set->entries[set->capacity]);
    if (index < 0 || (*size && index >= *size - 1) || index >= set->capacity)
    {
        QHullPrint_14058a1c0("qhull internal error (qh_setaddnth): nth %d is out-of-bounds for set:\n", index);
        PrintSet_140584480(qhmem_ferr, "", set);
        QHullError_140588280(5, nullptr, nullptr);
    }
    void** it = set->entries + index;
    void** next = it + 1;
    while ((*it++ = *next++) != nullptr)
    {
    }
    if (!(*size)--)
        *size = set->capacity;
}

__forceinline void CopyNonConvex(Ridge* r)
{
    Facet* top = r->top;
    Facet* bottom = r->bottom;
    if (top->ridges)
    {
        void** it = top->ridges->entries;
        while (Ridge* other = static_cast<Ridge*>(*it))
        {
            ++it;
            Facet* n = other->top == top ? other->bottom : other->top;
            if (bottom == n && other != r)
            {
                other->flags |= 0x4000000;
                if (qh_IStracing >= 4)
                    qh_fprintf(qh_ferr, "qh_copynonconvex: moved nonconvex flag from r%d to r%d\n", r->flags & 0xffffff, other->flags & 0xffffff);
                break;
            }
        }
    }
}
}

// @decomp va=0x14057a540 symbol=qh_renameridgevertex status=cleaned name=qh_renameridgevertex subsys=physics
extern "C" DECOMP_NOINLINE void qh_renameridgevertex(Ridge* r, Vertex* oldVertex, Vertex* newVertex)
{
    int index = 0;
    int oldIndex = Find(r->vertices, oldVertex);
    RemoveNth(r->vertices, oldIndex);
    if (r->vertices)
    {
        void** it = r->vertices->entries;
        while (Vertex* v = static_cast<Vertex*>(*it))
        {
            ++it;
            if (v == newVertex)
            {
                ++qh_deleted_14D411870;
                if (r->flags & 0x4000000)
                    CopyNonConvex(r);
                DeleteRidge_140580430(r);
                if (qh_IStracing >= 2)
                    qh_fprintf(qh_ferr, "qh_renameridgevertex: ridge r%d deleted.  It contained both v%d and v%d\n",
                               r->flags & 0xffffff, oldVertex->flags & 0xffffff, newVertex->flags & 0xffffff);
                return;
            }
            if ((v->flags & 0xffffff) < (newVertex->flags & 0xffffff))
                break;
            ++index;
        }
    }
    Insert_140583AB0(&r->vertices, index, newVertex);
    if (abs(oldIndex - index) & 1)
    {
        if (qh_IStracing >= 3)
            qh_fprintf(qh_ferr, "qh_renameridgevertex: swapped the top and bottom of ridge r%d\n", r->flags & 0xffffff);
        Facet* top = r->top;
        r->top = r->bottom;
        r->bottom = top;
    }
}
