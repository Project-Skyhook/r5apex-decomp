// Consolidated Source Engine decompilation unit.
#include "vphysics/qhull_state.h"
#include <emmintrin.h>
#include "tier0/platform.h"
#include "tier0/print_stream.h"
#include <intrin.h>
#include <string.h>
#include <stdarg.h>

// --- Merged from zqrd_hash.cpp ---
namespace src_m0 {
// Physics (QHull): qh_printhashtable — prints entries in the QHull ridge/facet hash table.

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
        PrintStream_1401DBCB0(fp, "hash %d f%d ", i, facet->id);
        if (facet->vertices)
        {
            void** it = facet->vertices->entries;
            while (Vertex* v = static_cast<Vertex*>(*it))
            {
                ++it;
                PrintStream_1401DBCB0(fp, "v%d ", v->flags & 0xffffff);
            }
        }
        PrintStream_1401DBCB0(fp, "\n neighbors:");
        if (facet->neighbors)
        {
            Facet* n = static_cast<Facet*>(facet->neighbors->entries[0]);
            j = 0;
            count = SetSize_1405845C0(facet->neighbors);
            for (; j < count; n = static_cast<Facet*>(facet->neighbors->entries[++j]))
            {
                int id = n == reinterpret_cast<Facet*>(2) ? -3 : n == reinterpret_cast<Facet*>(1) ? -2 : n ? int(n->id) : -1;
                PrintStream_1401DBCB0(fp, " %d", id);
            }
        }
        PrintStream_1401DBCB0(fp, "\n");
    }
}
} // namespace src_m0

// --- Merged from zqrd_insert.cpp ---
namespace src_m1 {
// Physics: inserts a keyed pointer entry into a CRC-hashed table.

namespace
{
extern "C" const u32 g_CrcTable_141315020[256];
extern "C" void InsertHashed_14058A9E0(void*, u64, void*, int);
}

// @decomp va=0x14058a8d0 symbol=InsertKey_14058A8D0 status=cleaned name=InsertKey subsys=physics
extern "C" DECOMP_NOINLINE void InsertKey_14058A8D0(void* table, u64 key, void* value)
{
    auto* bytes = reinterpret_cast<const byte*>(&key);
    u32 crc = 0xffffffffu;
    for (size_t i = 0; i < sizeof(key); ++i)
        crc = g_CrcTable_141315020[(size_t(bytes[i]) ^ crc) & 255] ^ (crc >> 8);

    InsertHashed_14058A9E0(table, key, value, crc | 0x80000000u);
}
} // namespace src_m1

// --- Merged from zqrd_listener.cpp ---
namespace src_m2 {
// CUtlMemory / CUtlVector growth and insertion helpers.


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
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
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
    s32 m_Size;                                      // +0x18

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
        m_Size += num;
    }

};


extern "C" void FlushMessages_140598B00(u8*);

// @decomp va=0x140598e10 symbol=AppendListener_140598E10 status=cleaned name=AppendListener subsys=physics
extern "C" DECOMP_NOINLINE void AppendListener_140598E10(u8* __restrict self, void* value)
{
    auto* vector = reinterpret_cast<TailVector<8>*>(self + 0x28);
    int index = vector->m_Size;
    vector->AddMultipleToTail(1);
    reinterpret_cast<void**>(vector->m_Memory.m_pMemory)[index] = value;
    FlushMessages_140598B00(self);
}
} // namespace src_m2

// --- Merged from zqrd_listener_tree.cpp ---
namespace src_m3 {
// VPhysics: inserts an entry into a 32-bit indexed physics listener red-black tree.

namespace
{
using Entry = void*;

struct Node
{
    int left, right, parent, tag;
    Entry entry;
};
struct Tree
{
    bool (*less)(const Entry*, const Entry*);
    Node* nodes;
    u64 capacity;
    s64 grow;
    int root, count, freeHead, last;
};
extern "C" Node* TreeLinks_14059ae70(Tree*, int);

extern "C" int NewNode_1401F88A0(Tree*);
extern "C" void Phys2_RB24InsertRebalance(Tree*, int);
}

// @decomp va=0x14059a880 symbol=InsertPhysicsTreeEntry_14059A880 status=cleaned name=InsertPhysicsTreeEntry subsys=physics
extern "C" DECOMP_NOINLINE int InsertPhysicsTreeEntry_14059A880(Tree* tree, const Entry* entry)
{
    int parent = -1;
    int index = tree->root;
    bool left = false;
    while (index != -1)
    {
        parent = index;
        if (tree->less(entry, &tree->nodes[index].entry))
        {
            index = TreeLinks_14059ae70(tree, index)->left;
            left = true;
        }
        else
        {
            index = TreeLinks_14059ae70(tree, index)->right;
            left = false;
        }
    }
    index = NewNode_1401F88A0(tree);
    Node& node = tree->nodes[index];
    node.parent = parent;
    node.left = node.right = -1;
    node.tag = 0;
    if (parent != -1)
    {
        Node& branch = tree->nodes[parent];
        if (left)
            branch.left = index;
        else
            branch.right = index;
    }
    else
        tree->root = index;
    Phys2_RB24InsertRebalance(tree, index);
    ++tree->count;
    tree->nodes[index].entry = *entry;
    return index;
}
} // namespace src_m3

// --- Merged from zqrd_makeridges.cpp ---
namespace src_m4 {
// Qhull: constructs ridge structures between a facet and its neighbors.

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


struct Ridge
{
    Set* vertices;
    Facet* top;
    Facet* bottom;
    unsigned flags;
};
__forceinline bool Remove(Set* set, Facet* ridge)
{
    if (!set)
        return false;
    void** it = set->entries;
    while (*it != ridge && *it)
        ++it;
    if (!*it)
        return false;
    int* size = reinterpret_cast<int*>(&set->entries[set->capacity]);
    if (!(*size)--)
        *size = set->capacity;
    void** last = set->entries + *size - 1;
    *it = *last;
    *last = nullptr;
    return true;
}

extern "C" int SetSize_1405845C0(Set*);
extern "C" Ridge* NewRidge_14057D8B0();
extern "C" Set* DeleteNth_140584280(Set*, int, int, int);
}

// @decomp va=0x140575840 symbol=qh_makeridges status=cleaned name=qh_makeridges subsys=physics
extern "C" DECOMP_NOINLINE void qh_makeridges(Facet* f)
{
    Facet* const duplicate = reinterpret_cast<Facet*>(2);
    int hasDuplicate = 0;
    if (!(f->flags & 0x1000))
        return;
    if (qh_IStracing_14D410B54 >= 4)
        PrintStream_1401DBCB0(qh_ferr_14D4114A8, "qh_makeridges: make ridges for f%d\n", f->id);
    f->flags &= ~0x1000;
    if (f->neighbors)
    {
        void** it = f->neighbors->entries;
        while (Facet* n = static_cast<Facet*>(*it))
        {
            ++it;
            if (n == duplicate)
                hasDuplicate = 1;
            else
                n->flags &= ~0x2000;
        }
    }
    if (f->ridges)
    {
        void** it = f->ridges->entries;
        while (Ridge* r = static_cast<Ridge*>(*it))
        {
            ++it;
            Facet* n = r->top == f ? r->bottom : r->top;
            n->flags |= 0x2000;
        }
    }
    if (f->neighbors)
    {
        Facet* n = static_cast<Facet*>(f->neighbors->entries[0]);
        int count = SetSize_1405845C0(f->neighbors);
        for (int i = 0; i < count; n = static_cast<Facet*>(f->neighbors->entries[++i]))
        {
            if (n == duplicate || (n->flags & 0x2000))
                continue;
            Ridge* r = NewRidge_14057D8B0();
            r->vertices = DeleteNth_140584280(f->vertices, qh_hull_dim_14D410D30, i, 0);
            int top = ((f->flags >> 11) ^ i) & 1;
            if (top)
            {
                r->top = f;
                r->bottom = n;
            }
            else
            {
                r->top = n;
                r->bottom = f;
            }
            Append(f->ridges, r);
            Append(n->ridges, r);
        }
    }
    if (hasDuplicate)
        while (Remove(f->neighbors, duplicate))
        {
        }
}
} // namespace src_m4

// --- Merged from zqrd_markvoronoi.cpp ---
namespace src_m5 {
// Physics (QHull): qh_markvoronoi — marks Voronoi vertices and ridge centers across hull facets.

namespace
{
struct Set
{
    int capacity, pad;
    void* entries[1];
};
struct Facet
{
    byte pad[0x18];
    double* normal;
    byte pad20[0x18];
    Facet* next;
    Set* vertices;
    Set* ridges;
    Set* neighbors;
    Set* outside;
    Set* coplanar;
    unsigned visit, id;
    unsigned flags;
};

extern "C" int qh_ATinfinity, qh_num_points, qh_mark_14D4115B0;
extern "C" unsigned qh_vertex_id;
extern "C" Facet* qh_facet_list;
extern "C" void ClearCenters_1405800A0(int);
extern "C" void VertexNeighbors_140583970();
extern "C" Set* PointVertices_140583380();
extern "C" int SkipFacet_1405726D0(Facet*);
}

// @decomp va=0x140569540 symbol=qh_markvoronoi status=cleaned name=qh_markvoronoi subsys=physics
extern "C" DECOMP_NOINLINE Set* qh_markvoronoi(Facet* list, Set* facets, int all, int* __restrict isLower, int* __restrict centers)
{
    ++qh_mark_14D4115B0;
    int lower = 0;
    ClearCenters_1405800A0(1);
    VertexNeighbors_140583970();
    Set* vertices = PointVertices_140583380();
    if (qh_ATinfinity)
        vertices->entries[qh_num_points - 1] = nullptr;
    ++qh_visit_id_14D4115C8;
    if (qh_visit_id_14D4115C8 < qh_vertex_id)
        qh_visit_id_14D4115C8 = qh_vertex_id;
    if (list)
    {
        for (Facet* f = list; f && f->next; f = f->next)
        {
            if ((all || !SkipFacet_1405726D0(f)) && !(f->flags & 0x10000))
            {
                lower = 1;
                break;
            }
        }
    }
    if (facets)
    {
        void** it = facets->entries;
        while (Facet* f = static_cast<Facet*>(*it))
        {
            ++it;
            if ((all || !SkipFacet_1405726D0(f)) && !(f->flags & 0x10000))
            {
                lower = 1;
                break;
            }
        }
    }
    for (Facet* f = qh_facet_list; f && f->next; f = f->next)
    {
        if (f->normal && int((f->flags >> 16) & 1) == lower)
            f->visit = 0;
        else
            f->visit = qh_visit_id_14D4115C8;
        f->flags &= ~0x2000;
        f->flags |= 0x4000;
    }
    int count = 1;
    for (Facet* f = list; f && f->next; f = f->next)
        if (all || !SkipFacet_1405726D0(f))
            f->visit = count++;
    if (facets)
    {
        void** it = facets->entries;
        while (Facet* f = static_cast<Facet*>(*it))
        {
            ++it;
            if (all || !SkipFacet_1405726D0(f))
                f->visit = count++;
        }
    }
    *isLower = lower;
    *centers = count;
    if (qh_IStracing_14D410B54 >= 2)
        PrintStream_1401DBCB0(qh_ferr_14D4114A8, "qh_markvoronoi: islower %d numcenters %d\n", lower, count);
    return vertices;
}
} // namespace src_m5

// --- Merged from zqrd_meminit.cpp ---
namespace src_m6 {
// Physics (QHull): initializes QHull quick-memory pool sizes and allocators.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
    }* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" int qh_flag_14D410B80;
extern "C" int qhmem_trace, qhmem_MAXsizes, qhmem_BUFsize, qhmem_BUFinit, qhmem_ALIGNmask;
extern "C" int qhmem_numsizes;
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" __declspec(noreturn) void QHullError_140588280(int, void*, void*);
extern "C" void MemSize_140572BF0(int);
extern "C" int CompareSizes_140572940(const void*, const void*);
extern "C" void SortSizes_1411BBEE0(void*, size_t, size_t, int (*)(const void*, const void*));

static FORCEINLINE void* Allocate(unsigned size)
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538->methods->Alloc(g_Allocator_14D40B538, size);
}
}

// @decomp va=0x140566770 symbol=InitQHullMemory_140566770 status=cleaned name=InitQHullMemory subsys=physics
extern "C" DECOMP_NOINLINE void InitQHullMemory_140566770()
{
    qhmem_trace = qh_IStracing_14D410B54;
    qhmem_MAXsizes = 18;
    qhmem_BUFsize = 65536;
    qhmem_BUFinit = 131072;
    qhmem_ALIGNmask = 7;
    int* sizes = static_cast<int*>(Allocate(18 * sizeof(int)));
    memset(sizes, 0, 18 * sizeof(int));
    qhmem_sizetable_14D4116A0 = sizes;
    void** lists = static_cast<void**>(Allocate(18 * sizeof(void*)));
    memset(lists, 0, 18 * sizeof(void*));
    qhmem_freelists_14D411698 = lists;
    if (!qhmem_sizetable_14D4116A0 || !qhmem_freelists_14D411698)
    {
        QHullPrint_14058a1c0("qhull error (qh_meminit): insufficient memory\n");
        QHullError_140588280(4, nullptr, nullptr);
    }
    if (qhmem_trace >= 1)
        QHullPrint_14058a1c0("qh_meminitbuffers: memory initialized with alignment %d\n", 8);
    MemSize_140572BF0(40);
    if (qh_flag_14D410B80)
    {
        MemSize_140572BF0(32);
        MemSize_140572BF0(32);
    }
    MemSize_140572BF0(120);
    MemSize_140572BF0(24);
    int bytes = qh_hull_dim_14D410D30 * 8 + 8;
    MemSize_140572BF0(bytes);
    MemSize_140572BF0(qh_normal_size_14D4114B8);
    MemSize_140572BF0(bytes + 8);
    SortSizes_1411BBEE0(qhmem_sizetable_14D4116A0, qhmem_numsizes, sizeof(int), CompareSizes_140572940);
    qhmem_LASTsize_14D411690 = qhmem_sizetable_14D4116A0[qhmem_numsizes - 1];
    if (qhmem_LASTsize_14D411690 >= qhmem_BUFsize || qhmem_LASTsize_14D411690 >= qhmem_BUFinit)
    {
        QHullPrint_14058a1c0("qhull error (qh_memsetup): largest mem size %d is >= buffer size %d or initial buffer size %d\n",
                             qhmem_LASTsize_14D411690, qhmem_BUFsize, qhmem_BUFinit);
        QHullError_140588280(4, nullptr, nullptr);
    }
    qhmem_indextable_14D4116A8 = static_cast<int*>(Allocate((qhmem_LASTsize_14D411690 + 1) * sizeof(int)));
    if (!qhmem_indextable_14D4116A8)
    {
        QHullPrint_14058a1c0("qhull error (qh_memsetup): insufficient memory\n");
        QHullError_140588280(4, nullptr, nullptr);
    }
    for (int i = qhmem_LASTsize_14D411690 + 1; i; )
    {
        --i;
        qhmem_indextable_14D4116A8[i] = i;
    }
    int index = 0;
    for (int i = 0; i <= qhmem_LASTsize_14D411690; ++i)
    {
        if (qhmem_indextable_14D4116A8[i] <= qhmem_sizetable_14D4116A0[index])
            qhmem_indextable_14D4116A8[i] = index;
        else
            qhmem_indextable_14D4116A8[i] = ++index;
    }
}
} // namespace src_m6

// --- Merged from zqrd_memstat.cpp ---
namespace src_m7 {
// Physics (QHull): qh_memstatistics — prints QHull pool allocator usage statistics.

namespace
{
extern "C" int qhmem_BUFsize, qhmem_BUFinit, qhmem_TABLEsize;
extern "C" int qhmem_freesize_14D4116C0, qhmem_cntshort, qhmem_cntlong;
extern "C" int qhmem_cntlongfree, qhmem_totshort_14D4116F4;
extern "C" int qhmem_totlong, qhmem_maxlong, qhmem_cntlarger, qhmem_totlarger;

static FORCEINLINE int ListLength(void* node)
{
    int count = 0;
    while (node)
    {
        ++count;
        node = *static_cast<void**>(node);
    }
    return count;
}
}

// @decomp va=0x140572c80 symbol=qh_memstatistics status=cleaned name=qh_memstatistics subsys=physics
extern "C" DECOMP_NOINLINE void qh_memstatistics(void* fp)
{
    if (!fp)
        return;
    int available = 0;
    for (int i = 0; i < qhmem_TABLEsize; ++i)
        available += ListLength(qhmem_freelists_14D411698[i]) * qhmem_sizetable_14D4116A0[i];

    PrintStream_1401DBCB0(fp, "\nmemory statistics:\n"
        "%7d quick allocations\n"
        "%7d short allocations\n"
        "%7d long allocations\n"
        "%7d short frees\n"
        "%7d long frees\n"
        "%7d bytes of short memory in use\n"
        "%7d bytes of short memory in freelists\n"
        "%7d bytes of long memory allocated (except for input)\n"
        "%7d bytes of long memory in use (in %d pieces)\n"
        "%7d bytes per memory buffer (initially %d bytes)\n",
        qhmem_cntquick_14D4116DC, qhmem_cntshort, qhmem_cntlong, qhmem_cntquickfree_14D4116EC, qhmem_cntlongfree,
        qhmem_totshort_14D4116F4 - qhmem_freesize_14D4116C0 - available, available, qhmem_maxlong, qhmem_totlong,
        qhmem_cntlong - qhmem_cntlongfree, qhmem_BUFsize, qhmem_BUFinit);
    if (qhmem_cntlarger)
    {
        PrintStream_1401DBCB0(fp, "%7d calls to qh_setlarger\n%7.2g     average copy size\n",
                   qhmem_cntlarger, float(qhmem_totlarger) / qhmem_cntlarger);
        PrintStream_1401DBCB0(fp, "  freelists (bytes->count):");
    }
    for (int i = 0; i < qhmem_TABLEsize; ++i)
        PrintStream_1401DBCB0(fp, " %d->%d", qhmem_sizetable_14D4116A0[i], ListLength(qhmem_freelists_14D411698[i]));
    PrintStream_1401DBCB0(fp, "\n\n");
}
} // namespace src_m7

// --- Merged from zqrd_mergecycle.cpp ---
namespace src_m8 {
// Physics (QHull): qh_mergecycle_all — merges all cycle facets detected during hull construction.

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
    if (qh_IStracing_14D410B54 >= 2)
        PrintStream_1401DBCB0(qh_ferr_14D4114A8, "qh_mergecycle_all: begin\n");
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
    if (qh_IStracing_14D410B54 >= 1)
        PrintStream_1401DBCB0(qh_ferr_14D4114A8, "qh_mergecycle_all: merged %d same cycles or facets into coplanar horizons\n", cycles);
}
} // namespace src_m8

// --- Merged from zqrd_mergen.cpp ---
namespace src_m9 {
// Qhull: merges neighbor lists of two facets and updates reciprocal references.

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


extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" void* qhmem_ferr_14D4116D0;
extern "C" void PrintSet_140584480(void*, const char*, Set*);
extern "C" __declspec(noreturn) void QHullError_140588280(int, void*, void*);
extern "C" __declspec(noreturn) void CycleError_140581430();
extern "C" void Compact_140583D10(Set*);
extern "C" void qh_makeridges(Facet*);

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
}

// @decomp va=0x140578410 symbol=qh_mergeneighbors status=cleaned name=qh_mergeneighbors subsys=physics
extern "C" DECOMP_NOINLINE void qh_mergeneighbors(Facet* a, Facet* b)
{
    if (qh_IStracing_14D410B54 >= 4)
        PrintStream_1401DBCB0(qh_ferr_14D4114A8, "qh_mergeneighbors: merge neighbors of f%d and f%d\n", a->id, b->id);
    ++qh_visit_id_14D4115C8;
    if (b->neighbors)
    {
        void** it = b->neighbors->entries;
        while (Facet* n = static_cast<Facet*>(*it))
        {
            ++it;
            n->visit = qh_visit_id_14D4115C8;
        }
    }
    if (a->neighbors)
    {
        void** it = a->neighbors->entries;
        while (Facet* n = static_cast<Facet*>(*it))
        {
            ++it;
            if (n->visit == qh_visit_id_14D4115C8)
            {
                if (n->flags & 0x1000)
                    qh_makeridges(n);
                if (n->neighbors->entries[0] != a)
                    Remove(n->neighbors, a);
                else
                {
                    Remove(n->neighbors, b);
                    Replace(n->neighbors, a, b);
                }
            }
            else if (n != b)
            {
                Append(b->neighbors, n);
                Replace(n->neighbors, a, b);
            }
        }
    }
    Remove(a->neighbors, b);
    Remove(b->neighbors, a);
}
} // namespace src_m9

// --- Merged from zqrd_mergeridges.cpp ---
namespace src_m10 {
// Qhull: deletes shared ridges and transfers remaining ridges from source to destination facet.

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
extern "C" void qh_memfree(void*, int);

__forceinline void Remove(Set* set, Ridge* ridge)
{
    if (!set)
        return;
    void** it = set->entries;
    while (*it != ridge && *it)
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

__forceinline void DeleteRidge(Ridge* ridge)
{
    if (ridge->vertices)
    {
        void** it = ridge->vertices->entries;
        while (Vertex* v = static_cast<Vertex*>(*it))
        {
            ++it;
            v->flags |= 0x4000000;
        }
    }
    Remove(ridge->top->ridges, ridge);
    Remove(ridge->bottom->ridges, ridge);
    if (ridge->vertices)
    {
        int bytes = ridge->vertices->capacity * 8 + 16;
        if (bytes <= qhmem_LASTsize_14D411690)
        {
            ++qhmem_cntquickfree_14D4116EC;
            void** slot = &qhmem_freelists_14D411698[qhmem_indextable_14D4116A8[bytes]];
            *reinterpret_cast<void**>(ridge->vertices) = *slot;
            *slot = ridge->vertices;
        }
        else
            qh_memfree(ridge->vertices, bytes);
        ridge->vertices = nullptr;
    }
    ++qhmem_cntquickfree_14D4116EC;
    void** slot = &qhmem_freelists_14D411698[qhmem_indextable_14D4116A8[sizeof(Ridge)]];
    *reinterpret_cast<void**>(ridge) = *slot;
    *slot = ridge;
}
}

// @decomp va=0x140578790 symbol=qh_mergeridges status=cleaned name=qh_mergeridges subsys=physics
extern "C" DECOMP_NOINLINE void qh_mergeridges(Facet* src, Facet* dest)
{
    if (qh_IStracing_14D410B54 >= 4)
        PrintStream_1401DBCB0(qh_ferr_14D4114A8, "qh_mergeridges: merge ridges of f%d and f%d\n", src->id, dest->id);
    if (dest->ridges)
    {
        void** it = dest->ridges->entries;
        while (Ridge* r = static_cast<Ridge*>(*it))
        {
            ++it;
            if (r->top == src || r->bottom == src)
            {
                DeleteRidge(r);
                --it;
            }
        }
    }
    if (src->ridges)
    {
        void** it = src->ridges->entries;
        while (Ridge* r = static_cast<Ridge*>(*it))
        {
            ++it;
            if (r->top == src)
                r->top = dest;
            else
                r->bottom = dest;
            Append(dest->ridges, r);
        }
    }
}
} // namespace src_m10

// --- Merged from zqrd_merges.cpp ---
namespace src_m11 {
// QHull convex hull polyhedron geometry and IVP compact ledge helpers


// ---------------------------------------------------------------------------
// QHull & IVP structures
// ---------------------------------------------------------------------------

struct qh_setT
{
    s32 maxsize;
    u32 _pad04;
    void* e[1];
};

struct qh_vertexT
{
    qh_vertexT* next;       // +0x00
    qh_vertexT* previous;   // +0x08
    f64* point;             // +0x10
    qh_setT* neighbors;     // +0x18
    u32 visitid;            // +0x20
    union
    {
        u32 id_and_flags;   // +0x24
        struct
        {
            u32 id : 24;
            u32 seen : 1;
            u32 seen2 : 1;
            u32 delridge : 1;
            u32 deleted : 1;
            u32 newlist : 1;
            u32 _res : 3;
        };
    };
};

struct qh_facetT;

struct qh_ridgeT
{
    qh_setT* vertices;      // +0x00
    qh_facetT* top;         // +0x08
    qh_facetT* bottom;      // +0x10
    union
    {
        u32 id_and_flags;   // +0x18
        struct
        {
            u32 id : 24;
            u32 top_flag : 1;
            u32 tested : 1;
            u32 nonconvex : 1;
            u32 _res : 5;
        };
    };
};

struct qh_facetT
{
    u64 f00;                // +0x00
    f64 furthestdist;       // +0x08
    u64 f10;                // +0x10
    f64* normal;            // +0x18
    qh_facetT* replace;     // +0x20
    f64* center;            // +0x28
    u64 f30;                // +0x30
    qh_facetT* next;        // +0x38
    qh_setT* vertices;      // +0x40
    qh_setT* ridges;        // +0x48
    qh_setT* neighbors;     // +0x50
    qh_setT* outsideset;    // +0x58
    qh_setT* coplanarset;   // +0x60
    u32 visitid;            // +0x68
    u32 id;                 // +0x6C
    union
    {
        u32 flags;          // +0x70
        struct
        {
            u32 _f0_8 : 9;
            u32 newfacet : 1;     // bit 9
            u32 visible : 1;      // bit 10
            u32 toporient : 1;    // bit 11
            u32 simplicial : 1;   // bit 12
            u32 seen : 1;         // bit 13
            u32 seen2 : 1;        // bit 14
            u32 _f15 : 1;
            u32 upperdelaunay : 1;// bit 16
            u32 _f17_25 : 9;
            u32 newmerge : 1;     // bit 26 (0x1a)
            u32 _f27_31 : 5;
        };
    };
    u32 _pad74;
};

extern "C"
{
    extern qh_setT* qh_facet_mergeset;
    extern s32 qh_MERGEexact;
    extern s32 qh_POSTmerging;
    extern s32 qhstat_totmerge;
    extern s32 qhstat_maxmerge;
    extern s32 qhstat_postmerge;
    void Util_qsort(void* base, size_t num, size_t size, s32 (__cdecl* cmp)(const void*, const void*));
    s32 qh_compare_facetmerge(const void* a, const void* b);
    s32 qh_compare_facetmerge2(const void* a, const void* b);
    s32 qh_setsize(qh_setT* set);
    s32 qh_test_appendmerge(qh_facetT* f1, qh_facetT* f2);
}

// @decomp va=0x140575310 symbol=qh_getmergeset status=cleaned name=qh_getmergeset subsys=physics
extern "C" DECOMP_NOINLINE void qh_getmergeset(qh_facetT* facetlist)
{
    qh_setsize(qh_facet_mergeset);
    if (qh_IStracing_14D410B54 >= 4)
        PrintStream_1401DBCB0(qh_ferr_14D4114A8, "qh_getmergeset: started.\n");
    ++qh_visit_id_14D4115C8;
    for (qh_facetT* facet = facetlist; facet && facet->next; facet = facet->next)
    {
        if (facet->newmerge)
            continue;
        facet->visitid = qh_visit_id_14D4115C8;
        facet->newmerge = 1;
        if (facet->neighbors)
        {
            auto np = reinterpret_cast<qh_facetT**>(&facet->neighbors->e[0]);
            qh_facetT* neighbor;
            while ((neighbor = *np++) != nullptr)
                neighbor->seen = 0;
        }
        if (facet->ridges)
        {
            auto rp = reinterpret_cast<qh_ridgeT**>(&facet->ridges->e[0]);
            qh_ridgeT* ridge;
            while ((ridge = *rp++) != nullptr)
            {
                if (ridge->tested && !ridge->nonconvex)
                    continue;
                auto* neighbor = ridge->top == facet ? ridge->bottom : ridge->top;
                if (neighbor->seen)
                {
                    ridge->nonconvex = 0;
                    ridge->tested = 1;
                }
                else if (neighbor->visitid != qh_visit_id_14D4115C8)
                {
                    ridge->nonconvex = 0;
                    ridge->tested = 1;
                    neighbor->seen = 1;
                    if (qh_test_appendmerge(facet, neighbor))
                        ridge->nonconvex = 1;
                }
            }
        }
    }
    s32 num = qh_setsize(qh_facet_mergeset);
    if (qh_MERGEexact)
    {
        Util_qsort(&qh_facet_mergeset->e[0], static_cast<size_t>(num), sizeof(void*), qh_compare_facetmerge);
    }
    else
    {
        Util_qsort(&qh_facet_mergeset->e[0], static_cast<size_t>(num), sizeof(void*), qh_compare_facetmerge2);
    }
    if (qh_POSTmerging)
    {
        qhstat_postmerge += num;
    }
    else
    {
        qhstat_totmerge += num;
        qhstat_maxmerge = (qhstat_maxmerge < num) ? num : qhstat_maxmerge;
    }
    if (qh_IStracing_14D410B54 >= 2)
    {
        PrintStream_1401DBCB0(qh_ferr_14D4114A8, "qh_getmergeset: %d merges found\n", num);
    }
}
} // namespace src_m11

// --- Merged from zqrd_message.cpp ---
namespace src_m12 {
// VPhysics: formats and dispatches indented physics diagnostic messages and warnings.

namespace
{
struct Buffer
{
    byte* volatile data;
    ptrdiff_t capacity, grow, get, put;
    byte error, flags;
    int tabs;
    ptrdiff_t maxPut, offset;
    bool (*getOverflow)(Buffer*, ptrdiff_t);
    bool (*putOverflow)(Buffer*, ptrdiff_t);
};
}
extern "C" void Put_14047EC90(Buffer*, const void*, ptrdiff_t);
extern "C" void PutChar_1401C8240(Buffer*, byte);
extern "C" void Tabs_1401C7E70(Buffer*);
extern "C" const char* FindChar_14119E744(const char*, int);

extern "C" u64* COM_GetPrintMessageBuffer();
extern "C" int Vsnprintf_1411ABF48(u64, char*, size_t, const char*, void*, va_list);

namespace
{
struct Listener
{
    virtual void Reserved() = 0;
    virtual void Message(const char*) = 0;
    virtual void Warning(const char*) = 0;
};

struct MessageQueue
{
    char pad[0x28];
    Listener** listeners;
    char pad2[0x10];
    int count;
    char pad3[0x8c];
    Buffer output;
};

static FORCEINLINE byte LastByte(Buffer* b)
{
    ptrdiff_t pos = b->put - b->offset;
    _ReadBarrier();
    return (pos + b->data)[-1];
}

static FORCEINLINE void WriteType(Buffer* __restrict b, byte type)
{
    if ((b->flags & 1) && b->put && LastByte(b) == '\n')
        Tabs_1401C7E70(b);
    PutChar_1401C8240(b, type);
}

static FORCEINLINE void WriteMessage(Buffer* __restrict b, const char* text)
{
    if (!(b->flags & 1))
    {
        Put_14047EC90(b, text, strlen(text) + 1);
        return;
    }
    if (!(b->flags & 16) && b->tabs > 0)
    {
        if (b->put && LastByte(b) == '\n')
            Tabs_1401C7E70(b);
        while (const char* newline = FindChar_14119E744(text, '\n'))
        {
            Put_14047EC90(b, text, int(newline - text + 1));
            text = newline + 1;
            if (!*text)
                break;
            Tabs_1401C7E70(b);
        }
    }
    size_t length = strlen(text);
    if (length)
        Put_14047EC90(b, text, length);
}
}

// @decomp va=0x1405992a0 symbol=DispatchMessage_1405992A0 status=cleaned name=DispatchMessage subsys=physics
extern "C" DECOMP_NOINLINE void DispatchMessage_1405992A0(MessageQueue* self, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    char buffer[8192];
    const char* message = format;
    auto savedArgs = args;
    const u64 options = *COM_GetPrintMessageBuffer() | 1;
    Vsnprintf_1411ABF48(options, buffer, sizeof(buffer) - 1, message, nullptr, savedArgs);
    va_end(args);
    buffer[sizeof(buffer) - 1] = 0;
    const int count = self->count;
    if (!count)
    {
        WriteType(&self->output, 1);
        WriteMessage(&self->output, buffer);
    }
    else
        for (int j = 0; j < count; ++j)
            self->listeners[j]->Message(buffer);
}

// @decomp va=0x140599470 symbol=DispatchWarning_140599470 status=cleaned name=DispatchWarning subsys=physics
extern "C" DECOMP_NOINLINE void DispatchWarning_140599470(MessageQueue* self, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    char buffer[8192];
    const char* message = format;
    auto savedArgs = args;
    const u64 options = *COM_GetPrintMessageBuffer() | 1;
    Vsnprintf_1411ABF48(options, buffer, sizeof(buffer) - 1, message, nullptr, savedArgs);
    va_end(args);
    buffer[sizeof(buffer) - 1] = 0;
    const int count = self->count;
    if (!count)
    {
        WriteType(&self->output, 2);
        WriteMessage(&self->output, buffer);
    }
    else
        for (int j = 0; j < count; ++j)
            self->listeners[j]->Warning(buffer);
}
} // namespace src_m12

// --- Merged from zqrd_nested.cpp ---
namespace src_m13 {
namespace
{
struct Allocator
{
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void free(void*) = 0;
};

extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();

struct Storage
{
    byte reserved[24];
    void* data;
    ptrdiff_t capacity, grow;
    ptrdiff_t size;

    FORCEINLINE void Purge()
    {
        size = 0;
        if (grow < 0)
            return;
        if (data)
        {
            auto* allocator = g_allocator_14D40B538;
            auto* storage = data;
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc();
                storage = data;
                g_allocator_14D40B538 = allocator;
            }
            allocator->free(storage);
            data = nullptr;
        }
        capacity = 0;
    }
};

struct StorageArray
{
    Storage* data;
    ptrdiff_t capacity, grow;
    int count;
};
}

// @decomp va=0x14059a7b0 symbol=ClearNestedStorage_14059A7B0 status=cleaned name=ClearNestedStorage subsys=physics
extern "C" DECOMP_NOINLINE void ClearNestedStorage_14059A7B0(StorageArray* array)
{
    for (int i = array->count - 1; i >= 0; --i)
        array->data[i].Purge();
    array->count = 0;
}
} // namespace src_m13

// --- Merged from zqrd_offsets.cpp ---
namespace src_m14 {
// Physics (QHull): emits offset line geometry relative to a facet plane.

namespace
{
struct Color
{
    double r, g, b;
};
}

extern "C" {
    void Normalize_14055CC80(double* vec, s32 dim, s32 toporient);
    void PrintLine_14056FB80(void* hull, const double* p1, const double* p2, const Color* out);
}
// @decomp va=0x140570b10 symbol=DrawOffset_140570B10 status=cleaned name=DrawOffset subsys=physics
extern "C" DECOMP_NOINLINE void DrawOffset_140570B10(void* hull, const double* base, const double* dir, const double* other, double scale, const Color* out)
{
    struct OffsetVectors
    {
        double padding[2];
        double tmp[4];
        double res[4];
    } storage;
    double* tmp = storage.tmp;
    double* res = storage.res;
    s32 k = qh_hull_dim_14D410D30;
    while (k--)
    {
        if (other)
            tmp[k] = base[k] - other[k];
        else if (dir)
            tmp[k] = dir[k];
        else
            tmp[k] = 0.0;
    }
    if (other)
        Normalize_14055CC80(tmp, qh_hull_dim_14D410D30, 1);
    k = qh_hull_dim_14D410D30;
    while (k--)
        res[k] = base[k] + scale * tmp[k];
    if (hull)
        PrintLine_14056FB80(hull, base, res, out);
}

// @decomp va=0x140570c00 symbol=DrawOffsets_140570C00 status=cleaned name=DrawOffsets subsys=physics
extern "C" DECOMP_NOINLINE void DrawOffsets_140570C00(void* output, const double* point, const double* plane, const double* origin, double offset)
{
    const Color red = {1.0, 0.0, 0.0};
    const Color yellow = {1.0, 1.0, 0.0};
    DrawOffset_140570B10(output, point, plane, origin, offset, &red);
    DrawOffset_140570B10(output, point, plane, origin, -offset, &yellow);
}
} // namespace src_m14

// --- Merged from zqrd_physics.cpp ---
namespace src_m15 {
// VPhysics: compact flag, invoke, register, stream print, and range peek helpers.

namespace
{
struct FlagTable
{
    void* unused[17];
    void (*Set)(void*, u16);
    u16 (*Get)(void*);
};

struct Handler
{
    void* pad[3];
    void (*Invoke)(void*, byte);
};

struct Registry
{
    struct Table
    {
        void* pad[8];
        void (*Register)(Registry*, int, void*, int, void*);
    }* vtable;
};

struct Range
{
    int pad[4];
    int left, top, right, bottom;
};

struct RangeStack
{
    byte pad[0xf0];
    Range* entries;
    u64 unused[2];
    int count;
};
}

extern "C" Registry* g_Registry_14D414768;
extern "C" u64* COM_GetPrintMessageBuffer();
extern "C" int Vfprintf_1411ABD60(u64, void*, const char*, void*, va_list);

// @decomp va=0x1405b8e40 symbol=AddFlags_1405B8E40 status=cleaned name=AddFlags subsys=physics
extern "C" DECOMP_NOINLINE u16 AddFlags_1405B8E40(FlagTable** self, u16 flags)
{
    u16 result = (*self)->Get(self) | flags;
    (*self)->Set(self, result);
    return result;
}

// @decomp va=0x1405b8e20 symbol=Invoke_1405B8E20 status=cleaned name=Invoke subsys=physics
extern "C" DECOMP_NOINLINE void Invoke_1405B8E20(Handler* self, void* target, byte value)
{
    self->Invoke(target, value);
}

// @decomp va=0x1405b94a0 symbol=Register_1405B94A0 status=cleaned name=Register subsys=physics
extern "C" DECOMP_NOINLINE void Register_1405B94A0(void* value)
{
    Registry* registry = g_Registry_14D414768;
    registry->vtable->Register(registry, 0, value, -1, nullptr);
}

// @decomp va=0x1401dbcb0 symbol=PrintStream_1401DBCB0 status=cleaned name=PrintStream subsys=physics
extern "C" DECOMP_NOINLINE int PrintStream_1401DBCB0(void* stream, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    const char* message = format;
    va_list savedArgs = args;
    u64 options = *COM_GetPrintMessageBuffer();
    int result = Vfprintf_1411ABD60(options, stream, message, nullptr, savedArgs);
    va_end(args);
    return result;
}

// @decomp va=0x140549a80 symbol=PeekRange_140549A80 status=cleaned name=PeekRange subsys=physics
extern "C" DECOMP_NOINLINE void PeekRange_140549A80(RangeStack* self, int* left, int* right, int* top, int* bottom)
{
    if (self->count)
    {
        _ReadBarrier();
        const Range& entry = (self->entries + self->count)[-1];
        *left = entry.left;
        *right = entry.right;
        *top = entry.top;
        *bottom = entry.bottom;
    }
}
} // namespace src_m15

// --- Merged from zqrd_pipes.cpp ---
namespace src_m16 {
namespace
{
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* InitAllocator_140462930();
struct String
{
    char* data;
    size_t capacity;
    s64 grow;
    size_t length;
    ~String()
    {
        length = 0;
        if (grow >= 0 && data)
        {
            if (!g_Allocator_14D40B538)
                g_Allocator_14D40B538 = InitAllocator_140462930();
            g_Allocator_14D40B538->Free(data);
        }
    }
};
struct Pipe { void* read; void* write; };
struct Params { Pipe input, output, error; void* process; String command; int status; };
struct Security { u32 size; void* descriptor; int inherit; };
extern "C" __declspec(dllimport) int CreatePipe(void**, void**, Security*, u32);
extern "C" __declspec(dllimport) int CloseHandle(void*);
extern "C" __declspec(dllimport) void* GetCurrentProcess();
extern "C" __declspec(dllimport) int DuplicateHandle(void*, void*, void*, void**, u32, int, u32);
extern "C" void CUtlString_SetDirect(String*, const char*, size_t);
extern "C" void* Launch_14059F320(void*, Params*, u32, void*);
}

// @decomp va=0x14059f630 symbol=LaunchWithPipes_14059F630 status=cleaned name=LaunchWithPipes subsys=physics
extern "C" DECOMP_NOINLINE void* LaunchWithPipes_14059F630(void* self, const char* command, u32 flags, void* options)
{
    alignas(16) Params params;
    params.command.data = nullptr;
    _mm_store_si128(reinterpret_cast<__m128i*>(&params.command.capacity), _mm_setzero_si128());
    params.command.length = 0;
    CUtlString_SetDirect(&params.command, command, command ? strlen(command) + 1 : 0);
    void* invalid = (void*)-1;
    if (!(flags & 1))
    {
        params.error.write = invalid;
        params.error.read = invalid;
        params.input.write = invalid;
        params.input.read = invalid;
        params.output.write = invalid;
        params.output.read = invalid;
        return Launch_14059F320(self, &params, flags, options);
    }
    Security security;
    security.size = sizeof(security);
    security.inherit = 1;
    security.descriptor = nullptr;
    u32 size = (flags & 16) << 16;
    if (!CreatePipe(&params.output.read, &params.output.write, &security, size))
        return nullptr;
    if (CreatePipe(&params.input.read, &params.input.write, &security, size))
    {
        int ok;
        if (flags & 4)
            ok = CreatePipe(&params.error.read, &params.error.write, &security, size);
        else
        {
            ok = DuplicateHandle(GetCurrentProcess(), params.output.write, GetCurrentProcess(), &params.error.write, 0, 1, 2);
            params.error.read = invalid;
        }
        if (ok)
        {
            void* result = Launch_14059F320(self, &params, flags, options);
            if (result)
                return result;
            CloseHandle(params.error.read);
            CloseHandle(params.error.write);
        }
        CloseHandle(params.input.read);
        CloseHandle(params.input.write);
    }
    CloseHandle(params.output.read);
    CloseHandle(params.output.write);
    return nullptr;
}
} // namespace src_m16

// --- Merged from zqrd_point3d.cpp ---
namespace src_m17 {
// Physics (QHull): prints 3D coordinates of a hull point.

extern "C" int PointId_14057D980(double*);

// @decomp va=0x140570350 symbol=PrintPoint3D_140570350 status=cleaned name=PrintPoint3D subsys=physics
extern "C" DECOMP_NOINLINE void PrintPoint3D_140570350(void* fp, double* point)
{
    double coords[4];
    int count = 0;
    for (int i = 0; i < qh_hull_dim_14D410D30; ++i)
    {
        if (qh_hull_dim_14D410D30 == 4)
        {
            if (i != qh_DROPdim_14D410B28)
                coords[count++] = point[i];
        }
        else if (i == qh_DROPdim_14D410B28)
            coords[count++] = 0.0;
        else
            coords[count++] = point[i];
    }
    while (count < 3)
        coords[count++] = 0.0;
    for (int i = 0; i < 3; ++i)
        PrintStream_1401DBCB0(fp, "%8.4g ", coords[i]);
    PrintStream_1401DBCB0(fp, " # p%d\n", PointId_14057D980(point));
}
} // namespace src_m17

// --- Merged from zqrd_pool.cpp ---
namespace src_m18 {
// Physics memory pool block allocator.


struct IMemAlloc_Phys24
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAlloc_Phys24* g_pMemAlloc;
extern "C" IMemAlloc_Phys24* CreateGlobalMemAlloc();
extern "C" void OutOfMem_140464c60(const char* msg);


static FORCEINLINE IMemAlloc_Phys24* GetMemAlloc_Phys24()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

struct PoolBlob_Phys24
{
    PoolBlob_Phys24* m_pPrev;
    s64 m_NumBlocks;
};

struct MemPool24_Phys24
{
    PoolBlob_Phys24* m_pHead;
    s64 m_NumAllocated;
    s64 m_BlocksPerBlob;
};

// Allocates a new 24-byte-block memory slab rounded up to the pool growth step and appends it to the blob chain.
// @decomp va=0x14059fe60 symbol=MemPool24_AddBlob_59fe60 status=cleaned name=MemPool24::AddBlob subsys=physics
extern "C" DECOMP_NOINLINE void MemPool24_AddBlob_59fe60(MemPool24_Phys24* self, s64 numBlocks)
{
    s64 b = self->m_BlocksPerBlob;
    if (!b)
        b = self->m_NumAllocated ? self->m_NumAllocated : 2;
    s64 step = b;
    if (b < numBlocks)
    {
        s64 a = numBlocks - 1;
        b += a;
        b = b - b % step;
    }
    self->m_NumAllocated += b;
    PoolBlob_Phys24* pBlob = (PoolBlob_Phys24*)GetMemAlloc_Phys24()->Alloc(sizeof(PoolBlob_Phys24) + (size_t)b * 24);
    if (!pBlob)
        OutOfMem_140464c60("CUtlFixedMemory overflow!\n");
    PoolBlob_Phys24* head = self->m_pHead;
    pBlob->m_pPrev = nullptr;
    pBlob->m_NumBlocks = b;
    if (!head)
    {
        self->m_pHead = pBlob;
        return;
    }
    PoolBlob_Phys24* cur = head;
    PoolBlob_Phys24* next = cur->m_pPrev;
    if (next)
    {
        do
        {
            cur = next;
            next = next->m_pPrev;
        } while (next);
    }
    cur->m_pPrev = pBlob;
}
} // namespace src_m18

// --- Merged from zqrd_pridges.cpp ---
namespace src_m19 {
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
extern "C" int qh_deleted_14D411588;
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
            PrintStream_1401DBCB0(fp, " r%d", r->flags & 0xffffff);
        }
    }
    PrintStream_1401DBCB0(fp, "\n");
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
        PrintStream_1401DBCB0(fp, "    - ridges (ids may be garbage):");
        PrintIds(fp, f->ridges);
        return;
    }
    PrintStream_1401DBCB0(fp, "    - ridges:\n");
    if (f->ridges)
    {
        void** it = f->ridges->entries;
        while (Ridge* r = static_cast<Ridge*>(*it))
        {
            ++it;
            r->flags &= ~0x1000000;
        }
    }
    if (qh_hull_dim_14D410D30 == 3)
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
        PrintStream_1401DBCB0(fp, "     - all ridges:");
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
} // namespace src_m19

// --- Merged from zqrd_printids.cpp ---
namespace src_m20 {
// Physics (QHull): qh_printpointid — prints point IDs from a QHull point set.

namespace
{
struct PointSet
{
    int maxsize;
    union Slot { double* point; int size; } e[1];
};
extern "C"
{
    extern double* qh_interior_point;
    extern double* qh_first_point;
    extern int qh_num_points;
    extern PointSet* qh_other_points;
}

static FORCEINLINE int FindPoint(PointSet* set, double* point)
{
    int size = set->e[set->maxsize].size;
    size = size ? size - 1 : set->maxsize;
    if (size > set->maxsize)
        return -1;
    auto* it = set->e;
    for (int i = 0; i < size; ++i)
        if ((it++)->point == point)
            return i;
    return -1;
}

static FORCEINLINE int PointId(double* point)
{
    if (!point)
        return -3;
    if (point == qh_interior_point)
        return -2;
    if (point >= qh_first_point && point < qh_first_point + qh_num_points * qh_hull_dim_14D410D30)
        return static_cast<int>(point - qh_first_point) / qh_hull_dim_14D410D30;
    int i = FindPoint(qh_other_points, point);
    return i == -1 ? -1 : qh_num_points + i;
}
}

// @decomp va=0x140560220 symbol=qh_printpointid status=cleaned name=qh_printpointid subsys=physics
extern "C" DECOMP_NOINLINE void qh_printpointid(void* file, const char* label, PointSet* set)
{
    if (label)
    {
        PrintStream_1401DBCB0(file, "%s", label);
        if (set)
        {
            auto* it = set->e;
            double* point;
            while ((point = (it++)->point) != nullptr)
                PrintStream_1401DBCB0(file, " p%d", PointId(point));
        }
    }
    else if (set)
    {
        auto* it = set->e;
        double* point;
        while ((point = (it++)->point) != nullptr)
            PrintStream_1401DBCB0(file, " %d", PointId(point));
    }
    PrintStream_1401DBCB0(file, "\n");
}
} // namespace src_m20

// --- Merged from zqrd_project.cpp ---
namespace src_m21 {
// Physics (QHull): prints ridges belonging to a hull facet.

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

extern "C" int qh_printed_ridges, qh_visible_14D411588;
extern "C" int qh_skip_14D410BE0, qh_good_14D410C70, qh_dots_14D410B24;
struct Ridge
{
    Set* vertices;
    Facet* top;
    Facet* bottom;
    unsigned flags;
};

extern "C" int qh_projected_14D4118A8;
extern "C" void DistPlane_14055B4F0(double*, Facet*, double*);
extern "C" double* ProjectPoint_14055CFE0(double*, Facet*, double);
extern "C" void PrintRidge_14056F600(void*, Facet*, Facet*, Set*, double*);
extern "C" void qh_memfree(void*, int);
}

// @decomp va=0x14056dc90 symbol=PrintFacetRidges_14056DC90 status=cleaned name=PrintFacetRidges subsys=physics
extern "C" DECOMP_NOINLINE void PrintFacetRidges_14056DC90(void* fp, Facet* f, double* color)
{
    f->visit = qh_visit_id_14D4115C8;
    if (qh_skip_14D410BE0 || ((f->flags & 0x400) && qh_visible_14D411588) || !f->ridges)
        return;
    void** itRidge = f->ridges->entries;
    while (Ridge* ridge = static_cast<Ridge*>(*itRidge))
    {
        ++itRidge;
        Facet* other = ridge->top == f ? ridge->bottom : ridge->top;
        if (other->visit == qh_visit_id_14D4115C8 || (qh_good_14D410C70 && !(other->flags & 0x40000)))
            continue;
        if (qh_dots_14D410B24)
            PrintRidge_14056F600(fp, f, other, ridge->vertices, color);
        else
        {
            if (qh_DROPdim_14D410B28 >= 0)
                PrintStream_1401DBCB0(fp, "OFF 3 1 1 # f%d\n", f->id);
            else
            {
                ++qh_printed_ridges;
                PrintStream_1401DBCB0(fp, "# r%d between f%d f%d\n", ridge->flags & 0xffffff, f->id, other->id);
            }
            if (ridge->vertices)
            {
                void** it = ridge->vertices->entries;
                while (Vertex* v = static_cast<Vertex*>(*it))
                {
                    ++it;
                    ++qh_projected_14D4118A8;
                    double distance;
                    DistPlane_14055B4F0(v->point, f, &distance);
                    double* point = ProjectPoint_14055CFE0(v->point, f, distance);
                    for (int i = 0; i < qh_hull_dim_14D410D30; ++i)
                        if (i != qh_DROPdim_14D410B28)
                            PrintStream_1401DBCB0(fp, "%8.4g ", point[i]);
                    PrintStream_1401DBCB0(fp, "\n");
                    qh_memfree(point, qh_normal_size_14D4114B8);
                }
            }
            if (qh_DROPdim_14D410B28 >= 0)
                PrintStream_1401DBCB0(fp, "3 0 1 2 %8.4g %8.4g %8.4g\n", color[0], color[1], color[2]);
        }
    }
}
} // namespace src_m21

// --- Merged from zqrd_pvisible.cpp ---
namespace src_m22 {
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

struct Vertex
{
    byte pad[0x10];
    double* point;
};
extern "C" int qh_onlymax_14D410BB4, qh_numoutside_14D411530;
extern "C" unsigned qh_facets_14D411538;
extern "C" double qh_maxplane_14D411578, qh_outside_14D410AF0;
extern "C" int qh_interior_14D410B60, qh_keep_14D410D2C, qh_coplanar_14D410B5C;
extern "C" Facet* qh_visible_14D4114E8;
extern "C" Facet* qh_newfacet_14D4114E0;
extern "C" Set* qh_deleted_14D4115F8;
extern "C" int SetSize_1405845C0(Set*);
extern "C" void PartitionPoint_14055A440(double*, Facet*);
extern "C" void PartitionCoplanar_14055A190(double*, Facet*, double*);
extern "C" __declspec(noreturn) void CycleError_140581430(Facet*);
}

// @decomp va=0x14055a6c0 symbol=qh_partitionvisible status=cleaned name=qh_partitionvisible subsys=physics
extern "C" DECOMP_NOINLINE void qh_partitionvisible(int, int* __restrict outside)
{
    int coplanar = 0;
    if (qh_onlymax_14D410BB4 && qh_maxplane_14D411578 > qh_outside_14D410AF0)
        qh_outside_14D410AF0 = qh_maxplane_14D411578;
    *outside = 0;
    for (Facet* f = qh_visible_14D4114E8; f && (f->flags & 0x400); f = f->next)
    {
        if (!f->outside && !f->coplanar)
            continue;
        Facet* replacement = f->cycle;
        unsigned count = 0;
        while (replacement && (replacement->flags & 0x400))
        {
            replacement = replacement->cycle;
            if (count++ > qh_facets_14D411538)
                CycleError_140581430(f);
        }
        if (!replacement)
            replacement = qh_newfacet_14D4114E0;
        if (f->outside)
        {
            int n = SetSize_1405845C0(f->outside);
            qh_numoutside_14D411530 -= n;
            *outside += n;
            if (f->outside)
            {
                void** it = f->outside->entries;
                while (double* point = static_cast<double*>(*it))
                {
                    ++it;
                    PartitionPoint_14055A440(point, replacement);
                }
            }
        }
        if (f->coplanar && (qh_coplanar_14D410B5C + qh_interior_14D410B60 + qh_keep_14D410D2C))
        {
            coplanar += SetSize_1405845C0(f->coplanar);
            if (f->coplanar)
            {
                void** it = f->coplanar->entries;
                while (double* point = static_cast<double*>(*it))
                {
                    ++it;
                    PartitionCoplanar_14055A190(point, replacement, nullptr);
                }
            }
        }
    }
    if (qh_deleted_14D4115F8)
    {
        void** it = qh_deleted_14D4115F8->entries;
        while (Vertex* v = static_cast<Vertex*>(*it))
        {
            ++it;
            if (v->point)
                PartitionCoplanar_14055A190(v->point, qh_newfacet_14D4114E0, nullptr);
        }
    }
    if (qh_IStracing_14D410B54 >= 1)
        PrintStream_1401DBCB0(qh_ferr_14D4114A8, "qh_partitionvisible: partitioned %d points from outsidesets and %d points from coplanarsets\n", *outside, coplanar);
}
} // namespace src_m22

// --- Merged from zqrd_qhmem.cpp ---
namespace src_m23 {
// Physics (QHull): qh_memalloc — allocates a block from the QHull quick-memory pool or heap.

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

extern "C"
{
    extern int qhmem_BUFsize, qhmem_BUFinit;
    extern int qhmem_ALIGNmask;
    extern byte* qhmem_curbuffer;
    extern byte* qhmem_freemem;
    extern int qhmem_freesize_14D4116C0;
    extern int qhmem_IStracing;
    extern int qhmem_cntshort, qhmem_cntlong, qhmem_curlong;
    extern int qhmem_totshort_14D4116F4, qhmem_totlong, qhmem_maxlong;
    void QHull_PrintFunc(const char*, ...);
    void qh_errexit(int, void*, void*);
}

static FORCEINLINE byte* Allocate(size_t size)
{
    auto* result = static_cast<byte*>(VectorAllocatorInstance()->Alloc(size));
    if (!result)
    {
        QHull_PrintFunc("qhull error (qh_memalloc): insufficient memory\n");
        qh_errexit(4, nullptr, nullptr);
    }
    return result;
}
}

// @decomp va=0x140572950 symbol=qh_memalloc status=cleaned name=qh_memalloc subsys=physics
extern "C" DECOMP_NOINLINE void* qh_memalloc(int size)
{
    if (static_cast<unsigned>(size) <= static_cast<unsigned>(qhmem_LASTsize_14D411690))
    {
        int index = qhmem_indextable_14D4116A8[size];
        auto* head = &qhmem_freelists_14D411698[index];
        void* item = *head;
        if (item)
        {
            ++qhmem_cntquick_14D4116DC;
            *head = *static_cast<void**>(*head);
            return item;
        }
        int bytes = qhmem_sizetable_14D4116A0[index];
        ++qhmem_cntshort;
        if (bytes > qhmem_freesize_14D4116C0)
        {
            int block = !qhmem_curbuffer ? qhmem_BUFinit : qhmem_BUFsize;
            qhmem_totshort_14D4116F4 += block;
            byte* data = Allocate(static_cast<unsigned>(block));
            *reinterpret_cast<byte**>(data) = qhmem_curbuffer;
            qhmem_curbuffer = data;
            int offset = (8 + qhmem_ALIGNmask) & ~qhmem_ALIGNmask;
            qhmem_freemem = data + offset;
            qhmem_freesize_14D4116C0 = block - offset;
        }
        byte* result = qhmem_freemem;
        qhmem_freemem += bytes;
        qhmem_freesize_14D4116C0 -= bytes;
        return result;
    }

    if (!qhmem_indextable_14D4116A8)
    {
        QHull_PrintFunc("qhull internal error (qh_memalloc): qhmem has not been initialized.\n");
        qh_errexit(5, nullptr, nullptr);
    }
    ++qhmem_cntlong;
    ++qhmem_curlong;
    qhmem_totlong += size;
    if (qhmem_maxlong < qhmem_totlong)
        qhmem_maxlong = qhmem_totlong;
    byte* result = Allocate(static_cast<unsigned>(size));
    if (qhmem_IStracing >= 5)
        QHull_PrintFunc("qh_memalloc long: %d bytes at %p\n", size, result);
    return result;
}
} // namespace src_m23
