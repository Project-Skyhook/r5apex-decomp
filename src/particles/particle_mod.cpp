// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include "vscript/script_reference_flag.h"
#include <intrin.h>
#include <cstring>
#include "vscript/script_numeric.h"
#include <string.h>
#include "tier1/utl_tree_ops.h"

// --- Merged from sc3_query_entity_float_netvar.cpp ---
namespace src_m0 {
// Particle helper: queries a float network variable from the owner entity handle.

namespace Sc3QueryNetVar
{
struct EntityEntry
{
    void* entity;
    u32 serial;
    u8 reserved[0x24];
};

extern "C" EntityEntry g_EntInfo_14241F1A8[];
extern "C" u64 HashKey_1407BEE60(void* self, const char* name);
extern "C" int FindNetVar_140C18A70(const char* name, u64 key, int cat, int altCat, bool* primary);
extern "C" void ReadFloatNetVar_140C18F50(void* ent, const char* name, int idx, float* out);
}
using namespace Sc3QueryNetVar;

// @decomp va=0x140b3ff40 symbol=QueryEntityFloatNetVar_140B3FF40 status=cleaned name=sub_140b3ff40 subsys=particles
extern "C" DECOMP_NOINLINE float QueryEntityFloatNetVar_140B3FF40(u8* self, const char* name)
{
    u64 key = HashKey_1407BEE60(self, name);
    int idx = FindNetVar_140C18A70(name, key, 3, -1, nullptr);
    if (idx < 0)
        return 0.0f;
    float out = 0.0f;
    u32 handle = *reinterpret_cast<u32*>(self + 0xb10);
    void* ent = nullptr;
    if (handle != 0xffffffffu && g_EntInfo_14241F1A8[static_cast<u16>(handle)].serial == (handle >> 16))
        ent = g_EntInfo_14241F1A8[static_cast<u16>(handle)].entity;
    ReadFloatNetVar_140C18F50(ent, name, idx, &out);
    return out;
}
} // namespace src_m0

// --- Merged from sr1_hash_ast_node.cpp ---
namespace src_m1 {
// Recursive AST node hash routine.

struct HashNode
{
    s32 kind;       // 0x00
    u32 pad04;      // 0x04
    union
    {
        struct
        {
            u32 value;  // 0x08
            s32 child;  // 0x0C
        };
        const u8* blob; // 0x08
    };
}; // 16 bytes

// @decomp va=0x140b2d320 symbol=HashAstNode status=cleaned name=sub_140b2d320 subsys=particles
extern "C" DECOMP_NOINLINE u32 HashAstNode(const HashNode* node)
{
    switch (node->kind)
    {
    case 0:
        return (static_cast<u32>(-1640531527) * (node->value + 1u)) / 0xF499u;
    case 1:
        return (HashAstNode(&node[node->child]) << 1) ^ node->value;
    case 2:
        return *reinterpret_cast<const u32*>(node->blob + 144);
    case 3:
        return (2u * HashAstNode(&node[static_cast<s32>(node->value)])) ^ 0x131u;
    case 4:
        return (2u * HashAstNode(&node[static_cast<s32>(node->value)])) ^ 0x2DDu;
    case 5:
    {
        const u8* blob = node->blob;
        u32 hash = HashAstNode(&node[*reinterpret_cast<const s16*>(blob + 4)]);
        blob = node->blob;
        u8 count = blob[0];
        for (int i = 0; i < count; ++i)
        {
            const s16* arr = reinterpret_cast<const s16*>(blob + 6);
            u32 childHash = HashAstNode(&node[arr[i]]);
            hash = (hash << 1) ^ (hash >> 17) ^ childHash;
            blob = node->blob;
            count = blob[0];
        }
        u32 b1 = blob[1] << 3;
        return (b1 ^ 0x55CE9Du) ^ (blob[2] ? 0x80u : 0u) ^ (hash << 1) ^ count;
    }
    case 6:
        return 2u * (HashAstNode(&node[node->child]) ^ 0x5D53Cu);
    case 7:
    {
        return (static_cast<u32>((HashAstNode(&node[node->child]) ^ 0x18B801u) << 1) ^ HashAstNode(&node[static_cast<s32>(node->value)])) << 1;
    }
    case 8:
        return *reinterpret_cast<const u32*>(node->blob + 4);
    default:
        return 0;
    }
}
} // namespace src_m1

// --- Merged from zq2p_beam_bounds.cpp ---
namespace src_m2 {
namespace
{
struct Vector
{
    float x, y, z;
};
struct Beam
{
    byte pad[0x230];
    unsigned flags;
    byte pad2[0x328 - 0x234];
    byte collision[0x450 - 0x328];
    Vector origin;
};

extern "C" const Vector* GetBeamStart_140B6E9B0(Beam*);
extern "C" const Vector* GetEntityPosition_140B6EA80(Beam*);
extern "C" void UpdateOrigin_140D00790(Beam*);
extern "C" void SetCollisionBounds_140B73330(void*, const Vector*, const Vector*);

static FORCEINLINE __m128 ExtractY(__m128 xy)
{
    const __m128 pair = _mm_castpd_ps(_mm_set_sd(_mm_cvtsd_f64(_mm_castps_pd(xy))));
    return _mm_move_ss(_mm_setzero_ps(), _mm_set1_ps(pair.m128_f32[1]));
}

static FORCEINLINE const Vector& GetOrigin(Beam* self)
{
    if (static_cast<byte>(self->flags >> 11) & 1)
        UpdateOrigin_140D00790(self);
    return self->origin;
}
}

// @decomp va=0x140b6f2d0 symbol=UpdateBeamBounds_140B6F2D0 status=cleaned name=UpdateBeamBounds subsys=particles
extern "C" DECOMP_NOINLINE void UpdateBeamBounds_140B6F2D0(Beam* self)
{
    Vector mins, maxs;
    const auto* start = GetBeamStart_140B6E9B0(self);
    const __m128 startXY = _mm_castpd_ps(_mm_load_sd(reinterpret_cast<const double*>(start)));
    std::memcpy(&mins.z, &start->z, 4);

    const auto* end = GetEntityPosition_140B6EA80(self);
    const __m128 endXY = _mm_castpd_ps(_mm_load_sd(reinterpret_cast<const double*>(end)));
    const __m128 startX = _mm_move_ss(_mm_setzero_ps(), startXY);
    const __m128 startY = ExtractY(startXY);
    std::memcpy(&maxs.z, &end->z, 4);
    const __m128 endY = ExtractY(endXY);
    const __m128 endX = _mm_move_ss(_mm_setzero_ps(), endXY);
    _mm_store_sd(reinterpret_cast<double*>(&mins), _mm_castps_pd(startXY));
    _mm_store_sd(reinterpret_cast<double*>(&maxs), _mm_castps_pd(endXY));

    const float minY = _mm_cvtss_f32(_mm_min_ss(startY, endY));
    const float minX = _mm_cvtss_f32(_mm_min_ss(startX, endX));
    const float minZ = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(mins.z), _mm_set_ss(maxs.z)));
    const float maxX = _mm_cvtss_f32(_mm_max_ss(startX, endX));
    const float maxY = _mm_cvtss_f32(_mm_max_ss(startY, endY));
    const float maxZ = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(mins.z), _mm_set_ss(maxs.z)));
    const auto& origin1 = GetOrigin(self);
    maxs = {maxX - origin1.x, maxY - origin1.y, maxZ - origin1.z};
    const auto& origin2 = GetOrigin(self);
    mins = {minX - origin2.x, minY - origin2.y, minZ - origin2.z};
    SetCollisionBounds_140B73330(self->collision, &mins, &maxs);
}
} // namespace src_m2

// --- Merged from zq2p_describe_table.cpp ---
namespace src_m3 {
namespace
{
struct String
{
    byte pad[0x40];
    char text[1];
};
struct Value
{
    u32 type;
    u32 flags;
    String* string;
};
struct Node
{
    Value value;
    Value key;
    int next;
    int reserved;
};
struct State;
struct Table
{
    byte pad[0x38];
    State* state;
    byte pad2[8];
    Node* nodes;
    int capacity, count;
};

extern "C" size_t Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" int DescribeValue_140B2BEE0(State*, const Value*, char*, int, int, int);
}

// @decomp va=0x140b368b0 symbol=DescribeScriptTable_140B368B0 status=cleaned name=SQTable::Describe subsys=particles
extern "C" DECOMP_NOINLINE int DescribeScriptTable_140B368B0(Table* table, char* output, int length, int maxDepth, volatile int depth)
{
    char* end = output + length;
    char* cursor = reinterpret_cast<char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(output))));
    cursor += Format_14047CBE0(cursor, end - cursor, "{");
    int displayed = 0;
    const int nextDepth = depth + 1;
    depth = nextDepth;
    size_t formatted;
    if (nextDepth >= maxDepth && table->capacity)
    {
        formatted = Format_14047CBE0(cursor, end - cursor, " ... /*%i*/}", table->count);
        cursor += formatted;
        goto finish;
    }

    for (int i = 0; i < table->capacity; ++i)
    {
        if (table->nodes[i].key.type == 0x1000001)
            continue;
        if (displayed > 0)
            cursor += Format_14047CBE0(cursor, end - cursor, ", ");
        if (table->nodes[i].key.type == 0x8000010)
            cursor += Format_14047CBE0(cursor, end - cursor, "%s = ", table->nodes[i].key.string->text);
        else
        {
            cursor += Format_14047CBE0(cursor, end - cursor, "[");
            cursor += DescribeValue_140B2BEE0(table->state, &table->nodes[i].key, cursor, static_cast<int>(end - cursor), maxDepth, depth);
            cursor += Format_14047CBE0(cursor, end - cursor, "] = ");
        }
        cursor += DescribeValue_140B2BEE0(table->state, &table->nodes[i].value, cursor, static_cast<int>(end - cursor), maxDepth, depth);
        if (++displayed == 3)
            break;
    }
    {
        const auto count = table->count;
        const auto remaining = end - cursor;
        auto* dest = reinterpret_cast<char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(cursor))));
        if (count > 3)
        {
            formatted = Format_14047CBE0(dest, remaining, " ... /*%i more*/}", count - 3);
            cursor += formatted;
        }
        else
        {
            formatted = Format_14047CBE0(dest, remaining, "}");
            cursor += formatted;
        }
    }
finish:
    return int(u64(cursor) - _mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(output))));
}
} // namespace src_m3

// --- Merged from zq2p_entry_alloc.cpp ---
namespace src_m4 {
namespace ParticleEntryTree
{
struct Tree_IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;               // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;                   // +0x28
};

extern "C" Tree_IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" Tree_IMemAlloc* CreateGlobalMemAlloc(void);

struct Tree_Iterator
{
    u16 index;

    Tree_Iterator(u16 i) : index(i) {}
};

template<typename Elem>
struct NodeTree
{
    void* compare;
    Elem* m_pMemory;
    s64 m_nAllocationCount;
    volatile s64 m_nGrowSize;
    u16 root;
    u16 count;
    u16 m_FirstFree;
    Tree_Iterator m_LastAlloc;
    Elem* m_pElements;
};

static FORCEINLINE u64 ByteOffset(u64 value)
{
    u64 result;
    _addcarry_u64(0, value, 0, &result);
    return result;
}

struct Node
{
    u16 left;
    u16 right;
    u16 parent, color;
    int index;
    void* methods;
    u64 data[2];
    u64 flags;
    u32 count;
};

template<typename Elem, s64 MinGrow>
static __forceinline void Tree_Grow(NodeTree<Elem>* self, u16& limit, u16& last)
{
    s64 nGrowSize = self->m_nGrowSize;

    if (nGrowSize < 0)
        return;
    s64 nNewAlloc = 0;
    s64 nNewSize = self->m_nAllocationCount + 1;
    if (nGrowSize)
    {
        s64 current = nNewSize - 1;
        nNewAlloc = current - current % nGrowSize + nGrowSize;
    }
    else
    {
        nNewAlloc = self->m_nAllocationCount;
        if (!nNewAlloc)
            nNewAlloc = MinGrow;
        while (nNewAlloc < nNewSize)
            nNewAlloc *= 2;
    }
    if ((u16)nNewAlloc < nNewSize)
    {
        if ((u16)nNewAlloc == 0 && nNewSize <= 0xFFFF)
        {
            --nNewAlloc;
        }
        else
        {
            if ((u16)nNewSize != nNewSize)
                return;
            while ((u16)nNewAlloc < nNewSize)
                nNewAlloc = (nNewAlloc + nNewSize) / 2;
        }
    }
    self->m_nAllocationCount = nNewAlloc;
    if (self->m_pMemory)
    {
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc();
        self->m_pMemory = (Elem*)g_pMemAlloc_14D40B538->Realloc(self->m_pMemory, (size_t)self->m_nAllocationCount * sizeof(Elem));
    }
    else
    {
        size_t bytes = nNewAlloc * sizeof(Elem);
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc();
        self->m_pMemory = (Elem*)g_pMemAlloc_14D40B538->Alloc(bytes);
    }
    limit = u16(self->m_nAllocationCount);
    last = self->m_LastAlloc.index;
}

extern "C" byte g_Methods_1414D9DF8[];
extern NodeTree<Node> g_Tree_14234C0B0;

}
using namespace ParticleEntryTree;

// @decomp va=0x140bca8b0 symbol=AllocTreeNode_140BCA8B0 status=cleaned name=AllocTreeNode subsys=particles
extern "C" DECOMP_NOINLINE u16 AllocTreeNode_140BCA8B0()
{
    auto self = &g_Tree_14234C0B0;
    u16 elem;
    int first = self->m_FirstFree;
    if (first == 0xFFFF)
    {
        u16 last = self->m_LastAlloc.index;
        u16 limit = u16(self->m_nAllocationCount);
        auto next = [](u16 index, u16 limit) -> Tree_Iterator {
            if (index < limit)
            {
                ++index;
                return index < limit ? Tree_Iterator(index) : Tree_Iterator(0xffff);
            }
            return u16(0) < limit ? Tree_Iterator(0) : Tree_Iterator(0xffff);
        };
        Tree_Iterator candidate = next(last, limit);
        if (candidate.index >= limit)
        {
            Tree_Grow<Node, 1>(self, limit, last);
            candidate = next(last, limit);
        }
        elem = candidate.index;
        self->m_LastAlloc = candidate;
    }
    else
    {
        elem = first;
        self->m_FirstFree = self->m_pMemory[elem].right;
    }

    void* methods = g_Methods_1414D9DF8;
    size_t index = ByteOffset(size_t(elem) * sizeof(Node));
    size_t storage = reinterpret_cast<size_t>(self->m_pMemory);
    *reinterpret_cast<int*>(index + (storage + offsetof(Node, index))) = -1;
    *reinterpret_cast<u64*>(index + (storage + offsetof(Node, data[0]))) = 0;
    *reinterpret_cast<u64*>(index + (storage + offsetof(Node, data[1]))) = 0;
    *reinterpret_cast<u64*>(index + (storage + offsetof(Node, flags))) = 0;
    *reinterpret_cast<u32*>(index + (storage + offsetof(Node, count))) = 0;
    *reinterpret_cast<void**>(storage + (index + offsetof(Node, methods))) = methods;
    self->m_pElements = self->m_pMemory;
    return elem;
}
} // namespace src_m4

// --- Merged from zq2p_fields.cpp ---
namespace src_m5 {
using namespace ScriptNumeric;

namespace
{
struct Entry { byte a, b; };
struct Player
{
    byte reserved[0x5fac];
    Entry entries[32];
};
extern "C" int g_Record_14239D668;
extern "C" int g_Index_142394BC8;
extern "C" int g_First_142394B88;
extern "C" int g_Second_142394BA8;
extern "C" void SQ_NewArray(VM*, int);
extern "C" void Append_1410621F0(VM*, int);
extern "C" void Miles_PushStruct_141063280(VM*, int);
extern "C" void Miles_SetFrameMember_1410633B0(VM*, int);

static FORCEINLINE void PushInt(VM* vm, int n)
{
    Value result{};
    result.object = nullptr;
    result.tag = 0x05000002;
    static_cast<volatile Value&>(result).integer = n;
    const u32 index = vm->top++;
    Value& slot = vm->stack[index];
    ReplaceSlot(slot, result);
}

static FORCEINLINE void PushInt(VM* vm, byte n)
{
    Value result;
    result.tag = 0x05000002;
    result.object = nullptr;
    static_cast<volatile Value&>(result).integer = n;
    const u32 index = vm->top++;
    Value& slot = vm->stack[index];
    ReplaceSlot(slot, result);
}
}

// @decomp va=0x140be87f0 symbol=PushPlayerEntries_140BE87F0 status=cleaned name=PushPlayerEntries subsys=particles
extern "C" DECOMP_NOINLINE int PushPlayerEntries_140BE87F0(Player* self, VM* vm)
{
    SQ_NewArray(vm, 0);
    for (s64 i = 0; i < 32; ++i)
    {
        Entry entry = self->entries[int(i)];
        if (!entry.b)
            continue;
        Miles_PushStruct_141063280(vm, g_Record_14239D668);
        PushInt(vm, int(i));
        Miles_SetFrameMember_1410633B0(vm, g_Index_142394BC8);
        PushInt(vm, entry.a);
        Miles_SetFrameMember_1410633B0(vm, g_First_142394B88);
        PushInt(vm, entry.b);
        Miles_SetFrameMember_1410633B0(vm, g_Second_142394BA8);
        Append_1410621F0(vm, -2);
    }
    return 1;
}
} // namespace src_m5

// --- Merged from zq2p_filtered_hull.cpp ---
namespace src_m6 {
namespace
{
struct Vector { float x, y, z; };
struct alignas(16) Ray
{
    byte pad[0x50];
    void* transform;
    byte pad58[8];
    int flags;
    byte pad64[12];
};
struct Surface { void* name; int data[2]; };
struct Trace
{
    byte pad[0x30];
    float fraction;
    byte pad34[12];
    Surface surface;
    int fractionLeft;
    byte pad54[0x12c];
};
struct Entity;
struct List
{
    Entity** entries;
    s64 capacity, grow;
    s64 reserved;
    Entity* local[16];
    s64 count;
};
struct Filter
{
    struct Methods
    {
        void* reserved[6];
        void (*Ignore)(Filter*, Entity*);
    }* methods;
    int group;
    void* first;
    void* ignore;
    int flags;
    List excluded;
    Entity* owner;
    void** link;
};
struct Engine
{
    struct Methods
    {
        void* pad[3];
        void (*Cast)(Engine*, Ray*, int, Filter*, Trace*);
        void* pad20[3];
        void (*CastList)(Engine*, Ray*, void*, int, Filter*, Trace*);
    }* methods;
};
struct Options
{
    Entity* entity;
    byte pad[12];
    int flags;
    Vector mins, maxs, axis;
    int mask, group;
    Filter* custom;
    void* list;
};
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" Engine* g_Engine_14D4EC380;
extern "C" Filter::Methods g_Filter_1414D92B8;
extern "C" Surface g_DefaultSurface_14131BA60;
extern "C" void InitHullRay_140229510(Ray*, Vector*, Vector*, Vector*, Vector*, Vector*);
extern "C" void Add_1408FE730(List*);
extern "C" void DestroyVectorOwner_140716530(Filter*);

static FORCEINLINE void Cast(Ray* ray, int mask, Filter* filter, Trace* result, void* list)
{
    if (list)
        g_Engine_14D4EC380->methods->CastList(g_Engine_14D4EC380, ray, list, mask, filter, result);
    else
        g_Engine_14D4EC380->methods->Cast(g_Engine_14D4EC380, ray, mask, filter, result);
}
}

// @decomp va=0x140bb20c0 symbol=TraceFilteredHull_140BB20C0 status=cleaned name=TraceFilteredHull subsys=particles
extern "C" DECOMP_NOINLINE void TraceFilteredHull_140BB20C0(Options* self, Vector* start, Vector* end, Trace* result)
{
    int flags = self->flags;
    int group = self->group;
    Entity* entity = self->entity;
    void* list = self->list;
    int mask = self->mask;
    Ray ray;
    ray.transform = nullptr;
    InitHullRay_140229510(&ray, start, end, &self->mins, &self->maxs, &self->axis);
    size_t bytes;
    _addcarry_u64(0, sizeof(Trace), 0, &bytes);
    int fill = 0;
    ray.flags = flags;
    Clear_14119FFD0(result, fill, bytes);
    result->surface = g_DefaultSurface_14131BA60;
    result->fraction = 1.0f;
    result->fractionLeft = 0;
    if (self->custom)
        Cast(&ray, mask, self->custom, result, list);
    else
    {
        alignas(16) Filter filter;
        filter.excluded.entries = filter.excluded.local;
        filter.excluded.capacity = 16;
        filter.excluded.grow = -1;
        filter.methods = &g_Filter_1414D92B8;
        filter.group = 0;
        filter.first = nullptr;
        filter.flags = group;
        filter.ignore = nullptr;
        filter.excluded.reserved = 0;
        filter.excluded.count = 0;
        filter.owner = entity;
        filter.link = nullptr;
        Add_1408FE730(&filter.excluded);
        *filter.excluded.entries = entity;
        filter.methods->Ignore(&filter, entity);
        Cast(&ray, mask, &filter, result, list);
        filter.methods = &g_Filter_1414D92B8;
        if (filter.link)
            *filter.link = nullptr;
        DestroyVectorOwner_140716530(&filter);
    }
}
} // namespace src_m6

// --- Merged from zq2p_register_emitters.cpp ---
namespace src_m7 {
namespace ParticleEmitters
{
struct EmitterDefinition;
struct EmitterVector
{
    EmitterDefinition** entries;
    s64 capacity, growSize;
    int count;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void* Realloc(void*, size_t) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();

template<bool addRoundingGap>
static FORCEINLINE s64 CalcCapacity(s64 current, s64 grow, s64 needed)
{
    if (grow)
    {
        s64 previous = needed - 1;
        if (addRoundingGap)
        {
            s64 remainder = previous % grow;
            s64 gap = grow - remainder;
            u64 result;
            _addcarry_u64(0, gap, previous, &result);
            return result;
        }
        return previous - previous % grow + grow;
    }
    if (!current)
        current = 4;
    while (current < needed)
        current *= 2;
    return current;
}

template<bool addRoundingGap>
static FORCEINLINE void Grow(EmitterVector& list, s64 needed)
{
    s64 grow = list.growSize;
    if (grow < 0)
        return;
    s64 capacity = CalcCapacity<addRoundingGap>(list.capacity, grow, needed);
    if (capacity < needed)
    {
        if (!capacity && needed < 0)
            --capacity;
        else
            while (capacity < needed)
                capacity = (capacity + needed) / 2;
    }
    Allocator* allocator = g_Allocator_14D40B538;
    list.capacity = capacity;
    _WriteBarrier();
    auto* existing = list.entries;
    if (existing)
    {
        auto* entries = existing;
        s64 size = capacity;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc();
            size = list.capacity;
            entries = list.entries;
            g_Allocator_14D40B538 = allocator;
        }
        list.entries = static_cast<EmitterDefinition**>(allocator->Realloc(entries, size * sizeof(EmitterDefinition*)));
    }
    else
    {
        size_t bytes = capacity * sizeof(EmitterDefinition*);
        allocator = reinterpret_cast<Allocator*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(size_t(allocator))));
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc();
        list.entries = static_cast<EmitterDefinition**>(allocator->Alloc(bytes));
    }
}

struct Registry
{
    byte reserved[0x60];
    EmitterVector emitters;
};
extern "C" Registry* g_Registry_14D4E6D68;

template<bool addRoundingGap = false, bool last = false>
static FORCEINLINE Registry* Append(Registry* registry, EmitterDefinition* system)
{
    EmitterVector& list = registry->emitters;
    int index = list.count;
    u64 difference;
    _subborrow_u64(0, u64(s64(index + 1)), u64(list.capacity), &difference);
    s64 extra = s64(difference);
    if (extra > 0)
        Grow<addRoundingGap>(list, s64(index + 1));
    ++list.count;
    if (last)
    {
        list.entries[index] = system;
        return nullptr;
    }

    size_t address;
    _addcarry_u64(0, size_t(system), 0, &address);
    auto* value = reinterpret_cast<EmitterDefinition*>(address);
    u64 slot;
    _addcarry_u64(0, s64(index), 0, &slot);
    auto* entries = list.entries;
    _ReadBarrier();
    Registry* next = g_Registry_14D4E6D68;
    entries[slot] = value;
    return next;
}

extern "C" EmitterDefinition g_ContinuousEmitter_1422C6818;
extern "C" EmitterDefinition g_InstantaneousEmitter_1422C2878;
extern "C" EmitterDefinition g_InstantaneousDistanceEmitter_1422C68B8;
extern "C" EmitterDefinition g_NoiseEmitter_1422C6798;
extern "C" EmitterDefinition g_MaintainCountEmitter_1422C2998;
extern "C" EmitterDefinition g_DistanceEmitter_1422C27F8;

// @decomp va=0x140aca4b0 symbol=RegisterParticleEmitterDefinitions_140ACA4B0 status=cleaned name=RegisterParticleEmitterDefinitions subsys=particles
extern "C" DECOMP_NOINLINE void RegisterParticleEmitterDefinitions_140ACA4B0()
{
    Registry* registry = g_Registry_14D4E6D68;
    registry = Append<true>(registry, &g_ContinuousEmitter_1422C6818);
    registry = Append<true>(registry, &g_InstantaneousEmitter_1422C2878);
    registry = Append<true>(registry, &g_InstantaneousDistanceEmitter_1422C68B8);
    registry = Append<true>(registry, &g_NoiseEmitter_1422C6798);
    registry = Append(registry, &g_MaintainCountEmitter_1422C2998);
    Append<false, true>(registry, &g_DistanceEmitter_1422C27F8);
}
}
} // namespace src_m7

// --- Merged from zq2p_register_input.cpp ---
namespace src_m8 {
namespace RegisterTables
{
struct GameSystem;
struct SystemVector
{
    GameSystem** entries;
    s64 capacity, growSize;
    int count;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void* Realloc(void*, size_t) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();

template<bool addRoundingGap>
static FORCEINLINE s64 CalcCapacity(s64 current, s64 grow, s64 needed)
{
    if (grow)
    {
        s64 previous = needed - 1;
        if (addRoundingGap)
        {
            s64 remainder = previous % grow;
            s64 gap = grow - remainder;
            u64 result;
            _addcarry_u64(0, gap, previous, &result);
            return result;
        }
        return previous - previous % grow + grow;
    }
    if (!current)
        current = 4;
    while (current < needed)
        current *= 2;
    return current;
}

template<bool addRoundingGap>
static FORCEINLINE void Grow(SystemVector& list, s64 needed)
{
    s64 grow = list.growSize;
    if (grow < 0)
        return;
    s64 capacity = CalcCapacity<addRoundingGap>(list.capacity, grow, needed);
    if (capacity < needed)
    {
        if (!capacity && needed < 0)
            --capacity;
        else
            while (capacity < needed)
                capacity = (capacity + needed) / 2;
    }
    Allocator* allocator = g_Allocator_14D40B538;
    list.capacity = capacity;
    _WriteBarrier();
    auto* existing = list.entries;
    if (existing)
    {
        auto* entries = existing;
        s64 size = capacity;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc();
            size = list.capacity;
            entries = list.entries;
            g_Allocator_14D40B538 = allocator;
        }
        list.entries = static_cast<GameSystem**>(allocator->Realloc(entries, size * sizeof(GameSystem*)));
    }
    else
    {
        size_t bytes = capacity * sizeof(GameSystem*);
        allocator = reinterpret_cast<Allocator*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(size_t(allocator))));
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc();
        list.entries = static_cast<GameSystem**>(allocator->Alloc(bytes));
    }
}

struct Registry
{
    SystemVector input;
    byte reserved[0xc0 - sizeof(SystemVector)];
    SystemVector output;
};
extern "C" Registry* g_Registry_14D4E6D68;

template<bool addRoundingGap = false, bool last = false>
static FORCEINLINE Registry* Append(Registry* registry, GameSystem* system)
{
    SystemVector& list = registry->input;
    int index = list.count;
    u64 difference;
    _subborrow_u64(0, u64(s64(index + 1)), u64(list.capacity), &difference);
    s64 extra = s64(difference);
    if (extra > 0)
        Grow<addRoundingGap>(list, s64(index + 1));
    ++list.count;
    if (last)
    {
        list.entries[index] = system;
        return nullptr;
    }

    size_t address;
    _addcarry_u64(0, size_t(system), 0, &address);
    auto* value = reinterpret_cast<GameSystem*>(address);
    u64 slot;
    _addcarry_u64(0, s64(index), 0, &slot);
    auto* entries = list.entries;
    _ReadBarrier();
    Registry* next = g_Registry_14D4E6D68;
    entries[slot] = value;
    return next;
}

extern "C" GameSystem g_System_1422D4BA8;
extern "C" GameSystem g_System_1422D4968;
extern "C" GameSystem g_System_1422D4E08;
extern "C" GameSystem g_System_1422D4A88;
extern "C" GameSystem g_System_1422D48E8;
extern "C" GameSystem g_System_1422D4B08;
extern "C" GameSystem g_System_1422D4568;
extern "C" GameSystem g_System_1422D4728;

// @decomp va=0x140afb4d0 symbol=RegisterTables_140AFB4D0 status=cleaned name=RegisterTables subsys=particles
extern "C" DECOMP_NOINLINE void RegisterTables_140AFB4D0()
{
    Registry* registry = g_Registry_14D4E6D68;
    registry = Append(registry, &g_System_1422D4BA8);
    registry = Append(registry, &g_System_1422D4968);
    registry = Append(registry, &g_System_1422D4E08);
    registry = Append(registry, &g_System_1422D4A88);
    registry = Append<true>(registry, &g_System_1422D48E8);
    registry = Append<true>(registry, &g_System_1422D4B08);
    registry = Append<true>(registry, &g_System_1422D4568);
    Append<true, true>(registry, &g_System_1422D4728);
}
}
} // namespace src_m8

// --- Merged from zq2p_register_output.cpp ---
namespace src_m9 {
namespace RegisterTables
{
struct GameSystem;
struct SystemVector
{
    GameSystem** entries;
    s64 capacity, growSize;
    int count;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void* Realloc(void*, size_t) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();

static FORCEINLINE s64 CalcCapacity(s64 current, s64 grow, s64 needed)
{
    if (grow)
    {
        s64 previous = needed - 1;
        return previous - previous % grow + grow;
    }
    if (!current)
        current = 4;
    while (current < needed)
        current *= 2;
    return current;
}

static FORCEINLINE void Grow(SystemVector& list, s64 needed)
{
    s64 grow = list.growSize;
    if (grow < 0)
        return;
    s64 capacity = CalcCapacity(list.capacity, grow, needed);
    if (capacity < needed)
    {
        if (!capacity && needed < 0)
            --capacity;
        else
            while (capacity < needed)
                capacity = (capacity + needed) / 2;
    }
    Allocator* allocator = g_Allocator_14D40B538;
    list.capacity = capacity;
    _WriteBarrier();
    auto* existing = list.entries;
    if (existing)
    {
        auto* entries = existing;
        s64 size = capacity;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc();
            size = list.capacity;
            entries = list.entries;
            g_Allocator_14D40B538 = allocator;
        }
        list.entries = static_cast<GameSystem**>(allocator->Realloc(entries, size * sizeof(GameSystem*)));
    }
    else
    {
        size_t bytes = capacity * sizeof(GameSystem*);
        allocator = reinterpret_cast<Allocator*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(size_t(allocator))));
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc();
        list.entries = static_cast<GameSystem**>(allocator->Alloc(bytes));
    }
}

struct Registry
{
    SystemVector input;
    byte reserved[0xc0 - sizeof(SystemVector)];
    SystemVector output;
};
extern "C" Registry* g_Registry_14D4E6D68;

template<bool last = false>
static FORCEINLINE Registry* Append(Registry* registry, GameSystem* system)
{
    SystemVector& list = registry->output;
    int index = list.count;
    u64 difference;
    _subborrow_u64(0, u64(s64(index + 1)), u64(list.capacity), &difference);
    s64 extra = s64(difference);
    if (extra > 0)
        Grow(list, s64(index + 1));
    ++list.count;
    if (last)
    {
        list.entries[index] = system;
        return nullptr;
    }

    size_t address;
    _addcarry_u64(0, size_t(system), 0, &address);
    auto* value = reinterpret_cast<GameSystem*>(address);
    u64 slot;
    _addcarry_u64(0, s64(index), 0, &slot);
    auto* entries = list.entries;
    _ReadBarrier();
    Registry* next = g_Registry_14D4E6D68;
    entries[slot] = value;
    return next;
}

extern "C" GameSystem g_System_1422C7C58;
extern "C" GameSystem g_System_1422C7BD8;
extern "C" GameSystem g_System_1422C7B58;
extern "C" GameSystem g_System_1422C6EE8;
extern "C" GameSystem g_System_1422C7A38;
extern "C" GameSystem g_System_1422C79B8;
extern "C" GameSystem g_System_1422C7938;

// @decomp va=0x140acca70 symbol=RegisterTables_140ACCA70 status=cleaned name=RegisterTables subsys=particles
extern "C" DECOMP_NOINLINE void RegisterTables_140ACCA70()
{
    Registry* registry = g_Registry_14D4E6D68;
    registry = Append(registry, &g_System_1422C7C58);
    registry = Append(registry, &g_System_1422C7BD8);
    registry = Append(registry, &g_System_1422C7B58);
    registry = Append(registry, &g_System_1422C6EE8);
    registry = Append(registry, &g_System_1422C7A38);
    registry = Append(registry, &g_System_1422C79B8);
    Append<true>(registry, &g_System_1422C7938);
}
}
} // namespace src_m9

// --- Merged from zq2p_release_resources.cpp ---
namespace src_m10 {
namespace
{
struct Allocator
{
    struct Methods
    {
        void* slots0[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();

static FORCEINLINE void Release(void* data)
{
    if (data)
    {
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateGlobalMemAlloc();
        g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, data);
    }
}

struct Resource
{
    virtual ~Resource() = default;
};
struct Entry
{
    byte reserved[0x58];
    void* extra;
    void* data;
    int count;
    int flags;
    void* reserved2;
    Resource* resource;
};
struct Pair
{
    void* left;
    void* right;
    byte pad[0x20];
};
struct Owner
{
    void* data;
    void* reserved;
    Entry* entries;
    void** buffers;
    Pair* pairs;
    byte pad[0x54 - 0x28];
    unsigned numBuffers;
    unsigned numPairs;
    byte pad5c[0x74 - 0x5c];
    int numEntries;
};
}

// @decomp va=0x140f44320 symbol=ReleaseResources_140F44320 status=cleaned name=ReleaseResources subsys=particles
extern "C" DECOMP_NOINLINE void ReleaseResources_140F44320(Owner* self)
{
    u64 address;
    _addcarry_u64(0, u64(self), 0, &address);
    self = reinterpret_cast<Owner*>(address);
    for (int i = 0; i < self->numEntries; ++i)
    {
        Entry& item = self->entries[i];
        if (item.flags & 1)
        {
            if (item.flags & 2)
                Release(item.extra);
            Release(item.data);
            item.data = nullptr;
            item.count = 0;
            delete item.resource;
        }
    }
    Release(self->data);
    Release(self->entries);
    for (unsigned i = 0; i < self->numBuffers; ++i)
        Release(self->buffers[i]);
    Release(self->buffers);
    for (unsigned i = 0; i < self->numPairs; ++i)
    {
        Pair& pair = self->pairs[i];
        Release(pair.left);
        Release(pair.right);
    }
    Release(self->pairs);
}
} // namespace src_m10

// --- Merged from zq2p_restore_physics.cpp ---
namespace src_m11 {
// Physics restore handler applies saved motion data to registered entities.

namespace PhysicsRestore
{
using Tree = UtlTree::CUtlRBTree<u16, 24>;
using Node = UtlTree::RBNode<u16, 24>;
struct Vector { float x, y, z; };
struct Physics
{
    struct Methods
    {
        void* reserved[0x128 / 8];
        void (*SetTransform)(Physics*, const void*, bool);
        void* reserved130[2];
        void (*SetVelocity)(Physics*, const Vector*, const Vector*);
    }* methods;
};
struct Entity
{
    struct Methods
    {
        void* reserved[0x568 / 8];
        void (*EnablePhysics)(Entity*, bool);
    }* methods;
    byte pad[0x3b8 - 8];
    Physics* physics;
};
struct Slot
{
    Entity* entity;
    unsigned serial;
    byte pad[36];
};
struct SavedMotion
{
    unsigned version;
    unsigned handle;
    byte pad[8];
    void* physics;
    byte transform[0x30];
    Vector velocity;
    Vector angularVelocity;
};
struct Reader
{
    struct Methods
    {
        void* reserved[2];
        void (*Read)(Reader*, SavedMotion*, const void*);
        void* reserved18[2];
        void (*ReadPhysics)(Reader*);
        void* reserved30[2];
        void (*End)(Reader*);
    }* methods;
};
struct Handler
{
    byte pad[0x40];
    Tree entities;
    byte pad68[0x8];
    bool active;
    byte pad71[0x108 - 0x71];
    int remaining;
};
extern "C" Slot g_EntitySlots_14241F1A8[];
extern "C" byte g_MotionFields_141726B20[];
extern "C" Node* TreeLinks_140C8E7D0(Tree*, u16);
extern "C" void* Clear_14119FFD0(void*, int, size_t);
}

using namespace PhysicsRestore;

// @decomp va=0x140bd4880 symbol=RestoreSavedPhysics_140BD4880 status=cleaned name=CPhysSaveRestoreBlockHandler::vfunc_7 subsys=particles
extern "C" DECOMP_NOINLINE void RestoreSavedPhysics_140BD4880(Handler* self, Reader* reader, u64 = 0, u64 address = 0)
{
    if (!self->active)
        return;
    struct Frame
    {
        Entity* key;
        u64 reserved;
        SavedMotion motion;
    } frame;
    SavedMotion& motion = frame.motion;
    Clear_14119FFD0(&motion, 0, sizeof(motion));
    u64 empty = static_cast<u32>(self->remaining);
    if (static_cast<int>(empty))
    {
        int remaining = static_cast<int>(empty);
        empty = 0;
        do
        {
            self->remaining = --remaining;
            reader->methods->Read(reader, &motion, g_MotionFields_141726B20);
            reader->methods->ReadPhysics(reader);
            unsigned handle = motion.handle;
            if (handle != ~0u)
            {
                u64 scaled = static_cast<u16>(handle) * 6ULL;
                address = reinterpret_cast<u64>(g_EntitySlots_14241F1A8) + scaled * 8;
                const auto& slot = *reinterpret_cast<const Slot*>(address);
                unsigned serial = slot.serial;
                if (serial == handle >> 16 && slot.entity)
                {
                    auto& tree = self->entities;
                    _addcarry_u64(0, 0, reinterpret_cast<u64>(slot.entity), &address);
                    Entity* entity = reinterpret_cast<Entity*>(address);
                    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(serial)) != handle >> 16)
                        entity = reinterpret_cast<Entity*>(empty);
                    frame.key = entity;
                    u16 index = tree.m_Root;
                    while (index != 0xffff)
                    {
                        if (tree.m_LessFunc(&frame.key, tree.m_pElements[index].m_pad))
                            index = TreeLinks_140C8E7D0(&tree, index)->m_Left;
                        else if (tree.m_LessFunc(tree.m_pElements[index].m_pad, &frame.key))
                            index = TreeLinks_140C8E7D0(&tree, index)->m_Right;
                        else
                            break;
                    }
                    if (index != 0xffff)
                    {
                        entity->methods->EnablePhysics(entity, true);
                        if (motion.physics != reinterpret_cast<void*>(empty) && entity->physics)
                        {
                            Physics* physics = entity->physics;
                            physics->methods->SetTransform(physics, motion.transform, true);
                            physics->methods->SetVelocity(physics, &motion.velocity, &motion.angularVelocity);
                        }
                    }
                }
            }
            reader->methods->End(reader);
            remaining = self->remaining;
        } while (remaining);
    }
    self->remaining = static_cast<int>(empty) - 1;
}
} // namespace src_m11

// --- Merged from zq2p_script_defaults.cpp ---
namespace src_m12 {
namespace SQDefaultValues
{
struct RefCounted
{
    virtual ~RefCounted() {}
    virtual void Release() = 0;
    u32 m_uiRef;
    void* m_pWeakRef;
};

struct SQTable : RefCounted {};
struct SQArray : RefCounted {};
struct SQString : RefCounted
{
    byte reserved[0x10];
    void* state;
};
struct SQSharedState
{
    byte reserved[0x4048];
    void* strings;
    byte gap[0x4430 - 0x4050];
    int m_context;
};

extern "C" SQTable* SQTable_AllocB1d3(SQSharedState*, int, int);

struct SQObject
{
    u32 _type;
    u32 _pad;
    RefCounted* _unVal;
};

struct SQObjectPtr : SQObject
{
    FORCEINLINE SQObjectPtr(SQTable* t) : SQObject{0xa000020, 0, t}
    {
        _unVal->m_uiRef++;
    }
    FORCEINLINE SQObjectPtr(SQArray* a) : SQObject{0x8000040, 0, a}
    {
        _unVal->m_uiRef++;
    }
    FORCEINLINE SQObjectPtr(SQString* s) : SQObject{0x8000010, 0, s}
    {
        _unVal->m_uiRef++;
    }
    FORCEINLINE ~SQObjectPtr()
    {
        if ((_type & 0x8000000u) && --_unVal->m_uiRef == 0)
            _unVal->Release();
    }
    FORCEINLINE SQObjectPtr& operator=(const SQObjectPtr& o)
    {
        if (o._type & 0x8000000u)
            o._unVal->m_uiRef++;
        if (_type & 0x8000000u)
        {
            RefCounted* old = _unVal;
            *static_cast<SQObject*>(this) = o;
            if (--old->m_uiRef == 0)
                old->Release();
        }
        else
            *static_cast<SQObject*>(this) = o;
        return *this;
    }
};

extern "C" SQArray* NewArray_140B1D460(SQSharedState*, int);
extern "C" SQString* InternScriptString_140B34C60(void*, const char*, int);
extern "C" void SQObjectPtr_AssignInt_140b1d230(SQObjectPtr*, int);

// @decomp va=0x140b2b8a0 symbol=ClearValue_140B2B8A0 status=cleaned name=ClearValue subsys=particles
extern "C" DECOMP_NOINLINE void ClearValue_140B2B8A0(SQObjectPtr* slot)
{
    const ScriptNumeric::ReferenceFlag previous(slot->_type);
    slot->_type = 0x1000001;
    slot->_pad = 0;
    if (previous)
    {
        RefCounted* ref = slot->_unVal;
        slot->_unVal = nullptr;
        if (--ref->m_uiRef == 0)
            ref->Release();
    }
    else
        slot->_unVal = nullptr;
}

static FORCEINLINE SQString* EmptyString(SQSharedState* state)
{
    auto* value = InternScriptString_140B34C60(state->strings, "", 0);
    value->state = state;
    return value;
}

// @decomp va=0x140b2d7e0 symbol=InitializeScriptValue_140B2D7E0 status=cleaned name=InitializeScriptValue subsys=particles
extern "C" DECOMP_NOINLINE void InitializeScriptValue_140B2D7E0(SQSharedState* state, SQObjectPtr* dst, const int* type)
{
    switch (*type)
    {
    case 0:
    {
        u32 oldType = dst->_type;
        dst->_type = 0x1000001;
        dst->_pad = 0;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(oldType & 0x8000000)))
        {
            RefCounted* old = dst->_unVal;
            dst->_unVal = nullptr;
            if (--old->m_uiRef == 0)
                old->Release();
        }
        else
            dst->_unVal = nullptr;
        break;
    }
    case 0x4000000:
        SQObjectPtr_AssignInt_140b1d230(dst, 0);
        break;
    case 0x8000010:
        *dst = EmptyString(state);
        break;
    case 0x8000040:
        *dst = NewArray_140B1D460(state, 0);
        break;
    case 0x8000400:
        *dst = EmptyString(state);
        dst->_type = 0x8000400;
        break;
    case 0x8200000:
        break;
    case 0xa000020:
        *dst = SQTable_AllocB1d3(state, 0, state->m_context);
        break;
    default:
        ClearValue_140B2B8A0(dst);
        if (!(*type & 0x8000000))
        {
            dst->_type = *type;
            dst->_pad = 0;
            dst->_unVal = nullptr;
        }
    }
}
}
} // namespace src_m12

// --- Merged from zq2p_script_player_indices.cpp ---
namespace src_m13 {
using namespace ScriptNumeric;

namespace
{
struct Entity
{
    struct
    {
        void* pad[93];
        bool (*IsPlayer)(Entity*);
    }* methods;
    byte pad[0x58 - 8];
    short index;
};
extern "C" Value g_NullValue_142348B20;
extern "C" byte g_EntityType_1423A29D0;
extern "C" int GetNext_141065D70(VM*);
extern "C" Entity* SQUserData_CastType(u64, const Value*, const byte*);
extern "C" void DevWarning_8ddb70(const char*, ...);

static FORCEINLINE void PushCounted(VM* vm, Value* stack, u32 index, const Value& value)
{
    u32 slotIndex;
    _addcarry_u32(0, index, 0, &slotIndex);
    auto& slot = stack[slotIndex];
    vm->top = index + 1;
    if (value.type & 0x08000000u)
        ++value.object->refs;
    ReplaceSlot(slot, value);
}

static FORCEINLINE void Pop(VM* vm)
{
    const u32 index = vm->top - 1;
    vm->top = index;
    auto& slot = vm->stack[index];
    const auto type = slot.type;
    slot.tag = 0x01000001;
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(type & 0x08000000u)))
    {
        auto* old = slot.object;
        slot.object = nullptr;
        if (--old->refs == 0)
            old->Release();
    }
    else
        slot.object = nullptr;
}
}

// @decomp va=0x140bb6350 symbol=ReadScriptPlayerIndices_140BB6350 status=cleaned name=ReadScriptPlayerIndices subsys=particles
extern "C" DECOMP_NOINLINE int ReadScriptPlayerIndices_140BB6350(VM* vm, void*, short* output)
{
    PushCounted(vm, vm->stack, vm->top, vm->args[1]);
    PushCounted(vm, vm->stack, vm->top, g_NullValue_142348B20);
    int count = 0;
    while (GetNext_141065D70(vm) >= 0)
    {
        const u64 index = static_cast<u32>(vm->top - 1) * 2ull;
        const Value value = reinterpret_cast<const Value*>(
            reinterpret_cast<const byte*>(vm->stack) + index * sizeof(u64))[0];
        auto* entity = SQUserData_CastType(index, &value, &g_EntityType_1423A29D0);
        if (!entity)
        {
            DevWarning_8ddb70("entity in list is not a valid entity");
            break;
        }
        if (!entity->methods->IsPlayer(entity))
        {
            const short index = entity->index;
            DevWarning_8ddb70("entNum %i is not a player", index != -1 ? index : 0);
            break;
        }
        _ReadBarrier();
        const short indexValue = entity->index;
        ++count;
        *output++ = indexValue;
        for (s64 i = 2; i; --i)
            Pop(vm);
    }
    for (s64 i = 2; i; --i)
        Pop(vm);
    return count;
}
} // namespace src_m13

// --- Merged from zq2p_set_soundscape.cpp ---
namespace src_m14 {
namespace
{
struct Buffer
{
    char* text;
    int capacity;
    s64 length;
};

struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
extern "C" char* ReadToken_140BBFA30(const char*, char*);
extern "C" char* CopyString_1411BD6D0(char*, const char*, size_t);
extern "C" char* AppendString_1411C1A80(char*, const char*, size_t);

FORCEINLINE Allocator* GetAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc();
    return g_Allocator_14D40B538;
}

FORCEINLINE char* Read(char* data, char* token)
{
    token[0] = 0;
    return data ? ReadToken_140BBFA30(data, token) : nullptr;
}

FORCEINLINE void Copy(char* dest, const char* source, s64 length)
{
    CopyString_1411BD6D0(dest, source, length);
    if (length > 0)
        dest[length - 1] = 0;
}

FORCEINLINE void Append(char* dest, const char* source, const Buffer* buffer)
{
    size_t used;
    _addcarry_u64(0, u64(-1), 0, &used);
    size_t address;
    _addcarry_u64(0, size_t(dest), 0, &address);
    const size_t capacity = buffer->capacity - (dest - buffer->text) - 1;
    do
    {
        ++used;
    } while (*reinterpret_cast<const char*>(address + used));

    size_t count = strlen(source);
    if (count + used >= capacity)
        count = capacity - used - 1;
    if (count)
        AppendString_1411C1A80(dest, source, count)[capacity - 1] = 0;
}
}

// @decomp va=0x140bbfb80 symbol=SetSoundscapeValue_140BBFB80 status=cleaned name=SetSoundscapeValue subsys=particles
extern "C" DECOMP_NOINLINE bool SetSoundscapeValue_140BBFB80(Buffer* buffer, const char* key, const char* value, int index)
{
    int matches = 0;
    char* data = buffer->text;
    char token[2048];
    while (data)
    {
        data = reinterpret_cast<char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(Read(data, token)))));
        if (token[0] == '}')
            return false;
        if (!strcmp(token, key) && ++matches > index)
        {
            const s64 length = strlen(buffer->text);
            char* tail = static_cast<char*>(GetAllocator()->Alloc(length));
            char* next = Read(data, token);
            Copy(tail, next, length);
            char text[1024];
            if (*value != '"')
                Format_14047CBE0(text, sizeof(text), "\"%s\"", value);
            else
                Copy(text, value, sizeof(text));
            int newLength = int(strlen(text));
            int delta = newLength - int(strlen(token)) - 2;
            Copy(data + 1, text, s64(newLength) + 1);
            Append(data, tail, buffer);
            buffer->length += delta;
            GetAllocator()->Free(tail);
            return true;
        }
        data = Read(data, token);
    }
    return false;
}
} // namespace src_m14

// --- Merged from zq2p_shared_tables.cpp ---
namespace src_m15 {
namespace SQSharedTables
{
struct RefCounted
{
    virtual ~RefCounted() {}
    virtual void Release() = 0;
    u32 m_uiRef;
    void* m_pWeakRef;
};

struct SQTable : RefCounted {};
struct SQSharedState
{
    byte reserved[0x4430];
    int m_context;
};

extern "C" SQTable* SQTable_AllocB1d3(SQSharedState*, int, int);

struct SQObject
{
    u32 _type;
    u32 _pad;
    RefCounted* _unVal;
};

struct SQObjectPtr : SQObject
{
    FORCEINLINE SQObjectPtr(SQTable* t) : SQObject{0xa000020, 0, t}
    {
        _unVal->m_uiRef++;
    }
    FORCEINLINE ~SQObjectPtr()
    {
        if ((_type & 0x8000000u) && --_unVal->m_uiRef == 0)
            _unVal->Release();
    }
    FORCEINLINE SQObjectPtr& operator=(const SQObjectPtr& o)
    {
        if (o._type & 0x8000000u)
            o._unVal->m_uiRef++;
        if (_type & 0x8000000u)
        {
            RefCounted* old = _unVal;
            *static_cast<SQObject*>(this) = o;
            if (--old->m_uiRef == 0)
                old->Release();
        }
        else
            *static_cast<SQObject*>(this) = o;
        return *this;
    }
};

// @decomp va=0x140b2fbf0 symbol=SQSharedState_InitExtra_140B2FBF0 status=cleaned name=SQSharedState_InitExtra subsys=particles
extern "C" DECOMP_NOINLINE void SQSharedState_InitExtra_140B2FBF0(SQSharedState* self, SQObjectPtr* extra)
{
    extra[0] = SQTable_AllocB1d3(self, 0, self->m_context);
    extra[1] = SQTable_AllocB1d3(self, 0, self->m_context);
    extra[2] = SQTable_AllocB1d3(self, 0, self->m_context);
    extra[3] = SQTable_AllocB1d3(self, 0, self->m_context);
    extra[4] = SQTable_AllocB1d3(self, 0, self->m_context);
    extra[5] = SQTable_AllocB1d3(self, 0, self->m_context);
    extra[6] = SQTable_AllocB1d3(self, 0, self->m_context);
}
}
} // namespace src_m15

// --- Merged from zq2p_soundscape_link.cpp ---
namespace src_m16 {
namespace
{
extern "C" bool g_InitSpecial_14172077A;
extern "C" byte g_Special_1694FE670[256];

extern "C" __declspec(noalias) void* Clear_14119FFD0(void*, int, size_t);
extern "C" int Compare_1411C3A50(const char*, const char*);
extern "C" const char* ReadToken_140BBFA30(const char*, char*);

static FORCEINLINE const char* Scan(const char* data, char (&token)[2048], byte* special)
{
    s64 length = 0;
    unsigned length32 = 0;
    token[0] = 0;
    if (g_InitSpecial_14172077A)
    {
        g_InitSpecial_14172077A = false;
        Clear_14119FFD0(special, 0, 256);
        auto* delimiters = "{}()'";
        signed char ch = '{';
        do
        {
            special[ch] = 1;
            ch = *++delimiters;
        } while (ch);
    }
    byte ch;
    do
    {
        while ((ch = static_cast<byte>(*data)) <= ' ')
        {
            if (!ch)
                return nullptr;
            ++data;
        }
        if (ch != '/' || data[1] != '/')
            break;
        while (*data && *data != '\n')
            ++data;
    } while (true);
    if (ch == '"')
    {
        ++data;
        do
        {
            ch = *data++;
            if (ch == '"' || !ch)
            {
                token[length] = 0;
                return data;
            }
            token[length++] = ch;
            ++length32;
        } while (length < 2048);
        length32 = _mm_cvtsi128_si32(_mm_cvtsi32_si128(length32)) - 1;
        length = _mm_cvtsi128_si64(_mm_cvtsi64_si128(length));
        token[--length] = 0;

    }
    if (special[ch])
    {
        token[length] = ch;
        token[length + 1] = 0;
        return data + 1;
    }
    do
    {
        ++data;
        s64 previous = length;
        unsigned previous32 = length32;
        token[length++] = ch;
        ++length32;
        ch = static_cast<byte>(*data);
        if (special[ch])
            break;
        if (length >= 2048)
        {
            length32 = previous32;
            token[previous] = 0;
            length = previous;
        }
    } while (ch > ' ');
    token[length] = 0;
    return data;
}
}

// @decomp va=0x140bbf590 symbol=ContainsSoundscapeLink_140BBF590 status=cleaned name=ContainsSoundscapeLink subsys=particles
extern "C" DECOMP_NOINLINE bool ContainsSoundscapeLink_140BBF590(const char* data)
{
    while (data)
    {
        char token[2048];
        data = Scan(data, token, g_Special_1694FE670);
        if (token[0] == '}')
            return false;
        if (!Compare_1411C3A50(token, "link_to_guid_0"))
            return true;
        token[0] = 0;
        if (data)
            data = ReadToken_140BBFA30(data, token);
    }
    return false;
}

// @decomp va=0x140bbf750 symbol=CountSoundscapeKeys_140BBF750 status=cleaned name=CountSoundscapeKeys subsys=particles
extern "C" DECOMP_NOINLINE int CountSoundscapeKeys_140BBF750(const char* data)
{
    int count = 0;
    while (data)
    {
        char token[2048];
        data = Scan(data, token, g_Special_1694FE670);
        if (token[0] == '}')
            break;
        ++count;
        if (!data)
            break;
        data = ReadToken_140BBFA30(data, token);
    }
    return count;
}
} // namespace src_m16

// --- Merged from zq2p_sprite.cpp ---
namespace src_m17 {
namespace
{
struct View;
struct ParticleDefinition
{
    byte reserved[0x8c];
    u32 renderFlags;
    byte reserved90[0x116];
    bool disableFastPath;
};
struct ParticleCollection
{
    byte reserved[0x40];
    u32 flags;
    byte reserved44[0x18];
    int count;
    byte reserved60[0x20];
    float minLength, maxLength;
    byte reserved88[0x10];
    ParticleDefinition* definition;
    byte reservedA0[0x20];
    bool fastPath;
    int orientation;
    float coefficient, depthBias, minSize, maxSize;
    byte reservedD8[4];
    int blendMode;
    bool useDepth;
};
struct RenderSprites
{
    byte reserved[0x70];
    byte spriteConfig[0x50];
    int orientation;
    bool allowFastPath;
    float depthBias;
    byte reservedCC[4];
    float coefficient, minSize, maxSize;
    byte reservedDC[0xc];
    byte cullConfig[0xd];
    bool useDepth;
    int blendMode;
};
struct VertexData
{
    void* vertices;
    int handle;
};
struct RenderEntry
{
    void* collection;
    VertexData* data;
    u16 renderer, flags;
};
struct SpriteContext
{
    byte reserved[0x24];
    float maxLength, minLength;
    byte reserved2C[4];
    bool buildGeometry;
    byte reserved31[3];
    byte geometryState[0x14];
    u32 stride, vertsPerParticle;
};

struct ParticleQuery
{
    struct Methods
    {
        void* reserved[8];
        bool (*UseAlternatePath)(ParticleQuery*);
    }* methods;
};
struct ParticleSystem
{
    byte reserved[0x1a0];
    ParticleQuery* query;
};
struct ConVarValue
{
    byte reserved[0x6c];
    int enabled;
};
extern "C" ParticleSystem* g_ParticleSystem_14D4E6D68;
extern "C" ConVarValue* g_AllowFastPath_142348088;
extern "C" ConVarValue* g_EnableFastPath_142347FE8;
extern "C" bool CullSpriteTrail_140AF33D0(const void*, const ParticleCollection*, const View*);
extern "C" VertexData* (*g_Allocate_14C1DF350)(u32, byte);
extern "C" void BuildSpriteTrailGeometry_140AF2EA0(ParticleCollection*, SpriteContext*, const void*, void*, const View*);
}

// @decomp va=0x140af3e70 symbol=PrepareParticleSprites_140AF3E70 status=cleaned name=C_OP_RenderSprites::vfunc_49 subsys=particles
extern "C" DECOMP_NOINLINE bool PrepareParticleSprites_140AF3E70(const RenderSprites* op, RenderEntry* entry,
    const View* view, ParticleCollection* collection, u32 flags, SpriteContext* context)
{
    if (CullSpriteTrail_140AF33D0(op->cullConfig, collection, view))
        return false;
    if (!(flags & collection->definition->renderFlags))
        return false;
    if (collection->count == 0)
        return false;

    auto* query = g_ParticleSystem_14D4E6D68->query;
    const bool alternate = query->methods->UseAlternatePath(query);
    const bool allowsFastPath = g_AllowFastPath_142348088->enabled ? true : !collection->definition->disableFastPath;
    const bool canUseFastPath = !(collection->flags & 0x3000000) && allowsFastPath;
    collection->fastPath = (g_EnableFastPath_142347FE8->enabled || op->allowFastPath) && canUseFastPath && !alternate;
    collection->orientation = op->orientation;
    collection->depthBias = op->depthBias;
    collection->coefficient = op->coefficient;
    collection->minSize = op->minSize;
    collection->maxSize = op->maxSize;
    collection->blendMode = op->blendMode;
    collection->useDepth = op->useDepth;

    entry->flags |= 2;
    entry->data = g_Allocate_14C1DF350(context->vertsPerParticle * context->stride * collection->count + 16, 0xf0);
    entry->data->vertices = entry->data + 1;
    entry->data->handle = -1;
    if (context->buildGeometry)
        BuildSpriteTrailGeometry_140AF2EA0(collection, context, op->spriteConfig, context->geometryState, view);

    collection->minLength = context->minLength;
    collection->maxLength = context->maxLength;
    return true;
}
} // namespace src_m17

// --- Merged from zq2p_surface_manifest.cpp ---
namespace src_m18 {
namespace
{
struct Symbol
{
    int name;
    int reserved;
};

struct KeyValues
{
    u32 key;
    void* string;
    void* wideString;
    void* extra;
    u64 data;
    unsigned short type;
    unsigned short nameHigh;
    unsigned reserved;
    KeyValues* next;
    KeyValues* child;
    KeyValues* chain;
    u64 unused;
};
struct KeyValuesSystem
{
    struct Methods
    {
        void* pad;
        KeyValues* (*alloc)(KeyValuesSystem*, size_t);
        void (*free)(KeyValuesSystem*, KeyValues*);
        void* unused;
        const char* (*getName)(KeyValuesSystem*, int);
        void* reserved[5];
        int (*symbol)(KeyValuesSystem*, int*, const char*, bool);
    }* methods;
};
}
extern "C" KeyValuesSystem g_keyValues_141F105C0;
extern "C" char* g_fileSystem_14D4ECC48;
extern "C" void* g_surfaceProps_14171F278;
extern "C" void LoadSurfaceFile_140BD6320(const char*, void*, char*);
extern "C" void Warn_140464C60(const char*, ...);
extern "C" bool Load_140473670(KeyValues*, void*, const char*, const char*, void*);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" void DestroyKeyValues_140473210(KeyValues*);
extern "C" int Compare_140466D30(const char*, const char*);

// @decomp va=0x140bd6430 symbol=LoadSurfaceManifest_140BD6430 status=cleaned name=LoadSurfaceManifest subsys=particles
extern "C" DECOMP_NOINLINE void LoadSurfaceManifest_140BD6430(void* = nullptr, Symbol storage = {})
{
    char* fileSystem = g_fileSystem_14D4ECC48;
    void* surfaces = g_surfaceProps_14171F278;
    const char* path = "scripts/surfaceproperties_manifest.txt";
    auto& system = g_keyValues_141F105C0;
    KeyValues* root = system.methods->alloc(&system, sizeof(KeyValues));
    if (root)
    {
        root->key &= 0xff000000;
        reinterpret_cast<byte*>(&root->key)[3] = 0;
        root->type = 0;
        root->nameHigh = 0;
        root->child = nullptr;
        root->next = nullptr;
        root->chain = nullptr;
        root->string = nullptr;
        root->wideString = nullptr;
        root->extra = nullptr;
        int& name = storage.name;
        name = -1;
        int symbol = system.methods->symbol(&system, &name, path, true);
        root->key &= 0xff000000u;
        root->key |= name & 0xffffff;
        reinterpret_cast<byte*>(&root->key)[3] = symbol;
        root->nameHigh = symbol >> 8;
    }
    else
        root = nullptr;
    void* fs = fileSystem ? fileSystem + 8 : nullptr;
    if (Load_140473670(root, fs, path, "GAME", nullptr))
    {
        if (!root)
            return;
        for (KeyValues* kv = root->child; kv; kv = kv->next)
        {
            int key = (kv->nameHigh << 8) | reinterpret_cast<byte*>(&kv->key)[3];
            if (Compare_140466D30(system.methods->getName(&system, key), "file"))
                continue;
            const char* text = GetString_140474AE0(kv, nullptr, "");
            text = reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(text))));
            LoadSurfaceFile_140BD6320(text, surfaces, fileSystem);
        }
    }
    else
        Warn_140464C60("Unable to load manifest file '%s'\n", path);
    if (root)
    {
        DestroyKeyValues_140473210(root);
        system.methods->free(&system, root);
    }
}
} // namespace src_m18

// --- Merged from zqnt_clearphys.cpp ---
namespace src_m19 {
namespace
{
using Tree = UtlTree::CUtlRBTree<u16, 24>;
using Node = UtlTree::RBNode<u16, 24>;
struct Records
{
    void* entries;
    s64 capacity, grow;
    int count;
};
struct Key
{
    void* entity;
    Records* records;
};
struct Handler
{
    byte pad[0x40];
    Tree records;
};
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" void** g_Handlers_14279F208;
extern "C" int g_HandlerCount_14279F220;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void Delete_14117FCF0(void*, size_t);
extern "C" void* Move_14119E100(void*, const void*, size_t);
extern "C" Node* TreeLinks_140C8E7D0(Tree*, u16);
extern "C" void PurgeTree_140C7C550(Tree*);
constexpr u16 Invalid = 0xffff;

static FORCEINLINE u16 Leftmost(Tree* tree, u16 index)
{
    while (TreeLinks_140C8E7D0(tree, index)->m_Left != Invalid)
        index = TreeLinks_140C8E7D0(tree, index)->m_Left;
    return index;
}

static FORCEINLINE u16 Next(Tree* tree, u16 index)
{
    if (TreeLinks_140C8E7D0(tree, index)->m_Right != Invalid)
        return Leftmost(tree, TreeLinks_140C8E7D0(tree, index)->m_Right);
    u16 parent = TreeLinks_140C8E7D0(tree, index)->m_Parent;
    while (TreeLinks_140C8E7D0(tree, TreeLinks_140C8E7D0(tree, index)->m_Parent)->m_Right == index)
    {
        index = parent;
        if (parent == Invalid)
            break;
        parent = TreeLinks_140C8E7D0(tree, index)->m_Parent;
    }
    return parent;
}

static FORCEINLINE void Purge(Records* records)
{
    auto* entries = records->entries;
    if (entries)
    {
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
        {
            allocator = CreateAllocator_140462930();
            entries = records->entries;
            g_Allocator_14D40B538 = allocator;
        }
        allocator->methods->Free(allocator, entries);
        records->entries = nullptr;
    }
    records->capacity = 0;
}
}

// @decomp va=0x140bd4aa0 symbol=ClearPhysicsRestore_140BD4AA0 status=cleaned name=ClearPhysicsRestore::vfunc_8 subsys=particles
extern "C" DECOMP_NOINLINE void ClearPhysicsRestore_140BD4AA0(Handler* self)
{
    Tree* tree = &self->records;
    for (u16 index = Leftmost(tree, tree->m_Root); index != Invalid; index = Next(tree, index))
    {
        Records* records = reinterpret_cast<Key*>(tree->m_pElements[index].m_pad)->records;
        if (records)
        {
            records->count = 0;
            if (records->grow >= 0)
            {
                Purge(records);
                _ReadBarrier();
                if (records->grow >= 0)
                    Purge(records);
            }
            Delete_14117FCF0(records, sizeof(Records));
        }
    }
    PurgeTree_140C7C550(tree);
    void* own = self ? reinterpret_cast<byte*>(self) + 0x10 : nullptr;
    int count = g_HandlerCount_14279F220;
    if (count <= 0)
        return;
    int index = 0;
    void** handlers = g_Handlers_14279F208;
    u64 offset = 0;
    do
    {
        if (*reinterpret_cast<void**>(offset + reinterpret_cast<byte*>(handlers)) == own)
            goto found;
        ++index;
        offset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(offset + 8));
    } while (index < count);
    return;
found:
    if (index == -1)
        return;
    const s64 remaining = count - index - 1;
    if (remaining > 0)
    {
        s64 next = s64(index + 1);
        Move_14119E100(handlers + index, handlers + next, sizeof(void*) * remaining);
    }
    --g_HandlerCount_14279F220;
}
} // namespace src_m19

// --- Merged from zqnt_physparams.cpp ---
namespace src_m20 {
namespace
{
struct Entity
{
    byte pad[0x68];
    const char* name;
};
struct Model;
struct Rules;
struct Parser;
struct Parameters
{
    byte pad[0x60c];
    int index;
    byte pad610[8];
    byte properties[0x20];
    const char* name;
    Entity* entity;
    byte pad648[8];
    bool enabled;
    byte pad651[7];
};
struct Reader
{
    struct Methods
    {
        void* reserved[15];
        Parser* (*Open)(Reader*, Model*);
        void* reserved80;
        void (*Close)(Reader*, Parser*);
    }* methods;
};
struct Parser
{
    struct Methods
    {
        void* reserved;
        const char* (*ReadName)(Parser*);
        bool (*End)(Parser*);
        void (*Read)(Parser*, Parameters*, Rules*);
        void* pad20[4];
        void (*Skip)(Parser*);
    }* methods;
};

extern "C" Reader* g_PhysicsReader_14171F270;
extern "C" Rules g_PhysicsRules_14238CDC8;
extern "C" const __m128 g_DefaultPhysics_14131B0C0[4];
extern "C" const char g_EmptyName_141324120[];
extern "C" void* SetMemory_14119FFD0(void*, int, size_t);
extern "C" void CopyPhysicsParameters_140852DA0(Parameters*, const Parameters*);

static FORCEINLINE void Init(Parameters* params)
{
    SetMemory_14119FFD0(params, 0, sizeof(Parameters));
    auto* data = reinterpret_cast<float*>(reinterpret_cast<byte*>(params) + 0x618);
    _mm_storeu_ps(data, g_DefaultPhysics_14131B0C0[0]);
    _mm_storeu_ps(data + 4, g_DefaultPhysics_14131B0C0[1]);
    _mm_storeu_ps(data + 8, g_DefaultPhysics_14131B0C0[2]);
    _mm_storeu_ps(data + 12, g_DefaultPhysics_14131B0C0[3]);
}

static FORCEINLINE int CompareName(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}
}

// @decomp va=0x140bd5e70 symbol=LoadParameters_140BD5E70 status=cleaned name=LoadParameters subsys=particles
extern "C" DECOMP_NOINLINE bool LoadParameters_140BD5E70(Parameters* params, Entity* entity, Model* model, int index)
{
    bool loaded = false;
    SetMemory_14119FFD0(params, 0, sizeof(Parameters));
    auto* data = reinterpret_cast<byte*>(params) + 0x618;
    __m128 row0 = g_DefaultPhysics_14131B0C0[0];
    __m128 row1 = g_DefaultPhysics_14131B0C0[1];
    Reader* reader = g_PhysicsReader_14171F270;
    memcpy(data + 0, &row0, 16);
    __m128 row2 = g_DefaultPhysics_14131B0C0[2];
    _mm_storeu_ps(reinterpret_cast<float*>(data + 16), row1);
    __m128 row3 = g_DefaultPhysics_14131B0C0[3];
    _mm_storeu_ps(reinterpret_cast<float*>(data + 32), row2);
    memcpy(data + 48, &row3, 16);
    Parser* parser = reader->methods->Open(reader, model);
    while (!parser->methods->End(parser))
    {
        const char* name = parser->methods->ReadName(parser);
        const int compared = CompareName(name, "solid");
        auto* methods = parser->methods;
        if (!compared)
        {
            Parameters local;
            Init(&local);
            methods->Read(parser, &local, &g_PhysicsRules_14238CDC8);
            if (index < 0 || local.index == index)
            {
                loaded = true;
                CopyPhysicsParameters_140852DA0(params, &local);
                break;
            }
        }
        else
            methods->Skip(parser);
    }
    g_PhysicsReader_14171F270->methods->Close(g_PhysicsReader_14171F270, parser);
    params->enabled = true;
    params->entity = entity;
    params->name = entity->name ? entity->name : g_EmptyName_141324120;
    return loaded;
}
} // namespace src_m20

// --- Merged from zqnt_posfx.cpp ---
namespace src_m21 {
namespace
{
struct Vector
{
    float x, y, z;
};
struct Entity
{
    byte pad[0x230];
    unsigned flags;
    byte pad2[0x310 - 0x234];
    unsigned parent;
    byte pad3[0x400 - 0x314];
    float transform[3][4];
    byte pad4[0xb2c - 0x430];
    int mode;
    byte pad5[0xba8 - 0xb30];
    Vector position;
};
struct EntitySlot
{
    Entity* entity;
    unsigned serial;
    byte pad[36];
};
struct EntitySystem
{
    byte pad[0x78];
    struct
    {
        byte pad[0x3c040];
        Entity* entities[65536];
    }* table;
};
extern "C" EntitySystem* g_EntitySystem_14D4EC368;
extern "C" EntitySlot g_EntitySlots_14241F1A8[];
extern "C" Vector g_TransformedPosition_16A306440;
extern "C" int GetEntityIndex_140B6CCD0(Entity*);
extern "C" Vector* GetOrigin_140B38600(Entity*);
extern "C" void UpdateTransform_140D00790(Entity*);
}

// @decomp va=0x140b6ea80 symbol=GetEntityPosition_140B6EA80 status=cleaned name=GetEntityPosition subsys=particles
extern "C" DECOMP_NOINLINE Vector* GetEntityPosition_140B6EA80(Entity* self)
{
    if (self->mode != 0 && self->mode != 3 && GetEntityIndex_140B6CCD0(self))
    {
        const short index = static_cast<short>(GetEntityIndex_140B6CCD0(self));
        if (index != -1)
        {
            Entity* entity = g_EntitySystem_14D4EC368->table->entities[index];
            if (entity)
                return GetOrigin_140B38600(entity);
        }
    }
    const unsigned parent = self->parent;
    if (parent == ~0u)
        return &self->position;
    const auto& slot = g_EntitySlots_14241F1A8[static_cast<unsigned short>(parent)];
    if (slot.serial != parent >> 16 || !slot.entity)
        return &self->position;
    if (static_cast<byte>(self->flags >> 11) & 1)
        UpdateTransform_140D00790(self);
    const float m00 = self->transform[0][0];
    const auto& v = self->position;
    const auto& m = self->transform;
    const float part0 = v.y * m[0][1];
    g_TransformedPosition_16A306440.x = part0 + v.x * m00 + v.z * m[0][2] + m[0][3];
    const float y = v.y * m[1][1];
    g_TransformedPosition_16A306440.y = y + v.x * m[1][0] + v.z * m[1][2] + m[1][3];
    const float z = v.y * m[2][1];
    g_TransformedPosition_16A306440.z = z + v.x * m[2][0] + v.z * m[2][2] + m[2][3];
    return &g_TransformedPosition_16A306440;
}
} // namespace src_m21

// --- Merged from zqpt_angles.cpp ---
namespace src_m22 {
// Debug overlay: draws coordinate axes oriented by Euler angles.

namespace
{
struct Vector { float x, y, z; };

struct DebugOverlay
{
    struct Methods
    {
        void* slots[5];
        void (*Line)(DebugOverlay*, const Vector&, const Vector&, int, int, int, bool, float);
    }* methods;
};
extern "C" DebugOverlay* g_Overlay_14D4ECC50;

static FORCEINLINE void Line(const Vector& start, const Vector& end, int r, int g, int b, bool noDepthTest, float duration)
{
    if (g_Overlay_14D4ECC50)
        g_Overlay_14D4ECC50->methods->Line(g_Overlay_14D4ECC50, start, end, r, g, b, noDepthTest, duration);
}
}

extern "C" void AngleVectors_14042C3A0(const Vector&, Vector*, Vector*, Vector*);

// @decomp va=0x140b77bc0 symbol=DrawAxis_140B77BC0 status=cleaned name=NDebugOverlay_Client::Axis subsys=particles
extern "C" DECOMP_NOINLINE void DrawAxis_140B77BC0(const Vector& origin, const Vector& angles, float size,
    bool noDepthTest, float duration)
{
    Vector forward, right, up;
    AngleVectors_14042C3A0(angles, &forward, &right, &up);
    forward = {origin.x + forward.x * size, origin.y + forward.y * size, origin.z + forward.z * size};
    right = {origin.x - right.x * size, origin.y - right.y * size, origin.z - right.z * size};
    up = {origin.x + up.x * size, origin.y + up.y * size, origin.z + up.z * size};

    Line(origin, forward, 255, 0, 0, noDepthTest, duration);
    Line(origin, right, 0, 255, 0, noDepthTest, duration);
    Line(origin, up, 0, 0, 255, noDepthTest, duration);
}
} // namespace src_m22

// --- Merged from zqpt_arraycall.cpp ---
namespace src_m23 {
// Squirrel thread_acall binding invoking a thread root function with an array of arguments.

namespace
{
struct SharedState;
struct RefCounted
{
    virtual void Destroy() = 0;
    virtual void Release() = 0;
    u32 refs;
    byte reserved[0x1c];
    SharedState* owner;
};

struct Object
{
    u32 type;
    u32 flags;
    union
    {
        RefCounted* ref;
        int integer;
        u64 raw;
    };
};

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr(const ObjectPtr& other)
    {
        static_cast<Object&>(*this) = other;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(type)) & 0x08000000u)
            ++ref->refs;
    }

    FORCEINLINE ObjectPtr& operator=(const ObjectPtr& obj)
    {
        if (obj.type & 0x08000000u)
            ++obj.ref->refs;
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            static_cast<Object&>(*this) = obj;
            if (--old->refs == 0)
                old->Release();
        }
        else
            static_cast<Object&>(*this) = obj;
        return *this;
    }

    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};

struct Array
{
    byte pad[0x48];
    ObjectPtr* data;
    int size;
};
struct VM
{
    byte pad[0x54];
    u32 bottom;
    ObjectPtr* base;
    SharedState* shared;
    byte pad68[0x10];
    u32 top;
    byte pad7C[12];
    ObjectPtr* stack;

    byte pad90[0x50];
    ObjectPtr root;
    byte padF0[0x4c];
    int error;

    FORCEINLINE void Push(const ObjectPtr& obj)
    {
        u32 i = top++;
        stack[i] = obj;
    }

    FORCEINLINE void Pop()
    {
        u32 i = top - 1;
        top = i;
        ObjectPtr& slot = stack[i];
        u32 tag = slot.type;
        slot.type = 0x1000001;
        slot.flags = 0;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(tag & 0x08000000)))
        {
            RefCounted* old = slot.ref;
            slot.ref = nullptr;
            if (--old->refs == 0)
                old->Release();
        }
        else
            slot.ref = nullptr;
    }
};
extern "C" int Throw_1410651E0(VM*, const char*);
extern "C" int Call_141065280(VM*, int, int, int);
extern "C" ObjectPtr g_Null_142348B20;
}

// @decomp va=0x140b234d0 symbol=ThreadArrayCall_140B234D0 status=cleaned name=thread_acall subsys=particles
extern "C" DECOMP_NOINLINE int ThreadArrayCall_140B234D0(VM* vm)
{
    ObjectPtr obj(vm->base[0]);
    if (obj.type == 0x08001000)
    {
        VM* thread = reinterpret_cast<VM*>(obj.ref);
        thread->Push(thread->root);
        Array* args = reinterpret_cast<Array*>(vm->base[1].ref);
        int count = args->size;
        if (count > 0)
            for (size_t i = 0; i < u32(count); ++i)
                thread->Push(args->data[i]);

        if (Call_141065280(thread, count + 1, 1, 1) >= 0)
        {
            vm->Push(thread->stack[thread->top - 1]);
            thread->Pop();
        }
        else
        {
            thread->error = 1;
            _ReadBarrier();
            thread->Pop();
            vm->Push(g_Null_142348B20);
        }
        return 1;
    }
    return Throw_1410651E0(vm, "wrong parameter");
}
} // namespace src_m23
