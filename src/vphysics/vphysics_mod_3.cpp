// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include "tier0/platform.h"
#include <stdlib.h>
#include <emmintrin.h>
#include <string.h>
#include "tier1/utl_buffer_purge.h"

// --- Merged from zqrd_reduce.cpp ---
namespace src_m0 {
// Qhull: removes redundant and shared vertices across newly created facets.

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
    byte pad[8];
    double* point;
    Set* neighbors;
    unsigned visit;
    unsigned flags;
};
extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" __declspec(noreturn) void QHullError_140588280(int, void*, void*);
extern "C" int PointId_14057D980(void*);
extern "C" int SetSize_1405845C0(Set*);
extern "C" Set* PopTemp_140584780();
extern "C" void PushTemp_140584840(Set*);
extern "C" Set* qhmem_tempstack;
extern "C" int qhmem_LASTsize, qhmem_cntquickfree;
extern "C" int* qhmem_indextable;
extern "C" void** qhmem_freelists;
extern "C" void qh_memfree(void*, int);

static FORCEINLINE void FreeTemp(Set* set)
{
    Set* last = PopTemp_140584780();
    if (last != set)
    {
        PushTemp_140584840(last);
        QHullPrint_14058a1c0("qhull internal error (qh_settempfree): set %p (size %d) was not last temporary allocated (depth %d, set %p, size %d)\n",
                             set, SetSize_1405845C0(set), SetSize_1405845C0(qhmem_tempstack) + 1, last, SetSize_1405845C0(last));
        QHullError_140588280(5, nullptr, nullptr);
    }
    int bytes = set->capacity * 8 + 16;
    if (bytes <= qhmem_LASTsize)
    {
        ++qhmem_cntquickfree;
        void** slot = &qhmem_freelists[qhmem_indextable[bytes]];
        *reinterpret_cast<void**>(set) = *slot;
        *slot = set;
    }
    else
        qh_memfree(set, bytes);
}
extern "C" int qh_IStracing, qh_hull_dim, qh_merge_14D410B98;
extern "C" void* qh_ferr;
extern "C" Facet* qh_newfacet_14D4114E0;
extern "C" Vertex* qh_newvertex_14D411520;
extern "C" int MergeDegenerate_140576190();
extern "C" int qh_remove_extravertices(Facet*);
extern "C" Vertex* qh_rename_sharedvertex(Vertex*, Facet*);
extern "C" Set* Intersections_1405797F0(Vertex*);
extern "C" Set* VertexRidges_14057B550(Vertex*);
extern "C" Vertex* FindNew_140573E30(Vertex*, Set*, Set*);
extern "C" void qh_renamevertex(Vertex*, Vertex*, Set*, Facet*, Facet*);

__forceinline Vertex* Redundant(Vertex* v)
{
    if (qh_hull_dim < 4)
        return nullptr;
    if (qh_IStracing >= 3)
        qh_fprintf(qh_ferr, "qh_redundant_vertex: check if v%d can be renamed\n", v->flags & 0xffffff);
    Set* vertices = Intersections_1405797F0(v);
    if (!vertices)
        return nullptr;
    Set* ridges = VertexRidges_14057B550(v);
    Vertex* replacement = FindNew_140573E30(v, vertices, ridges);
    if (replacement)
        qh_renamevertex(v, replacement, ridges, nullptr, nullptr);
    if (ridges)
        FreeTemp(ridges);
    FreeTemp(vertices);
    return replacement;
}
}

// @decomp va=0x140579ac0 symbol=qh_reducevertices status=cleaned name=qh_reducevertices subsys=physics
extern "C" DECOMP_NOINLINE int qh_reducevertices()
{
    int shared = 0, redundant = 0;
    if (qh_hull_dim == 2)
        return 0;
    int degenerate = 0;
    if (MergeDegenerate_140576190())
        degenerate = 1;
restart:
    for (Facet* f = qh_newfacet_14D4114E0; f && f->next; f = f->next)
    {
        if (f->flags & 0x10000000)
        {
            if (!qh_merge_14D410B98)
                f->flags &= ~0x10000000;
            qh_remove_extravertices(f);
        }
    }
    if (!qh_merge_14D410B98)
        return 0;
    for (Facet* f = qh_newfacet_14D4114E0; f && f->next; f = f->next)
    {
        if (f->flags & 0x10000000)
        {
            f->flags &= ~0x10000000;
            if (f->vertices)
            {
                void** it = f->vertices->entries;
                while (Vertex* v = static_cast<Vertex*>(*it))
                {
                    ++it;
                    if ((v->flags & 0x4000000) && qh_rename_sharedvertex(v, f))
                    {
                        ++shared;
                        --it;
                    }
                }
            }
        }
    }
    for (Vertex* v = qh_newvertex_14D411520; v && v->next; v = v->next)
    {
        if ((v->flags & 0x4000000) && !(_mm_cvtsi128_si32(_mm_cvtsi32_si128(v->flags)) & 0x8000000))
        {
            v->flags &= ~0x4000000;
            if (Redundant(v))
            {
                ++redundant;
                if (MergeDegenerate_140576190())
                {
                    degenerate = 1;
                    goto restart;
                }
            }
        }
    }
    if (qh_IStracing >= 1)
        qh_fprintf(qh_ferr, "qh_reducevertices: renamed %d shared vertices and %d redundant vertices. Degen? %d\n",
                   shared, redundant, degenerate);
    return degenerate;
}
} // namespace src_m0

// --- Merged from zqrd_redundant.cpp ---
namespace src_m1 {
// Qhull: tests neighbors of a facet for degeneracy or containment relative to a deleted facet.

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


struct Vertex
{
    byte pad[0x20];
    unsigned visit;
};
extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" int qh_IStracing;
extern "C" void* qh_ferr;
extern "C" unsigned qh_vertex_visit_14D4115CC;
extern "C" int qh_hull_dim, qhmem_cntquick;
extern "C" int* qhmem_indextable;
extern "C" void** qhmem_freelists;
extern "C" void* qh_memalloc(int);
extern "C" int SetSize_1405845C0(Set*);
extern "C" Set* qh_degen_14D4115E0;
extern "C" void Insert_140583AB0(Set**, int, void*);
extern "C" void Append_140583BA0(Set**, void*);
struct Merge
{
    double angle;
    Facet* first;
    Facet* second;
    int type;
};
__forceinline Merge* MakeMerge(Facet* a, Facet* b, int type)
{
    __int64 index = qhmem_indextable[sizeof(Merge)];
    void** table = qhmem_freelists;
    Merge* m = static_cast<Merge*>(table[_mm_cvtsi128_si64(_mm_cvtsi64_si128(index))]);
    if (m)
    {
        ++qhmem_cntquick;
        table[index] = *static_cast<void**>(table[index]);
    }
    else
        m = static_cast<Merge*>(qh_memalloc(sizeof(Merge)));
    m->first = a;
    m->second = b;
    m->type = type;
    return m;
}

__forceinline Merge* Last(Set* set)
{
    if (!set)
        return nullptr;
    int size = *reinterpret_cast<int*>(&set->entries[set->capacity]);
    if (!size)
        return static_cast<Merge*>(set->entries[set->capacity - 1]);
    if (size > 1)
        return static_cast<Merge*>(set->entries[size - 2]);
    return nullptr;
}

template<bool direct>
__forceinline void TestFacet(Facet* f, Facet* parent)
{
    int count = SetSize_1405845C0(f->neighbors);
    if (count < qh_hull_dim)
    {
        if (!(f->flags & 0x60000000))
        {
            Merge* m = MakeMerge(f, f, 6);
            f->flags |= 0x20000000;
            Merge* last = Last(qh_degen_14D4115E0);
            if (last && last->type != 6)
                Insert_140583AB0(&qh_degen_14D4115E0, 0, m);
            else if (direct)
                Append(qh_degen_14D4115E0, m);
            else
                Append_140583BA0(&qh_degen_14D4115E0, m);
        }
        if (qh_IStracing >= 2)
        {
            if (direct)
                qh_fprintf(qh_ferr, "qh_degen_redundant_neighbors: f%d is degenerate with %d neighbors.  Neighbor of f%d.\n",
                           f->id, count, parent->id);
            else
                qh_fprintf(qh_ferr, "qh_degen_redundant_neighbors: f%d is degenerate with %d neighbors.\n", f->id, count);
        }
    }
}
}

// @decomp va=0x1405739f0 symbol=qh_degen_redundant_neighbors status=cleaned name=qh_degen_redundant_neighbors subsys=physics
extern "C" DECOMP_NOINLINE void qh_degen_redundant_neighbors(Facet* f, Facet* deleted)
{
    if (qh_IStracing >= 4)
        qh_fprintf(qh_ferr, "qh_degen_redundant_neighbors: test neighbors of f%d with delfacet f%d\n",
                   f->id, deleted ? deleted->id : -1);
    TestFacet<false>(f, nullptr);
    Facet* source = deleted ? deleted : f;
    ++qh_vertex_visit_14D4115CC;
    if (f->vertices)
    {
        void** it = f->vertices->entries;
        while (Vertex* v = static_cast<Vertex*>(*it))
        {
            ++it;
            v->visit = qh_vertex_visit_14D4115CC;
        }
    }
    if (source->neighbors)
    {
        void** it = source->neighbors->entries;
        while (Facet* n = static_cast<Facet*>(*it))
        {
            ++it;
            if (n == f)
                continue;
            if (n->vertices)
            {
                void** vertex = n->vertices->entries;
                while (Vertex* v = static_cast<Vertex*>(*vertex))
                {
                    ++vertex;
                    if (v->visit != qh_vertex_visit_14D4115CC)
                        goto next_neighbor;
                }
            }
            if (!(n->flags & 0x40000000))
            {
                Merge* m = MakeMerge(n, f, 7);
                n->flags |= 0x40000000;
                Append(qh_degen_14D4115E0, m);
            }
            if (qh_IStracing >= 2)
                qh_fprintf(qh_ferr, "qh_degen_redundant_neighbors: f%d is contained in f%d.  merge\n", n->id, f->id);
        next_neighbor:;
        }
    }
    if (source->neighbors)
    {
        void** it = source->neighbors->entries;
        while (Facet* n = static_cast<Facet*>(*it))
        {
            ++it;
            if (n != f)
                TestFacet<true>(n, f);
        }
    }
}
} // namespace src_m1

// --- Merged from zqrd_rename.cpp ---
namespace src_m2 {
// Qhull: replaces a vertex reference in a ridge, deleting the ridge if both endpoints match.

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
} // namespace src_m2

// --- Merged from zqrd_ridgehash.cpp ---
namespace src_m3 {
// Physics (QHull): finds a matching ridge entry in the ridge hash table.

namespace
{
struct Set
{
    int capacity, pad;
    void* entries[1];
};
struct Ridge
{
    Set* vertices;
};

extern "C" int qh_hull_dim, qh_lookup_14D4119A8, qh_compare_14D4119B0;
extern "C" __declspec(noalias) int HashVertices_14057C1D0(int, Set*, int, int, void*);

static FORCEINLINE bool MatchVertices(Set* first, Set* second, void* skip, void* other)
{
    int skipped = 0;
    void** a = first->entries;
    void** b = second->entries;
    for (;;)
    {
        if (*a == skip)
        {
            ++a;
            ++skipped;
        }
        if (other)
        {
            if (*b == other)
            {
                ++b;
                ++skipped;
            }
        }
        else if (*a != *b)
        {
            other = *b++;
            ++skipped;
            if (!other)
                return false;
        }
        if (!*a)
            return skipped == 2 && !*b;
        if (*a++ != *b++)
            return false;
    }
}
}

// @decomp va=0x1405756a0 symbol=FindMatchingRidge_1405756A0 status=cleaned name=FindMatchingRidge subsys=physics
extern "C" DECOMP_NOINLINE Ridge* FindMatchingRidge_1405756A0(Set* table, int size, Ridge* ridge, void* skip, void* other, int* __restrict slot)
{
    ++qh_lookup_14D4119A8;
    *slot = 0;
    int i = HashVertices_14057C1D0(size, ridge->vertices, qh_hull_dim - 1, 0, skip);
    while (Ridge* entry = static_cast<Ridge*>(table->entries[i]))
    {
        if (entry == ridge)
            *slot = -1;
        else
        {
            ++qh_compare_14D4119B0;
            if (MatchVertices(ridge->vertices, entry->vertices, skip, other))
                return entry;
        }
        if (++i == size)
            i = 0;
    }
    if (!*slot)
        *slot = i;
    return nullptr;
}
} // namespace src_m3

// --- Merged from zqrd_sharedvertex.cpp ---
namespace src_m4 {
// Qhull: resolves a pinched vertex shared between two facets by renaming where valid.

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
    byte pad[8];
    double* point;
    Set* neighbors;
    unsigned visit;
    unsigned flags;
};
extern "C" Set* SetTemp_140584640(int);
extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" __declspec(noreturn) void QHullError_140588280(int, void*, void*);
extern "C" int PointId_14057D980(void*);
extern "C" int SetSize_1405845C0(Set*);
extern "C" Set* PopTemp_140584780();
extern "C" void PushTemp_140584840(Set*);
extern "C" Set* qhmem_tempstack;
extern "C" int qhmem_LASTsize, qhmem_cntquickfree;
extern "C" int* qhmem_indextable;
extern "C" void** qhmem_freelists;
extern "C" void qh_memfree(void*, int);

static FORCEINLINE void FreeTemp(Set* set)
{
    Set* last = PopTemp_140584780();
    if (last != set)
    {
        PushTemp_140584840(last);
        QHullPrint_14058a1c0("qhull internal error (qh_settempfree): set %p (size %d) was not last temporary allocated (depth %d, set %p, size %d)\n",
                             set, SetSize_1405845C0(set), SetSize_1405845C0(qhmem_tempstack) + 1, last, SetSize_1405845C0(last));
        QHullError_140588280(5, nullptr, nullptr);
    }
    int bytes = set->capacity * 8 + 16;
    if (bytes <= qhmem_LASTsize)
    {
        ++qhmem_cntquickfree;
        void** slot = &qhmem_freelists[qhmem_indextable[bytes]];
        *reinterpret_cast<void**>(set) = *slot;
        *slot = set;
    }
    else
        qh_memfree(set, bytes);
}
__forceinline void Remove(Set* set, Vertex* vertex)
{
    if (!set)
        return;
    void** it = set->entries;
    while (*it != vertex && *it)
        ++it;
    if (!*it)
        return;
    int* size = reinterpret_cast<int*>(&set->entries[set->capacity]);
    if (!(*size)--)
        *size = set->capacity;
    void** last = set->entries + *size - 1;
    *it = *last;
    *last = nullptr;
}

extern "C" int qh_hull_dim, qh_setsize_14D4114C0, qh_IStracing, qh_shared_14D4119E0;
extern "C" unsigned qh_visit_id;
extern "C" void* qh_ferr;
extern "C" Set* SetTemp_140584640(int);
extern "C" void PrintError_140588570(const char*, void*, void*, void*, void*);
extern "C" __declspec(noalias) void VertexRidges_14057B670(Vertex*, Facet*, Set**);
extern "C" Set* Intersect_140583890(Set*, Set*);
extern "C" Vertex* FindNew_140573E30(Vertex*, Set*, Set*);
extern "C" void RenameVertex_14057A7E0(Vertex*, Vertex*, Set*, Facet*, Facet*);
}

// @decomp va=0x14057a140 symbol=qh_rename_sharedvertex status=cleaned name=qh_rename_sharedvertex subsys=physics
extern "C" DECOMP_NOINLINE Vertex* qh_rename_sharedvertex(Vertex* v, Facet* f)
{
    Facet* other = nullptr;
    if (SetSize_1405845C0(v->neighbors) == 2)
    {
        other = static_cast<Facet*>(v->neighbors->entries[0]);
        if (other == f)
            other = static_cast<Facet*>(v->neighbors->entries[1]);
    }
    else
    {
        if (qh_hull_dim == 3)
            return nullptr;
        ++qh_visit_id;
        if (f->neighbors)
        {
            void** it = f->neighbors->entries;
            while (Facet* n = static_cast<Facet*>(*it))
            {
                ++it;
                n->visit = qh_visit_id;
            }
        }
        if (v->neighbors)
        {
            void** it = v->neighbors->entries;
            while (Facet* n = static_cast<Facet*>(*it))
            {
                ++it;
                if (n->visit == qh_visit_id)
                {
                    if (other)
                        return nullptr;
                    other = n;
                }
            }
        }
        if (!other)
        {
            QHullPrint_14058a1c0("qhull internal error (qh_rename_sharedvertex): v%d's neighbors not in f%d\n", v->flags & 0xffffff, f->id);
            PrintError_140588570("ERRONEOUS", f, nullptr, nullptr, v);
            QHullError_140588280(5, nullptr, nullptr);
        }
    }
    Set* ridges = SetTemp_140584640(qh_setsize_14D4114C0);
    other->visit = ++qh_visit_id;
    if (f->ridges)
        VertexRidges_14057B670(v, f, &ridges);
    else
        f->visit = qh_visit_id - 1;
    if (qh_IStracing >= 2)
        qh_fprintf(qh_ferr, "qh_rename_sharedvertex: p%d (v%d) is shared by f%d (%d ridges) and f%d\n",
                   PointId_14057D980(v->point), v->flags & 0xffffff, f->id, SetSize_1405845C0(ridges), other->id);
    ++qh_shared_14D4119E0;
    Set* vertices = Intersect_140583890(f->vertices, other->vertices);
    Remove(vertices, v);
    PushTemp_140584840(vertices);
    Vertex* replacement = FindNew_140573E30(v, vertices, ridges);
    if (replacement)
        RenameVertex_14057A7E0(v, replacement, ridges, f, other);
    if (vertices)
        FreeTemp(vertices);
    if (ridges)
        FreeTemp(ridges);
    return replacement;
}
} // namespace src_m4

// --- Merged from zqrd_simp.cpp ---
namespace src_m5 {
// Physics (QHull): qh_makenew_simplicial — creates simplicial replacement facets from horizon ridges.

namespace
{
struct Vertex
{
    byte pad[0x24];
    unsigned id : 24;
};
struct Facet;
struct FacetSet { int capacity, pad; Facet* entries[1]; };
struct VertexSet { int capacity, pad; Vertex* entries[1]; };
struct Facet
{
    byte pad[0x20];
    Facet* cycle;
    byte reserved[0x28];
    FacetSet* neighbors;
    byte reserved58[0x14];
    int id;
    unsigned flags;
};
extern "C" __declspec(noalias) VertexSet* MatchVertices_14057C040(Facet*, Facet*, int*, int*);
extern "C" Facet* MakeFacet_14057C300(VertexSet*, int, Facet*);
extern "C" int qh_PREmerge_14D410BC0, qh_MERGEexact_14D410B78, qh_ONLYgood_14D410BB0, qh_IStracing;
extern "C" void* qh_ferr;
extern "C" int qh_fprintf(void*, const char*, ...);
}

// @decomp va=0x14057c820 symbol=qh_makenew_simplicial status=cleaned name=qh_makenew_simplicial subsys=physics
extern "C" DECOMP_NOINLINE Facet* qh_makenew_simplicial(Facet* visible, Vertex* apex, int* count)
{
    Facet* result = nullptr;
    int skipHorizon = 0, skipVisible = 0;
    Facet** it = visible->neighbors->entries;
    while (Facet* horizon = *it)
    {
        ++it;
        if (horizon->flags & 0x2400)
            continue;
        VertexSet* vertices = MatchVertices_14057C040(horizon, visible, &skipHorizon, &skipVisible);
        vertices->entries[0] = apex;
        int flip = (skipVisible ^ skipHorizon) & 1;
        int top = (horizon->flags & 0x800) ? (skipHorizon & 1) : !(skipHorizon & 1);
        result = MakeFacet_14057C300(vertices, top, horizon);
        ++*count;
        if ((horizon->flags & 0x800000) && (qh_PREmerge_14D410BC0 || qh_MERGEexact_14D410B78))
        {
            result->flags |= 0x1000000;
            result->cycle = result;
        }
        if (!qh_ONLYgood_14D410BB0)
            horizon->neighbors->entries[skipHorizon] = result;
        if (qh_IStracing >= 4)
            qh_fprintf(qh_ferr, "qh_makenew_simplicial: create facet f%d top %d from v%d and horizon f%d skip %d top %d and visible f%d skip %d, flip? %d\n",
                       result->id, top, apex->id, horizon->id, skipHorizon,
                       (horizon->flags >> 11) & 1, visible->id, skipVisible, flip);
    }
    return result;
}
} // namespace src_m5

// --- Merged from zqrd_simplex.cpp ---
namespace src_m6 {
// Physics (QHull): qh_createsimplex — initializes the starting simplex facets from seed vertices.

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
};
extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" __declspec(noreturn) void QHullError_140588280(int, void*, void*);
extern "C" int SetSize_1405845C0(Set*);
extern "C" Set* PopTemp_140584780();
extern "C" void PushTemp_140584840(Set*);
extern "C" Set* qhmem_tempstack;
extern "C" int qhmem_LASTsize, qhmem_cntquickfree;
extern "C" int* qhmem_indextable;
extern "C" void** qhmem_freelists;
extern "C" void qh_memfree(void*, int);

static FORCEINLINE void FreeTemp(Set* set)
{
    Set* last = PopTemp_140584780();
    if (last != set)
    {
        PushTemp_140584840(last);
        QHullPrint_14058a1c0("qhull internal error (qh_settempfree): set %p (size %d) was not last temporary allocated (depth %d, set %p, size %d)\n",
                             set, SetSize_1405845C0(set), SetSize_1405845C0(qhmem_tempstack) + 1, last, SetSize_1405845C0(last));
        QHullError_140588280(5, nullptr, nullptr);
    }
    int bytes = set->capacity * 8 + 16;
    if (bytes <= qhmem_LASTsize)
    {
        ++qhmem_cntquickfree;
        void** slot = &qhmem_freelists[qhmem_indextable[bytes]];
        *reinterpret_cast<void**>(set) = *slot;
        *slot = set;
    }
    else
        qh_memfree(set, bytes);
}
extern "C" Set* SetTemp_140584640(int);
extern "C" __declspec(noalias) void SetLarger_1405840D0(Set**);

__forceinline void Append(Set*& result, Facet* facet)
{
    int* size;
    if (!result || !*(size = reinterpret_cast<int*>(&result->entries[result->capacity])))
    {
        SetLarger_1405840D0(&result);
        size = reinterpret_cast<int*>(&result->entries[result->capacity]);
    }
    void** slot = result->entries + *size - 1;
    *slot = facet;
    ++*size;
    slot[1] = nullptr;
}


extern "C" int qh_hull_dim, qh_IStracing;
struct Counts { int facets, vertices; };
extern "C" Counts qh_counts_14D411528;
extern "C" void* qh_ferr;
extern "C" void* qhmem_ferr;
extern "C" Facet *qh_facet_list, *qh_facet_tail, *qh_newfacet_list;
extern "C" Vertex *qh_vertex_list, *qh_vertex_tail, *qh_newvertex_list;
extern "C" Facet* NewFacet_14057D7C0();
extern "C" Vertex* NewVertex_1405831A0(void*);
extern "C" void AppendFacet_14057B770(Facet*);
extern "C" void AppendVertex_14057B7F0(Vertex*);
extern "C" Set* DeleteNth_140584280(Set*, int, int, int);
extern "C" void PrintSet_140584480(void*, const char*, Set*);

__forceinline void Truncate(Set* set, int size)
{
    if (size < 0 || size > set->capacity)
    {
        QHullPrint_14058a1c0("qhull internal error (qh_settruncate): size %d out of bounds for set:\n", size);
        PrintSet_140584480(qhmem_ferr, "", set);
        QHullError_140588280(5, nullptr, nullptr);
    }
    *reinterpret_cast<int*>(&set->entries[set->capacity]) = size + 1;
    set->entries[size] = nullptr;
}
}

// @decomp va=0x140580150 symbol=qh_createsimplex status=cleaned name=qh_createsimplex subsys=physics
extern "C" DECOMP_NOINLINE void qh_createsimplex(Set* vertices)
{
    int top = 1;
    Set* facets = SetTemp_140584640(qh_hull_dim + 1);
    qh_facet_list = qh_newfacet_list = qh_facet_tail = NewFacet_14057D7C0();
    qh_counts_14D411528.facets = qh_counts_14D411528.vertices = 0;
    qh_vertex_list = qh_newvertex_list = qh_vertex_tail = NewVertex_1405831A0(nullptr);
    if (vertices)
    {
        void** it = vertices->entries;
        Vertex* vertex = static_cast<Vertex*>(*it);
        int size = SetSize_1405845C0(vertices);
        for (int i = 0; i < size; ++i, vertex = static_cast<Vertex*>(*++it))
        {
            Facet* f = NewFacet_14057D7C0();
            f->vertices = DeleteNth_140584280(vertices, size, i, 0);
            f->flags &= ~0x800;
            f->flags |= (top & 1) << 11;
            AppendFacet_14057B770(f);
            f->flags |= 0x200;
            AppendVertex_14057B7F0(vertex);
            Append(facets, f);
            top ^= 1;
        }
    }

    for (Facet* f = qh_newfacet_list; f && f->next; f = f->next)
    {
        int count = 0;
        for (Facet* other = qh_newfacet_list; other && other->next; other = other->next)
            if (other != f)
                f->neighbors->entries[count++] = other;
        Truncate(f->neighbors, qh_hull_dim);
    }
    if (facets)
        FreeTemp(facets);
    if (qh_IStracing >= 1)
        qh_fprintf(qh_ferr, "qh_createsimplex: created simplex\n");
}
} // namespace src_m6

// --- Merged from zqrd_spheres.cpp ---
namespace src_m7 {
// Qhull: writes Geomview sphere instances centered at each vertex in the given set.

extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" int qh_hull_dim, qh_DROPdim;
extern "C" int PointId_14057D980(double*);

namespace
{
static FORCEINLINE void PrintPoint3D(void* fp, double* point)
{
    double coords[4];
    int count = 0;
    for (int i = 0; i < qh_hull_dim; ++i)
    {
        if (qh_hull_dim == 4)
        {
            if (i != qh_DROPdim)
                coords[count++] = point[i];
        }
        else if (i == qh_DROPdim)
            coords[count++] = 0.0;
        else
            coords[count++] = point[i];
    }
    while (count < 3)
        coords[count++] = 0.0;
    for (int i = 0; i < 3; ++i)
        qh_fprintf(fp, "%8.4g ", coords[i]);
    qh_fprintf(fp, " # p%d\n", PointId_14057D980(point));
}

struct Vertex
{
    byte pad[0x10];
    double* point;
    void* neighbors;
    unsigned visit, flags;
};
struct Set
{
    int capacity, pad;
    Vertex* entries[1];
};
extern "C" int qh_printed_14D4115B0;
}

// @decomp va=0x140570d70 symbol=PrintSpheres_140570D70 status=cleaned name=PrintSpheres subsys=physics
extern "C" DECOMP_NOINLINE void PrintSpheres_140570D70(void* fp, Set* vertices, double radius)
{
    if (!fp)
        return;
    ++qh_printed_14D4115B0;
    qh_fprintf(fp, R"geom({appearance {-edge -normal normscale 0} {
INST geom {define vsphere OFF
18 32 48

0 0 1
1 0 0
0 1 0
-1 0 0
0 -1 0
0 0 -1
0.707107 0 0.707107
0 -0.707107 0.707107
0.707107 -0.707107 0
-0.707107 0 0.707107
-0.707107 -0.707107 0
0 0.707107 0.707107
-0.707107 0.707107 0
0.707107 0.707107 0
0.707107 0 -0.707107
0 0.707107 -0.707107
-0.707107 0 -0.707107
0 -0.707107 -0.707107

3 0 6 11
3 0 7 6	
3 0 9 7	
3 0 11 9
3 1 6 8	
3 1 8 14
3 1 13 6
3 1 14 13
3 2 11 13
3 2 12 11
3 2 13 15
3 2 15 12
3 3 9 12
3 3 10 9
3 3 12 16
3 3 16 10
3 4 7 10
3 4 8 7
3 4 10 17
3 4 17 8
3 5 14 17
3 5 15 14
3 5 16 15
3 5 17 16
3 6 13 11
3 7 8 6
3 9 10 7
3 11 12 9
3 14 8 17
3 15 13 14
3 16 12 15
3 17 10 16
} transforms { TLIST
)geom");
    if (vertices)
    {
        Vertex** it = vertices->entries;
        while (Vertex* v = *it)
        {
            ++it;
            qh_fprintf(fp, "%8.4g 0 0 0 # v%d\n 0 %8.4g 0 0\n0 0 %8.4g 0\n", radius, v->flags & 0xffffff, radius, radius);
            PrintPoint3D(fp, v->point);
            qh_fprintf(fp, "1\n");
        }
    }
    qh_fprintf(fp, "}}}\n");
}
} // namespace src_m7

// --- Merged from zqrd_triangles.cpp ---
namespace src_m8 {
// Physics (QHull): prints simplicial ridge triangles for a facet.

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
    byte pad[0x10];
    double* point;
};

extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" unsigned qh_visit_id;
extern "C" int qh_hull_dim, qh_DROPdim, qh_printed_ridges, qh_visible_14D411588;
extern "C" int qh_skip_14D410BE0, qh_good_14D410C70, qh_dots_14D410B24;
extern "C" Set* qh_setnew_delnthsorted(Set*, int, int, int);
extern "C" void PrintRidge_14056F600(void*, Facet*, Facet*, Set*, double*);
extern "C" int qhmem_LASTsize, qhmem_cntquickfree;
extern "C" int* qhmem_indextable;
extern "C" void** qhmem_freelists;
extern "C" void qh_memfree(void*, int);
}

// @decomp va=0x14056dee0 symbol=PrintSimplicialRidges_14056DEE0 status=cleaned name=PrintSimplicialRidges subsys=physics
extern "C" DECOMP_NOINLINE void PrintSimplicialRidges_14056DEE0(void* fp, Facet* f, double* color)
{
    f->visit = qh_visit_id;
    if (qh_skip_14D410BE0 || ((f->flags & 0x400) && qh_visible_14D411588) || !f->neighbors)
        return;
    void** neighbor = f->neighbors->entries;
    while (Facet* other = static_cast<Facet*>(*neighbor))
    {
        ++neighbor;
        if (other->visit == qh_visit_id || (qh_good_14D410C70 && !(other->flags & 0x40000)))
            continue;
        int index = int(neighbor - 1 - f->neighbors->entries);
        Set* vertices = qh_setnew_delnthsorted(f->vertices, qh_hull_dim, index, 0);
        if (qh_dots_14D410B24)
            PrintRidge_14056F600(fp, f, other, vertices, color);
        else
        {
            if (qh_DROPdim >= 0)
                qh_fprintf(fp, "OFF 3 1 1 # ridge between f%d f%d\n", f->id, other->id);
            else
            {
                ++qh_printed_ridges;
                qh_fprintf(fp, "# ridge between f%d f%d\n", f->id, other->id);
            }
            if (vertices)
            {
                void** it = vertices->entries;
                while (Vertex* v = static_cast<Vertex*>(*it))
                {
                    ++it;
                    for (int i = 0; i < qh_hull_dim; ++i)
                        if (i != qh_DROPdim)
                            qh_fprintf(fp, "%8.4g ", v->point[i]);
                    qh_fprintf(fp, "\n");
                }
            }
            if (qh_DROPdim >= 0)
                qh_fprintf(fp, "3 0 1 2 %8.4g %8.4g %8.4g\n", color[0], color[1], color[2]);
        }
        if (vertices)
        {
            int bytes = vertices->capacity * 8 + 16;
            if (bytes <= qhmem_LASTsize)
            {
                ++qhmem_cntquickfree;
                void** slot = &qhmem_freelists[qhmem_indextable[bytes]];
                *reinterpret_cast<void**>(vertices) = *slot;
                *slot = vertices;
            }
            else
                qh_memfree(vertices, bytes);
        }
    }
}
} // namespace src_m8

// --- Merged from zqrd_twins.cpp ---
namespace src_m9 {
// Source Engine: Searches an integer-keyed red-black tree and returns the node index.

namespace
{
struct Links
{
    u16 left, right, parent, color;
};

struct Entry
{
    Links links;
    int key, value;
};

struct Tree
{
    bool (*less)(const int&, const int&);
    Entry* nodes;
    s64 capacity, grow;
    u16 root;
};

extern "C" Links* TreeLinks_14059dff0(Tree*, u16);
}

// @decomp va=0x14059dc60 symbol=FindIntegerKey_14059DC60 status=cleaned name=FindIntegerKey subsys=physics
extern "C" DECOMP_NOINLINE u16 FindIntegerKey_14059DC60(Tree* tree, const int& key)
{
    int search = key;
    u16 index = tree->root;
    while (index != 0xffff)
    {
        if (tree->less(search, tree->nodes[index].key))
            index = TreeLinks_14059dff0(tree, index)->left;
        else if (tree->less(tree->nodes[index].key, search))
            index = TreeLinks_14059dff0(tree, index)->right;
        else
            break;
    }
    return index;
}

extern "C" void* g_LockMethods_1413AA328[];
extern "C" void (*DeleteCriticalSection_1412969A0)(void*);
extern "C" void SizedDelete_14117FCF0(void*, size_t);

// @decomp va=0x14059ff40 symbol=DeleteLock_14059FF40 status=cleaned name=DeleteLock subsys=physics
extern "C" DECOMP_NOINLINE void* DeleteLock_14059FF40(u64* self, u32 flags)
{
    self[0] = reinterpret_cast<u64>(g_LockMethods_1413AA328);
    DeleteCriticalSection_1412969A0(self + 2);
    if (flags & 1)
        SizedDelete_14117FCF0(self, 0x38);
    return self;
}
} // namespace src_m9

// --- Merged from zqrd_updatev.cpp ---
namespace src_m10 {
// Qhull: deletes interior vertices and refreshes vertex neighbor lists.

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


__forceinline void Remove(Set* set, Facet* facet)
{
    if (!set)
        return;
    void** it = set->entries;
    while (*it != facet && *it)
        ++it;
    if (!*it)
        return;
    int* size = reinterpret_cast<int*>(&set->entries[set->capacity]);
    if (!(*size)--)
        *size = set->capacity;
    void** last = set->entries + *size - 1;
    *it = *last;
    *last = nullptr;
}


struct Vertex
{
    Vertex* next;
    Vertex* previous;
    double* point;
    Set* neighbors;
    unsigned visit, flags;
};
extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" void* qh_ferr;
extern "C" int qh_IStracing, qh_vertexneighbors_14D411164;
extern "C" Vertex* qh_newvertex_14D411520;
extern "C" Facet* qh_newfacet_14D4114E0;
extern "C" Facet* qh_visible_14D4114E8;
extern "C" Set* qh_deleted_14D4115F8;
extern "C" void Compact_140583D10(Set*);
extern "C" int PointId_14057D980(double*);

__forceinline void Delete(Vertex* v, Facet* f)
{
    v->flags |= 0x8000000;
    Append(qh_deleted_14D4115F8, v);
    if (qh_IStracing >= 2)
        qh_fprintf(qh_ferr, "qh_updatevertices: delete vertex p%d (v%d) in f%d\n",
                   PointId_14057D980(v->point), v->flags & 0xffffff, f->id);
}

template<bool neighbors>
__forceinline void Update()
{
    for (Facet* f = qh_visible_14D4114E8; f && (f->flags & 0x400); f = f->next)
    {
        if (f->vertices)
        {
            void** it = f->vertices->entries;
            while (Vertex* v = static_cast<Vertex*>(*it))
            {
                ++it;
                if (v->flags & 0x18000000)
                    continue;
                if (neighbors && v->neighbors)
                {
                    void** next = v->neighbors->entries;
                    while (Facet* n = static_cast<Facet*>(*next))
                    {
                        ++next;
                        if (!(n->flags & 0x400))
                        {
                            Remove(v->neighbors, f);
                            goto next_vertex;
                        }
                    }
                }
                Delete(v, f);
            next_vertex:;
            }
        }
    }
}
}

// @decomp va=0x14057db10 symbol=qh_updatevertices status=cleaned name=qh_updatevertices subsys=physics
extern "C" DECOMP_NOINLINE void qh_updatevertices()
{
    if (qh_IStracing >= 3)
        qh_fprintf(qh_ferr, "qh_updatevertices: delete interior vertices and update vertex->neighbors\n");
    if (qh_vertexneighbors_14D411164)
    {
        for (Vertex* v = qh_newvertex_14D411520; v && v->next; v = v->next)
        {
            if (v->neighbors)
            {
                void** it = v->neighbors->entries;
                while (Facet* f = static_cast<Facet*>(*it))
                {
                    ++it;
                    if (f->flags & 0x400)
                        it[-1] = nullptr;
                }
            }
            Compact_140583D10(v->neighbors);
        }
        for (Facet* f = qh_newfacet_14D4114E0; f && f->next; f = f->next)
        {
            if (f->vertices)
            {
                void** it = f->vertices->entries;
                while (Vertex* v = static_cast<Vertex*>(*it))
                {
                    ++it;
                    Append(v->neighbors, f);
                }
            }
        }
        Update<true>();
    }
    else
        Update<false>();
}
} // namespace src_m10

// --- Merged from zqrd_vectors.cpp ---
namespace src_m11 {
// VPhysics: inserts 16-byte blocks and nested vector entries with CUtlVector growth.

struct VecMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" VecMemAlloc* g_pMemAlloc;
extern "C" VecMemAlloc* CreateGlobalMemAlloc();

static FORCEINLINE VecMemAlloc* GetVecMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct UtlVecStorage
{
    u8* m_pMemory;           // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (u8*)GetVecMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)GetVecMemAlloc()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct UtlVecBlock
{
    UtlVecStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                        // +0x18

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
        m_Size += num;
    }

    FORCEINLINE void Shift(int index, int n)
    {
        AddMultipleToTail(n);
        s64 remaining = m_Size - index - n;
        if (remaining > 0 && n > 0)
            memmove(m_Memory.m_pMemory + (index + n) * ElemSize, m_Memory.m_pMemory + index * ElemSize, remaining * ElemSize);
    }
};

// @decomp va=0x14059dd20 symbol=InsertBlock16_14059DD20 status=cleaned name=InsertBlock16 subsys=physics
extern "C" DECOMP_NOINLINE int InsertBlock16_14059DD20(UtlVecBlock<16>* __restrict self, int index)
{
    self->Shift(index, 0x7ff);
    return index;
}

struct NestedEntry
{
    u64 reserved[3];
    void* data;
    s64 capacity, grow, length;
};

static FORCEINLINE void InitEntry(volatile NestedEntry* entries, int index)
{
    entries[index].data = nullptr;
    entries[index].capacity = 0;
    entries[index].grow = 0;
    entries[index].length = 0;
}

// @decomp va=0x14059a680 symbol=AddNestedEntry_14059A680 status=cleaned name=AddNestedEntry subsys=physics
extern "C" DECOMP_NOINLINE int AddNestedEntry_14059A680(UtlVecBlock<56>* __restrict self)
{
    const int index = self->m_Size;
    self->AddMultipleToTail(1);
    _ReadWriteBarrier();
    InitEntry(reinterpret_cast<NestedEntry*>(self->m_Memory.m_pMemory), index);
    return index;
}
} // namespace src_m11

// --- Merged from zqrd_vneighbors.cpp ---
namespace src_m12 {
// Physics (QHull): qh_test_vneighbors — validates vertex neighbor lists across the convex hull.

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
    byte pad[0x18];
    Set* neighbors;
};

extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" void* qh_ferr;
extern "C" int qh_IStracing, qh_VERTEXneighbors, qh_nonconvex_14D411C78;
extern "C" unsigned qh_visit_id;
extern "C" Facet* qh_facets_14D4114E0;
extern "C" void VertexNeighbors_140583970();
extern "C" int TestMerge_14057AAF0(Facet*, Facet*);
}

// @decomp va=0x14057afc0 symbol=qh_test_vneighbors status=cleaned name=qh_test_vneighbors subsys=physics
extern "C" DECOMP_NOINLINE int qh_test_vneighbors()
{
    int count = 0;
    if (qh_IStracing >= 1)
        qh_fprintf(qh_ferr, "qh_test_vneighbors: testing vertex neighbors for convexity\n");
    if (!qh_VERTEXneighbors)
        VertexNeighbors_140583970();

    for (Facet* f = qh_facets_14D4114E0; f && f->next; f = f->next)
        f->flags &= ~0x2000;
    for (Facet* f = qh_facets_14D4114E0; f && f->next; f = f->next)
    {
        f->flags |= 0x2000;
        f->visit = qh_visit_id++;
        if (f->neighbors)
        {
            void** it = f->neighbors->entries;
            while (*it)
            {
                ++it;
                f->visit = qh_visit_id;
            }
        }
        if (f->vertices)
        {
            void** it = f->vertices->entries;
            while (Vertex* v = static_cast<Vertex*>(*it))
            {
                ++it;
                if (v->neighbors)
                {
                    void** neighbor = v->neighbors->entries;
                    while (Facet* other = static_cast<Facet*>(*neighbor))
                    {
                        ++neighbor;
                        if (!(other->flags & 0x2000) && other->visit != qh_visit_id && TestMerge_14057AAF0(f, other))
                            ++count;
                    }
                }
            }
        }
    }
    qh_nonconvex_14D411C78 += count;
    if (qh_IStracing >= 1)
        qh_fprintf(qh_ferr, "qh_test_vneighbors: found %d non-convex, vertex neighbors\n", count);
    return count > 0;
}
} // namespace src_m12

// --- Merged from zqrd_weight.cpp ---
namespace src_m13 {
// Physics: appends a weighted entry to a dynamic vector.
// CUtlMemory / CUtlVector growth and insertion helpers.


namespace
{
struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" VectorAllocator* g_pMemAlloc;
extern "C" VectorAllocator* CreateGlobalMemAlloc();

static FORCEINLINE VectorAllocator* VectorAllocatorInstance()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct TailStorage
{
    u8* m_pMemory;           // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + _mm_cvtsi128_si64(_mm_cvtsi64_si128((nNewSize - 1) / nGrowSize))) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = m_nAllocationCount + num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested <= -1)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (u8*)VectorAllocatorInstance()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)VectorAllocatorInstance()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct TailVector
{
    TailStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                   // +0x18

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity(need);
        m_Size += num;
    }

};

struct WeightedEntry
{
    void* item;
    float weight;
    bool active;
};
extern "C" TailVector<16> g_WeightedEntries_141F12240;
extern "C" float g_ActiveWeight_141F121DC;
}

// @decomp va=0x1405ab1c0 symbol=AddWeightedEntry_1405AB1C0 status=cleaned name=AddWeightedEntry subsys=physics
extern "C" DECOMP_NOINLINE void AddWeightedEntry_1405AB1C0(void* item, float weight, bool active)
{
    WeightedEntry value = { item, weight, active };
    int index = g_WeightedEntries_141F12240.m_Size;
    g_WeightedEntries_141F12240.AddMultipleToTail(1);
    reinterpret_cast<WeightedEntry*>(g_WeightedEntries_141F12240.m_Memory.m_pMemory)[index] = value;
    if (active)
        g_ActiveWeight_141F121DC = weight;
}
} // namespace src_m13

// --- Merged from zqsl_clientphysics.cpp ---
namespace src_m14 {
namespace
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}


struct Entity
{
    struct Interface
    {
        virtual void Slot0() = 0;
        virtual void Slot1() = 0;
        virtual void Release() = 0;
    };
    byte reserved[24];
    Interface* Get() { return reinterpret_cast<Interface*>(reinterpret_cast<byte*>(this) + 24); }
};
struct Node
{
    void* entity;
    u16 previous, next;
    u32 serial;
};
static_assert(sizeof(Node) == 2 * sizeof(u64), "");
struct List
{
    Entity** data;
    s64 capacity, grow;
    int count;

    FORCEINLINE void Clear()
    {
        while (count > 0)
            data[0]->Get()->Release();
    }
    FORCEINLINE void ClearReverse()
    {
        while (count)
            data[count - 1]->Get()->Release();
    }
};
struct Record
{
    byte head[40];
    float scale;
    byte tail[60];
};
extern "C"
{
    extern u64* g_Nodes_1422B3FE0;
    extern u16 g_First_1422B3FF8;
    extern byte g_EntityType_142888A58, g_ClientPhysPropType_14288C2C0;
    Entity* Cast_14119FA5C(void*, int, void*, void*, int);
    extern List g_List_16434DC70, g_List_16447CA60, g_List_16447CB48;
    extern bool g_Enabled_16447CB40;
    extern void* g_Data_16447CBB8;
    extern void* g_Data_16447EBC0;
    extern List g_List_16447CA40, g_List_16447CA10, g_List_16447AE00;
    extern int g_Last_14171FB28;
    extern List g_List_16434DBD8, g_List_16434DC08;
    void Remove_1405E1720(Entity::Interface*);
    extern Entity* g_Entities_16434FD00[50];
    extern Entity* g_Entities_16434D9F0[50];
    extern s64 g_Count_16434FE90, g_Count_16434DB80;
    extern float g_Time_141F1C3E8;
    extern void* g_Active_14D413E48;
    extern bool g_Valid_14D414748;
    extern int g_Index_14D413E64;
    extern u64 g_State_141F1C3E0;
    extern Record g_Records_141F1C3EC[4];
}
}

// @decomp va=0x1405bbf50 symbol=ReleaseClientPhysics_1405BBF50 status=cleaned name=ReleaseClientPhysics subsys=physics
extern "C" DECOMP_NOINLINE void ReleaseClientPhysics_1405BBF50()
{
    u16 index = g_First_1422B3FF8;
    for (;;)
    {
        void* object = nullptr;
        if (index != 0xffff)
        {
            u64* nodes = g_Nodes_1422B3FE0;
            // Each entry occupies two consecutive 64-bit slots.
            u64 slots = index;
            _addcarry_u64(0, slots, slots, &slots);
            Node& node = *reinterpret_cast<Node*>(&nodes[slots]);
            object = node.entity;
            index = node.next;
        }
        if (!object)
            break;
        if (auto* prop = Cast_14119FA5C(object, 0, &g_EntityType_142888A58, &g_ClientPhysPropType_14288C2C0, 0))
            prop->Get()->Release();
    }
    g_List_16434DC70.Clear();
    g_List_16447CA60.Clear();
    g_Enabled_16447CB40 = false;
    g_List_16447CB48.Clear();
    Memory()->Free(g_Data_16447CBB8);
    g_Data_16447CBB8 = nullptr;
    Memory()->Free(g_Data_16447EBC0);
    g_Data_16447EBC0 = nullptr;
    g_List_16447CA40.ClearReverse();
    g_List_16447CA10.ClearReverse();
    g_Last_14171FB28 = -1;
    g_List_16447AE00.count = 0;
    if (g_List_16447AE00.grow >= 0)
    {
        if (g_List_16447AE00.data)
        {
            Memory()->Free(g_List_16447AE00.data);
            g_List_16447AE00.data = nullptr;
        }
        g_List_16447AE00.capacity = 0;
    }
    while (g_List_16434DBD8.count > 0)
        Remove_1405E1720(g_List_16434DBD8.data[0]->Get());
    g_List_16434DC08.Clear();
    for (int i = 0; i < g_Count_16434FE90; ++i)
        g_Entities_16434FD00[i]->Get()->Release();
    for (int i = 0; i < g_Count_16434DB80; ++i)
        g_Entities_16434D9F0[i]->Get()->Release();
    g_Count_16434FE90 = 0;
    g_Count_16434DB80 = 0;
    g_Active_14D413E48 = nullptr;
    g_Valid_14D414748 = false;
    g_Index_14D413E64 = 0;
    g_State_141F1C3E0 = 0;
    g_Time_141F1C3E8 = -1.0f;
    memset(&g_Records_141F1C3EC[0], 0, sizeof(Record));
    g_Records_141F1C3EC[0].scale = 1.0f;
    memset(&g_Records_141F1C3EC[1], 0, sizeof(Record));
    g_Records_141F1C3EC[1].scale = 1.0f;
    memset(&g_Records_141F1C3EC[2], 0, sizeof(Record));
    g_Records_141F1C3EC[2].scale = 1.0f;
    memset(&g_Records_141F1C3EC[3], 0, sizeof(Record));
    g_Records_141F1C3EC[3].scale = 1.0f;
}
} // namespace src_m14

// --- Merged from zqsl_constraint.cpp ---
namespace src_m15 {
namespace
{
extern "C" const char* ParseToken_140328120(const char*, char*, int);

struct Parser
{
    void** methods;
    const char* current;
    char block[1024];

    FORCEINLINE void Read(char* key, char* value)
    {
        char token[1024];
        const char* next = ParseToken_140328120(current, token, sizeof(token));
        if (ptrdiff_t(strlen(token)) < 1024)
        {
            strncpy(key, token, 1024);
            key[1023] = 0;
            _strlwr(key);
        }
        if (strcmp(key, "}") == 0)
            *value = 0;
        else
        {
            next = ParseToken_140328120(next, token, sizeof(token));
            if (ptrdiff_t(strlen(token)) < 1024)
            {
                strncpy(value, token, 1024);
                value[1023] = 0;
                _strlwr(value);
            }
        }
        current = next;
    }
};

extern "C" void NextBlock_140593410(Parser*);
extern "C" int Scan_1401DBD60(const char*, const char*, ...);
struct Handler
{
    struct Methods
    {
        void (*ReadKey)(Handler*, void*, const char*, const char*);
        void (*Defaults)(Handler*, void*);
    }* methods;
};
struct Axis
{
    float minimum, maximum, velocity, friction;
};
struct Constraint
{
    byte header[0x78];
    int parent, child;
    Axis x, y, z;
    byte pad[2];
    bool active;
};
static_assert(sizeof(Constraint) == 0xb4, "");
extern "C" int Compare_140466D30(const char*, const char*);

static FORCEINLINE const unsigned char* Cursor(const unsigned char* p)
{
    return reinterpret_cast<const unsigned char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)p)));
}

static FORCEINLINE int FoldLower(int character) {
    return static_cast<unsigned int>(character - 'A') <= ('Z' - 'A') ? character + ('a' - 'A') : character;
}

static FORCEINLINE int CompareKey(const unsigned char* rhs, const unsigned char* lhs) {
    for (;;) {
        int left = lhs[0], right = rhs[0];
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
        left = lhs[1];
        right = rhs[1];
        lhs = Cursor(lhs + 2);
        rhs = Cursor(rhs + 2);
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
    }
}
}

// @decomp va=0x140593d30 symbol=ParseConstraint_140593D30 status=cleaned name=CVPhysicsParse::ParseRagdollConstraint subsys=physics
extern "C" DECOMP_NOINLINE void ParseConstraint_140593D30(Parser* parser, Constraint* constraint, Handler* handler)
{
    struct TokenBuffer { byte reserved[16]; char key[1024]; } buffer;
    char value[1024];
    char (&key)[1024] = buffer.key;
    *key = 0;
    if (handler)
        handler->methods->Defaults(handler, constraint);
    else
    {
        memset(constraint, 0, sizeof(*constraint));
        constraint->parent = constraint->child = -1;
    }
    constraint->active = true;
    while (parser->current)
    {
        parser->Read(key, value);
        if (*key == '}')
        {
            NextBlock_140593410(parser);
            return;
        }
        if (!CompareKey((const byte*)"parent", (const byte*)key))
            constraint->parent = atoi(value);
        else if (!CompareKey((const byte*)"child", (const byte*)key))
            constraint->child = atoi(value);
        else if (!CompareKey((const byte*)"xmin", (const byte*)key))
            constraint->x.minimum = float(atof(value));
        else if (!CompareKey((const byte*)"xmax", (const byte*)key))
            constraint->x.maximum = float(atof(value));
        else if (!CompareKey((const byte*)"xfriction", (const byte*)key))
        {
            constraint->x.velocity = 0;
            constraint->x.friction = float(atof(value));
        }
        else if (!CompareKey((const byte*)"ymin", (const byte*)key))
            constraint->y.minimum = float(atof(value));
        else if (!Compare_140466D30(key, "ymax"))
            constraint->y.maximum = float(atof(value));
        else if (!Compare_140466D30(key, "yfriction"))
        {
            constraint->y.velocity = 0;
            constraint->y.friction = float(atof(value));
        }
        else if (!Compare_140466D30(key, "zmin"))
            constraint->z.minimum = float(atof(value));
        else if (!Compare_140466D30(key, "zmax"))
            constraint->z.maximum = float(atof(value));
        else if (!Compare_140466D30(key, "zfriction"))
        {
            constraint->z.velocity = 0;
            constraint->z.friction = float(atof(value));
        }
        else if (handler)
            handler->methods->ReadKey(handler, constraint, key, value);
    }
}

namespace
{
struct Friction
{
    float minimum, maximum;
    float timeIn, timeOut, hold;
};
}

// @decomp va=0x140595590 symbol=ParseAnimatedFriction_140595590 status=cleaned name=CVPhysicsParse::vfunc_11 subsys=physics
extern "C" DECOMP_NOINLINE void ParseAnimatedFriction_140595590(Parser* parser, Friction* data, Handler* handler)
{
    if (handler)
        handler->methods->Defaults(handler, data);
    else
        memset(data, 0, sizeof(*data));
    struct TokenBuffer { byte reserved[16]; char key[1024]; } buffer;
    char value[1024];
    char (&key)[1024] = buffer.key;
    *key = 0;
    while (parser->current)
    {
        parser->Read(key, value);
        if (*key == '}')
        {
            NextBlock_140593410(parser);
            return;
        }
        if (!CompareKey((const byte*)"animfrictionmin", (const byte*)key))
            data->minimum = float(atof(value));
        else if (!CompareKey((const byte*)"animfrictionmax", (const byte*)key))
            data->maximum = float(atof(value));
        else if (!CompareKey((const byte*)"animfrictiontimein", (const byte*)key))
            data->timeIn = float(atof(value));
        else if (!CompareKey((const byte*)"animfrictiontimeout", (const byte*)key))
            data->timeOut = float(atof(value));
        else if (!CompareKey((const byte*)"animfrictiontimehold", (const byte*)key))
            data->hold = float(atof(value));
        else if (handler)
            handler->methods->ReadKey(handler, data, key, value);
    }
}

namespace
{
struct Contents
{
    int index, contents;
};
}

// @decomp va=0x140595250 symbol=ParseContents_140595250 status=cleaned name=CVPhysicsParse::vfunc_10 subsys=physics
extern "C" DECOMP_NOINLINE void ParseContents_140595250(Parser* parser, Contents* data, Handler* handler)
{
    if (handler)
        handler->methods->Defaults(handler, data);
    else
    {
        data->index = -1;
        data->contents = 0;
    }
    struct TokenBuffer { byte reserved[16]; char key[1024]; } buffer;
    char value[1024];
    char (&key)[1024] = buffer.key;
    *key = 0;
    while (parser->current)
    {
        parser->Read(key, value);
        if (*key == '}')
        {
            NextBlock_140593410(parser);
            return;
        }
        if (!CompareKey((const byte*)"index", (const byte*)key))
            data->index = atoi(value);
        else if (!CompareKey((const byte*)"contents", (const byte*)key))
            data->contents = atoi(value);
        else if (handler)
            handler->methods->ReadKey(handler, data, key, value);
    }
}
} // namespace src_m15

// --- Merged from zqsl_expression.cpp ---
namespace src_m16 {
namespace
{
struct Base
{
    char data[0x40];
};

struct IConVar
{
    void* methods;
};

struct ConVar : Base, IConVar
{
    ConVar* parent;
    const char* initial;
    char data[0x10];
    float number;
    int value;
};

struct CvarSystem
{
    using Find = ConVar* (*)(CvarSystem*, const char*);
    Find* methods;
};

extern "C" CvarSystem* g_Cvars_14D40B348;
extern "C" ConVar g_EmptyCvar_141F0A360;
extern "C" bool g_WarnMissing_1427D7D3F;


struct ConVarRef
{
    IConVar* object;
    ConVar* variable;

    explicit ConVarRef(const char* name)
    {
        ConVar* found = g_Cvars_14D40B348
            ? g_Cvars_14D40B348->methods[16](g_Cvars_14D40B348, name)
            : &g_EmptyCvar_141F0A360;
        object = found;
        if (!object)
            object = static_cast<IConVar*>(&g_EmptyCvar_141F0A360);
        variable = static_cast<ConVar*>(object);
        if (object == static_cast<IConVar*>(&g_EmptyCvar_141F0A360) && (g_Cvars_14D40B348 || g_WarnMissing_1427D7D3F))
            g_WarnMissing_1427D7D3F = false;
    }
};

struct Expression { byte pad[12]; bool value; byte gap[3]; };
struct Tree { void* compare; Expression* nodes; byte pad[0x20]; };
struct System
{
    struct Methods
    {
        void* reserved[3];
        int (*FindSymbol)(System*, const char*, bool);
    }* methods;
    byte pad[0xf8];
    Tree tree;
    byte lock[40];
};
extern "C"
{
    __declspec(dllimport) void EnterCriticalSection(void*);
    __declspec(dllimport) void LeaveCriticalSection(void*);
    u16 Lookup_14059DC60(Tree*, const int*);
    const char* Language_140465220();
    int Compare_140466D30(const char*, const char*);
}

struct Guard
{
    void* lock;
    explicit Guard(void* p) : lock(p) { EnterCriticalSection(lock); }
    ~Guard() { LeaveCriticalSection(lock); }
};

static FORCEINLINE bool HasPrefix(const char* text)
{
    size_t left = 5;
    const char* prefix = "CVAR_";
    const char* name = text;
    do
    {
        int a = *name++;
        int b = *prefix++;
        --left;
        if (a != b)
        {
            if (a >= 'a' && a <= 'z') a -= 32;
            if (b >= 'a' && b <= 'z') b -= 32;
            if (a != b) return false;
        }
        if (!a) break;
    } while (left);
    return true;
}
}

// @decomp va=0x14059d920 symbol=ExpressionSymbol_14059D920 status=cleaned name=CKeyValuesSystem::GetKeyValuesExpressionSymbol subsys=physics
extern "C" DECOMP_NOINLINE bool ExpressionSymbol_14059D920(System* system, const char* symbol)
{
    if (!symbol)
        return false;
    const char* name = *symbol == '$' ? symbol + 1 : symbol;
    int key = system->methods->FindSymbol(system, name, false);
    if (key != -1)
    {
        Guard scope(system->lock);
        u16 index = Lookup_14059DC60(&system->tree, &key);
        if (index != 0xffff)
        {
            bool value = system->tree.nodes[index].value;
            return value;
        }
    }
    if (!Compare_140466D30(name, "GAMECONSOLESPLITSCREEN") ||
        !Compare_140466D30(name, "GAMECONSOLEGUEST"))
        return false;
    if (!Compare_140466D30(name, "ENGLISH") ||
        !Compare_140466D30(name, "JAPANESE") ||
        !Compare_140466D30(name, "GERMAN") ||
        !Compare_140466D30(name, "FRENCH") ||
        !Compare_140466D30(name, "SPANISH") ||
        !Compare_140466D30(name, "ITALIAN") ||
        !Compare_140466D30(name, "KOREAN") ||
        !Compare_140466D30(name, "TCHINESE") ||
        !Compare_140466D30(name, "PORTUGUESE") ||
        !Compare_140466D30(name, "SCHINESE") ||
        !Compare_140466D30(name, "POLISH") ||
        !Compare_140466D30(name, "RUSSIAN") ||
        !Compare_140466D30(name, "TURKISH"))
    {
        const char* language = Language_140465220();
        if (!language || !*language)
            language = "english";
        return !Compare_140466D30(name, language);
    }
    if (HasPrefix(name))
    {
        ConVarRef ref(name + 5);
        if (ref.object != static_cast<IConVar*>(&g_EmptyCvar_141F0A360))
            return ref.variable->value != 0;
    }
    return false;
}
} // namespace src_m16

// --- Merged from zqsl_keyshutdown.cpp ---
namespace src_m17 {
namespace
{
using Tree = ContainerPurge::Tree<u16>;
struct Node
{
    u16 left, right, parent, tag;
    int name;
    bool value;
};
struct System
{
    void** methods;
    byte gap[8];
    byte firstPool[0x28];
    byte reserved[0x10];
    void* strings;
    byte gap2[0x28];
    byte secondPool[0x30];
    BufferCleanup::Buffer storage;
    int count;
    Tree symbols;
    byte gap3[0x10];
    Tree expressions;
    byte gap4[8];
    byte lock[40];
};
static_assert(offsetof(System, expressions) == 0x100, "Expression table offset");
extern "C"
{
    extern System g_Keys_141F105C0;
    extern void* g_Methods_1413AA1F0[];
    extern void (*g_Report_14D40E7E8)(const char*, ...);
    __declspec(dllimport) void DeleteCriticalSection(void*);
    Node* TreeLinks_14059DFF0(Tree*, u16);
    void Clear_14059DE80(Tree*);
    void ReleaseBlocks_140479530(void*);
    void Purge_140479900(void*);
}
}

// @decomp va=0x14059cdf0 symbol=ShutdownKeys_14059CDF0 status=cleaned name=ShutdownKeyValuesSystem subsys=physics
extern "C" DECOMP_NOINLINE void ShutdownKeys_14059CDF0()
{
    System& system = g_Keys_141F105C0;
    system.methods = g_Methods_1413AA1F0;
    DeleteCriticalSection(system.lock);
    Tree& tree = system.expressions;
    constexpr u16 invalid = 0xffff;
    constexpr u16 zeroIndex = 0;
    u16 last = tree.lastAllocated;
    if (last != invalid)
    {
        u16 capacity = u16(tree.memory.allocationCount);
        u16 index = zeroIndex;
        index = index >= capacity ? invalid : index;
        while (index != invalid)
        {
            if (index < capacity && index <= last)
            {
                if (TreeLinks_14059DFF0(&tree, index)->left != index)
                {
                    static_cast<Node*>(tree.memory.data)[index].right = tree.freeHead;
                    static_cast<Node*>(tree.memory.data)[index].left = index;
                    tree.freeHead = index;
                }
                capacity = u16(tree.memory.allocationCount);
                last = tree.lastAllocated;
            }
            if (index == last)
                break;

            const u16 candidate = index + 1;
            u16 next = invalid;
            if (candidate < capacity)
                next = candidate;
            index = next;
        }
        tree.root = invalid;
        tree.count = 0;
    }
    tree.freeHead = invalid;
    BufferCleanup::Purge(tree.memory);
    tree.lastAllocated = 0xffff;
    BufferCleanup::Purge(tree.memory);
    Clear_14059DE80(&system.symbols);
    BufferCleanup::Purge(system.symbols.memory);
    system.count = 0;
    if (system.storage.growSize >= 0)
    {
        void* memory = system.storage.data;
        if (memory)
        {
            if (!BufferCleanup::g_pMemAlloc)
                BufferCleanup::g_pMemAlloc = BufferCleanup::CreateGlobalMemAlloc();
            BufferCleanup::g_pMemAlloc->Free(system.storage.data);
            system.storage.data = nullptr;
        }

        system.storage.allocationCount = 0;
    }
    BufferCleanup::Purge(system.storage);

    int leaks = *reinterpret_cast<int*>(system.secondPool + 12);
    if (leaks > 0 && g_Report_14D40E7E8)
        g_Report_14D40E7E8("Memory leak: mempool blocks left in memory: %d\n", leaks);
    ReleaseBlocks_140479530(system.secondPool);
    if (*reinterpret_cast<u64*>(system.firstPool + 24))
        Purge_140479900(system.firstPool);
    if (!BufferCleanup::g_pMemAlloc)
        BufferCleanup::g_pMemAlloc = BufferCleanup::CreateGlobalMemAlloc();
    BufferCleanup::g_pMemAlloc->Free(system.strings);
}
} // namespace src_m17

// --- Merged from zqsl_solid.cpp ---
namespace src_m18 {
namespace
{
extern "C" const char* ParseToken_140328120(const char*, char*, int);

struct Parser
{
    void** methods;
    const char* current;
    char block[1024];

    FORCEINLINE void Read(char* key, char* value)
    {
        char token[1024];
        const char* next = ParseToken_140328120(current, token, sizeof(token));
        if (ptrdiff_t(strlen(token)) < 1024)
        {
            strncpy(key, token, 1024);
            key[1023] = 0;
            _strlwr(key);
        }
        if (strcmp(key, "}") == 0)
            *value = 0;
        else
        {
            next = ParseToken_140328120(next, token, sizeof(token));
            if (ptrdiff_t(strlen(token)) < 1024)
            {
                strncpy(value, token, 1024);
                value[1023] = 0;
                _strlwr(value);
            }
        }
        current = next;
    }
};

extern "C" void NextBlock_140593410(Parser*);
extern "C" int Scan_1401DBD60(const char*, const char*, ...);
struct Handler
{
    struct Methods
    {
        void (*ReadKey)(Handler*, void*, const char*, const char*);
        void (*Defaults)(Handler*, void*);
    }* methods;
};
struct Vec { float x, y, z; };
struct Fluid
{
    int index;
    char surface[512];
    byte pad[4];
    float plane[4];
    Vec velocity;
    float damping;
    byte gap[0x14];
    int contents;
};
static_assert(sizeof(Fluid) == 0x240, "");

struct Solid
{
    char name[512], parent[512], surface[512];
    Vec center;
    int index;
    byte reserved[8];
    Vec* overrideCenter;
    float mass, inertia, damping, rotDamping;
    byte pad[24];
    float volume, drag;
    bool collisionsEnabled;
};
static_assert(sizeof(Solid) == 0x658, "");
extern "C" int Compare_140466D30(const char*, const char*);

static FORCEINLINE const unsigned char* Cursor(const unsigned char* p)
{
    return reinterpret_cast<const unsigned char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)p)));
}

static FORCEINLINE int FoldLower(int character) {
    return static_cast<unsigned int>(character - 'A') <= ('Z' - 'A') ? character + ('a' - 'A') : character;
}

static FORCEINLINE int CompareKey(const unsigned char* rhs, const unsigned char* lhs) {
    for (;;) {
        int left = lhs[0], right = rhs[0];
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
        left = lhs[1];
        right = rhs[1];
        lhs = Cursor(lhs + 2);
        rhs = Cursor(rhs + 2);
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
    }
}
}

// @decomp va=0x1405935c0 symbol=ParseSolid_1405935C0 status=cleaned name=CVPhysicsParse::ParseSolid subsys=physics
extern "C" DECOMP_NOINLINE void ParseSolid_1405935C0(Parser* parser, Solid* solid, Handler* handler)
{
    char key[1024], value[1024];
    *key = 0;
    if (handler)
        handler->methods->Defaults(handler, solid);
    else
        memset(solid, 0, sizeof(*solid));
    solid->collisionsEnabled = false;
    while (parser->current)
    {
        parser->Read(key, value);
        if (*key == '}')
        {
            NextBlock_140593410(parser);
            return;
        }
        if (!CompareKey((const byte*)"index", (const byte*)key))
            solid->index = atoi(value);
        else if (!CompareKey((const byte*)"name", (const byte*)key))
        {
            strncpy(solid->name, value, 512);
            solid->name[511] = 0;
        }
        else if (!CompareKey((const byte*)"parent", (const byte*)key))
        {
            strncpy(solid->parent, value, 512);
            ((char*)Cursor((const byte*)solid->parent))[511] = 0;
        }
        else if (!CompareKey((const byte*)"surfaceprop", (const byte*)key))
        {
            strncpy(solid->surface, value, 512);
            ((char*)Cursor((const byte*)solid->surface))[511] = 0;
        }
        else if (!CompareKey((const byte*)"mass", (const byte*)key))
            solid->mass = float(atof(value));
        else if (!CompareKey((const byte*)"massCenterOverride", (const byte*)key))
        {
            Vec* __restrict center = (Vec*)Cursor((const byte*)&solid->center);
            float x, y, z;
            Scan_1401DBD60(value, "%f %f %f", &x, &y, &z);
            center->x = x;
            center->y = y;
            center->z = z;
            solid->overrideCenter = center;
        }
        else if (!Compare_140466D30(key, "inertia"))
            solid->inertia = float(atof(value));
        else if (!Compare_140466D30(key, "damping"))
            solid->damping = float(atof(value));
        else if (!Compare_140466D30(key, "rotdamping"))
            solid->rotDamping = float(atof(value));
        else if (!Compare_140466D30(key, "volume"))
            solid->volume = float(atof(value));
        else if (!Compare_140466D30(key, "drag"))
            solid->drag = float(atof(value));
        else if (!Compare_140466D30(key, "rollingdrag"))
            continue;
        else if (handler)
            handler->methods->ReadKey(handler, solid, key, value);
    }
}

// @decomp va=0x140594470 symbol=ParseFluid_140594470 status=cleaned name=CVPhysicsParse::ParseFluid subsys=physics
extern "C" DECOMP_NOINLINE void ParseFluid_140594470(Parser* parser, Fluid* fluid, Handler* handler)
{
    char key[1024], value[1024];
    *key = 0;
    fluid->index = -1;
    if (handler)
        handler->methods->Defaults(handler, fluid);
    else
    {
        memset(fluid, 0, sizeof(*fluid));
        strcpy(fluid->surface, "water");
    }
    while (parser->current)
    {
        parser->Read(key, value);
        if (*key == '}')
        {
            NextBlock_140593410(parser);
            return;
        }
        if (!CompareKey((const byte*)"index", (const byte*)key))
            fluid->index = atoi(value);
        else if (!CompareKey((const byte*)"damping", (const byte*)key))
            fluid->damping = float(atof(value));
        else if (!CompareKey((const byte*)"surfaceplane", (const byte*)key))
        {
            float x, y, z, w;
            Scan_1401DBD60(value, "%f %f %f %f", &x, &y, &z, &w);
            fluid->plane[0] = x;
            fluid->plane[1] = y;
            fluid->plane[2] = z;
            fluid->plane[3] = w;
        }
        else if (!CompareKey((const byte*)"currentvelocity", (const byte*)key))
        {
            Vec v;
            Scan_1401DBD60(value, "%f %f %f", &v.x, &v.y, &v.z);
            fluid->velocity.x = v.x;
            fluid->velocity.y = v.y;
            fluid->velocity.z = v.z;
        }
        else if (!CompareKey((const byte*)"contents", (const byte*)key))
            fluid->contents = atoi(value);
        else if (!CompareKey((const byte*)"surfaceprop", (const byte*)key))
        {
            strncpy(fluid->surface, value, 512);
            ((char*)Cursor((const byte*)fluid->surface))[511] = 0;
        }
        else if (handler)
            handler->methods->ReadKey(handler, fluid, key, value);
    }
}
} // namespace src_m18
