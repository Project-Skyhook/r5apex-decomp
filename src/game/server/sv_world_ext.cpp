// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>
#include <emmintrin.h>
#include "mathlib/vector.h"
#include <float.h>
#include "vscript/script_instance.h"
#include "vscript/script_numeric.h"

// --- Merged from sw1_break_parser_large.cpp ---
namespace src_u0 {
// Server break parser parse key value.

namespace
{
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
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

struct BreakModel
{
    float offset[3];
    char modelName[512];
    char placementName[512];
    float fadeTime;
    float fadeDist;
    float health;
    float burstScale;
    int collisionGroup;
    bool isRagdoll;
    bool placementIsBone;
    bool isMotionDisabled;
    int mpBreakMode;
};

struct BreakParser
{
    void* methods;
    float defaultBurstScale;
    int defaultCollisionGroup;
    bool wroteCollisionGroup;
};

extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);
extern "C" void ParseFloats_140C428D0(float*, int, const char*);
extern "C" double ParseDouble_1411B2F0C(const char*);
extern "C" int ParseInt_1411ADD80(const char*);

static FORCEINLINE void CopyName(char (&dest)[512], const char* value)
{
    CopyText_1411BD6D0(dest, value, sizeof(dest));
    dest[sizeof(dest) - 1] = 0;
}
}

// @decomp va=0x140c0df20 symbol=BreakParser_ParseKeyValue_140C0DF20 status=cleaned name=BreakParser_ParseKeyValue subsys=server_and_world
extern "C" DECOMP_NOINLINE void BreakParser_ParseKeyValue_140C0DF20(
    BreakParser* parser, BreakModel* model, const char* key, const char* value)
{
    if (!Compare_140466D30(key, "model"))
        CopyName(model->modelName, value);
    else if (!Compare_140466D30(key, "ragdoll"))
    {
        CopyName(model->modelName, value);
        model->isRagdoll = true;
    }
    else if (!Compare_140466D30(key, "motiondisabled"))
        model->isMotionDisabled = true;
    else if (!Compare_140466D30(key, "offset"))
        ParseFloats_140C428D0(model->offset, 3, value);
    else if (!Compare_140466D30(key, "health"))
        model->health = float(ParseDouble_1411B2F0C(value));
    else if (!Compare_140466D30(key, "fadetime"))
    {
        model->fadeTime = float(ParseDouble_1411B2F0C(value));
        if (!parser->wroteCollisionGroup)
            model->collisionGroup = 1;
    }
    else if (!Compare_140466D30(key, "fadedist"))
        model->fadeDist = float(ParseDouble_1411B2F0C(value));
    else if (!Compare_140466D30(key, "debris"))
    {
        model->collisionGroup = ParseInt_1411ADD80(value) > 0 ? 1 : 4;
        parser->wroteCollisionGroup = true;
    }
    else if (!Compare_140466D30(key, "burst"))
        model->burstScale = float(ParseDouble_1411B2F0C(value));
    else if (!Compare_140466D30(key, "placementbone"))
    {
        CopyName(model->placementName, value);
        model->placementIsBone = true;
    }
    else if (!Compare_140466D30(key, "placementattachment"))
    {
        CopyName(model->placementName, value);
        model->placementIsBone = false;
    }
    else if (!Compare_140466D30(key, "multiplayer_break"))
    {
        if (!Compare_140466D30(value, "server"))
            model->mpBreakMode = 1;
        else if (!Compare_140466D30(value, "client"))
            model->mpBreakMode = 2;
    }
}
} // namespace src_u0

// --- Merged from sw1_damage_definitions_large.cpp ---
namespace src_u1 {
// Server read damage definition.

namespace DamageDefinitions
{
struct KeyValues
{
    u8 reserved[3];
    u8 low;
    u8 gap[38];
    u16 high;
};
struct KeySystem;
struct KeyMethods
{
    void* pad[4];
    const char* (*Name)(KeySystem*, int);
};
struct KeySystem { KeyMethods* methods; };
struct DamageDef
{
    const char* name;
    u8 reserved[0x104];
    int explosionFlags;
    int damageFlags;
    KeyValues* data;
};
struct Field
{
    const char* name;
    const char* fallback;
    u8 info[20];
    u8 type;
    u8 gap[11];
};
extern "C" DamageDef* g_defs_165C4D0E0;
extern "C" Field g_fields_142393980[];
extern "C" const char* g_explosionFlags_14131B760[6];
extern "C" KeySystem g_keys_141F105C0;
extern "C" u8 g_strings_1657893A8[];
extern "C" int NewDefinition_140C7CDC0();
extern "C" const char* Intern_14047BDA0(void*, const char*);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" int ParseFlags_140C71530(u16, const char*, const char*, const char*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void SetString_140474FD0(KeyValues*, const char*);
extern "C" void ReadField_140FB2790(Field, DamageDef*, KeyValues*);

static FORCEINLINE int Lower(int c)
{
    return unsigned(c - 'A') <= 25 ? c + 32 : c;
}

static DECOMP_NOINLINE int Compare_140466D30(const char* a, const char* b)
{
    for (;;)
    {
        int x = u8(*a++);
        int y = u8(*b++);
        if (x == y)
        {
            if (!x)
                return 0;
        }
        else
        {
            if (!y)
                return x - y;
            int delta = Lower(x) - Lower(y);
            if (delta)
                return delta;
        }
    }
}

static FORCEINLINE int ExplosionFlag(const char* name)
{
    for (size_t i = 0; i < 6; ++i)
        if (!Compare_140466D30(g_explosionFlags_14131B760[i], name))
            return 1 << i;
    return 0;
}
}
using namespace DamageDefinitions;

// @decomp va=0x140c38710 symbol=ReadDamageDefinition_140C38710 status=cleaned name=ReadDamageDefinition subsys=server_and_world
extern "C" DECOMP_NOINLINE void ReadDamageDefinition_140C38710(KeyValues* data)
{
    DamageDef& def = g_defs_165C4D0E0[NewDefinition_140C7CDC0()];
    const char* name = data ? g_keys_141F105C0.methods->Name(&g_keys_141F105C0, (data->high << 8) | data->low) : "";
    def.data = data;
    if (!name)
        name = "";
    const char* pooled = *name ? Intern_14047BDA0(g_strings_1657893A8, name) : nullptr;
    def.name = pooled && *pooled ? pooled : nullptr;

    const char* damage = GetString_140474AE0(data, "damage_flags", "");
    if (damage && *damage)
        def.damageFlags = ParseFlags_140C71530(144, damage, "damageDefs.txt", name);
    const char* explosion = GetString_140474AE0(data, "explosion_flags", "");
    if (explosion && *explosion)
    {
        char buffer[512];
        strncpy(buffer, explosion, sizeof(buffer));
        buffer[sizeof(buffer) - 1] = 0;
        char* token = strtok(buffer, " |");
        int flags = 0;
        while (token)
        {
            flags |= ExplosionFlag(token);
            token = strtok(nullptr, " |");
        }
        def.explosionFlags = flags;
    }

    for (Field* field = g_fields_142393980; field->name; ++field)
    {
        KeyValues* key = FindKey_1404744E0(data, field->name, false);
        if (!key)
        {
            if (field->type == 1 || !field->fallback)
                continue;
            const char* value = field->fallback;
            if (KeyValues* entry = FindKey_1404744E0(data, field->name, true))
                SetString_140474FD0(entry, value);
            key = FindKey_1404744E0(data, field->name, false);
        }
        ReadField_140FB2790(*field, &def, key);
    }
}
} // namespace src_u1

// --- Merged from sw1_damage_record_large.cpp ---
namespace src_u2 {
// Server append damage record.

namespace
{
#pragma pack(push, 4)
struct Record
{
    char prefix[0x10c];
    long long flags;
    int reserved;
    void* data;
};
#pragma pack(pop)
static_assert(sizeof(Record) == 0x120, "Damage record size");
struct DamageList
{
    Record* memory;
    long long capacity;
    long long growSize;
    int count;
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual Record* Allocate(unsigned long long size) = 0;
    virtual void Reserved2() = 0;
    virtual Record* Reallocate(Record* memory, unsigned long long size) = 0;
};
}
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" DamageList g_DamageList_165C4D0E0;

static __forceinline void Grow(DamageList& list, long long amount)
{
    if (list.growSize < 0)
        return;

    unsigned __int64 result;
    long long requested = amount + list.capacity;
    long long capacity = list.capacity;
    if (list.growSize)
    {
        capacity = requested - 1;
        capacity -= capacity % list.growSize;
        _addcarry_u64(0, capacity, list.growSize, &result);
        capacity = result;
    }
    else
    {
        if (!capacity)
            capacity = 1;
        if (capacity < requested)
        {
            do { capacity *= 2; } while (capacity < requested);
            _ReadWriteBarrier();
        }
    }
    if (capacity < requested)
    {
        if (!capacity && requested < 0)
            capacity = -1;
        else
            while (capacity < requested)
                capacity = (capacity + requested) / 2;
    }
    list.capacity = capacity;
    if (list.memory)
    {
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
        list.memory = allocator->Reallocate(list.memory, list.capacity * sizeof(Record));
    }
    else
    {
        unsigned long long size = list.capacity * sizeof(Record);
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
        list.memory = allocator->Allocate(size);
    }
}


// @decomp va=0x140c7cdc0 symbol=AppendDamageRecord_140C7CDC0 status=cleaned name=AppendDamageRecord subsys=server_and_world
extern "C" int AppendDamageRecord_140C7CDC0()
{
    DamageList& list = g_DamageList_165C4D0E0;
    int index = list.count;
    long long amount = index + 1 - list.capacity;
    if (amount > 0)
        Grow(list, amount);
    ++list.count;
    Record& record = list.memory[index];
    record.data = nullptr;
    record.flags = 0;
    return index;
}
} // namespace src_u2

// --- Merged from sw1_entity_data_destructor_large.cpp ---
namespace src_u3 {
// Server CEntityDataInstantiator helper: destroy entity data instantiator.

struct IMemAlloc_EntityData
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc_EntityData* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc_EntityData* CreateGlobalMemAlloc_140462930();

static FORCEINLINE IMemAlloc_EntityData* GetMemAlloc_EntityData()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

struct UtlMem_EntityData
{
    void* m_pMemory;          // +0x00
    s64   m_nAllocationCount; // +0x08
    s64   m_nGrowSize;        // +0x10

    FORCEINLINE void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                GetMemAlloc_EntityData()->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

struct UtlVec32_EntityData
{
    UtlMem_EntityData m_Memory; // +0x00
    s32        m_Size;   // +0x18
    u32        m_pad1C;  // +0x1C
};

struct EntityDataInstantiator
{
    void* table;
    UtlVec32_EntityData entries;
    byte reserved[0x18];
};

extern "C" void OuterVec_ClearPurge_1401D1990(UtlVec32_EntityData*);
extern "C" void Delete_14117FCF0(void*, size_t);
extern "C" void* g_table_1414F1688;

// @decomp va=0x140c7bd80 symbol=DestroyEntityDataInstantiator_140C7BD80 status=cleaned name=CEntityDataInstantiator::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE EntityDataInstantiator* DestroyEntityDataInstantiator_140C7BD80(
    EntityDataInstantiator* inst, unsigned flags)
{
    auto self = &inst->entries;
    s64 count = self->m_Size;
    for (s64 i = 0; i < count; ++i)
    {
        UtlVec32_EntityData* element = static_cast<UtlVec32_EntityData*>(self->m_Memory.m_pMemory) + i;
        element->m_Size = 0;
        element->m_Memory.Purge();
    }
    OuterVec_ClearPurge_1401D1990(self);
    self->m_Memory.Purge();
    self->m_Memory.Purge();
    inst->table = &g_table_1414F1688;
    if (flags & 1)
        Delete_14117FCF0(inst, sizeof(*inst));
    return inst;
}
} // namespace src_u3

// --- Merged from sw1_global_tree_24_large.cpp ---
namespace src_u4 {
// Server alloc tree node.

// ---------------------------------------------------------------------------
// Source Engine CUtlRBTree node allocation
// ---------------------------------------------------------------------------

struct Tree_IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;               // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;                   // +0x28
};

static Tree_IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" Tree_IMemAlloc* CreateGlobalMemAlloc_140462930(void);

struct Tree_Iterator
{
    u16 index;

    Tree_Iterator(u16 i) : index(i) {}
};

template<typename Elem>
struct ServerTree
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

    FORCEINLINE bool valid(const Tree_Iterator& i) const
    {
        return i.index < u16(m_nAllocationCount);
    }

    FORCEINLINE Tree_Iterator next(const Tree_Iterator& i) const
    {
        u16 idx = i.index;
        ++idx;
        return valid(idx) ? Tree_Iterator(idx) : Tree_Iterator(0xffff);
    }

    FORCEINLINE Tree_Iterator first() const
    {
        return valid(0) ? Tree_Iterator(0) : Tree_Iterator(0xffff);
    }
};

struct Node
{
    u16 left;
    u16 right;
    u8 data[20];
};

template<typename Elem, s64 MinGrow>
static __forceinline void Tree_Grow(ServerTree<Elem>* self, u16& limit, u16& last)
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
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
        self->m_pMemory = (Elem*)g_pMemAlloc_14D40B538->Realloc(self->m_pMemory, (size_t)self->m_nAllocationCount * sizeof(Elem));
    }
    else
    {
        size_t bytes = nNewAlloc * sizeof(Elem);
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
        self->m_pMemory = (Elem*)g_pMemAlloc_14D40B538->Alloc(bytes);
    }
    limit = u16(self->m_nAllocationCount);
    last = self->m_LastAlloc.index;
}


extern ServerTree<Node> g_Tree_142391230;

// @decomp va=0x140c913a0 symbol=AllocTreeNode_140C913A0 status=cleaned name=AllocTreeNode subsys=server_and_world
extern "C" DECOMP_NOINLINE u16 AllocTreeNode_140C913A0()
{
    auto self = &g_Tree_142391230;
    u16 elem;
    u16 first = self->m_FirstFree;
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
            Tree_Grow<Node, 2>(self, limit, last);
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
    self->m_pElements = self->m_pMemory;
    return elem;
}
} // namespace src_u4

// --- Merged from sw1_legendary_models_large.cpp ---
namespace src_u5 {
// Server set legendary models.

namespace LegendaryModels
{
struct WeaponInfo
{
    u8 pad[6];
    char name[80];
    u8 gap[0x570a4 - 86];
    char view[8][256];
    char world[8][256];
};
extern "C" WeaponInfo* FindWeapon_140C72F60(const char*);
extern "C" void PrecacheWeapon_140E390F0(const char*);
extern "C" void PrecacheModel_140CFDCC0(const char*);
extern "C" void ReportError_1408DDB70(const char*, ...);
}
using namespace LegendaryModels;

// @decomp va=0x140c68bb0 symbol=SetLegendaryModels_140C68BB0 status=cleaned name=SetLegendaryModels subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetLegendaryModels_140C68BB0(
    const char* weapon, int index, const char* view, const char* world)
{
    if (!weapon || !*weapon)
    {
        ReportError_1408DDB70("Weapon name for setting legendary model is invalid!");
        return;
    }

    WeaponInfo* info = FindWeapon_140C72F60(weapon);
    if (!info)
    {
        PrecacheWeapon_140E390F0(weapon);
        info = FindWeapon_140C72F60(weapon);
        if (!info)
        {
            ReportError_1408DDB70(" Could not find weapon info for %s. Trying to set legendary models for weapon. ", weapon);
            return;
        }
    }

    if (!view || !world)
    {
        ReportError_1408DDB70(" Model names not defined while setting legendary models for %s. World model name: %s ; View model name : %s ", weapon, world, view);
        return;
    }
    if (index >= 8)
    {
        ReportError_1408DDB70(" Legendary index invalid. Trying to set for index %d when max is %d. ", index, 8);
        return;
    }
    if (*view)
        PrecacheModel_140CFDCC0(view);
    if (*world)
        PrecacheModel_140CFDCC0(world);
    if (strlen(view) > 256 || strlen(world) > 256)
        ReportError_1408DDB70("Model name too long. Setting legendary model for weapon %s.", info->name);
    strcpy(info->view[index], view);
    strcpy(info->world[index], world);
}
} // namespace src_u5

// --- Merged from sw1_list_node_large.cpp ---
namespace src_u6 {
// Server alloc list node.

// ---------------------------------------------------------------------------
// Source Engine CUtlLinkedList<T, unsigned short>::AllocInternal
// ---------------------------------------------------------------------------

struct EngineList_IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;               // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;                   // +0x28
};

static EngineList_IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" EngineList_IMemAlloc* CreateGlobalMemAlloc_140462930(void);

struct EngineList_Iterator
{
    u16 index;

    EngineList_Iterator(u16 i) : index(i) {}
};

template<typename Elem>
struct EngineLinkedList
{
    Elem* m_pMemory;        // +0x00
    s64 m_nAllocationCount; // +0x08
    volatile s64 m_nGrowSize; // +0x10
    u16 m_Head;             // +0x18
    u16 m_Tail;             // +0x1a
    u16 m_FirstFree;        // +0x1c
    u16 m_ElementCount;     // +0x1e
    u16 m_TotalElements;    // +0x20
    EngineList_Iterator m_LastAlloc; // +0x22
    u8 pad_24[4];
    Elem* m_pElements;      // +0x28

    FORCEINLINE bool valid(const EngineList_Iterator& i) const
    {
        return i.index < u16(m_nAllocationCount);
    }

    FORCEINLINE EngineList_Iterator next(const EngineList_Iterator& i) const
    {
        u16 idx = i.index;
        ++idx;
        return valid(idx) ? EngineList_Iterator(idx) : EngineList_Iterator(0xffff);
    }

    FORCEINLINE EngineList_Iterator first() const
    {
        return valid(0) ? EngineList_Iterator(0) : EngineList_Iterator(0xffff);
    }
};

struct ServerListElement
{
    u32 data;
    u16 m_Previous;
    u16 m_Next;
};

template<typename Elem, s64 MinGrow>
static __forceinline void EngineList_Grow(EngineLinkedList<Elem>* self)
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
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
        self->m_pMemory = (Elem*)g_pMemAlloc_14D40B538->Realloc(self->m_pMemory, (size_t)self->m_nAllocationCount * sizeof(Elem));
    }
    else
    {
        size_t bytes = nNewAlloc * sizeof(Elem);
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
        self->m_pMemory = (Elem*)g_pMemAlloc_14D40B538->Alloc(bytes);
    }
}

template<typename Elem, s64 MinGrow>
static __forceinline u16 EngineList_AllocInternal(EngineLinkedList<Elem>* self, int& overflow, int& invalid)
{
    u16 elem;
    u16 first = self->m_FirstFree;
    if (first == 0xFFFF)
    {
        EngineList_Iterator candidate = self->valid(self->m_LastAlloc) ? self->next(self->m_LastAlloc) : self->first();
        if (!self->valid(candidate))
        {
            EngineList_Grow<Elem, MinGrow>(self);

            self->m_pElements = self->m_pMemory;
            candidate = self->valid(self->m_LastAlloc) ? self->next(self->m_LastAlloc) : self->first();
            if (!self->valid(candidate))
            {
                if (overflow < 10)
                    ++overflow;
                return 0xFFFF;
            }
        }

        if (candidate.index == 0xFFFF)
        {
            if (invalid < 10)
                ++invalid;
            return 0xFFFF;
        }
        ++self->m_TotalElements;
        self->m_LastAlloc = candidate;
        elem = candidate.index;
    }
    else
    {
        elem = first;
        self->m_FirstFree = self->m_pMemory[elem].m_Next;
    }

    self->m_pMemory[elem].m_Next = elem;
    self->m_pMemory[elem].m_Previous = elem;
    return elem;
}


extern int g_overflow_16981D038;
extern int g_invalid_16981D078;

// @decomp va=0x140c8f5f0 symbol=AllocListNode_140C8F5F0 status=cleaned name=AllocListNode subsys=server_and_world
extern "C" DECOMP_NOINLINE u16 AllocListNode_140C8F5F0(EngineLinkedList<ServerListElement>* __restrict list)
{
    return EngineList_AllocInternal<ServerListElement, 4>(list, g_overflow_16981D038, g_invalid_16981D078);
}
} // namespace src_u6

// --- Merged from sw1_model_sequence_large.cpp ---
namespace src_u7 {
// Server resolve sequence.

namespace ModelLookup
{
struct Context;
struct Models;
struct Cache;
struct Allocator;
struct ModelMethods
{
    void* pad;
    void* (*Find)(Models*, int);
    void* gap[34];
    u16 (*GetHandle)(Models*, void*);
};
struct Models { ModelMethods* methods; };
struct CacheMethods
{
    void* pad[13];
    void* (*GetHeader)(Cache*, u16, Context*);
    void* gap[30];
    void (*Release)(Cache*, Context*);
};
struct Cache { CacheMethods* methods; };
struct AllocationMethods
{
    void* pad[5];
    void (*Free)(Allocator*, void*);
};
struct Allocator { AllocationMethods* methods; };
extern "C" Models* g_models_14D4EC360;
extern "C" Cache* g_cache_14D40B328;
extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void Init_14033D8B0(Context*, int, void*, Cache*);
extern "C" bool Valid_14033D9C0(Context*);
extern "C" void Release_14033F180(int, void*);

struct Header
{
    u8 pad[0xf4];
    int attachmentCount;
    int attachmentOffset;
};
struct Attachment
{
    int name;
    u8 pad[56];
};
struct Memory
{
    void* data;
    u64 count;
    s64 grow;

    FORCEINLINE void Purge()
    {
        if (grow < 0)
            return;
        if (data)
        {
            if (!g_allocator_14D40B538)
                g_allocator_14D40B538 = CreateAllocator_140462930();
            g_allocator_14D40B538->methods->Free(g_allocator_14D40B538, data);
            data = nullptr;
        }
        count = 0;
    }

    FORCEINLINE ~Memory() { Purge(); }
};
struct alignas(16) Context
{
    void* pad;
    Header* header;
    void* aux;
    Memory items;
    int size;
    int gap;
    int local;
    int gap2;
    int* storage;
    u8 pad3[0x800];
    void* extra;
    void* pad4;
    void* block;
    u8 pad5[16];
    Cache* cache;
    void* cacheData;
    void* link;
    u16 handle;
    u16 gap6;
    int type;

    FORCEINLINE Context()
    {
        items.data = nullptr;
        _mm_store_si128(reinterpret_cast<__m128i*>(&items.count), _mm_setzero_si128());
        size = 0;
        local = 0;
        storage = &local;
        cache = nullptr;
        cacheData = nullptr;
        link = nullptr;
        handle = 0xffff;
        extra = nullptr;
    }

    FORCEINLINE ~Context()
    {
        Release_14033F180(type, block);
        block = nullptr;
        if (cache)
            cache->methods->Release(cache, this);
        size = 0;
        items.Purge();
    }
};

extern "C" int FindSequence_14033DBC0(Context*, const char*);
extern "C" int FindActivity_140B41320(Context*, const char*);
extern "C" int LookupSequence_14033DD20(Context*, const char*);
extern "C" int SelectSequence_140B405D0(int, int (*)(), Context*, int, bool, void*, int, int);
extern "C" int SequenceSeed_140B388E0();
}
using namespace ModelLookup;

// @decomp va=0x140c76ab0 symbol=ResolveSequence_140C76AB0 status=cleaned name=ResolveSequence subsys=server_and_world
extern "C" DECOMP_NOINLINE bool ResolveSequence_140C76AB0(int index, const char* name, int* result)
{
    void* model = g_models_14D4EC360->methods->Find(g_models_14D4EC360, index);
    if (!model)
        return false;
    u16 handle = g_models_14D4EC360->methods->GetHandle(g_models_14D4EC360, model);
    Context ctx;
    ctx.header = nullptr;
    ctx.aux = nullptr;
    ctx.size = 0;
    ctx.block = nullptr;
    void* header = g_cache_14D40B328->methods->GetHeader(g_cache_14D40B328, handle, &ctx);
    Init_14033D8B0(&ctx, 1, header, g_cache_14D40B328);
    if (Valid_14033D9C0(&ctx))
    {
        int seq = FindSequence_14033DBC0(&ctx, name);
        if (seq < 0)
        {
            int activity = FindActivity_140B41320(&ctx, name);
            if (activity != -1)
                seq = SelectSequence_140B405D0(1, SequenceSeed_140B388E0, &ctx, activity, false, nullptr, 0, -1);
            else
            {
                seq = LookupSequence_14033DD20(&ctx, name);
                if (seq < 0)
                    return false;
            }
        }
        if (seq != -1)
        {
            *result = seq;
            return true;
        }
    }
    return false;
}
} // namespace src_u7

// --- Merged from sw1_movement_trigger_large.cpp ---
namespace src_u8 {
// Server CTriggerPlayerMovement helpers: movement start touch and movement end touch.

namespace
{
struct NetworkField
{
    virtual void Changed(void*) = 0;
};

template<bool entering>
static FORCEINLINE void UpdateMovement(byte* trigger, byte* player)
{
    using PassesFilter = bool (*)(byte*, byte*);
    using IsPlayer = bool (*)(byte*);
    if (!(*reinterpret_cast<PassesFilter**>(trigger))[0x8c8 / 8](trigger, player) ||
        !player || !(*reinterpret_cast<IsPlayer**>(player))[0x2e8 / 8](player))
        return;
    auto& flags = *reinterpret_cast<u32*>(trigger + 0x5b4);
    auto& buttons = *reinterpret_cast<int*>(player + 0x60f0);
    if (byte(flags >> 11) & 1)
    {
        if (entering)
            buttons |= 4;
        else
            buttons &= ~4;
    }
    if (byte(flags >> 12) & 1)
    {
        if (entering)
            buttons |= 0x8000;
        else
            buttons &= ~0x8000;
    }
    if ((byte(flags >> 7) & 1) && player[0x5b04] != !entering)
    {
        reinterpret_cast<NetworkField*>(player + 0x5a90)->Changed(player + 0x5b04);
        player[0x5b04] = !entering;
    }
}
}

// @decomp va=0x140c3aee0 symbol=MovementStartTouch_140C3AEE0 status=cleaned name=CTriggerPlayerMovement::vfunc_129 subsys=server_and_world
extern "C" void MovementStartTouch_140C3AEE0(byte* trigger, byte* player)
{
    UpdateMovement<true>(trigger, player);
}

// @decomp va=0x140c3af80 symbol=MovementEndTouch_140C3AF80 status=cleaned name=CTriggerPlayerMovement::vfunc_131 subsys=server_and_world
extern "C" void MovementEndTouch_140C3AF80(byte* trigger, byte* player)
{
    UpdateMovement<false>(trigger, player);
}
} // namespace src_u8

// --- Merged from sw1_player_team_arrays_large.cpp ---
namespace src_u9 {
// Server sq get player array of team and sq get player array of team alive.

struct SQString_SSN3
{
    u8 pad_00[0x40];
    char m_szVal[1];            // +0x40
};

struct SQObject_SSN3
{
    union
    {
        struct
        {
            u32 m_nType;        // +0x00
            u32 pad_04;
            union
            {
                s32 m_nInt;
                f32 m_flFloat;
                void* m_pPtr;
                SQString_SSN3* m_pStr;
            };                  // +0x08
        };
        struct
        {
            u32 m_nVecType;     // +0x00
            Vector m_vecVal;    // +0x04..+0x0f
        };
    };
};

struct SQSharedState_SSN3
{
    u8 pad_00[0x4428];
    void* m_pErrorHandler;      // +0x4428
    u8 pad_4430[0x08];
    s32 m_bHasError;            // +0x4438
};

struct SQVM_SSN3
{
    u8 pad_00[0x54];
    s32 m_nStackBaseIdx;        // +0x54
    SQObject_SSN3* m_pStackBase;  // +0x58
    SQSharedState_SSN3* m_pShared; // +0x60
    u8 pad_68[0x10];
    s32 m_nTopIdx;              // +0x78
};

struct CPlayerEdictList_SSN3
{
    u8 pad_00[0x3c040];
    u8* m_pPlayers[128];        // +0x3c040
};

struct CGlobalVars_SSN3
{
    u8 pad_00[0x10];
    f32 curtime;                // +0x10
    u8 pad_14[0x14];
    f32 m_flTime28;             // +0x28
    u8 pad_2c[0x08];
    s32 m_nMaxClients;          // +0x34
    u8 pad_38[0x40];
    CPlayerEdictList_SSN3* m_pEdictList; // +0x78
};

extern "C" CGlobalVars_SSN3* g_pGlobals_SSN3;
extern "C" void SQScript_ReportError_SSN3(void* handler, SQVM_SSN3* vm);
extern "C" void sq_newarray_SSN3(SQVM_SSN3* vm, s32 size);
extern "C" void sq_pushobject_SSN3(SQVM_SSN3* vm, SQObject_SSN3 obj);
extern "C" void sq_arrayappend_SSN3(SQVM_SSN3* vm, s32 idx);
extern "C" SQObject_SSN3* CBaseEntity_GetScriptInstance_SSN3(void* ent);

static __forceinline s32 SQCheckError_SSN3(SQVM_SSN3* vm)
{
    SQSharedState_SSN3* shared = vm->m_pShared;
    if (shared->m_bHasError == 0)
        return 1;
    SQScript_ReportError_SSN3(shared->m_pErrorHandler, vm);
    return -1;
}

static __forceinline u8* UTIL_PlayerByIndexCached_SSN3(CGlobalVars_SSN3* g, s32 maxClients, s32 idx)
{
    if (idx <= 0 || idx > maxClients)
        return nullptr;
    s16 s = (s16)idx;
    if (s == -1)
        return nullptr;
    return g->m_pEdictList->m_pPlayers[s];
}

static __forceinline void AppendEntityToSQArray_SSN3(SQVM_SSN3* vm, u8* ent)
{
    SQObject_SSN3* obj = CBaseEntity_GetScriptInstance_SSN3(ent);
    if (obj)
    {
        sq_pushobject_SSN3(vm, *obj);
        sq_arrayappend_SSN3(vm, -2);
    }
}


static FORCEINLINE bool MatchTeam(u32 team, u32 playerTeam)
{
    if (team == 0xffffffffu)
        return true;
    return team == 0xfffffffeu ? playerTeam != 1 : team == playerTeam;
}

// @decomp va=0x140c7ebf0 symbol=SQ_GetPlayerArrayOfTeam_SSN3 status=cleaned name=SQ_GetPlayerArrayOfTeam_SSN3 subsys=server_and_world
extern "C" s32 SQ_GetPlayerArrayOfTeam_SSN3(SQVM_SSN3* vm)
{
    s32 team;
    SQObject_SSN3* arg = &vm->m_pStackBase[1];
    u32 ty = arg->m_nType;
    if (ty & 0x04000000u)
    {
        if (ty == 0x5000004u)
            team = (s32)arg->m_flFloat;
        else
            team = arg->m_nInt;
    }
    sq_newarray_SSN3(vm, 0);
    CGlobalVars_SSN3* g = g_pGlobals_SSN3;
    s32 i = 1;
    s32 maxC = g->m_nMaxClients;
    if (maxC >= 1)
    {
        do
        {
            u8* p = UTIL_PlayerByIndexCached_SSN3(g, maxC, i);
            if (p && *(s32*)(p + 0x6300) != 2 && MatchTeam(team, *(s32*)(p + 0x594)) && *(u8*)(p + 0x6e39) != 0)
            {
                AppendEntityToSQArray_SSN3(vm, p);
                g = g_pGlobals_SSN3;
            }
            maxC = g->m_nMaxClients;
            ++i;
        } while (i <= maxC);
    }
    return SQCheckError_SSN3(vm);
}

// @decomp va=0x140c7ef60 symbol=SQ_GetPlayerArrayOfTeamAlive_SSN3 status=cleaned name=SQ_GetPlayerArrayOfTeamAlive_SSN3 subsys=server_and_world
extern "C" s32 SQ_GetPlayerArrayOfTeamAlive_SSN3(SQVM_SSN3* vm)
{
    s32 team;
    SQObject_SSN3* arg = &vm->m_pStackBase[1];
    u32 ty = arg->m_nType;
    if (ty & 0x04000000u)
    {
        if (ty == 0x5000004u)
            team = (s32)arg->m_flFloat;
        else
            team = arg->m_nInt;
    }
    sq_newarray_SSN3(vm, 0);
    CGlobalVars_SSN3* g = g_pGlobals_SSN3;
    s32 i = 1;
    s32 maxC = g->m_nMaxClients;
    if (maxC >= 1)
    {
        do
        {
            u8* p = UTIL_PlayerByIndexCached_SSN3(g, maxC, i);
            if (p && *(s32*)(p + 0x6300) != 2 && MatchTeam(team, *(s32*)(p + 0x594)) && *(u8*)(p + 0x6e39) != 0 && *(u8*)(p + 0x499) == 0)
            {
                AppendEntityToSQArray_SSN3(vm, p);
                g = g_pGlobals_SSN3;
            }
            maxC = g->m_nMaxClients;
            ++i;
        } while (i <= maxC);
    }
    return SQCheckError_SSN3(vm);
}
} // namespace src_u9

// --- Merged from sw1_push_weapon_setting_large.cpp ---
namespace src_u10 {
// Server push weapon setting.

namespace WeaponScript
{
struct VM;
struct Field
{
    const char* name;
    u8 pad[8];
    u8 type;
    u8 gap[3];
    u16 offset;
    u8 tail[10];
};
extern "C" Field g_fields_165C41D60[];
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void PushInteger_141061C70(VM*, int);
extern "C" void PushFloat_141061DA0(VM*, float);
extern "C" void PushBool_141061CD0(VM*, int);
extern "C" void PushString_141061A50(VM*, const char*, int);
extern "C" void PushAsset_141061B50(VM*, const char*, int);
extern "C" void PushVector_141061D30(VM*, const float*);

static DECOMP_NOINLINE const char* TypeName_140C739D0(u8 type)
{
    switch (type)
    {
    case 2: return "float";
    case 1: return "int";
    case 8: return "enum";
    case 3: return "bool";
    case 4: return "string";
    case 5: return "asset";
    case 6: return "vector";
    case 7: return "weapon_string";
    case 9: return "<special>";
    default: return "";
    }
}
}
using namespace WeaponScript;

// @decomp va=0x140c73a70 symbol=PushWeaponSetting_140C73A70 status=cleaned name=PushWeaponSetting subsys=server_and_world
extern "C" DECOMP_NOINLINE bool PushWeaponSetting_140C73A70(
    VM* vm, void*, int index, const u8* settings, u8 expected)
{
    if (index <= 0 || index >= 984)
    {
        Error_1408DDB70("Invalid weapon setting index #%d.", index);
        return false;
    }
    const Field& field = g_fields_165C41D60[index];
    if (expected && expected != field.type)
    {
        Error_1408DDB70("Weapon setting '%s' is type %s, not %s.\n",
                        field.name, TypeName_140C739D0(field.type), TypeName_140C739D0(expected));
        return false;
    }
    switch (field.type)
    {
    case 1:
    case 8:
        PushInteger_141061C70(vm, *reinterpret_cast<const int*>(settings + field.offset));
        return true;
    case 2:
        PushFloat_141061DA0(vm, *reinterpret_cast<const float*>(settings + field.offset));
        return true;
    case 3:
        PushBool_141061CD0(vm, settings[field.offset]);
        return true;
    case 4:
        PushString_141061A50(vm, *reinterpret_cast<const char* const*>(settings + field.offset), -1);
        return true;
    case 5:
        PushAsset_141061B50(vm, *reinterpret_cast<const char* const*>(settings + field.offset), -1);
        return true;
    case 6:
        PushVector_141061D30(vm, reinterpret_cast<const float*>(settings + field.offset));
        return true;
    case 7:
        Error_1408DDB70("Unhandled wpn-str-type mod setting \"%s\". Code will need to specifically support this type.", field.name);
        return false;
    case 9:
        Error_1408DDB70("Unhandled special-type mod setting \"%s\". Code will need to specifically support this type.", field.name);
        return false;
    default:
        return false;
    }
}
} // namespace src_u10

// --- Merged from sw1_query_reset_large.cpp ---
namespace src_u11 {
// Server reset query.

namespace
{
struct Node
{
    void* data;
    Node* next;
    void* owner;
};

extern "C" void Release_140CBCBB0(void*);
extern "C" void DeleteNode_14117FCF0(Node*, size_t);

struct Queue
{
    Node* tail;
    Node* head;

    void Clear()
    {
        while (head)
        {
            Node* node = head;
            head = node->next;
            DeleteNode_14117FCF0(node, sizeof(Node));
        }
        tail = nullptr;
    }
};

struct Vector
{
    float x, y, z;
    void Set(const Vector& v) { x = v.x; y = v.y; z = v.z; }
};

struct Query
{
    byte pad00[0x10];
    void* resource;
    byte pad18[0x10];
    Queue pending;
    byte pad38[0x10];
    Queue completed;
    int count;
    int first, last;
    int pad64;
    int index;
    int pad6c;
    bool status;
    byte pad71[0x2b];
    int slots[4];
    float startTime, endTime, elapsed;
    Vector point;
    int flags;
    bool valid;
    byte padc9[7];
    int source, destination, handle;
    bool active;
    Vector start, end;
    int state;
    float distance, limit, cost;
};

extern "C" Vector g_Zero_167215060;
}

// @decomp va=0x140c96a90 symbol=ResetQuery_140C96A90 status=cleaned name=ResetQuery subsys=server_and_world
extern "C" DECOMP_NOINLINE void ResetQuery_140C96A90(Query* query)
{
    Release_140CBCBB0(query->resource);
    query->resource = nullptr;
    query->pending.Clear();
    query->completed.Clear();
    query->state = 0;
    query->start.Set(g_Zero_167215060);
    query->end.Set(g_Zero_167215060);
    query->source = -1;
    query->destination = -1;
    query->distance = 0;
    query->active = false;
    query->limit = FLT_MAX;
    query->cost = 0;
    query->count = 0;
    query->first = -1;
    query->last = -1;
    query->index = -1;
    query->status = false;
    query->slots[0] = -1;
    query->slots[1] = -1;
    query->slots[2] = -1;
    query->slots[3] = -1;
    query->startTime = 0;
    query->endTime = -1;
    query->elapsed = 0;
    volatile u32 nanBits = 0x7fc00000;
    query->point.x = query->point.y = query->point.z = *reinterpret_cast<volatile float*>(&nanBits);
    query->flags = 0;
    query->valid = false;
    query->handle = -1;
}
} // namespace src_u11

// --- Merged from sw1_script_ent_fire_large.cpp ---
namespace src_u12 {
// Server script ent fire now and script ent fire.

using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_1423A29D0;
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void FireInput_140C46660(void*, const char*, const char*, float, void*, void*, bool);
extern "C" void DoEntFireByInstanceHandle_140C46BB0(void*, const char*, const char*, float, void*, void*);

// @decomp va=0x140c852f0 symbol=ScriptEntFireNow_140C852F0 status=cleaned name=ScriptEntFireNow subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptEntFireNow_140C852F0(VM* vm)
{
    Value arg = vm->args[5];
    void* caller = CastType(vm, &arg, &g_entityClass_1423A29D0);
    arg = vm->args[4];
    void* activator = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    const char* parameter = vm->args[3].stringObject + 0x40;
    const char* action = vm->args[2].stringObject + 0x40;
    arg = vm->args[1];
    void* entity = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    if (!action || !*action)
        Error_1408DDB70("DoEntFireByInstanceHandleNow was sent a null or empty action!");
    else
        FireInput_140C46660(entity, action, parameter, 0, activator, caller, true);
    return Finish(vm, 0);
}

// @decomp va=0x140c853f0 symbol=ScriptEntFire_140C853F0 status=cleaned name=ScriptEntFire subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptEntFire_140C853F0(VM* vm)
{
    Value arg = vm->args[6];
    void* caller = CastType(vm, &arg, &g_entityClass_1423A29D0);
    arg = vm->args[5];
    void* activator = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    const Value& time = vm->args[4];
    float delay = time.type == 0x05000004 ? time.number : float(time.integer);
    const char* parameter = vm->args[3].stringObject + 0x40;
    const char* action = vm->args[2].stringObject + 0x40;
    arg = vm->args[1];
    void* entity = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    DoEntFireByInstanceHandle_140C46BB0(entity, action, parameter, delay, activator, caller);
    return Finish(vm, 0);
}
} // namespace src_u12

// --- Merged from sw1_script_entity_calls_large.cpp ---
namespace src_u13 {
// Server script test point, script test segment, script stop status effects, and related helpers.

using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_1423A29D0;
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void StopAll_140C34360(void*);
extern "C" void PushBool_141061CD0(VM*, int);
extern "C" bool TestPoint_140C5D880(void*, const float*);
extern "C" bool TestSegment_140C4CBF0(void*, const float*, const float*);
extern "C" void ApplyEntity_140C242F0(void*, void*, float);
extern "C" void ApplyPoint_140C1F7F0(void*, const float*, void*);

static FORCEINLINE const float* VectorData(const Value& value)
{
    return reinterpret_cast<const float*>(&value) + 1;
}

// @decomp va=0x140c84150 symbol=ScriptTestPoint_140C84150 status=cleaned name=ScriptTestPoint subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptTestPoint_140C84150(VM* vm)
{
    const Value* args = vm->args;
    Value arg = args[1];
    void* entity = CastType(vm, &arg, &g_entityClass_1423A29D0);
    PushBool_141061CD0(vm, TestPoint_140C5D880(entity, VectorData(args[2])));
    return Finish(vm, 1);
}

// @decomp va=0x140c86790 symbol=ScriptTestSegment_140C86790 status=cleaned name=ScriptTestSegment subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptTestSegment_140C86790(VM* vm)
{
    const Value* args = vm->args;
    Value arg = args[1];
    void* entity = CastType(vm, &arg, &g_entityClass_1423A29D0);
    PushBool_141061CD0(vm, TestSegment_140C4CBF0(entity, VectorData(args[2]), VectorData(args[3])));
    return Finish(vm, 1);
}

// @decomp va=0x140c874b0 symbol=ScriptStopStatusEffects_140C874B0 status=cleaned name=ScriptStopStatusEffects subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptStopStatusEffects_140C874B0(VM* vm)
{
    Value arg = vm->args[1];
    void* entity = CastType(vm, &arg, &g_entityClass_1423A29D0);
    if (!entity)
        Error_1408DDB70("%s passed null ent", "StatusEffect_StopAll");
    else
        StopAll_140C34360(entity);
    return Finish(vm, 0);
}

// @decomp va=0x140c88920 symbol=ScriptApplyEntity_140C88920 status=cleaned name=ScriptApplyEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptApplyEntity_140C88920(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    const Value& second = vm->args[2];
    float value = second.type == 0x05000004 ? second.number : float(second.integer);
    Value arg = vm->args[1];
    void* entity = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    ApplyEntity_140C242F0(receiver, entity, value);
    return Finish(vm, 0);
}

// @decomp va=0x140c89ae0 symbol=ScriptApplyPoint_140C89AE0 status=cleaned name=ScriptApplyPoint subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptApplyPoint_140C89AE0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value arg = vm->args[2];
    void* entity = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    ApplyPoint_140C1F7F0(receiver, VectorData(vm->args[1]), entity);
    return Finish(vm, 0);
}
} // namespace src_u13

// --- Merged from sw1_script_entity_query_large.cpp ---
namespace src_u14 {
// Server script entity query.

namespace ServerKeyFields
{
struct Value { u32 type; };
struct SharedState
{
    u8 reserved[0x4428];
    void* errorHandler;
    u8 pad[8];
    int hasError;
};
struct Argument
{
    u32 type;
    u32 component;
    union
    {
        char* string;
        float number;
        int integer;
    };
};

struct VM
{
    u8 reserved[0x58];
    Argument* args;
    SharedState* shared;
};

extern "C" bool GetReceiver_1410586E0(VM*, void**);
extern "C" void HandleError_141055B50(void*, VM*);
struct Variant { Value* object; u32 count; u16 flags; u16 type; };
extern "C" void PushObject_141059A60(VM*, Variant*);
extern "C" void ReleaseObject_140B34440(void*, Value*);
extern "C" void FreeValue_14117FCF0(Value*, u64);

static FORCEINLINE int PushResult(VM* vm, const Variant* result)
{
    alignas(16) Variant arg = *result;
    PushObject_141059A60(vm, &arg);
    if (arg.type == 0x23)
    {
        Value* old = arg.object;
        if (old && (arg.flags & 2))
        {
            if (old->type & 0x08000000)
                ReleaseObject_140B34440(reinterpret_cast<u8*>(vm->shared) + 0x4050, old);
            _ReadWriteBarrier();
            if (arg.flags & 1)
                FreeValue_14117FCF0(old, 8);
        }
    }
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 1;
    HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}
}

using namespace ServerKeyFields;

extern "C" Variant* ReadEntity_140C352F0(Variant*, void*);
extern "C" void* GetEntity_141056980(VM*, Argument*, void*);
extern "C" byte g_EntityClass_1423A29D0;

// @decomp va=0x140c87240 symbol=ScriptEntityQuery_140C87240 status=cleaned name=ScriptEntityQuery subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptEntityQuery_140C87240(VM* vm)
{
    Variant result;
    void* entity;
    {
        Argument arg = vm->args[1];
        entity = GetEntity_141056980(vm, &arg, &g_EntityClass_1423A29D0);
    }
    return PushResult(vm, ReadEntity_140C352F0(&result, entity));
}
} // namespace src_u14

// --- Merged from sw1_script_index_queries_large.cpp ---
namespace src_u15 {
// Server script index query.

using namespace ScriptBinding;
extern "C" void Query_140C5B7D0(VM*, int, bool);
extern "C" int Query_140C5C720(VM*, int, bool);

static FORCEINLINE int ReadInteger(const Value& arg)
{
    int value;
    if (arg.type & 0x04000000)
        value = arg.type == 0x05000004 ? int(arg.number) : arg.integer;
    return value;
}

// @decomp va=0x140c7fd60 symbol=ScriptIndexQuery_140C7FD60 status=cleaned name=ScriptIndexQuery subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptIndexQuery_140C7FD60(VM* vm)
{
    int index = ReadInteger(vm->args[1]);
    Query_140C5B7D0(vm, index, false);
    return Finish(vm, 1);
}

// @decomp va=0x140c7fdd0 symbol=ScriptIndexQuery_140C7FDD0 status=cleaned name=ScriptIndexQuery subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptIndexQuery_140C7FDD0(VM* vm)
{
    int index = ReadInteger(vm->args[1]);
    Query_140C5B7D0(vm, index, true);
    return Finish(vm, 1);
}

// @decomp va=0x140c80100 symbol=ScriptIndexQuery_140C80100 status=cleaned name=ScriptIndexQuery subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptIndexQuery_140C80100(VM* vm)
{
    int index = ReadInteger(vm->args[1]);
    return Finish(vm, Query_140C5C720(vm, index, false));
}

// @decomp va=0x140c80160 symbol=ScriptIndexQuery_140C80160 status=cleaned name=ScriptIndexQuery subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptIndexQuery_140C80160(VM* vm)
{
    int index = ReadInteger(vm->args[1]);
    return Finish(vm, Query_140C5C720(vm, index, true));
}
} // namespace src_u15

// --- Merged from sw1_script_insert_sound_large.cpp ---
namespace src_u16 {
// Server script insert sound.

using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_1423A29D0;
extern "C" int InsertSound_140E06BD0(int, const float*, int, float, void*, int, void*);

static FORCEINLINE float FloatArgument(const Value& value)
{
    return value.type == 0x05000004 ? value.number : float(value.integer);
}

static FORCEINLINE int IntegerArgument(const Value& value)
{
    return value.type == 0x05000002 ? value.integer : int(value.number);
}

// @decomp va=0x140c84e50 symbol=ScriptInsertSound_140C84E50 status=cleaned name=ScriptInsertSound subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptInsertSound_140C84E50(VM* vm)
{
    const Value* args = vm->args;
    float duration = FloatArgument(args[7]);
    float volume = FloatArgument(args[6]);
    int context = IntegerArgument(args[4]);
    int type = IntegerArgument(args[3]);
    Value arg = args[2];
    void* target = CastType(vm, &arg, &g_entityClass_1423A29D0);
    arg = vm->args[1];
    void* owner = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    InsertSound_140E06BD0(type | context, reinterpret_cast<const float*>(&args[5]) + 1, int(volume), duration, owner, 0, target);
    return Finish(vm, 0);
}
} // namespace src_u16

// --- Merged from sw1_script_pause_effects_large.cpp ---
namespace src_u17 {
// Server script pause status effect type and script pause status effect.

using namespace ScriptBinding;
extern SQTypeTag g_entityClass_1423A29D0;
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" int SetPauseState_140C34550(void*, u32, u32, bool);
extern "C" void PushBool_141061CD0(VM*, int);

// @decomp va=0x140c86fe0 symbol=ScriptPauseStatusEffectType_140C86FE0 status=cleaned name=ScriptPauseStatusEffectType subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptPauseStatusEffectType_140C86FE0(VM* vm)
{
    int pause = vm->args[3].integer;
    const Value& index = vm->args[2];
    int type = index.type == 0x05000002 ? index.integer : int(index.number);
    Value frame[2];
    Value& arg = frame[1];
    arg = vm->args[1];
    void* entity = CastType(vm, &arg, &g_entityClass_1423A29D0);
    int changed;
    if (!entity)
    {
        Error_1408DDB70("%s passed null ent", "StatusEffect_SetPauseStateForAllOfType");
        changed = 0;
    }
    else
        changed = SetPauseState_140C34550(entity, u32(type) << 25, 0xfe000000, pause != 0);
    arg.object = nullptr;
    arg.integer = changed;
    arg.tag = 0x05000002;
    return Push(vm, arg);
}

// @decomp va=0x140c870e0 symbol=ScriptPauseStatusEffect_140C870E0 status=cleaned name=ScriptPauseStatusEffect subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptPauseStatusEffect_140C870E0(VM* vm)
{
    int pause = vm->args[3].integer;
    const Value& index = vm->args[2];
    int handle = index.type == 0x05000002 ? index.integer : int(index.number);
    Value frame[2];
    Value& arg = frame[1];
    arg = vm->args[1];
    void* entity = CastType(vm, &arg, &g_entityClass_1423A29D0);
    bool changed;
    if (!entity)
    {
        Error_1408DDB70("%s passed = null ent", "StatusEffect_SetPauseState");
        changed = false;
    }
    else if (handle == -1)
        changed = false;
    else
        changed = SetPauseState_140C34550(entity, handle, 0xffffffff, pause != 0) > 0;
    PushBool_141061CD0(vm, changed);
    return Finish(vm, 1);
}
} // namespace src_u17

// --- Merged from sw1_script_query_objects_large.cpp ---
namespace src_u18 {
// Server script read weapon, script read setting, script smooth vector, and related helpers.

namespace ServerQueryObject
{
struct Value { u32 type; };
struct SharedState
{
    u8 reserved[0x4428];
    void* errorHandler;
    u8 pad[8];
    int hasError;
};
struct Argument
{
    u32 type;
    u32 component;
    union
    {
        char* string;
        float number;
        int integer;
    };

    float Float() const
    {
        return type == 0x05000004 ? number : static_cast<float>(integer);
    }
    const char* Text() const { return string + 0x40; }
};

struct VM
{
    u8 reserved[0x58];
    Argument* args;
    SharedState* shared;
};

extern "C" bool GetReceiver_1410586E0(VM*, void**);
extern "C" void HandleError_141055B50(void*, VM*);
struct Variant { Value* object; u32 count; u16 flags; u16 type; };
extern "C" void PushObject_141059A60(VM*, Variant*);
extern "C" void ReleaseObject_140B34440(void*, Value*);
extern "C" void FreeValue_14117FCF0(Value*, u64);

static FORCEINLINE int PushResult(VM* vm, const Variant* result)
{
    alignas(16) Variant arg = *result;
    PushObject_141059A60(vm, &arg);
    if (arg.type == 0x23)
    {
        Value* old = arg.object;
        if (old && (arg.flags & 2))
        {
            if (old->type & 0x08000000)
                ReleaseObject_140B34440(reinterpret_cast<u8*>(vm->shared) + 0x4050, old);
            _ReadWriteBarrier();
            if (arg.flags & 1)
                FreeValue_14117FCF0(old, 8);
        }
    }
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 1;
    HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}
}

using namespace ServerQueryObject;

extern "C" Variant* ReadWeapon_140C48310(Variant*, const char*);

// @decomp va=0x140c82e90 symbol=ScriptReadWeapon_140C82E90 status=cleaned name=ScriptReadWeapon subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptReadWeapon_140C82E90(VM* vm)
{
    Variant result;
    return PushResult(vm, ReadWeapon_140C48310(&result, vm->args[1].Text()));
}

extern "C" Variant* ReadSetting_140C47B00(Variant*, const char*, const char*);

// @decomp va=0x140c83170 symbol=ScriptReadSetting_140C83170 status=cleaned name=ScriptReadSetting subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptReadSetting_140C83170(VM* vm)
{
    Variant result;
    return PushResult(vm, ReadSetting_140C47B00(&result, vm->args[1].Text(), vm->args[2].Text()));
}

extern "C" Variant* SmoothVector_140C5C300(Variant*, const void*, const void*, const void*, float, float);

// @decomp va=0x140c837b0 symbol=ScriptSmoothVector_140C837B0 status=cleaned name=ScriptSmoothVector subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptSmoothVector_140C837B0(VM* vm)
{
    Variant result;
    return PushResult(vm, SmoothVector_140C5C300(&result, &vm->args[1].component, &vm->args[2].component,
                            &vm->args[3].component, vm->args[4].Float(), vm->args[5].Float()));
}

extern "C" Variant* SmoothFloat_140C5BF90(Variant*, float, float, float, float, float);

// @decomp va=0x140c838b0 symbol=ScriptSmoothFloat_140C838B0 status=cleaned name=ScriptSmoothFloat subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptSmoothFloat_140C838B0(VM* vm)
{
    Variant result;
    return PushResult(vm, SmoothFloat_140C5BF90(&result, vm->args[1].Float(), vm->args[2].Float(),
                            vm->args[3].Float(), vm->args[4].Float(), vm->args[5].Float()));
}
} // namespace src_u18

// --- Merged from sw1_script_random_float_large.cpp ---
namespace src_u19 {
// Server sq random float and sq random float range.

namespace ServerRandomFloat
{
using namespace ScriptNumeric;

struct Stream
{
    struct Methods
    {
        void* reserved[2];
        float (*RandomFloat)(Stream*, float, float);
    }* methods;
};
extern Stream g_random; // 0x14241d000

static FORCEINLINE float ReadFloat(const Value& arg)
{
    float value;
    if (arg.type & 0x04000000)
        value = arg.type == 0x05000002 ? float(arg.integer) : arg.number;
    return value;
}

static FORCEINLINE int PushRandom(VM* vm, float low, float high)
{
    Value result;
    result.tag = 0x05000004;
    std::memset(&result.object, 0, sizeof(result.object));
    result.number = g_random.methods->RandomFloat(&g_random, low, high);
    return Push(vm, result);
}
}
using namespace ServerRandomFloat;

// @decomp va=0x140c80ba0 symbol=SQ_RandomFloat_140C80BA0 status=cleaned name=SQ_RandomFloat subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_RandomFloat_140C80BA0(VM* vm)
{
    float high = ReadFloat(vm->args[1]);
    return PushRandom(vm, 0, high);
}

// @decomp va=0x140c80c70 symbol=SQ_RandomFloatRange_140C80C70 status=cleaned name=SQ_RandomFloatRange subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_RandomFloatRange_140C80C70(VM* vm)
{
    float low = ReadFloat(vm->args[1]);
    float high = ReadFloat(vm->args[2]);
    return PushRandom(vm, low, high);
}
} // namespace src_u19

// --- Merged from sw1_script_survival_loot_large.cpp ---
namespace src_u20 {
// Server script loot nearby pos and script loot nearby player.

using namespace ScriptBinding;
namespace
{
struct Vector { float x, y, z; };
extern "C" SQTypeTag g_entityClass_1423A29D0;
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void GetSurvivalLoot_140C5B200(VM*, u8*, Vector);
extern "C" void CalcAbsolutePosition_140D00790(u8*);

static FORCEINLINE int ArgCount(VM* vm)
{
    return vm->top - *reinterpret_cast<u32*>(vm->pad + 0x54);
}
}

// @decomp va=0x140c7fae0 symbol=ScriptLootNearbyPos_140C7FAE0 status=cleaned name=ScriptLootNearbyPos subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptLootNearbyPos_140C7FAE0(VM* vm)
{
    int result;
    if (ArgCount(vm) != 5)
    {
        Error_1408DDB70("Wrong number of arguments for GetSurvivalLootNearbyPos. Needs vector pos, float distToCheck, bool traceToPos, bool sortByDistToPos \n");
        result = -1;
    }
    else
    {
        const Value& arg = vm->args[1];
        const Vector* pos = arg.type == 0x40000 ? reinterpret_cast<const Vector*>(&arg.type + 1) : nullptr;
        GetSurvivalLoot_140C5B200(vm, nullptr, *pos);
        result = 1;
    }
    return Finish(vm, result);
}

// @decomp va=0x140c7fb70 symbol=ScriptLootNearbyPlayer_140C7FB70 status=cleaned name=ScriptLootNearbyPlayer subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptLootNearbyPlayer_140C7FB70(VM* vm)
{
    int result;
    if (ArgCount(vm) != 5)
    {
        Error_1408DDB70("Wrong number of arguments for GetSurvivalLootNearbyPlayer. Needs entity player, float distToCheck, bool traceToPlayer, bool sortByDistToPlayer \n");
        result = -1;
    }
    else
    {
        u8* player;
        {
            Value arg = vm->args[1];
            player = arg.type == 0x01000001 ? nullptr :
                static_cast<u8*>(CastType(vm, &arg, &g_entityClass_1423A29D0));
        }
        if (u8(*reinterpret_cast<u32*>(player + 0x230) >> 11) & 1)
            CalcAbsolutePosition_140D00790(player);
        GetSurvivalLoot_140C5B200(vm, player, *reinterpret_cast<const Vector*>(player + 0x450));
        result = 1;
    }
    return Finish(vm, result);
}
} // namespace src_u20

// --- Merged from sw1_script_trace_results_large.cpp ---
namespace src_u21 {
// Server script trace entity and script query entity.

using namespace ScriptBinding;
namespace
{
extern "C" SQTypeTag g_entityClass_1423A29D0;
extern "C" void PushEntity_140B38440(VM*, void*);
extern "C" void* Query_140C46C90(const char*, const float*, const char*, int);
extern "C" void* Trace_140F95DE0(const float*, float, float, const float*, float, float, float, void*);

static FORCEINLINE float Float(const Value& arg)
{
    return arg.type == 0x05000004 ? arg.number : float(arg.integer);
}

static FORCEINLINE const float* VectorData(const Value& arg)
{
    return reinterpret_cast<const float*>(&arg) + 1;
}
}

// @decomp va=0x140c84040 symbol=ScriptTraceEntity_140C84040 status=cleaned name=ScriptTraceEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptTraceEntity_140C84040(VM* vm)
{
    Value arg = vm->args[8];
    void* ignored = CastType(vm, &arg, &g_entityClass_1423A29D0);
    const Value* args = vm->args;
    void* entity = Trace_140F95DE0(VectorData(args[1]), Float(args[2]), Float(args[3]),
        VectorData(args[4]), Float(args[5]), Float(args[6]), Float(args[7]), ignored);
    PushEntity_140B38440(vm, entity);
    return Finish(vm, 1);
}

// @decomp va=0x140c85270 symbol=ScriptQueryEntity_140C85270 status=cleaned name=ScriptQueryEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptQueryEntity_140C85270(VM* vm)
{
    const Value* args = vm->args;
    int index = args[4].type == 0x05000002 ? args[4].integer : int(args[4].number);
    const char* parameter = args[3].stringObject + 0x40;
    const char* name = args[1].stringObject + 0x40;
    void* entity = Query_140C46C90(name, VectorData(args[2]), parameter, index);
    PushEntity_140B38440(vm, entity);
    return Finish(vm, 1);
}
} // namespace src_u21

// --- Merged from sw1_senses_destroy_large.cpp ---
namespace src_u22 {
// Server destroy senses.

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
extern "C" Allocator* CreateGlobalMemAlloc();
static Allocator* g_pMemAlloc;
extern "C" byte g_SensesTable_141510548[];
extern "C" __declspec(dllimport) void DeleteCriticalSection(void*);

struct Vector
{
    void* data;
    s64 capacity;
    s64 growSize;
    int count;

    FORCEINLINE void ReleaseStorage()
    {
        if (growSize < 0)
            return;
        if (data)
        {
            if (!g_pMemAlloc)
                g_pMemAlloc = CreateGlobalMemAlloc();
            g_pMemAlloc->Free(data);
            data = nullptr;
        }
        capacity = 0;
    }

    FORCEINLINE void Destroy()
    {
        count = 0;
        ReleaseStorage();
        ReleaseStorage();
    }
};
struct Senses
{
    void* methods;
    byte reserved[0x450];
    Vector sightProgress;
    Vector seenHighPriority;
    Vector seenNPCs;
    Vector seenMisc;
    Vector teamSpotted;
    byte state[0x40];
    byte mutex[40];
};
}

// @decomp va=0x140ca0ef0 symbol=DestroySenses_140CA0EF0 status=cleaned name=DestroySenses subsys=server_and_world
extern "C" DECOMP_NOINLINE void DestroySenses_140CA0EF0(Senses* self)
{
    DeleteCriticalSection(self->mutex);
    self->teamSpotted.Destroy();
    self->seenMisc.Destroy();
    self->seenNPCs.Destroy();
    self->seenHighPriority.Destroy();
    self->sightProgress.Destroy();
    self->methods = g_SensesTable_141510548;
}
} // namespace src_u22

// --- Merged from sw1_survival_prop_name_large.cpp ---
namespace src_u23 {
// Server set survival prop name.

namespace SurvivalProps
{
struct EntityList
{
    u8 reserved[0x78];
    short* flags;
};

extern EntityList* g_entityList; // 0x14d4ec368
extern "C" void Warn_1408DDB70(const char*, ...);

static FORCEINLINE bool NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
    {
        _InterlockedOr16(g_entityList->flags + (short)index + 32, 0x200);
        return true;
    }
    return false;
}

struct WeaponNames
{
    struct Methods
    {
        void* slots[3];
        int (*Count)(WeaponNames*);
        void* reserved[4];
        int (*Add)(WeaponNames*, bool, const char*, int, const void*);
        int (*Find)(WeaponNames*, const char*);
    }* methods;
};

extern "C" void Initialize_140C11040(u8*);
extern "C" const u16* WeaponInfo_140C72F60(const char*);
extern "C" WeaponNames* g_Names_14D4EC3A0;
extern "C" bool g_Precaching_14D4E6F1B;
extern "C" byte* g_Strict_14231B898;
}
using namespace SurvivalProps;

// @decomp va=0x140c0fc70 symbol=SetSurvivalPropName_140C0FC70 status=cleaned name=SetSurvivalPropName subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetSurvivalPropName_140C0FC70(u8* prop, const char* name)
{
    if (!name || !*name)
    {
        Warn_1408DDB70("Tried to set survival prop name to an empty string!");
        return;
    }

    Initialize_140C11040(prop);
    int index = g_Names_14D4EC3A0->methods->Find(g_Names_14D4EC3A0, name);
    if (index == 0xffff)
    {
        if (!g_Precaching_14D4E6F1B && *reinterpret_cast<int*>(g_Strict_14231B898 + 0x6c))
            Warn_1408DDB70("Attempted to use \"%s\" which has not been precached. Call %s( $\"%s\" ) during level load",
                           name, "PrecacheWeapon", name);
        if (g_Names_14D4EC3A0->methods->Count(g_Names_14D4EC3A0) >= 255)
        {
            Warn_1408DDB70("Too many weapon types trying to precache %s for prop survival. Current max types: %i\n", name, 255);
            return;
        }
        index = g_Names_14D4EC3A0->methods->Add(g_Names_14D4EC3A0, true, name, -1, nullptr);
        if (index == 0xffff)
        {
            Warn_1408DDB70("Add string for prop survival failed for %s. Max weapon types: %i", name, 255);
            return;
        }
    }
    int& current = *reinterpret_cast<int*>(prop + 0x11fc);
    if (current != index)
    {
        NetworkStateChanged(prop);
        current = index;
    }
    if (const u16* info = WeaponInfo_140C72F60(name))
        *reinterpret_cast<u16*>(prop + 0x1204) = *info;
}
} // namespace src_u23
