// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"
#include <emmintrin.h>
#include <algorithm>

// --- Merged from zq2r_neighbor_intersections.cpp ---
namespace src_m0 {
namespace
{
template<class T>
static FORCEINLINE T* Address(T* pointer)
{
    u64 address;
    _addcarry_u64(0, u64(pointer), 0, &address);
    return reinterpret_cast<T*>(address);
}

struct Set
{
    int capacity, pad;
    void* entries[1];
};
struct Facet
{
    byte pad[0x40];
    Set* vertices;
    byte pad48[0x28];
    unsigned flags;
};
struct Vertex
{
    byte pad[0x10];
    void* point;
    Set* neighbors;
    int visit;
    unsigned flags;
};

extern "C" void qh_fprintf_1401DBCB0(void*, const char*, ...);
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" void QHullError_140588280(int, void*, void*);
extern "C" int SetSize_1405845C0(Set*);
extern "C" Set* PopTemp_140584780();
extern "C" void PushTemp_140584840(Set*);
extern "C" Set* qhmem_tempstack_14D4116C8;
extern "C" int qhmem_LASTsize_14D411690, qhmem_cntquickfree_14D4116EC;
extern "C" int* qhmem_indextable_14D4116A8;
extern "C" void** qhmem_freelists_14D411698;
extern "C" void qh_memfree(void*, int);

static FORCEINLINE void FreeTemp(Set* set)
{
    Set* last = PopTemp_140584780();
    if (last != set)
    {
        PushTemp_140584840(last);
        QHullPrint_14058a1c0("qhull internal error (qh_settempfree): set %p (size %d) was not last temporary allocated (depth %d, set %p, size %d)\n",
                             set, SetSize_1405845C0(set), SetSize_1405845C0(qhmem_tempstack_14D4116C8) + 1, last, SetSize_1405845C0(last));
        QHullError_140588280(5, nullptr, nullptr);
    }
    int bytes = set->capacity * 8 + 16;
    if (bytes <= qhmem_LASTsize_14D411690)
    {
        ++qhmem_cntquickfree_14D4116EC;
        void** slot = &qhmem_freelists_14D411698[qhmem_indextable_14D4116A8[bytes]];
        *reinterpret_cast<void**>(set) = *slot;
        *slot = set;
    }
    else
        qh_memfree(set, bytes);
}
}

extern "C" Set* NewSet_1405841B0(int);
extern "C" Set* Intersect_140583890(Set*, Set*);
extern "C" void RemoveVertex_140583F90(Set*, Vertex*);
extern "C" void FreeTemp_1405846E0(Set**);
extern "C" int qh_intersections_14D4119E0, qh_empty_14D4119D0, qh_IStracing_14D410B54;
extern "C" void* qh_ferr_14D4114A8;

// @decomp va=0x1405797f0 symbol=qh_neighbor_intersections status=cleaned name=qh_neighbor_intersections subsys=physics
extern "C" DECOMP_NOINLINE Set* qh_neighbor_intersections(Vertex* v)
{
    if (v->neighbors)
    {
        void** it = v->neighbors->entries;
        while (Facet* f = static_cast<Facet*>(*it))
        {
            ++it;
            if (f->flags & 0x1000)
                return nullptr;
        }
    }
    Facet* a = static_cast<Facet*>(v->neighbors->entries[0]);
    Facet* b = static_cast<Facet*>(v->neighbors->entries[1]);
    ++qh_intersections_14D4119E0;
    if (!a)
        return nullptr;
    Set* vertices;
    if (!b)
    {
        Set* src = a->vertices;
        int length = *reinterpret_cast<int*>(&src->entries[src->capacity]);
        int n = length ? length - 1 : src->capacity;
        vertices = NewSet_1405841B0(n);
        *reinterpret_cast<int*>(&vertices->entries[vertices->capacity]) = n + 1;
        memcpy(vertices->entries, src->entries, (n + 1) * sizeof(void*));
    }
    else
        vertices = Intersect_140583890(a->vertices, b->vertices);
    PushTemp_140584840(vertices);
    RemoveVertex_140583F90(vertices, v);
    if (v->neighbors)
    {
        Facet* f = static_cast<Facet*>(v->neighbors->entries[0]);
        int size = SetSize_1405845C0(v->neighbors);
        for (int i = 0; i < size; f = static_cast<Facet*>(v->neighbors->entries[++i]))
        {
            if (i < 2)
                continue;
            ++qh_intersections_14D4119E0;
            Set* common = Intersect_140583890(vertices, f->vertices);
            if (vertices)
                FreeTemp(Address(vertices));
            vertices = common;
            Set* current = vertices;
            PushTemp_140584840(vertices);
            if (!vertices->entries[0])
            {
                ++qh_empty_14D4119D0;
                FreeTemp_1405846E0(&current);
                return nullptr;
            }
        }
    }
    if (qh_IStracing_14D410B54 >= 3)
        qh_fprintf_1401DBCB0(qh_ferr_14D4114A8, "qh_neighbor_intersections: %d vertices in neighbor intersection of v%d\n", SetSize_1405845C0(vertices), v->flags & 0xffffff);
    return vertices;
}
} // namespace src_m0

// --- Merged from zqnt_initbuilder.cpp ---
namespace src_m1 {
namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
        void* unused[3];
        void (*Free)(Allocator*, void*);
    }* methods;
};

static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}

static FORCEINLINE void* Allocate(size_t size)
{
    Memory();
    return g_Allocator_14D40B538->methods->Alloc(g_Allocator_14D40B538, size);
}

static FORCEINLINE void* AllocateZeroed(int size)
{
    void* result = Allocate(size);
    memset(result, 0, size);
    return result;
}

template<class T>
static FORCEINLINE T& Element(T* base, int index)
{
    u64 offset = sizeof(T) * index;
    u64 address;
    _addcarry_u64(0, 0, reinterpret_cast<u64>(base), &address);
    return *reinterpret_cast<T*>(address + offset);
}

struct Source
{
    struct Vertex { float x, y, z; int id; };
    int pointCount;
    Vertex* points;
    byte state[16];
    int edgeCount;
};
struct Solid
{
    struct Point
    {
        float x, y, z;
        int id;
        Solid* owner;
        void* edge;

        FORCEINLINE void Set(float px, float py, float pz)
        {
            x = px;
            y = py;
            z = pz;
        }
    };
    struct Edge
    {
        void* link;
        Solid* owner;
        void* next;
    };
    Source* source;
    byte state[0x50];
    void* head;
    int count;
    Point* points;
    int pointCount;
    Edge* edges;
    int edgeCount;
    byte pad[0x14];
};
struct Hash
{
    void** methods;
    byte state[16];
};
struct Builder
{
    Solid* solid;
    void* result;
    Hash* hash;
};
extern "C" void InitHash_14058A330(Hash*, int);
extern "C" void* g_HashMethods_14139B170[];
extern "C" void Build_1405576A0(Builder*);
}

// @decomp va=0x140556c70 symbol=InitBuilder_140556C70 status=cleaned name=InitBuilder subsys=physics
extern "C" DECOMP_NOINLINE Builder* InitBuilder_140556C70(Builder* self, Source* source)
{
    auto hash = static_cast<Hash*>(Allocate(sizeof(Hash)));
    if (hash)
    {
        InitHash_14058A330(hash, 8);
        hash->methods = g_HashMethods_14139B170;
    }
    else
        hash = nullptr;
    self->hash = hash;

    auto solid = static_cast<Solid*>(Allocate(sizeof(Solid)));
    if (solid)
    {
        solid->head = nullptr;
        solid->count = 0;
        memset(solid, 0, sizeof(Solid));
        solid->source = source;
        solid->pointCount = source->pointCount;
        solid->points = static_cast<Solid::Point*>(AllocateZeroed(solid->pointCount * sizeof(Solid::Point)));
        for (int i = 0; i < solid->pointCount; ++i)
        {
            Source::Vertex& v = source->points[i];
            Solid::Point& p = solid->points[i];
            float y = v.y;
            float z = v.z;
            p.Set(v.x, y, z);
            p.id = v.id;
            Element(solid->points, i).owner = solid;
        }
        solid->edgeCount = source->edgeCount;
        solid->edges = static_cast<Solid::Edge*>(AllocateZeroed(solid->edgeCount * sizeof(Solid::Edge)));
        for (int i = 0; i < solid->edgeCount; ++i)
            Element(solid->edges, i).owner = solid;
        solid->source = nullptr;
    }
    else
        solid = nullptr;
    self->solid = solid;
    solid->source = source;
    self->result = nullptr;
    Build_1405576A0(self);
    return self;
}
} // namespace src_m1

// --- Merged from zqrd_allmerges.cpp ---
namespace src_m2 {
// Qhull: iteratively merges coplanar, concave, and degenerate facets from the merge set.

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
    Facet* replacement;
    byte pad2[0x10];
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
    Vertex* previous;
    double* point;
    Set* neighbors;
    unsigned visit, flags;
};
struct Merge
{
    double angle;
    Facet* first;
    Facet* second;
    int type;
};
extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" void* qh_ferr;
extern "C" int qh_IStracing, qh_hull_dim, qh_num_facets;
extern "C" int qh_vertexneighbors_14D411164, qh_exact_14D410B78, qh_independent_14D410B7C;
extern "C" int qh_post_14D4115A8, qh_check_14D410B0C, qh_pause_14D410C80, qh_saved_14D411658;
extern "C" Facet* qh_newfacet_14D4114E0;
extern "C" Set* qh_merges_14D4115D8;
extern "C" Vertex* qh_vertex_list;
extern "C" int* qhmem_indextable;
extern "C" void** qhmem_freelists;
extern "C" int qhmem_cntquickfree;
extern "C" int SetSize_1405845C0(Set*);
extern "C" Merge* PopMerge_140583EA0(Set*);
extern "C" void MergePair_140576580(Facet*, Facet*, int);
extern "C" int MergeDegenerate_140576190();
extern "C" int qh_reducevertices();
extern "C" void CollectMerges_140575310(Facet*);
extern "C" int TestNeighbors_14057AFC0();
extern "C" void CheckFlipped_14057E7D0(Facet*, int);
extern "C" void PrintHull_140583670();
}

// @decomp va=0x1405730c0 symbol=qh_all_merges status=cleaned name=qh_all_merges subsys=physics
extern "C" DECOMP_NOINLINE void qh_all_merges(int reduce, int test)
{
    int coplanar = 0, concave = 0, degenerate = 0, recent = 0;
    if (qh_IStracing >= 2)
        qh_fprintf(qh_ferr, "qh_all_merges: starting to merge facets beginning from f%d\n",
                   qh_newfacet_14D4114E0 ? qh_newfacet_14D4114E0->id : -1);
restart:
    int merged = 0;
    while (SetSize_1405845C0(qh_merges_14D4115D8))
    {
        while (Merge* m = PopMerge_140583EA0(qh_merges_14D4115D8))
        {
            Facet* a = m->first;
            Facet* b = m->second;
            int type = m->type;
            ++qhmem_cntquickfree;
            void** slot = &qhmem_freelists[qhmem_indextable[sizeof(Merge)]];
            *reinterpret_cast<void**>(m) = *slot;
            *slot = m;
            if ((_mm_cvtsi128_si32(_mm_cvtsi32_si128(a->flags)) & 0x400) || (b->flags & 0x400))
                continue;
            if (((a->flags & 0x200) && !(_mm_cvtsi128_si32(_mm_cvtsi32_si128(a->flags)) & 0x4000000) ||
                 (b->flags & 0x200) && !(_mm_cvtsi128_si32(_mm_cvtsi32_si128(b->flags)) & 0x4000000)) &&
                qh_independent_14D410B7C && type <= 2)
                continue;
            MergePair_140576580(a, b, type);
            degenerate += MergeDegenerate_140576190();
            ++recent;
            merged = 1;
            if (type == 3)
                ++concave;
            else
                ++coplanar;
        }
        if (qh_post_14D4115A8 && qh_hull_dim <= 5 && recent > 2)
        {
            recent = 0;
            qh_reducevertices();
        }
        CollectMerges_140575310(qh_newfacet_14D4114E0);
    }
    if (qh_vertexneighbors_14D411164)
    {
        int update = 0;
        if (qh_hull_dim >= 4 && qh_post_14D4115A8)
        {
            for (Vertex* v = qh_vertex_list; v && v->next; v = v->next)
                v->flags |= 0x4000000;
            update = 1;
        }
        if ((merged || reduce) && (!qh_exact_14D410B78 || qh_post_14D4115A8) && qh_hull_dim <= 5)
        {
            reduce = 0;
            update = 1;
        }
        if (update && qh_reducevertices())
        {
            CollectMerges_140575310(qh_newfacet_14D4114E0);
            goto restart;
        }
    }
    if (test && TestNeighbors_14057AFC0())
        goto restart;
    if (qh_check_14D410B0C && !qh_exact_14D410B78)
    {
        qh_saved_14D411658 = qh_pause_14D410C80;
        qh_pause_14D410C80 = 0;
        CheckFlipped_14057E7D0(qh_newfacet_14D4114E0, 0);
        qh_pause_14D410C80 = qh_saved_14D411658;
    }
    if (qh_IStracing >= 1)
        qh_fprintf(qh_ferr, "qh_all_merges: merged %d coplanar facets %d concave facets and %d degen or redundant facets.\n",
                   coplanar, concave, degenerate);
    if (qh_IStracing >= 4 && qh_num_facets < 50)
        PrintHull_140583670();
}
} // namespace src_m2

// --- Merged from zqrd_allocrecord.cpp ---
namespace src_m3 {
namespace
{
struct Record
{
    void* data[2];
    Record* prev;
    Record* next;
};
struct Block
{
    Block* next;
    ptrdiff_t count;
    Record records[1];
};
struct Iterator
{
    Block* block;
    ptrdiff_t index;
    FORCEINLINE Iterator(Block* b = nullptr, ptrdiff_t i = -1): block(b), index(i) {}
    FORCEINLINE bool operator==(const Iterator& rhs) const
    {
        return block == rhs.block && index == rhs.index;
    }
    FORCEINLINE bool Valid() const
    {
        return block && index >= 0 && index < block->count;
    }
    FORCEINLINE static Iterator First(Block* b)
    {
        return b ? Iterator(b, 0) : Iterator();
    }
    FORCEINLINE Iterator Next() const
    {
        if (!Valid())
            return Iterator();
        if (index + 1 < block->count)
            return Iterator(block, index + 1);
        return First(block->next);
    }
};
}

namespace
{
struct Store
{
    Block* head;
    void* pad[2];
    Record* first;
    Record* last;
    Record* free;
    size_t count;
    size_t reserved;
    Iterator end;
    Record* cached;

    FORCEINLINE Iterator Next() const
    {
        return end.Valid() ? end.Next() : Iterator::First(head);
    }
};
}


extern "C" void Expand_14059AD90(Store*, int);
extern "C" int g_RecordFailures_1696CCD6C;
extern "C" int g_BlockFailures_1696CCD80;

// @decomp va=0x14059aa50 symbol=AllocRecord_14059AA50 status=cleaned name=AllocRecord subsys=physics
extern "C" DECOMP_NOINLINE Record* AllocRecord_14059AA50(Store* self)
{
    Record* record = self->free;
    if (!record)
    {
        Iterator next = self->Next();
        if (!next.Valid())
        {
            Expand_14059AD90(self, 1);
            self->cached = nullptr;
            next = self->Next();
            if (!next.Valid())
            {
                if (g_BlockFailures_1696CCD80 < 10)
                    ++g_BlockFailures_1696CCD80;
                return nullptr;
            }
        }
        if (!&next.block->records[next.index])
        {
            if (g_RecordFailures_1696CCD6C < 10)
                ++g_RecordFailures_1696CCD6C;
            return nullptr;
        }
        self->end = next;
        record = self->end.Valid() ? &self->end.block->records[self->end.index] : nullptr;
        ++self->reserved;
    }
    else
    {
        self->free = record->next;
    }
    record->next = nullptr;
    record->prev = nullptr;
    _ReadWriteBarrier();
    return record;
}
} // namespace src_m3

// --- Merged from zqrd_arguments.cpp ---
namespace src_m4 {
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
struct String;
extern "C" __declspec(noalias) void Grow_1401C8320(String*, ptrdiff_t);

struct String
{
    char* data;
    ptrdiff_t capacity, grow, size;

    FORCEINLINE ptrdiff_t Length() const { return size ? size - 1 : 0; }

    FORCEINLINE void SetSize(ptrdiff_t total)
    {
        size = total;
        if (total > capacity)
        {
            Grow_1401C8320(this, total - capacity);
            size = total > capacity ? capacity : size;
        }
    }

    FORCEINLINE char* Get()
    {
        if (!size)
        {
            SetSize(1);
            data[0] = 0;
        }
        return data;
    }
};
extern "C" __declspec(noalias) String* Append_14047FCB0(String*, const char*);
struct Service
{
    struct Methods
    {
        void* pad[9];
        void* (*Launch)(Service*, const char*, u32, void*);
    }* methods;
};
}

// @decomp va=0x14059f870 symbol=LaunchArguments_14059F870 status=cleaned name=LaunchArguments subsys=physics
extern "C" DECOMP_NOINLINE void* LaunchArguments_14059F870(Service* self, int argc, const char** argv, u32 flags, void* options)
{
    String text;
    text.data = nullptr;
    text.capacity = 0;
    text.grow = 0;
    text.size = 0;
    for (int i = 0; i < argc; ++i)
    {
        Append_14047FCB0(&text, argv[i]);
        if (i != argc - 1)
        {
            ptrdiff_t old = text.Length();
            ptrdiff_t length = old + 1;
            text.SetSize(length > 0 ? length + 1 : 0);
            length = text.Length();
            ptrdiff_t count = length - old < 1 ? length - old : 1;
            char* data = text.Get() + 1;
            memcpy(data + (old - 1), " ", count);
            data[length - 1] = 0;
        }
    }
    void* result = self->methods->Launch(self, text.Get(), flags, options);
    if (text.grow >= 0 && text.data)
    {
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = InitAllocator_140462930();
        g_Allocator_14D40B538->Free(text.data);
    }
    return result;
}
} // namespace src_m4

// --- Merged from zqrd_attach.cpp ---
namespace src_m5 {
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
} // namespace src_m5

// --- Merged from zqrd_boundary.cpp ---
namespace src_m6 {
// Physics (QHull): prints boundary vertices for facets in a hull set.

namespace
{
struct Set
{
    int capacity, pad;
    void* entries[1];
};
struct Facet
{
    byte pad[0x70];
    unsigned flags;
};
struct Vertex
{
    byte pad[0x10];
    void* point;
    Set* neighbors;
    int visit;
    unsigned flags;
};

extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" void QHullError_140588280(int, void*, void*);
extern "C" Set* FacetVertices_140568ED0(Facet*, Set*, int);
extern "C" void VertexNeighbors_140583970();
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
}

// @decomp va=0x14056ca00 symbol=PrintBoundaryVertices_14056CA00 status=cleaned name=PrintBoundaryVertices subsys=physics
extern "C" DECOMP_NOINLINE void PrintBoundaryVertices_14056CA00(void* fp, Facet* list, Set* facets, int all)
{
    int count = 0;
    Set* vertices = FacetVertices_140568ED0(list, facets, all);
    VertexNeighbors_140583970();
    if (vertices)
    {
        void** it = vertices->entries;
        while (Vertex* v = static_cast<Vertex*>(*it))
        {
            ++it;
            int lower = 0, upper = 0;
            if (v->neighbors)
            {
                void** neighbor = v->neighbors->entries;
                while (Facet* f = static_cast<Facet*>(*neighbor))
                {
                    ++neighbor;
                    if (f->flags & 0x10000)
                        upper = 1;
                    else
                        lower = 1;
                }
            }
            if (upper && lower)
            {
                v->flags |= 0x1000000;
                ++count;
            }
            else
                v->flags &= ~0x1000000;
        }
    }
    qh_fprintf(fp, "%d\n", count);
    if (vertices)
    {
        void** it = vertices->entries;
        while (Vertex* v = static_cast<Vertex*>(*it))
        {
            ++it;
            if (v->flags & 0x1000000)
                qh_fprintf(fp, "%d\n", PointId_14057D980(v->point));
        }
        FreeTemp(vertices);
    }
}
} // namespace src_m6

// --- Merged from zqrd_cache.cpp ---
namespace src_m7 {
// VPhysics: inserts an entry into a physics cache vector.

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

struct Entry
{
    int scale;
    void* surface;
};

// @decomp va=0x14058d410 symbol=CacheInsert_14058D410 status=cleaned name=CacheInsert subsys=physics
extern "C" DECOMP_NOINLINE int CacheInsert_14058D410(UtlVecBlock<16>* __restrict self, int, const Entry* entry)
{
    self->Shift(0, 1);
    *reinterpret_cast<Entry*>(self->m_Memory.m_pMemory) = *entry;
    return 0;
}
} // namespace src_m7

// --- Merged from zqrd_center.cpp ---
namespace src_m8 {
// Physics (QHull): prints the computed center coordinates of a facet.

namespace
{
struct Facet
{
    byte pad[0x18];
    double* normal;
    byte pad20[8];
    double* center;
    byte pad30[0x10];
    void* vertices;
    byte pad48[0x24];
    int id;
    unsigned flags;
};

extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" int qh_center_type, qh_hull_dim, qh_ATinfinity, qh_DELAUNAY;
extern "C" double* FacetCenter_14055ED80(void*);
extern "C" double* Centrum_14055CA80(Facet*);
}

// @decomp va=0x14056ba40 symbol=PrintCenter_14056BA40 status=cleaned name=PrintCenter subsys=physics
extern "C" DECOMP_NOINLINE void PrintCenter_14056BA40(void* fp, int format, const char* prefix, Facet* facet)
{
    if (!fp || (qh_center_type != 1 && qh_center_type != 2))
        return;
    if (prefix)
        qh_fprintf(fp, prefix, facet->id);
    int dim;
    if (qh_center_type == 1)
    {
        dim = qh_hull_dim - 1;
        if (facet->normal && (facet->flags & 0x10000) && qh_ATinfinity)
        {
            for (int i = 0; i < dim; ++i)
                qh_fprintf(fp, "%6.16g ", -10.101);
        }
        else
        {
            if (!facet->center)
                facet->center = FacetCenter_14055ED80(facet->vertices);
            for (int i = 0; i < dim; ++i)
                qh_fprintf(fp, "%6.16g ", facet->center[i]);
        }
    }
    else
    {
        dim = qh_hull_dim;
        if (format == 24 && qh_DELAUNAY)
            --dim;
        if (!facet->center)
            facet->center = Centrum_14055CA80(facet);
        for (int i = 0; i < dim; ++i)
            qh_fprintf(fp, "%6.16g ", facet->center[i]);
    }
    if (format == 7 && dim == 2)
        qh_fprintf(fp, " 0\n");
    else
        qh_fprintf(fp, "\n");
}
} // namespace src_m8

// --- Merged from zqrd_counts.cpp ---
namespace src_m9 {
// Physics (QHull): counts facets and simple facets across a hull facet set.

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
} // namespace src_m9

// --- Merged from zqrd_cycle_vneighbors.cpp ---
namespace src_m10 {
// Qhull: updates vertex neighbor sets when merging a facet cycle into a horizon facet.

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
    Facet* samecycle;
    byte pad28[0x10];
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
extern "C" void QHullError_140588280(int, void*, void*);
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
extern "C" Set* SetTemp_140584640(int);
extern "C" __declspec(noalias) void SetLarger_1405840D0(Set**);

__forceinline void Append(Set*& result, void* facet)
{
    if (!facet)
        return;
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

__forceinline void RemoveSorted(Set* set, Vertex* vertex)
{
    if (!set)
        return;
    void** it = set->entries;
    while (*it != vertex && *it)
        ++it;
    if (!*it)
        return;
    void** next = it + 1;
    while ((*it++ = *next++) != nullptr)
    {
    }
    int* size = reinterpret_cast<int*>(&set->entries[set->capacity]);
    if (!(*size)--)
        *size = set->capacity;
}

extern "C" unsigned qh_visit_id, qh_vertex_visit_14D4115CC;
extern "C" int qh_IStracing, qh_setsize_14D4114C0, qh_deleted_14D411840;
extern "C" void* qh_ferr;
extern "C" Set* qh_del_vertices;
extern "C" void Compact_140583D10(Set*);

__forceinline Set* BaseVertices(Facet* cycle)
{
    Set* vertices = SetTemp_140584640(qh_setsize_14D4114C0);
    Vertex* apex = static_cast<Vertex*>(cycle->vertices->entries[0]);
    apex->visit = ++qh_vertex_visit_14D4115CC;
    for (Facet* f = cycle->samecycle; f; f = f->samecycle)
    {
        if (!(f->flags & 0x200000) && f->vertices)
        {
            void** it = f->vertices->entries;
            while (Vertex* v = static_cast<Vertex*>(*it))
            {
                ++it;
                if (v->visit != qh_vertex_visit_14D4115CC)
                {
                    Append(vertices, v);
                    v->visit = qh_vertex_visit_14D4115CC;
                    v->flags &= ~0x1000000;
                }
            }
        }
        if (f == cycle)
            break;
    }
    if (qh_IStracing >= 4)
        qh_fprintf(qh_ferr, "qh_basevertices: found %d vertices\n", SetSize_1405845C0(vertices));
    return vertices;
}
}

// @decomp va=0x140577700 symbol=qh_mergecycle_vneighbors status=cleaned name=qh_mergecycle_vneighbors subsys=physics
extern "C" DECOMP_NOINLINE void qh_mergecycle_vneighbors(Facet* cycle, Facet* merged)
{
    if (qh_IStracing >= 4)
        qh_fprintf(qh_ferr, "qh_mergecycle_vneighbors: update vertex neighbors for newfacet\n");
    unsigned visit = qh_visit_id - 1;
    merged->visit = visit;
    Set* vertices = BaseVertices(cycle);
    Append(vertices, cycle->vertices->entries[0]);
    if (vertices)
    {
        void** it = vertices->entries;
        while (Vertex* v = static_cast<Vertex*>(*it))
        {
            ++it;
            v->flags |= 0x4000000;
            if (v->neighbors)
            {
                void** neighbors = v->neighbors->entries;
                while (Facet* n = static_cast<Facet*>(*neighbors))
                {
                    ++neighbors;
                    if (n->visit == visit)
                        neighbors[-1] = nullptr;
                }
            }
            Compact_140583D10(v->neighbors);
            Append(v->neighbors, merged);
            if (!v->neighbors->entries[1])
            {
                ++qh_deleted_14D411840;
                if (qh_IStracing >= 2)
                    qh_fprintf(qh_ferr, "qh_mergecycle_vneighbors: deleted v%d when merging cycle f%d into f%d\n",
                               v->flags & 0xffffff, cycle->id, merged->id);
                RemoveSorted(merged->vertices, v);
                v->flags |= 0x8000000;
                Append(qh_del_vertices, v);
            }
        }
        FreeTemp(vertices);
    }
    if (qh_IStracing >= 3)
        qh_fprintf(qh_ferr, "qh_mergecycle_vneighbors: merged vertices from cycle f%d into f%d\n", cycle->id, merged->id);
}
} // namespace src_m10

// --- Merged from zqrd_cyclen.cpp ---
namespace src_m11 {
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

// @decomp va=0x140576e10 symbol=CycleNeighbors_140576E10 status=cleaned name=qh_mergecycle_neighbors subsys=physics
extern "C" DECOMP_NOINLINE void CycleNeighbors_140576E10(Facet* cycle, Facet* horizon)
{
    int deleted = 0, added = 0;
    unsigned visit = ++qh_visit_id;
    for (Facet* f = cycle->cycle; f; f = f->cycle)
    {
        if (f->visit == visit || (f->flags & 0x400))
            CycleError_140581430();
        f->visit = visit;
        if (f == cycle)
            break;
    }
    horizon->visit = ++qh_visit_id;
    if (qh_IStracing >= 4)
        qh_fprintf(qh_ferr, "qh_mergecycle_neighbors: delete shared neighbors from newfacet\n");
    if (horizon->neighbors)
    {
        void** it = horizon->neighbors->entries;
        while (Facet* n = static_cast<Facet*>(*it))
        {
            ++it;
            if (n->visit == visit)
            {
                it[-1] = nullptr;
                ++deleted;
            }
            else
                n->visit = qh_visit_id;
        }
    }
    Compact_140583D10(horizon->neighbors);
    if (qh_IStracing >= 4)
        qh_fprintf(qh_ferr, "qh_mergecycle_neighbors: update neighbors\n");
    for (Facet* f = cycle->cycle; f; f = f->cycle)
    {
        if (f->neighbors)
        {
            void** it = f->neighbors->entries;
            while (Facet* n = static_cast<Facet*>(*it))
            {
                ++it;
                if (n->visit == visit)
                    continue;
                if (n->flags & 0x1000)
                {
                    if (n->visit != qh_visit_id)
                    {
                        Append(horizon->neighbors, n);
                        Replace(n->neighbors, f, horizon);
                        ++added;
                        n->visit = qh_visit_id;
                        if (n->ridges)
                        {
                            void** edge = n->ridges->entries;
                            while (Ridge* r = static_cast<Ridge*>(*edge))
                            {
                                ++edge;
                                if (r->top == f)
                                {
                                    r->top = horizon;
                                    break;
                                }
                                if (r->bottom == f)
                                {
                                    r->bottom = horizon;
                                    break;
                                }
                            }
                        }
                    }
                    else
                    {
                        qh_makeridges(n);
                        Remove(n->neighbors, f);
                    }
                }
                else
                {
                    Remove(n->neighbors, f);
                    if (n->visit != qh_visit_id)
                    {
                        Append(n->neighbors, horizon);
                        Append(horizon->neighbors, n);
                        ++added;
                        n->visit = qh_visit_id;
                    }
                }
            }
        }
        if (f == cycle)
            break;
    }
    if (qh_IStracing >= 2)
        qh_fprintf(qh_ferr, "qh_mergecycle_neighbors: deleted %d neighbors and added %d\n", deleted, added);
}
} // namespace src_m11

// --- Merged from zqrd_degen.cpp ---
namespace src_m12 {
// Qhull: tests a facet for containment or degeneracy and queues a merge when needed.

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
    byte pad[16];
    Set* neighbors;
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

__forceinline bool Contains(Facet* outer, Facet* inner)
{
    ++qh_vertex_visit_14D4115CC;
    if (outer->vertices)
    {
        void** it = outer->vertices->entries;
        while (Vertex* v = static_cast<Vertex*>(*it))
        {
            ++it;
            v->visit = qh_vertex_visit_14D4115CC;
        }
    }
    if (inner->vertices)
    {
        void** it = inner->vertices->entries;
        while (Vertex* v = static_cast<Vertex*>(*it))
        {
            ++it;
            if (v->visit != qh_vertex_visit_14D4115CC)
                return false;
        }
    }
    return true;
}
}

// @decomp va=0x140573720 symbol=qh_degen_redundant_facet status=cleaned name=qh_degen_redundant_facet subsys=physics
extern "C" DECOMP_NOINLINE void qh_degen_redundant_facet(Facet* f)
{
    if (qh_IStracing >= 4)
        qh_fprintf(qh_ferr, "qh_degen_redundant_facet: test facet f%d for degen/redundant\n", f->id);
    if (f->neighbors)
    {
        void** it = f->neighbors->entries;
        while (Facet* n = static_cast<Facet*>(*it))
        {
            ++it;
            if (Contains(n, f))
            {
                if (!(f->flags & 0x40000000))
                {
                    Merge* m = MakeMerge(f, n, 7);
                    f->flags |= 0x40000000;
                    Append(qh_degen_14D4115E0, m);
                }
                if (qh_IStracing >= 2)
                    qh_fprintf(qh_ferr, "qh_degen_redundant_facet: f%d is contained in f%d.  merge\n", f->id, reinterpret_cast<Facet*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<__int64>(n))))->id);
                return;
            }
        }
    }
    if (SetSize_1405845C0(f->neighbors) < qh_hull_dim)
    {
        if (!(f->flags & 0x60000000))
        {
            Merge* m = MakeMerge(f, f, 6);
            f->flags |= 0x20000000;
            Merge* last = Last(qh_degen_14D4115E0);
            if (last && last->type != 6)
                Insert_140583AB0(&qh_degen_14D4115E0, 0, m);
            else
                Append_140583BA0(&qh_degen_14D4115E0, m);
        }
        if (qh_IStracing >= 2)
            qh_fprintf(qh_ferr, "qh_degen_redundant_neighbors: f%d is degenerate.\n", f->id);
    }
}
} // namespace src_m12

// --- Merged from zqrd_deletevisible.cpp ---
namespace src_m13 {
// Physics (QHull): qh_deletevisible — deletes visible facets and returns their storage to QHull pools.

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
    byte pad40[0x30];
    unsigned flags;
};
struct Vertex
{
    Vertex* next;
    Vertex* prev;
    void* point;
    Set* neighbors;
    int visit;
    unsigned flags;
};

extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" __declspec(noreturn) void QHullError_140588280(int, void*, void*);
extern "C" int SetSize_1405845C0(Set*);
extern "C" int qhmem_LASTsize, qhmem_cntquickfree;
extern "C" int* qhmem_indextable;
extern "C" void** qhmem_freelists;
extern "C" void qh_memfree(void*, int);

extern "C" void* qh_ferr;
extern "C" void* qhmem_ferr;
extern "C" int qh_IStracing, qh_num_visible, qh_num_vertices;
extern "C" int qh_count_14D411CF0, qh_max_14D411CF8, qh_count_14D411878, qh_max_14D411880;
extern "C" Set* qh_del_vertices;
extern "C" Facet* qh_visible_list;
extern "C" Vertex* qh_vertex_14D411508;
extern "C" Vertex* qh_vertex_list;
extern "C" Vertex* qh_newvertex_list;
extern "C" void SetPrint_140584480(void*, const char*, Set*);
extern "C" void DeleteFacet_14057BC90(Facet*);
}

// @decomp va=0x14057bdf0 symbol=qh_deletevisible status=cleaned name=qh_deletevisible subsys=physics
extern "C" DECOMP_NOINLINE void qh_deletevisible()
{
    int count = 0;
    int vertices = SetSize_1405845C0(qh_del_vertices);
    if (qh_IStracing >= 1)
        qh_fprintf(qh_ferr, "qh_deletevisible: delete %d visible facets and %d vertices\n", qh_num_visible, vertices);
    Facet* facet = qh_visible_list;
    while (facet && (facet->flags & 0x400))
    {
        Facet* next = facet->next;
        ++count;
        DeleteFacet_14057BC90(facet);
        facet = next;
    }
    if (count != qh_num_visible)
    {
        QHullPrint_14058a1c0("qhull internal error (qh_deletevisible): qh num_visible %d is not number of visible facets %d\n", qh_num_visible, count);
        QHullError_140588280(5, nullptr, nullptr);
    }
    qh_num_visible = 0;
    qh_count_14D411CF0 += count;
    if (qh_max_14D411CF8 < count)
        qh_max_14D411CF8 = count;
    qh_count_14D411878 += vertices;
    if (qh_max_14D411880 < vertices)
        qh_max_14D411880 = vertices;
    if (qh_del_vertices)
    {
        void** it = qh_del_vertices->entries;
        while (Vertex* v = static_cast<Vertex*>(*it))
        {
            ++it;
            if (v == qh_vertex_14D411508)
                qh_vertex_14D411508 = nullptr;
            Vertex* next = v->next;
            Vertex* prev = v->prev;
            if (v == qh_newvertex_list)
                qh_newvertex_list = next;
            if (prev)
            {
                prev->next = next;
                next->prev = prev;
            }
            else
            {
                qh_vertex_list = v->next;
                qh_vertex_list->prev = nullptr;
            }
            --qh_num_vertices;
            if (qh_IStracing >= 4)
                qh_fprintf(qh_ferr, "qh_removevertex: remove v%d from vertex_list\n", v->flags & 0xffffff);
            if (v->neighbors)
            {
                int bytes = v->neighbors->capacity * 8 + 16;
                if (bytes <= qhmem_LASTsize)
                {
                    ++qhmem_cntquickfree;
                    void** slot = &qhmem_freelists[qhmem_indextable[bytes]];
                    *reinterpret_cast<void**>(v->neighbors) = *slot;
                    *slot = v->neighbors;
                }
                else
                    qh_memfree(v->neighbors, bytes);
                v->neighbors = nullptr;
            }
            qh_memfree(v, sizeof(Vertex));
        }
    }
    Set* set = qh_del_vertices;
    if (set->capacity < 0)
    {
        QHullPrint_14058a1c0("qhull internal error (qh_settruncate): size %d out of bounds for set:\n", 0);
        SetPrint_140584480(qhmem_ferr, "", set);
        QHullError_140588280(5, nullptr, nullptr);
    }
    *reinterpret_cast<int*>(&set->entries[set->capacity]) = 1;
    set->entries[0] = nullptr;
}
} // namespace src_m13

// --- Merged from zqrd_delnth.cpp ---
namespace src_m14 {
namespace
{
struct Set
{
    int capacity, pad;
    void* entries[1];
};

extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" void QHullError_140588280(int, void*, void*);
extern "C" void SetPrint_140584480(void*, const char*, Set*);
extern "C" Set* NewSet_1405841B0(int);
extern "C" void* qhmem_ferr;

template<int Count>
__forceinline void CopyFixed(void**& src, void**& dst)
{
    void* entry;
    for (int j = 0; j < Count - 1; ++j)
    {
        entry = *src++;
        *dst++ = entry;
    }
    entry = *src++;
    *dst++ = entry;
}

template<bool IsTail>
__forceinline void CopyEntries(void**& src, void**& dst, int count)
{
    switch (count)
    {
    case 4:
        CopyFixed<4>(src, dst);
        break;
    case 3:
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        break;
    case 2:
        if (IsTail)
        {
            *dst++ = *src++;
            *dst++ = *src++;
        }
        else
            CopyFixed<2>(src, dst);
        break;
    case 1:
        *dst++ = *src++;
        break;
    case 0: break;
    default:
        memcpy(dst, src, count * sizeof(void*));
        dst += count;
        src += count;
    }
}
}

// @decomp va=0x140584280 symbol=qh_setnew_delnthsorted status=cleaned name=qh_setnew_delnthsorted subsys=physics
extern "C" DECOMP_NOINLINE Set* qh_setnew_delnthsorted(Set* set, int size, int nth, int extra)
{
    int tail = size - nth - 1;
    if (tail < 0)
    {
        QHullPrint_14058a1c0("qhull internal error (qh_setaddnth): nth %d is out-of-bounds for set:\n", nth);
        SetPrint_140584480(qhmem_ferr, "", set);
        QHullError_140588280(5, nullptr, nullptr);
    }
    Set* result = NewSet_1405841B0(size + extra - 1);
    *reinterpret_cast<int*>(&result->entries[result->capacity]) = size + extra;
    void** dst = result->entries + extra;
    void** src = set->entries;
    CopyEntries<false>(src, dst, nth);
    ++src;
    CopyEntries<true>(src, dst, tail);
    *dst = nullptr;
    return result;
}
} // namespace src_m14

// --- Merged from zqrd_drop.cpp ---
namespace src_m15 {
// Qhull: checks whether a facet shares no ridges with a neighbor and drops the neighbor link.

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
extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" int qh_IStracing;
extern "C" void* qh_ferr;
extern "C" unsigned qh_visit_id;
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


extern "C" int qh_furthest_14D411554, qh_removed_14D411930, qh_degenerate_14D411928, qh_angle_14D410AE4;

template<bool direct>
__forceinline void TestFacet(Facet* f)
{
    if (SetSize_1405845C0(f->neighbors) < qh_hull_dim)
    {
        ++qh_degenerate_14D411928;
        if (!(f->flags & 0x60000000))
        {
            Merge* m = MakeMerge(f, f, 6);
            if (qh_angle_14D410AE4)
                m->angle = 5.0;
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
            qh_fprintf(qh_ferr, "qh_maydropneighbors: f%d is degenerate.\n", f->id);
    }
}
}

// @decomp va=0x140575d90 symbol=qh_maydropneighbor status=cleaned name=qh_maydropneighbor subsys=physics
extern "C" DECOMP_NOINLINE void qh_maydropneighbor(Facet* f)
{
    ++qh_visit_id;
    if (qh_IStracing >= 4)
        qh_fprintf(qh_ferr, "qh_maydropneighbor: test f%d for no ridges to a neighbor\n", f->id);
    if (f->ridges)
    {
        void** it = f->ridges->entries;
        while (Ridge* r = static_cast<Ridge*>(*it))
        {
            ++it;
            r->top->visit = qh_visit_id;
            r->bottom->visit = qh_visit_id;
        }
    }
    if (f->neighbors)
    {
        void** it = f->neighbors->entries;
        while (Facet* n = static_cast<Facet*>(*it))
        {
            ++it;
            if (n->visit != qh_visit_id)
            {
                if (qh_IStracing)
                    qh_fprintf(qh_ferr, "qh_maydropneighbor: facets f%d and f%d are no longer neighbors during p%d\n",
                               f->id, n->id, qh_furthest_14D411554);
                ++qh_removed_14D411930;
                Remove(f->neighbors, n);
                --it;
                Remove(n->neighbors, f);
                TestFacet<false>(n);
            }
        }
    }
    TestFacet<true>(f);
}
} // namespace src_m15

// --- Merged from zqrd_dupridges.cpp ---
namespace src_m16 {
// Qhull: identifies facets with duplicate ridges and queues them for merging.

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
    union { unsigned flags; struct { unsigned unused:21, duplicate:1, merged:1; }; };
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


extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" int qh_IStracing;
extern "C" void* qh_ferr;
extern "C" int qhmem_cntquick;
extern "C" int* qhmem_indextable;
extern "C" void** qhmem_freelists;
extern "C" void* qh_memalloc(int);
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

extern "C" Set* qh_merge_14D4115D8;
extern "C" void qh_makeridges(Facet*);

__forceinline bool HasNeighbor(Facet* n, Facet* f)
{
    if (n->neighbors)
    {
        void** it = reinterpret_cast<Set*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<__int64>(n->neighbors))))->entries;
        while (Facet* other = static_cast<Facet*>(*it))
        {
            ++it;
            if (other == f)
                return true;
        }
    }
    return false;
}
}

// @decomp va=0x140575ad0 symbol=qh_mark_dupridges status=cleaned name=qh_mark_dupridges subsys=physics
extern "C" DECOMP_NOINLINE void qh_mark_dupridges(Facet* list)
{
    int count = 0;
    if (qh_IStracing >= 4)
        qh_fprintf(qh_ferr, "qh_mark_dupridges: identify duplicate ridges\n");
    if (!list)
        return;
    for (Facet* f = list; f && f->next; f = f->next)
    {
        if ((f->flags & 0x100000) && f->neighbors)
        {
            void** it = f->neighbors->entries;
            while (Facet* n = static_cast<Facet*>(*it))
            {
                ++it;
                if (n == reinterpret_cast<Facet*>(2))
                    f->flags |= 0x200000;
                else if ((n->flags & 0x100000) && !HasNeighbor(n, f))
                {
                    if (!(f->flags & 0x40000000))
                        Append(qh_merge_14D4115D8, MakeMerge(f, n, 5));
                    f->flags |= 0x600000;
                    ++count;
                }
            }
        }
    }
    if (!count)
        return;
    for (Facet* f = list; f && f->next; f = f->next)
        if (f->duplicate && !f->merged)
            qh_makeridges(f);
    if (qh_merge_14D4115D8)
    {
        void** it = qh_merge_14D4115D8->entries;
        while (Merge* m = static_cast<Merge*>(*it))
        {
            ++it;
            if (m->type == 5)
            {
                Append(m->second->neighbors, m->first);
                qh_makeridges(m->first);
            }
        }
    }
    if (qh_IStracing >= 1)
        qh_fprintf(qh_ferr, "qh_mark_dupridges: found %d duplicated ridges\n", count);
}
} // namespace src_m16

// --- Merged from zqrd_each.cpp ---
namespace src_m17 {
// Qhull: iterates Voronoi ridges around a site vertex and invokes the output callback.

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
extern "C" void QHullError_140588280(int, void*, void*);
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

extern "C" int qh_num_facets, qh_hull_dim, qh_IStracing, qh_setsize_14D4114C0;
extern "C" unsigned qh_vertex_visit_14D4115CC;
extern "C" void* qh_ferr;
extern "C" Set* qh_detvridge3(Vertex*, Vertex*);
extern "C" void SortSizes_1411BBEE0(void*, size_t, size_t, int (*)(const void*, const void*));
extern "C" int CompareVisit_140567630(const void*, const void*);
using Callback = void (*)(void*, Vertex*, Vertex*, Set*, int);

__forceinline Set* Collect(Vertex* v)
{
    Set* set = SetTemp_140584640(qh_setsize_14D4114C0);
    int infinity = 1;
    if (v->neighbors)
    {
        void** it = v->neighbors->entries;
        while (Facet* f = static_cast<Facet*>(*it))
        {
            ++it;
            if (f->flags & 0x2000)
            {
                if (f->visit)
                    Append(set, f);
                else if (infinity)
                {
                    infinity = 0;
                    Append(set, f);
                }
            }
        }
    }
    SortSizes_1411BBEE0(set->entries, SetSize_1405845C0(set), sizeof(Facet*), CompareVisit_140567630);
    return set;
}
}

// @decomp va=0x140568a40 symbol=qh_eachvoronoi status=cleaned name=qh_eachvoronoi subsys=physics
extern "C" DECOMP_NOINLINE int qh_eachvoronoi(void* fp, Callback output, Vertex* site, int count, int select, int order)
{
    ++qh_vertex_visit_14D4115CC;
    unsigned facets = qh_num_facets;
    count = 0;
    site->flags |= 0x1000000;
    if (site->neighbors)
    {
        void** it = site->neighbors->entries;
        while (Facet* f = static_cast<Facet*>(*it))
        {
            ++it;
            if (unsigned(f->visit) < facets)
                f->flags |= 0x2000;
        }
    }
    if (site->neighbors)
    {
        void** it = site->neighbors->entries;
        while (Facet* f = static_cast<Facet*>(*it))
        {
            ++it;
            if (!(f->flags & 0x2000) || !f->vertices)
                continue;
            void** points = f->vertices->entries;
            while (Vertex* v = static_cast<Vertex*>(*points))
            {
                ++points;
                if (v->visit == qh_vertex_visit_14D4115CC || (v->flags & 0x1000000))
                    continue;
                v->visit = qh_vertex_visit_14D4115CC;
                int total = 0;
                int infinity = 1;
                if (v->neighbors)
                {
                    void** neighbors = v->neighbors->entries;
                    while (Facet* n = static_cast<Facet*>(*neighbors))
                    {
                        ++neighbors;
                        if (n->flags & 0x2000)
                        {
                            if (n->visit)
                                ++total;
                            else if (infinity)
                            {
                                ++total;
                                infinity = 0;
                            }
                        }
                    }
                }
                if (total < qh_hull_dim - 1)
                    continue;
                int unbounded;
                if (infinity)
                {
                    if (select == 2)
                        continue;
                    unbounded = 0;
                }
                else
                {
                    if (select == 1)
                        continue;
                    unbounded = 1;
                }
                ++count;
                if (qh_IStracing >= 4)
                    qh_fprintf(qh_ferr, "qh_eachvoronoi: Voronoi ridge of %d vertices between sites %d and %d\n",
                               total, PointId_14057D980(site->point), PointId_14057D980(v->point));
                if (output)
                {
                    Set* ridge = order && qh_hull_dim == 4 ? qh_detvridge3(site, v) : Collect(v);
                    output(fp, site, v, ridge, unbounded);
                    if (ridge)
                        FreeTemp(ridge);
                }
            }
        }
    }
    if (site->neighbors)
    {
        void** it = site->neighbors->entries;
        while (Facet* f = static_cast<Facet*>(*it))
        {
            ++it;
            f->flags &= ~0x2000;
        }
    }
    return count;
}
} // namespace src_m17

// --- Merged from zqrd_end.cpp ---
namespace src_m18 {
// Physics (QHull): qh_printend — prints the closing trailer for a QHull output format.

namespace
{
struct Facet { byte pad[56]; Facet* next; };
struct FacetSet { int capacity, pad; Facet* entries[1]; };
extern "C" int qh_numfacets_printed, qh_hull_dim, qh_DROPdim, qh_PRINTdim_flag;
extern "C" int qh_visit_id, qh_numridges, qh_printed_ridges, qh_CDDoutput;
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" void PrintRidges_14056C250(void*, Facet*, int*, int, int);
extern "C" void QHullError_140588280(int, Facet*, Facet*);
extern "C" int qh_fprintf(void*, const char*, ...);

static FORCEINLINE int PrintRidgeList(void* fp, Facet* first, FacetSet* set, int all)
{
    int ridges = 0;
    for (Facet* list = first; list && list->next; list = list->next)
        PrintRidges_14056C250(fp, list, &ridges, all, ridges);
    if (set)
    {
        Facet** it = set->entries;
        Facet* facet;
        while ((facet = *it++) != nullptr)
            PrintRidges_14056C250(fp, facet, &ridges, all, ridges);
    }
    return ridges;
}
}

// @decomp va=0x14056c090 symbol=qh_printend status=cleaned name=qh_printend subsys=physics
extern "C" DECOMP_NOINLINE void qh_printend(void* fp, int format, Facet* first, FacetSet* set, int all)
{
    if (!fp)
        return;
    if (!qh_numfacets_printed)
        QHullPrint_14058a1c0("qhull warning: no facets printed\n");
    switch (format)
    {
    case 7:
        if (qh_hull_dim == 4 && qh_DROPdim < 0 && !qh_PRINTdim_flag)
        {
            ++qh_visit_id;
            int count = PrintRidgeList(fp, first, set, all);
            if (count != qh_numridges || qh_printed_ridges != qh_numridges)
            {
                QHullPrint_14058a1c0("qhull internal error (qh_printend): number of ridges %d != number printed %d and at end %d\n", qh_numridges, qh_printed_ridges, count);
                QHullError_140588280(5, nullptr, nullptr);
            }
            break;
        }
    case 14:
        qh_fprintf(fp, "}\n");
        break;
    case 9:
    case 11:
    case 12:
    case 20:
        if (qh_CDDoutput)
            qh_fprintf(fp, "end\n");
        break;
    }
}
} // namespace src_m18

// --- Merged from zqrd_extra.cpp ---
namespace src_m19 {
// Qhull: removes extra vertices from a facet once they have lost all incident ridges.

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
    byte pad[16];
    Set* neighbors;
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
extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" int qh_IStracing;
extern "C" void* qh_ferr;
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

extern "C" int SetSize_1405845C0(Set*);
extern "C" int qh_extra_14D411BD0, qh_deleted_14D411BD8;
extern "C" Set* qh_del_vertices;

__forceinline void RemoveSorted(Set* set, Vertex* vertex)
{
    if (!set)
        return;
    void** it = set->entries;
    while (*it != vertex && *it)
        ++it;
    if (!*it)
        return;
    void** next = it + 1;
    while ((*it++ = *next++) != nullptr)
    {
    }
    int* size = reinterpret_cast<int*>(&set->entries[set->capacity]);
    if (!(*size)--)
        *size = set->capacity;
}
}

// @decomp va=0x140579e80 symbol=qh_remove_extravertices status=cleaned name=qh_remove_extravertices subsys=physics
extern "C" DECOMP_NOINLINE int qh_remove_extravertices(Facet* f)
{
    int changed = 0;
    if (qh_IStracing >= 4)
        qh_fprintf(qh_ferr, "qh_remove_extravertices: test f%d for extra vertices\n", f->id);
    if (f->vertices)
    {
        void** it = f->vertices->entries;
        while (Vertex* v = static_cast<Vertex*>(*it))
        {
            ++it;
            v->flags &= ~0x1000000;
        }
    }
    if (f->ridges)
    {
        void** it = f->ridges->entries;
        while (Ridge* r = static_cast<Ridge*>(*it))
        {
            ++it;
            if (r->vertices)
            {
                void** vertex = r->vertices->entries;
                while (Vertex* v = static_cast<Vertex*>(*vertex))
                {
                    ++vertex;
                    v->flags |= 0x1000000;
                }
            }
        }
    }
    if (f->vertices)
    {
        void** it = f->vertices->entries;
        while (Vertex* v = static_cast<Vertex*>(*it))
        {
            ++it;
            if (v->flags & 0x1000000)
                continue;
            ++qh_extra_14D411BD0;
            changed = 1;
            RemoveSorted(f->vertices, v);
            Remove(v->neighbors, f);
            if (!SetSize_1405845C0(v->neighbors))
            {
                v->flags |= 0x8000000;
                Append(qh_del_vertices, v);
                ++qh_deleted_14D411BD8;
                if (qh_IStracing >= 2)
                    qh_fprintf(qh_ferr, "qh_remove_extravertices: v%d deleted because it's lost all ridges\n", v->flags & 0xffffff);
            }
            else if (qh_IStracing >= 3)
                qh_fprintf(qh_ferr, "qh_remove_extravertices: v%d removed from f%d because it's lost all ridges\n", v->flags & 0xffffff, f->id);
            --it;
        }
    }
    return changed;
}
} // namespace src_m19

// --- Merged from zqrd_extremes.cpp ---
namespace src_m20 {
// Physics (QHull): qh_printextremes_2d — prints extreme vertices of a 2D convex hull.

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

namespace
{
struct Vertex
{
    byte pad[16];
    double* point;
    byte pad18[8];
    unsigned visit;
};
extern "C" unsigned qh_vertex_visit_14D4115CC;
extern "C" Set* FacetVertices_140568ED0(Facet*, Set*, int);
extern "C" void FreeSet_1405846E0(Set**);
extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" int PointId_14057D980(double*);
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" void PrintError_140588570(const char*, void*, void*, void*, void*);
extern "C" void QHullError_140588280(int, void*, void*);

__forceinline void PrintExtreme(void* fp, Vertex* v)
{
    if (v->visit != qh_vertex_visit_14D4115CC)
    {
        v->visit = qh_vertex_visit_14D4115CC;
        qh_fprintf(fp, "%d\n", PointId_14057D980(v->point));
    }
}
}

// @decomp va=0x14056c760 symbol=qh_printextremes_2d status=cleaned name=qh_printextremes_2d subsys=physics
extern "C" DECOMP_NOINLINE void qh_printextremes_2d(void* fp, Facet* list, Set* facets, int all)
{
    if (!fp)
        return;
    int count = 0, simple = 0, ridges = 0, neighbors = 0, coplanar = 0;
    if (list)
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
    qh_visit_id += count + 1;
    Set* vertices = FacetVertices_140568ED0(list, facets, all);
    qh_fprintf(fp, "%d\n", SetSize_1405845C0(vertices));
    FreeSet_1405846E0(&vertices);
    if (!count)
        return;
    if (!list)
        list = static_cast<Facet*>(facets->entries[0]);
    ++qh_vertex_visit_14D4115CC;
    ++qh_visit_id;
    Facet* f = list;
    do
    {
        Vertex* a;
        Vertex* b;
        Facet* next;
        if (f->flags & 0x800)
        {
            a = static_cast<Vertex*>(f->vertices->entries[0]);
            b = static_cast<Vertex*>(f->vertices->entries[1]);
            next = static_cast<Facet*>(f->neighbors->entries[0]);
        }
        else
        {
            a = static_cast<Vertex*>(f->vertices->entries[1]);
            b = static_cast<Vertex*>(f->vertices->entries[0]);
            next = static_cast<Facet*>(f->neighbors->entries[1]);
        }
        if (f->visit == qh_visit_id)
        {
            QHullPrint_14058a1c0("qh_printextremes_2d: loop in facet list.  facet %d nextfacet %d\n", f->id, next->id);
            PrintError_140588570("ERRONEOUS", f, next, nullptr, nullptr);
            QHullError_140588280(5, nullptr, nullptr);
        }
        if (f->visit)
        {
            PrintExtreme(fp, a);
            PrintExtreme(fp, b);
        }
        f->visit = qh_visit_id;
        f = next;
    } while (f && f != list);
}
} // namespace src_m20

// --- Merged from zqrd_facetvertices.cpp ---
namespace src_m21 {
// Physics (QHull): qh_facetvertices — collects the unique vertices referenced by a facet set.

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
extern "C" unsigned qh_vertex_visit_14D4115CC;
extern "C" Facet* qh_facet_list;
extern "C" Vertex* qh_vertex_list;
extern "C" int qh_num_vertices, qh_setsize_14D4114C0;
extern "C" Set* SetTemp_140584640(int);
extern "C" __declspec(noalias) void SetLarger_1405840D0(Set**);
extern "C" int SkipFacet_1405726D0(Facet*);

__forceinline void Append(Set*& result, Vertex* vertex)
{
    vertex->visit = qh_vertex_visit_14D4115CC;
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

__forceinline void Collect(Set*& result, Facet* f, int all)
{
    if ((all || !SkipFacet_1405726D0(f)) && f->vertices)
    {
        void** it = f->vertices->entries;
        while (Vertex* v = static_cast<Vertex*>(*it))
        {
            ++it;
            if (v->visit != qh_vertex_visit_14D4115CC)
                Append(result, v);
        }
    }
}
}

// @decomp va=0x140568ed0 symbol=FacetVertices_140568ED0 status=cleaned name=qh_facetvertices subsys=physics
extern "C" DECOMP_NOINLINE Set* FacetVertices_140568ED0(Facet* list, Set* facets, int all)
{
    ++qh_vertex_visit_14D4115CC;
    Set* result;
    if (list == qh_facet_list && all && !facets)
    {
        result = SetTemp_140584640(qh_num_vertices);
        for (Vertex* v = qh_vertex_list; v && v->next; v = v->next)
            Append(result, v);
        goto done;
    }
    result = SetTemp_140584640(qh_setsize_14D4114C0);
    for (Facet* f = list; f && f->next; f = f->next)
        Collect(result, f, all);
    if (facets)
    {
        void** it = facets->entries;
        while (Facet* f = static_cast<Facet*>(*it))
        {
            ++it;
            Collect(result, f, all);
        }
    }
done:
    return result;
}
} // namespace src_m21

// --- Merged from zqrd_filtermodels.cpp ---
namespace src_m22 {
namespace ClientSort
{
struct Item { u64 value; };
struct GreaterKey
{
    bool operator()(Item a, Item b) const { return a.value > b.value; }
};
}
using namespace ClientSort;
extern template void std::_Sort_unchecked(Item*, Item*, ptrdiff_t, GreaterKey);

namespace
{
struct Model { byte pad[40]; bool active; };
struct Models;
struct ModelMethods { void* pad[36]; u16 (*Index)(Models*, const char*); };
struct Models { ModelMethods* methods; };
struct Cache;
struct CacheMethods { void* pad[18]; Model* (*Get)(Cache*, u16); };
struct Cache { CacheMethods* methods; };
struct Renderable;
struct RenderMethods { void* pad[98]; u32 (*Flags)(Renderable*, int); };
struct Renderable { RenderMethods* methods; };
struct Entity;
struct EntityMethods { void* pad[6]; Renderable* (*GetRenderable)(Entity*); };
struct Entity { EntityMethods* methods; };
struct Object;
struct ObjectMethods
{
    void* pad;
    Entity* (*GetEntity)(Object*);
    const float* (*Position)(Object*);
    void* pad2[8];
    const char* (*Name)(Object*);
};
struct Object { ObjectMethods* methods; };
struct List { byte pad[0x10040]; byte view[0x68]; u32 count; u32 reserved; Item items[1]; };
struct Context { byte pad[16]; List* list; byte reserved[0x8000]; Object* objects[4096]; u16 indices[1]; };
extern "C" Models* g_Models_14D413E20;
extern "C" Cache* g_ModelCache_14D40B328;
extern "C" void UpdateList_1405B3E70(List*);
extern "C" int SelectLOD_1407290D0(void*, const float*, Model*, bool);

static FORCEINLINE Model* Lookup(Object* obj)
{
    const char* name = obj->methods->Name(obj);
    if (!name)
        return nullptr;
    u16 index = g_Models_14D413E20->methods->Index(g_Models_14D413E20, name);
    if (index == 0xffff)
        return nullptr;
    return g_ModelCache_14D40B328->methods->Get(g_ModelCache_14D40B328, index);
}
}

// @decomp va=0x1405b40a0 symbol=FilterModels_1405B40A0 status=cleaned name=FilterModels subsys=physics
extern "C" DECOMP_NOINLINE void FilterModels_1405B40A0(Context* self)
{
    List* list = self->list;
    UpdateList_1405B3E70(list);
    u32 count = list->count;
    if (!count)
        return;

    u16* indices = self->indices;
    Object** objects = self->objects;
    u32 removed = 0;
    Item* items = list->items;
    for (u32 i = 0; i < count; ++i)
    {
        u32 key = u32(items[i].value);
        if ((key & 0x30000000) != 0x30000000)
            continue;
        Object* obj = objects[indices[u32(items[i].value) & 0xfffff]];
        Model* model = Lookup(obj);
        if (!model || !model->active)
            continue;
        model = Lookup(obj);
        int lod = model ? SelectLOD_1407290D0(list->view, obj->methods->Position(obj), model, false) : 0;
        Entity* entity = obj->methods->GetEntity(obj);
        Renderable* renderable = entity->methods->GetRenderable(entity);
        if (!(renderable->methods->Flags(renderable, lod) & 2))
        {
            items[i].value = 0;
            ++removed;
        }
    }
    GreaterKey compare;
    std::sort(items, items + count, compare);
    list->count -= removed;
}
} // namespace src_m22

// --- Merged from zqrd_freebuf.cpp ---
namespace src_m23 {
// Physics (QHull): qh_freebuffers — releases QHull temporary heap buffers.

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
    extern int qh_IStracing, qh_hull_dim, qh_input_dim;
    extern void* qh_ferr;
    int qh_fprintf(void*, const char*, ...);
    void qh_memfree(void*, int);
    extern int qhmem_LASTsize, qhmem_cntquickfree;
    extern int* qhmem_indextable;
    extern void** qhmem_freelists;
    extern void* qh_buffer_14D411200;
    extern __declspec(align(16)) void* qh_buffers_14D411170[2];
    extern __declspec(align(16)) void* qh_buffers_14D411180[2];
    extern __declspec(align(16)) void* qh_scratch_14D411600[2];
    extern int* qh_set_14D4115F0;
    extern int* qh_set_14D4115F8;
    extern int* qh_set_14D411670;
    extern void* qh_buffer_14D411610;
    extern void* qh_buffer_14D411620;
    extern void* qh_buffer_14D411628;
    extern void* qh_buffer_14D410D20;
    extern void* qh_buffer_14D410D18;
    extern void* qh_first_point;
    extern int qh_POINTSmalloc;
    extern void* qh_input_points;
    extern int qh_INPUTmalloc;
}

static FORCEINLINE void FreeSet(int*& set)
{
    if (set)
    {
        int bytes = *set * 8 + 16;
        if (bytes <= qhmem_LASTsize)
        {
            ++qhmem_cntquickfree;
            void** slot = &qhmem_freelists[qhmem_indextable[bytes]];
            *reinterpret_cast<void**>(set) = *slot;
            *slot = set;
        }
        else
            qh_memfree(set, bytes);
        set = nullptr;
    }
}

static FORCEINLINE void FreeBuffer(void*& buffer)
{
    if (void* ptr = buffer)
    {
        VectorAllocatorInstance()->Free(ptr);
        buffer = nullptr;
    }
}
}

// @decomp va=0x140561aa0 symbol=qh_freebuffers status=cleaned name=qh_freebuffers subsys=physics
extern "C" DECOMP_NOINLINE void qh_freebuffers()
{
    if (qh_IStracing >= 5)
        qh_fprintf(qh_ferr, "qh_freebuffers: freeing up global memory buffers\n");
    qh_memfree(qh_buffer_14D411200, qh_hull_dim * 8);
    qh_memfree(qh_buffers_14D411170[1], (qh_input_dim + 1) * 8);
    qh_memfree(qh_buffers_14D411170[0], (qh_input_dim + 1) * 8);
    qh_memfree(qh_buffers_14D411180[1], (qh_input_dim + 1) * 8);
    qh_memfree(qh_buffers_14D411180[0], (qh_input_dim + 1) * 8);
    qh_memfree(qh_scratch_14D411600[0], qh_hull_dim * (qh_hull_dim + 1) * 8);
    qh_memfree(qh_scratch_14D411600[1], (qh_hull_dim + 1) * 8);
    qh_buffers_14D411170[0] = nullptr;
    qh_buffers_14D411170[1] = nullptr;
    qh_buffer_14D411200 = nullptr;
    qh_buffers_14D411180[0] = nullptr;
    qh_buffers_14D411180[1] = nullptr;
    qh_scratch_14D411600[0] = nullptr;
    qh_scratch_14D411600[1] = nullptr;
    FreeSet(qh_set_14D4115F0);
    FreeSet(qh_set_14D4115F8);
    FreeSet(qh_set_14D411670);
    FreeBuffer(qh_buffer_14D411610);
    FreeBuffer(qh_buffer_14D411620);
    FreeBuffer(qh_buffer_14D411628);
    FreeBuffer(qh_buffer_14D410D20);
    if (void* p = qh_buffer_14D410D18)
        VectorAllocatorInstance()->Free(p);
    qh_buffer_14D410D18 = nullptr;
    qh_buffer_14D411610 = nullptr;
    qh_buffer_14D411628 = nullptr;
    qh_buffer_14D410D20 = nullptr;
    qh_buffer_14D411620 = nullptr;
    void* firstPoint = qh_first_point;
    if (firstPoint && qh_POINTSmalloc)
    {
        VectorAllocatorInstance()->Free(firstPoint);
        qh_first_point = nullptr;
    }
    void* inputPoints = qh_input_points;
    if (inputPoints && qh_INPUTmalloc)
    {
        VectorAllocatorInstance()->Free(inputPoints);
        qh_input_points = nullptr;
    }
    if (qh_IStracing >= 5)
        qh_fprintf(qh_ferr, "qh_freebuffers: finished\n");
}
} // namespace src_m23
