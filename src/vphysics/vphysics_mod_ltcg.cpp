// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "vphysics/qhull_state.h"
#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>

// --- Merged from zq2e_physics_pool.cpp ---
namespace src_m0 {
namespace {
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Slot2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
struct Entry {
    void* value;
    u16 previous, next;
};
struct Pool {
    Entry* data;
    s64 capacity;
    s64 grow;
    byte pad[0x38];
    u16 free, count;
    int allocated;
    Entry* entries;
    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            s64 prior = nAllocationCount;
            nGrowSize -= prior % nGrowSize;
            unsigned __int64 val;
            _addcarry_u64(0, nGrowSize, prior, &val);
            nAllocationCount = val;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = 2;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (grow < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(capacity, grow, nAllocationRequested);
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
        Allocator* allocator = g_MemAlloc_14D40B538;
        capacity = nNew;
        _ReadWriteBarrier();
        Entry* memory = data;
        if (memory)
        {
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc();
                nNew = capacity;
                memory = data;
                g_MemAlloc_14D40B538 = allocator;
            }
            data = static_cast<Entry*>(allocator->Reallocate(memory, nNew * sizeof(Entry)));
        }
        else
        {
            size_t bytes = nNew * sizeof(Entry);
            if (!allocator)
                g_MemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc();
            data = static_cast<Entry*>(allocator->Allocate(bytes));
        }
    }
};
}

extern "C" int full_1696CCD68;
extern "C" int failed_1696CCD64;

// @decomp va=0x14058ead0 symbol=Pool_Allocate_14058EAD0 status=cleaned name=PhysicsPool_Allocate subsys=physics
extern "C" u16 Pool_Allocate_14058EAD0(Pool* self)
{
    u16 index;
    if (self->free == 0xffff)
    {
        int next = self->allocated;
        if (u16(next) != next || u16(next) == 0xffff)
        {
            int count = full_1696CCD68;
            if (count < 10)
                full_1696CCD68 = count + 1;
            return 0xffff;
        }
        if (self->allocated == self->capacity)
        {
            self->EnsureCapacity(self->capacity + 1);
            self->entries = self->data;
            if (self->allocated >= self->capacity)
            {
                if (failed_1696CCD64 < 10)
                    ++failed_1696CCD64;
                return 0xffff;
            }
        }
        index = u16(self->allocated++);
    }
    else
    {
        index = self->free;
        self->free = self->data[self->free].next;
    }
    self->data[index].previous = index;
    self->data[index].next = index;
    ++self->count;
    return index;
}
} // namespace src_m0

// --- Merged from zq2r_hull.cpp ---
namespace src_m1 {
namespace
{
struct Facet
{
    byte data[0x48];
    void* ridges;
};
struct Ridge
{
    void* vertices;
    Facet* top;
    Facet* bottom;
};
struct Vertex;
using File = QHullFile;
extern "C" File* g_Output_14D4114A0;
extern "C" int g_ForceOutput_14D410B2C;
extern "C" int g_Finished_14D4115B4;
extern "C" int g_Formats_14D410BF0[28];

extern "C" void Print_14058A1C0(const char*, ...);
extern "C" void PrintFacetHeader_14056E130(File*, Facet*);
extern "C" void PrintFacetRidges_14056E9B0(File*, Facet*);
extern "C" void PrintRidge_140570CB0(File*, Ridge*);
extern "C" void PrintVertex_140571120(File*, Vertex*);
extern "C" void WriteNeighborhood(File*, int, Facet*, Facet*);

// The neighborhood printer only consumes the facet pair from the error context.
static DECOMP_NOINLINE void PrintNeighbors_14056FFC0(File* file, int format, Facet* first, Facet* second, Ridge*)
{
    WriteNeighborhood(file, format, first, second);
}

extern "C" __declspec(dllexport) void WriteFacetNeighborhood(File* file, int format, Facet* first, Facet* second)
{
    PrintNeighbors_14056FFC0(file, format, first, second, nullptr);
}

static FORCEINLINE void PrintFacet(File* file, Facet* facet)
{
    PrintFacetHeader_14056E130(file, facet);
    if (facet->ridges)
        PrintFacetRidges_14056E9B0(file, facet);
}
}

// @decomp va=0x140588570 symbol=PrintError_140588570 status=cleaned name=PrintError subsys=physics
extern "C" DECOMP_NOINLINE void PrintError_140588570(const char* message, Facet* facet, Facet* other, Ridge* ridge, Vertex* vertex)
{
    if (!qh_ferr_14D4114A8)
        return;
    if (facet)
    {
        Print_14058A1C0("%s FACET:\n", message);
        PrintFacet(qh_ferr_14D4114A8, facet);
    }
    if (other && qh_ferr_14D4114A8)
    {
        Print_14058A1C0("%s OTHER FACET:\n", message);
        PrintFacet(qh_ferr_14D4114A8, other);
    }
    if (ridge)
    {
        Print_14058A1C0("%s RIDGE:\n", message);
        PrintRidge_140570CB0(qh_ferr_14D4114A8, ridge);
        if (ridge->top && ridge->top != facet && ridge->top != other)
            PrintFacet(qh_ferr_14D4114A8, ridge->top);
        if (ridge->bottom && ridge->bottom != facet && ridge->bottom != other)
            PrintFacet(qh_ferr_14D4114A8, ridge->bottom);
        if (!facet)
            facet = ridge->top;
        if (!other)
        {
            other = ridge->top;
            if (other == facet)
                other = ridge->bottom;
        }
    }
    if (vertex)
    {
        Print_14058A1C0("%s VERTEX:\n", message);
        PrintVertex_140571120(qh_ferr_14D4114A8, vertex);
    }
    if (g_Output_14D4114A0 && g_ForceOutput_14D410B2C && facet && !g_Finished_14D4115B4 && !qh_IStracing_14D410B54)
    {
        Print_14058A1C0("ERRONEOUS and NEIGHBORING FACETS to output\n");
        for (int i = 0; i < 28; ++i)
            PrintNeighbors_14056FFC0(g_Output_14D4114A0, g_Formats_14D410BF0[i], facet, other, ridge);
    }
}
} // namespace src_m1

// --- Merged from zqrd_clearstore.cpp ---
namespace src_m2 {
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

// @decomp va=0x14059ad20 symbol=IsRecordAfterIterator_14059AD20 status=cleaned name=IsRecordAfterIterator subsys=physics linkage=internal
static DECOMP_NOINLINE bool IsRecordAfterIterator_14059AD20(void*, const Record* record, const Iterator& iterator)
{
    Block* block = iterator.block;
    if (!block) return false;
    s64 index = iterator.index;
    if (index < 0) return false;
    s64 count = static_cast<s64>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(static_cast<u64>(block->count))));
    if (index >= count) return false;

    const Record* first = block->records;
    if (record >= first && record < first + count)
    {
        u64 step = index * sizeof(Record) + offsetof(Block, records);
        u64 address;
        _addcarry_u64(0, step, reinterpret_cast<u64>(block), &address);
        return reinterpret_cast<s64>(record) > static_cast<s64>(address);
    }

    for (block = block->next; block; block = block->next)
    {
        const Record* blockFirst = block->records;
        if (record >= blockFirst && record < blockFirst + block->count)
            return true;
    }
    return false;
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
};
}

// @decomp va=0x14059a460 symbol=ClearStore_14059A460 status=cleaned name=ClearStore subsys=physics
extern "C" DECOMP_NOINLINE void ClearStore_14059A460(Store* self)
{
    if (self->end == Iterator())
        return;
    for (Iterator it = Iterator::First(self->head); !(it == Iterator()); it = it.Next())
    {
        if (it.Valid())
        {
            Record* record = &it.block->records[it.index];
            if (record && !IsRecordAfterIterator_14059AD20(self, record, self->end) &&
                (record->prev != record || record->next == record))
            {
                it.block->records[it.index].prev = record;
                it.block->records[it.index].next = self->free;
                self->free = record;
            }
        }
        alignas(16) Iterator end = self->end;
        if (it == end)
            break;
    }
    self->first = nullptr;
    self->last = nullptr;
    self->count = 0;
}
} // namespace src_m2

// --- Merged from zqrd_destroystore.cpp ---
namespace src_m3 {
namespace
{
struct Record
{
    void* data[1];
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

static DECOMP_NOINLINE bool IsRecordAfterIterator_1402A0980(void*, const Record* record, const Iterator& iterator)
{
    Block* block = iterator.block;
    if (!block || iterator.index < 0 || iterator.index >= block->count)
        return false;

    const Record* first = block->records;
    if (record >= first && record < first + block->count)
        return reinterpret_cast<intptr_t>(record) > reinterpret_cast<intptr_t>(block->records + iterator.index);

    for (block = block->next; block; block = block->next)
    {
        const Record* blockFirst = block->records;
        if (record >= blockFirst && record < blockFirst + block->count)
            return true;
    }
    return false;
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
};
}

struct Container
{
    void** vtable;
    Store store;
};
extern "C" void ReleaseStore_1402DA030(Store*);
extern "C" void* BaseVTable_141324A78[];

// @decomp va=0x14059e5a0 symbol=DestroyStore_14059E5A0 status=cleaned name=DestroyStore subsys=physics
extern "C" DECOMP_NOINLINE void DestroyStore_14059E5A0(Container* owner)
{
    Store* self = &owner->store;
    if (!(self->end == Iterator()))
    {
        for (Iterator it = Iterator::First(self->head); !(it == Iterator()); it = it.Next())
        {
            if (it.Valid())
            {
                u64 pos;
                _addcarry_u64(0, 0, it.index, &pos);
                Record* record = &it.block->records[pos];
                if (record && !IsRecordAfterIterator_1402A0980(self, record, self->end) &&
                    (record->prev != record || record->next == record))
                {
                    it.block->records[pos].prev = record;
                    it.block->records[pos].next = self->free;
                    self->free = record;
                }
            }
            alignas(16) Iterator end = self->end;
            if (it == end)
                break;
        }
        self->first = nullptr;
        self->last = nullptr;
        self->count = 0;
    }
    ReleaseStore_1402DA030(self);
    owner->vtable = BaseVTable_141324A78;
}
} // namespace src_m3

// --- Merged from zqrd_exids.cpp ---
namespace src_m4 {
// Physics (QHull): prints extreme point indices in input order.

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
    Vertex* next;
    byte pad[8];
    void* point;
    Set* neighbors;
    int visit;
    unsigned flags;
};

extern "C" int PrintStream_1401DBCB0(void*, const char*, ...);
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" void QHullError_140588280(int, void*, void*);
extern "C" Set* FacetVertices_140568ED0(Facet*, Set*, int);
extern "C" Set* SetTemp_140584640(int);
extern "C" Set* qh_other_14D4115F0;
extern "C" int qh_num_points_14D410D38;

static DECOMP_NOINLINE void SetZero_1405848F0(Set* set, int first, int total)
{
    memset(set->entries + first, 0, (total + 1 - first) * sizeof(void*));
    if (total < set->capacity)
        *reinterpret_cast<int*>(&set->entries[set->capacity]) = total + 1;
}

extern "C" int PointId_14057D980(void*);
extern "C" int SetSize_1405845C0(Set*);
extern "C" Set* PopTemp_140584780();
extern "C" void PushTemp_140584840(Set*);
extern "C" Set* qhmem_tempstack_14D4116C8;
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

// @decomp va=0x14056c4f0 symbol=PrintExtremeIds_14056C4F0 status=cleaned name=PrintExtremeIds subsys=physics
extern "C" DECOMP_NOINLINE void PrintExtremeIds_14056C4F0(void* fp, Facet* list, Set* facets, int all)
{
    int count = 0;
    int total = qh_num_points_14D410D38 + SetSize_1405845C0(qh_other_14D4115F0);
    Set* points = SetTemp_140584640(total);
    SetZero_1405848F0(points, 0, total);
    Set* vertices = FacetVertices_140568ED0(list, facets, all);
    if (vertices)
    {
        void** it = vertices->entries;
        while (Vertex* v = static_cast<Vertex*>(*it))
        {
            ++it;
            void* point = v->point;
            int id = PointId_14057D980(point);
            if (id >= 0)
            {
                points->entries[id] = point;
                ++count;
            }
        }
        FreeTemp(vertices);
    }
    PrintStream_1401DBCB0(fp, "%d\n", count);
    if (points)
    {
        void** it = points->entries;
        void* point = *it;
        int index = 0;
        int n = SetSize_1405845C0(points);
        for (__int64 i = 0; i < n; ++i, point = *++it, ++index)
            if (point)
                PrintStream_1401DBCB0(fp, "%d\n", index);
        FreeTemp(points);
    }
}

extern "C" Vertex* g_VertexList_14D411510;
extern "C" void qh_point_add(Set*, void*, void*);

// @decomp va=0x140583380 symbol=qh_pointvertex status=cleaned name=qh_pointvertex subsys=physics
extern "C" DECOMP_NOINLINE Set* qh_pointvertex()
{
    int total = SetSize_1405845C0(qh_other_14D4115F0) + qh_num_points_14D410D38;
    Set* points = SetTemp_140584640(total);
    SetZero_1405848F0(points, 0, total);
    for (Vertex* vertex = g_VertexList_14D411510; vertex && vertex->next; vertex = vertex->next)
        qh_point_add(points, vertex->point, vertex);
    return points;
}
} // namespace src_m4

// --- Merged from zqrd_points.cpp ---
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
extern "C" int PrintStream_1401DBCB0(void*, const char*, ...);
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" void QHullError_140588280(int, void*, void*);
extern "C" int PointId_14057D980(void*);
extern "C" int SetSize_1405845C0(Set*);
extern "C" Set* PopTemp_140584780();
extern "C" void PushTemp_140584840(Set*);
extern "C" Set* qhmem_tempstack_14D4116C8;
extern "C" void qh_memfree(void*, int);

extern "C" void SetPrint_140584480(void*, const char*, Set*);
extern "C" void* qhmem_ferr_14D4116D0;
__forceinline int Size(Set* set)
{
    if (!set)
        return 0;
    int n = *reinterpret_cast<int*>(&set->entries[set->capacity]);
    if (n)
    {
        if (--n > set->capacity)
        {
            QHullPrint_14058a1c0("qhull internal error (qh_setsize): current set size %d is greater than maximum size %d\n", n, set->capacity);
            SetPrint_140584480(qhmem_ferr_14D4116D0, "set: ", set);
            QHullError_140588280(5, nullptr, nullptr);
        }
    }
    else
        n = set->capacity;
    return n;
}

template<bool expand>
static FORCEINLINE void FreeTemp(Set* set)
{
    Set* last = PopTemp_140584780();
    if (last != set)
    {
        PushTemp_140584840(last);
        if (expand)
            QHullPrint_14058a1c0("qhull internal error (qh_settempfree): set %p (size %d) was not last temporary allocated (depth %d, set %p, size %d)\n",
                             set, Size(set), Size(qhmem_tempstack_14D4116C8) + 1, last, Size(last));
        else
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
extern "C" Set* SetTemp_140584640(int);
extern "C" Set* FacetVertices_140568ED0(Facet*, Set*, int);
extern "C" int SkipFacet_1405726D0(Facet*);
static DECOMP_NOINLINE void SetZero_1405848F0(Set* set, int first, int total)
{
    memset(set->entries + first, 0, (total + 1 - first) * sizeof(void*));
    if (total < set->capacity)
        *reinterpret_cast<int*>(&set->entries[set->capacity]) = total + 1;
}

extern "C" int qh_num_points_14D410D38, qh_cdd_14D410B08;
extern "C" int qh_keep_14D410B60, qh_keep_14D410B5C, qh_keep_14D410D2C;
extern "C" char qh_command_14D410D5C[], qh_input_14D410E5C[];
extern "C" Set* qh_other_14D4115F0;

__forceinline void Collect(Set* result, Facet* f, int all)
{
    if ((all || !SkipFacet_1405726D0(f)) && f->coplanar)
    {
        void** it = f->coplanar->entries;
        while (void* point = *it)
        {
            ++it;
            int id = PointId_14057D980(point);
            if (id >= 0)
                result->entries[id] = point;
        }
    }
}
}

// @decomp va=0x140570550 symbol=PrintPoints_140570550 status=cleaned name=PrintPoints subsys=physics
extern "C" DECOMP_NOINLINE void PrintPoints_140570550(void* fp, Facet* list, Set* facets, int all)
{
    int total = qh_num_points_14D410D38 + SetSize_1405845C0(qh_other_14D4115F0);
    int count = 0;
    Set* points = SetTemp_140584640(total);
    SetZero_1405848F0(points, 0, total);
    Set* vertices = FacetVertices_140568ED0(list, facets, all);
    if (vertices)
    {
        void** it = vertices->entries;
        while (Vertex* v = static_cast<Vertex*>(*it))
        {
            ++it;
            void* point = v->point;
            int id = PointId_14057D980(point);
            if (id >= 0)
                points->entries[id] = point;
        }
    }
    if (qh_keep_14D410B60 || qh_keep_14D410B5C || qh_keep_14D410D2C)
    {
        for (Facet* f = list; f && f->next; f = f->next)
            Collect(points, f, all);
        if (facets)
        {
            void** it = facets->entries;
            while (Facet* f = static_cast<Facet*>(*it))
            {
                ++it;
                Collect(points, f, all);
            }
        }
    }
    if (vertices)
        FreeTemp<false>(vertices);
    if (points)
    {
        void** it = points->entries;
        void* point = *it;
        int n = Size(points);
        for (__int64 i = 0; i < n; ++i, point = *++it)
            if (point)
                ++count;
    }
    if (qh_cdd_14D410B08)
        PrintStream_1401DBCB0(fp, "%s | %s\nbegin\n%d %d real\n", qh_input_14D410E5C, qh_command_14D410D5C, count, qh_hull_dim_14D410D30 + 1);
    else
        PrintStream_1401DBCB0(fp, "%d\n%d\n", qh_hull_dim_14D410D30, count);
    if (points)
    {
        void** it = points->entries;
        double* point = static_cast<double*>(*it);
        int n = Size(points);
        for (__int64 i = 0; i < n; ++i, point = static_cast<double*>(*++it))
        {
            if (!point)
                continue;
            if (qh_cdd_14D410B08)
                PrintStream_1401DBCB0(fp, "1 ");
            if (fp)
            {
                int d = qh_hull_dim_14D410D30;
                while (d--)
                {
                    double value = *point++;
                    PrintStream_1401DBCB0(fp, "%6.16g ", value);
                }
                PrintStream_1401DBCB0(fp, "\n");
            }
        }
    }
    if (qh_cdd_14D410B08)
        PrintStream_1401DBCB0(fp, "end\n");
    if (points)
        FreeTemp<true>(points);
}
} // namespace src_m5

// --- Merged from zqrd_renvert.cpp ---
namespace src_m6 {
// Qhull: renames a vertex across ridges and facets, updating neighbor links and cleaning extras.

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
struct Vertex
{
    byte pad[0x18];
    Set* neighbors;
    unsigned visit, flags;
};

extern "C" int qh_trace_vertex_14D411500;
extern "C" int qh_multiple_14D411BE0, qh_pinched_14D411BE8, qh_pair_14D411BF0;
extern "C" Set* qh_deleted_14D4115F8;
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" void qh_renameridgevertex(Ridge*, Vertex*, Vertex*);
extern "C" void qh_maydropneighbor(Facet*);
extern "C" int qh_remove_extravertices(Facet*);
extern "C" int SetSize_1405845C0(Set*);
extern "C" void Delete_140583E30(Set*, Facet*);

__forceinline void Remove(Set* set, Vertex* v)
{
    if (!set)
        return;
    void** it = set->entries;
    while (*it != v && *it)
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

static DECOMP_NOINLINE void DeleteSorted_140583F90(Set* set, Vertex* v)
{
    Remove(set, v);
}
}

// @decomp va=0x14057a7e0 symbol=qh_renamevertex status=cleaned name=qh_renamevertex subsys=physics
extern "C" DECOMP_NOINLINE void qh_renamevertex(Vertex* from, Vertex* to, Set* ridges, Facet* oldfacet, Facet* neighbor)
{
    int trace = 0;
    if (qh_IStracing_14D410B54 >= 2 || (from->flags & 0xffffff) == qh_trace_vertex_14D411500 ||
        (to->flags & 0xffffff) == qh_trace_vertex_14D411500)
        trace = 1;
    if (ridges)
    {
        void** it = ridges->entries;
        while (Ridge* r = static_cast<Ridge*>(*it))
        {
            ++it;
            qh_renameridgevertex(r, from, to);
        }
    }
    if (!oldfacet)
    {
        ++qh_multiple_14D411BE0;
        if (trace)
            QHullPrint_14058a1c0("qh_renamevertex: renamed v%d to v%d in several facets\n", from->flags & 0xffffff, to->flags & 0xffffff);
        if (from->neighbors)
        {
            void** it = from->neighbors->entries;
            while (Facet* f = static_cast<Facet*>(*it))
            {
                ++it;
                qh_maydropneighbor(f);
                Remove(f->vertices, from);
                if (qh_remove_extravertices(f))
                    --it;
            }
        }
        if (!(from->flags & 0x8000000))
        {
            from->flags |= 0x8000000;
            Append(qh_deleted_14D4115F8, from);
        }
    }
    else if (SetSize_1405845C0(from->neighbors) == 2)
    {
        ++qh_pair_14D411BF0;
        if (trace)
            QHullPrint_14058a1c0("qh_renamevertex: renamed v%d to v%d in oldfacet f%d\n",
                                 from->flags & 0xffffff, to->flags & 0xffffff, oldfacet->id);
        if (from->neighbors)
        {
            void** it = from->neighbors->entries;
            while (Facet* f = static_cast<Facet*>(*it))
            {
                ++it;
                DeleteSorted_140583F90(f->vertices, from);
            }
        }
        from->flags |= 0x8000000;
        Append(qh_deleted_14D4115F8, from);
    }
    else
    {
        ++qh_pinched_14D411BE8;
        if (trace || qh_IStracing_14D410B54)
            QHullPrint_14058a1c0("qh_renamevertex: renamed pinched v%d to v%d between f%d and f%d\n",
                                 from->flags & 0xffffff, to->flags & 0xffffff, oldfacet->id, neighbor->id);
        DeleteSorted_140583F90(oldfacet->vertices, from);
        Delete_140583E30(from->neighbors, oldfacet);
        qh_remove_extravertices(neighbor);
    }
}
} // namespace src_m6
