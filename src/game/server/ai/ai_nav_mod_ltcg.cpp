// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include "tier0/platform.h"
#include "game/shared/script_class_registration.h"

// --- Merged from zq2p_queue_entity_position.cpp ---
namespace src_m0 {
namespace
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Slot2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc();
    return g_MemAlloc_14D40B538;
}

static FORCEINLINE u32 Index(u32 value)
{
    u32 result;
    _addcarry_u32(0, value, 0, &result);
    return result;
}

struct Vector { float x, y, z; };
struct Entity { byte reserved[8]; u32 handle; };
struct Record
{
    u32 handle;
    Vector position;
    bool flag;
};

struct Actor
{
    byte reserved[0x5ba8];
    Record* records;
    s64 capacity;
    s64 growth;
    int count;

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            s64 prior = nNewSize - 1;
            unsigned __int64 val;
            _addcarry_u64(0, nGrowSize - prior % nGrowSize, prior, &val);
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
        if (growth < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(capacity, growth, nAllocationRequested);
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
        capacity = nNew;

        Record*& storage = records;
        if (storage)
            records = static_cast<Record*>(Memory()->Reallocate(storage, capacity * sizeof(Record)));
        else
        {
            size_t bytes = nNew * sizeof(Record);
            records = static_cast<Record*>(Memory()->Allocate(bytes));
        }
    }
};

// @decomp va=0x140e93fc0 symbol=QueueEntityPosition_140E93FC0 status=cleaned name=QueueEntityPosition subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void QueueEntityPosition_140E93FC0(Actor* actor, Entity* entity, const Vector& position, bool flag)
{
    Record record;
    union { u32 handle; struct { u32 keyIndex:16; u32 serial:16; }; };
    handle = entity ? Index(entity->handle) : ~0u;
    record.handle = handle;
    record.position.x = position.x;
    record.position.y = position.y;
    record.position.z = position.z;
    record.flag = flag;
    int index = actor->count;
    s64 needed = index + 1;
    if (needed - actor->capacity > 0)
        actor->EnsureCapacity(needed);
    ++actor->count;
    Record& out = actor->records[index];
    out.handle = record.handle;
    out.position = record.position;
    out.flag = record.flag;
}
}
} // namespace src_m0

// --- Merged from zqan_AppendAIRecord.cpp ---
namespace src_m1 {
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

// @decomp va=0x140e97990 symbol=AppendAIRecord_140E97990 status=cleaned name=AppendAIRecord subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AppendAIRecord_140E97990(byte* self, void* a, void* b, void* c)
{
    auto& list = *reinterpret_cast<TailVector<24>*>(self + 0x63c8);
    struct Record { void* a; void* b; void* c; };
    Record item = { a, b, c };
    int index = list.m_Size;
    list.AddMultipleToTail(1);
    reinterpret_cast<Record*>(list.m_Memory.m_pMemory)[index] = item;
}
} // namespace src_m1

// --- Merged from zqan_combat.cpp ---
namespace src_m2 {
namespace StringPoolTree
{
struct Node
{
    u16 left, right, parent, color;
    const char* item;
};
struct Tree
{
    bool (*less)(const char* const&, const char* const&);
    Node* nodes;
    ptrdiff_t capacity, grow;
    u16 root, count, free, last;
    Node* elements;
    u16 invalid, reserved;
};
extern "C" Node* At_140481D30(Tree*, u16);
}
using namespace StringPoolTree;

extern "C" u16 Find_140480FF0(Tree*, const char* const&);


namespace
{
using Schedule = int (*)(void*);
struct Selector
{
    Schedule method;
    int adjustment;
};
struct Selectors
{
    Selector* data;
    s64 capacity;
    s64 grow;
    int count;
};
struct ClassInfo
{
    const char* name;
    void* map;
};

extern "C" Tree g_StringPool_1657893A8;
extern "C" Selectors g_Selectors_165DB1718;
extern "C" ClassInfo* g_Classes_165DB00D8;
extern "C" int g_CombatantClass_14172B818;
extern "C" int AddClass_140D855A0();
extern "C" const char* Intern_14047BDA0(Tree*, const char*);
extern "C" void InsertSchedule_1401B4CB0(void*, const char*, const int&);
extern "C" byte g_ScheduleNames_165DB15C0[];
extern "C" void AddName_1401E97E0(void*, const char* const&);
extern "C" int Snipe_140EF3FA0(void*);
extern "C" int MoveToSquadAssignedNode_140EF3D40(void*);
extern "C" int CombatNewEnemy_140EF3B50(void*);
extern "C" int CombatOccludedEnemy_140EF3E40(void*);
extern "C" int EnemyNotAttackable_140EF40E0(void*);

static DECOMP_NOINLINE int AddSelector_140F36E20(Selectors*, Selector value)
{
    using namespace ScriptClasses;
    Selectors& list = g_Selectors_165DB1718;
    int index = list.count;
    s64 required = index + 1;
    s64 capacity = list.capacity;
    if (required - capacity > 0 && list.grow >= 0)
    {
        if (list.grow)
            capacity = (1 + (required - 1) / list.grow) * list.grow;
        else
        {
            if (!capacity)
                capacity = 2;
            while (capacity < required)
                capacity *= 2;
        }
        if (capacity < required)
        {
            if (!capacity && required < 0)
                capacity = -1;
            else
                while (capacity < required)
                    capacity = (capacity + required) / 2;
        }
        list.capacity = capacity;
        if (list.data)
        {
            if (!g_pMemAlloc)
                g_pMemAlloc = CreateGlobalMemAlloc();
            list.data = static_cast<Selector*>(g_pMemAlloc->Realloc(list.data, list.capacity * sizeof(Selector)));
        }
        else
        {
            size_t bytes = list.capacity * sizeof(Selector);
            if (!g_pMemAlloc)
                g_pMemAlloc = CreateGlobalMemAlloc();
            list.data = static_cast<Selector*>(g_pMemAlloc->Alloc(bytes));
        }
    }
    ++list.count;
    list.data[index] = value;
    return index;
}

static FORCEINLINE const char* Lookup(Tree& pool, const char* name)
{
    u16 index = Find_140480FF0(&pool, name);
    if (index < u16(pool.capacity) && index <= pool.last && At_140481D30(&pool, index)->left != index)
        return (const char*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)pool.nodes[index].item));
    return nullptr;
}

static FORCEINLINE void AddName(const char* name)
{
    const char* text = Lookup(g_StringPool_1657893A8, name);
    const char* value = text && *text ? text : nullptr;
    AddName_1401E97E0(g_ScheduleNames_165DB15C0, value);
}

static FORCEINLINE void Register(ClassInfo& info, const char* name, Schedule method)
{
    Selector value = {method, 0};
    int index = AddSelector_140F36E20(&g_Selectors_165DB1718, value);
    Intern_14047BDA0(&g_StringPool_1657893A8, name);
    int id = index;
    InsertSchedule_1401B4CB0(info.map, name, id);
}
}

// @decomp va=0x140ef2b20 symbol=RegisterCombatSchedules_140EF2B20 status=cleaned name=RegisterCombatSchedules subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void RegisterCombatSchedules_140EF2B20()
{
    g_Selectors_165DB1718.count = 0;
    g_CombatantClass_14172B818 = AddClass_140D855A0();
    ClassInfo& info = g_Classes_165DB00D8[g_CombatantClass_14172B818];
    Tree& pool = g_StringPool_1657893A8;
    const char* text = Lookup(pool, "CAI_Combatant");
    if (!text || !*text)
        text = nullptr;
    info.name = text;
    if (!text)
    {
        text = Intern_14047BDA0(&pool, "CAI_Combatant");
        info.name = text && *text ? text : nullptr;
    }
    Register(info, "SelectSchedule_Snipe", Snipe_140EF3FA0);
    AddName("SelectSchedule_Snipe");
    Register(info, "SelectSchedule_MoveToSquadAssignedNode", MoveToSquadAssignedNode_140EF3D40);
    AddName("SelectSchedule_MoveToSquadAssignedNode");
    Register(info, "SelectSchedule_CombatNewEnemy", CombatNewEnemy_140EF3B50);
    Register(info, "SelectSchedule_CombatOccludedEnemy", CombatOccludedEnemy_140EF3E40);
    Register(info, "SelectSchedule_EnemyNotAttackable", EnemyNotAttackable_140EF40E0);
}
} // namespace src_m2

// --- Merged from zqan_pending_event.cpp ---
namespace src_m3 {
// AI and nav: selects the ReactCloak schedule when an NPC has a pending cloak event.

namespace
{
struct Target
{
    struct Methods
    {
        void* slots[0x6d0 / 8];
        bool (*IsReady)(Target*, bool);
    }* methods;
};
struct NPC
{
    struct Methods
    {
        void* slots[0x3f8 / 8];
        Target* (*GetTarget)(NPC*);
    }* methods;
    byte base[0x5a3c - 8];
    uint32 pendingEvents;
    byte state[0x5f18 - 0x5a40];
    int eventTick;
};
struct FrameState
{
    byte base[0x10];
    int tick;
};
}
extern FrameState* g_eventFrameState;

// @decomp va=0x140edc3b0 symbol=SelectSchedule_ReactCloak_140EDC3B0 status=cleaned name=SelectSchedule_ReactCloak subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectSchedule_ReactCloak_140EDC3B0(NPC* self)
{
    const uint32 events = self->pendingEvents;
    if (static_cast<byte>(events >> 3) & 1)
    {
        const FrameState* frame = g_eventFrameState;
        self->pendingEvents = events & ~8u;
        const int tick = frame->tick;
        _ReadWriteBarrier();
        const NPC::Methods* methods = self->methods;
        self->eventTick = tick;
        Target* target = methods->GetTarget(self);
        if (target && target->methods->IsReady(target, true))
            return 93;
        return 92;
    }
    return 0;
}
} // namespace src_m3

// --- Merged from zqan_position_history.cpp ---
namespace src_m4 {
// Server AI navigation: records a timestamped NPC position history entry.

namespace
{
struct Vector
{
    float x, y, z;
    void Copy(const Vector& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
    }
};
struct Record
{
    Vector point;
    float expiration;
    int type;
    int id;
};
struct History
{
    byte pad[0x1158];
    Record entries[32];
    int index;
};
struct Globals
{
    byte reserved[16];
    float curtime;
};
struct Setting
{
    byte pad[0x6c];
    int value;
};
extern "C" Globals* __restrict gpGlobals_14D4EC368;
extern "C" Setting* g_setting_1427BCF38;
}

// @decomp va=0x140f1ce90 symbol=RecordPosition_140F1CE90 status=cleaned name=RecordPosition subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void RecordPosition_140F1CE90(History* history, const Vector& point, int type, int id)
{
    if (g_setting_1427BCF38->value)
        return;
    history->entries[history->index].point.Copy(point);
    history->entries[history->index].type = type;
    history->entries[history->index].id = id;
    history->entries[history->index].expiration = gpGlobals_14D4EC368->curtime + 120.0f;
    if (--history->index < 0)
        history->index = 31;
}
} // namespace src_m4

// --- Merged from zqan_run_schedule_selector.cpp ---
namespace src_m5 {
// Server AI: dispatches a schedule selector callback and logs non-silent selections.

namespace
{
struct __multiple_inheritance SelectorOwner;
using Callback = int (SelectorOwner::*)();
struct ScheduleSelector
{
    uint64 selection;
    byte state[4];
    bool silent;
    byte pad[3];
    int index;
};
struct NPC
{
    byte base[0x6408];
    int lastSelection;
    unsigned selectedAt[3];
    uint64 selections[3];
};
struct FrameState
{
    byte base[0x10];
    unsigned tickBits;
};
}
extern const Callback* g_scheduleCallbacks;
extern FrameState* g_eventFrameState;

static FORCEINLINE void PushSelection(NPC* self, uint64 const* selection)
{
    const int index = (self->lastSelection + 1) % 3;
    const FrameState* frame = g_eventFrameState;
    self->lastSelection = index;
    self->selectedAt[index] = frame->tickBits;
    self->selections[index] = *selection;
}

// @decomp va=0x140edd0b0 symbol=RunScheduleSelector status=cleaned name=RunScheduleSelector subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int RunScheduleSelector(NPC* self, const ScheduleSelector* selector)
{
    const Callback callback = g_scheduleCallbacks[selector->index];
    const int schedule = (reinterpret_cast<SelectorOwner*>(self)->*callback)();
    if (schedule && !selector->silent)
        PushSelection(self, &selector->selection);
    return schedule;
}
} // namespace src_m5

// --- Merged from zqnt_activity.cpp ---
namespace src_m6 {
namespace
{
struct Header
{
    byte pad[0xc0];
    int sequenceCount;
    int sequenceOffset;
};
struct VirtualModel
{
    struct Sequence
    {
        void* group;
        void* descriptor;
        void* data;
    };
    byte pad[8];
    Sequence* sequences;
    byte pad2[16];
    int count;
};
struct Studio
{
    byte pad[8];
    Header* header;
    VirtualModel* model;
    byte pad2[0x858 - 0x18];
    void* mapping;
};
struct ModelInfo
{
    struct Methods
    {
        void* reserved;
        void* (*GetModel)(ModelInfo*, int);
    }* methods;
};
struct NPC
{
    byte pad[0xde];
    short model;
    byte pad2[0xfd8 - 0xe0];
    Studio* studio;
    byte pad3[0x5ac8 - 0xfe0];
    int seed;
    byte pad4[4];
    unsigned short modifiers[36];
    long long modifierCount;
    int idleSequence, moveSequence;
};
extern "C" ModelInfo* g_Models_14D4EC360;
extern "C" int g_Version_141724334;
extern "C" byte g_Random_14241D000[];
extern "C" int Translate_140E96610(NPC*, int, void*);
extern "C" int SpecialSequence_140ED6560(NPC*);
extern "C" int SelectSequence_140B4C6F0(NPC*, int, unsigned short*, int);
extern "C" void LockStudio_140B4F170(NPC*);
extern "C" bool HasSequences_14033D9C0(Studio*);
extern "C" int GetVersion_14033DF50(Studio*);
extern "C" void SetVersion_14033E070(Studio*, int);
extern "C" int CountSequences_1401D1F60(Studio*);
extern "C" int IndexSequence_140B40390(Studio*, int);
extern "C" void IndexActivity_140B401B0(void*);
extern "C" void* CreateMapping_14033EC70(Studio*);
extern "C" int SelectWeighted_140B40E30(void*, void*, void*, void*, Studio*, int, unsigned short*, int, int);

DECOMP_NOINLINE int SelectSeeded_140B407C0(NPC*, void*, Studio* studio, int activity, unsigned short* modifiers, int count, int seed)
{
    if (!studio || !HasSequences_14033D9C0(studio))
        return -1;
    if (GetVersion_14033DF50(studio) < g_Version_141724334 && HasSequences_14033D9C0(studio))
    {
        for (int i = 0; i < CountSequences_1401D1F60(studio); ++i)
        {
            VirtualModel* model = studio->model;
            if (model ? (i >= model->count || !model->sequences[i].descriptor) : i >= studio->header->sequenceCount)
                continue;
            int fallback = IndexSequence_140B40390(studio, i);
            void* descriptor;
            if (studio->model)
                descriptor = studio->model->sequences[i].descriptor;
            else
            {
                Header* h = studio->header;
                int index = unsigned(i) < unsigned(h->sequenceCount) ? i : fallback;
                descriptor = reinterpret_cast<byte*>(h) + h->sequenceOffset + 0xd0 * index;
            }
            IndexActivity_140B401B0(descriptor);
        }
        SetVersion_14033E070(studio, g_Version_141724334);
    }
    if (!studio->mapping)
        studio->mapping = CreateMapping_14033EC70(studio);
    return SelectWeighted_140B40E30(studio->mapping, nullptr, g_Random_14241D000, nullptr, studio,
                                    activity, modifiers, count, seed);
}

FORCEINLINE int Select(NPC* npc, long long count, unsigned short* modifiers, int activity, int seed)
{
    if (seed == -1)
        return SelectSequence_140B4C6F0(npc, activity, modifiers, int(count));
    if (!npc->studio && g_Models_14D4EC360->methods->GetModel(g_Models_14D4EC360, npc->model))
        LockStudio_140B4F170(npc);
    Studio* studio = npc->studio;
    return SelectSeeded_140B407C0(npc, nullptr, studio && studio->header ? studio : nullptr, activity, modifiers, int(count), seed);
}
}

// @decomp va=0x140e96bc0 symbol=ResolveActivity_140E96BC0 status=cleaned name=ResolveActivity subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ResolveActivity_140E96BC0(NPC* npc, int activity, int* seq, int* translated, void* context)
{
    *seq = -1;
    *translated = Translate_140E96610(npc, activity, context);
    if (activity == 43)
        *seq = SpecialSequence_140ED6560(npc);
    else if (npc->idleSequence != -1 && activity >= 1 && activity <= 5)
        *seq = npc->idleSequence;
    else if (npc->moveSequence != -1 && activity == 44)
        *seq = npc->moveSequence;
    if (*seq == -1)
    {
        auto* modifiers = npc->modifiers;
        int seed = npc->seed;
        int selected = *translated;
        long long count = npc->modifierCount;
        *seq = Select(npc, count, modifiers, selected, seed);
        if (*seq == -1)
        {
            if (*translated == 20)
            {
                *translated = 11;
                *seq = SelectSequence_140B4C6F0(npc, *translated, npc->modifiers, int(npc->modifierCount));
            }
            if (*translated >= 37 && *translated <= 42)
            {
                *translated = Translate_140E96610(npc, 20, context);
                *seq = SelectSequence_140B4C6F0(npc, *translated, npc->modifiers, int(npc->modifierCount));
            }
        }
        if (*seq == -1)
            *seq = 0;
    }
    npc->seed = -1;
}
} // namespace src_m6

// --- Merged from zqnt_destroy.cpp ---
namespace src_m7 {
namespace
{
struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
struct List
{
    void* data;
    long long capacity, growth;
    int count;

    __forceinline void Purge()
    {
        if (growth >= 0)
        {
            if (data)
            {
                if (!g_MemAlloc_14D40B538)
                    g_MemAlloc_14D40B538 = CreateAllocator_140462930();
                g_MemAlloc_14D40B538->methods->Free(g_MemAlloc_14D40B538, data);
                data = nullptr;
            }
            capacity = 0;
        }
    }

    __forceinline void Destroy()
    {
        count = 0;
        Purge();
        Purge();
    }

    __forceinline void PurgeOwned()
    {
        if (growth >= 0)
        {
            void* storage = data;
            if (storage)
            {
                if (!g_MemAlloc_14D40B538)
                {
                    g_MemAlloc_14D40B538 = CreateAllocator_140462930();
                    storage = data;
                }
                g_MemAlloc_14D40B538->methods->Free(g_MemAlloc_14D40B538, storage);
                data = nullptr;
            }
            capacity = 0;
        }
    }

    __forceinline void DestroyOwned()
    {
        count = 0;
        PurgeOwned();
        PurgeOwned();
    }
};
struct Component
{
    struct Methods
    {
        void* pad;
        void (*Destroy)(Component*, int);
    }* methods;
};
__forceinline void Release(Component* p)
{
    if (p)
        p->methods->Destroy(p, 1);
}
struct Output { byte data[40]; };
struct ScriptObject { unsigned type; unsigned pad; void* value; };
struct NPC
{
    void* methods;
    byte pad[0x5900 - 8];
    void* lastWeapon;
    byte pad2[0x5960 - 0x5908];
    void* methods2;
    void* methods3;
    byte pad3[7];
    bool spottable;
    byte pad4[0x5a10 - 0x5978];
    List behaviors;
    byte pad5[0x5b18 - 0x5a30];
    void* schedule;
    byte pad6[0x5b48 - 0x5b20];
    Component* senses;
    byte pad7[0x5ba8 - 0x5b50];
    List squadEnemyQueue;
    byte pad8[0x5c08 - 0x5bc8];
    List unreachable;
    Component* navigator;
    Component* localNavigator;
    Component* pathfinder;
    Component* moveProbe;
    Component* motor;
    byte pad9[0x5cc0 - 0x5c50];
    ScriptObject script;
    Component* enemies;
    byte pad10[0x5db0 - 0x5cd8];
    struct Squad* squad;
    byte pad11[0x5e08 - 0x5db8];
    Component* tactics;
    byte pad12[0x5e20 - 0x5e10];
    void** regulatorMethods;
    byte pad13[0x5fe0 - 0x5e28];
    Output OnDamaged;
    Output OnFoundEnemy;
    Output OnSeeEnemy;
    Output OnCantSeeEnemy;
    Output OnNoticePotentialEnemy;
    Output OnGainEnemyLOS;
    Output OnLostEnemyLOS;
    Output OnLostEnemy;
    Output OnFoundPlayer;
    Output OnLostPlayerLOS;
    Output OnLostPlayer;
    Output OnHearPlayer;
    Output OnHearCombat;
    Output OnSleep;
    Output OnWake;
    Output OnStateChange;
    Output OnFailedToPath;
    Output OnEnterGoalRadius;
    Output OnFinishedAssault;
    Output OnSawCorpse;
    Output OnGiveWeapon;
    Output OnTakeWeapon;
    Output OnSpecialAttack;
    Output OnScheduleChange;
    Output OnSyncedMeleeBegin;
    List queuedOutput;
    byte pad14[0x6610 - 0x63e8];
    void* lockMethods;
    byte pad15[8];
    byte lock[40];
};
struct VM { byte pad[0x60]; byte* shared; };
struct ScriptSystem { void* methods; VM* vm; };
struct Node { NPC* npc; long long prev, next; };
struct Manager
{
    byte lock[0x48];
    NPC** items;
    byte pad[16];
    int count;

    __forceinline int Find(NPC* npc) const
    {
        for (int i = 0; i < count; ++i)
            if (items[i] == npc)
                return i;
        return -1;
    }
};
extern "C" void* g_NPC_1415983F8[];
extern "C" void* g_Interface_141592788[];
extern "C" void* g_Sink_141596DB8[];
extern "C" void* g_Lock_1413AA328[];
extern "C" void* g_Regulator_141510548[];
extern "C" void* g_Character_14150EED8[];
struct SpottableList { Node* data; unsigned long long capacity; long long grow, first, last, free, count, used, highest; };
extern "C" SpottableList g_Spottables_1423A2A50;

extern "C" Manager g_Manager_165789460;
extern "C" ScriptSystem* g_Script_14D4EA680;
extern "C" void ReleaseScript_140B34440(void*, ScriptObject*);
extern "C" void DestroyOutput_140D0D0C0(Output*);
extern "C" void ClearInventory_140CD4580(NPC*);
extern "C" void DestroyCharacter_140CC5120(NPC*);
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" __declspec(dllimport) void DeleteCriticalSection(void*);

static DECOMP_NOINLINE void Unlink_140D29920(SpottableList*, long long index)
{
    if (static_cast<unsigned long long>(index) >= g_Spottables_1423A2A50.capacity || index > g_Spottables_1423A2A50.highest)
        return;
    Node& node = g_Spottables_1423A2A50.data[index];
    if (node.prev == index)
        return;
    if (node.prev != -1)
        g_Spottables_1423A2A50.data[node.prev].next = node.next;
    else
        g_Spottables_1423A2A50.first = node.next;
    if (node.next != -1)
        g_Spottables_1423A2A50.data[node.next].prev = node.prev;
    else
        g_Spottables_1423A2A50.last = node.prev;
    node.prev = node.next = index;
    --g_Spottables_1423A2A50.count;
}
}

// @decomp va=0x140eb8230 symbol=DestroyBaseNPC_140EB8230 status=cleaned name=DestroyBaseNPC subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void DestroyBaseNPC_140EB8230(NPC* npc)
{
    npc->methods = g_NPC_1415983F8;
    npc->methods2 = g_Interface_141592788;
    npc->methods3 = g_Sink_141596DB8;
    if (npc->spottable)
    {
        long long index = g_Spottables_1423A2A50.first;
        while (index != -1 && g_Spottables_1423A2A50.data[index].npc != npc)
            index = g_Spottables_1423A2A50.data[index].next;
        if (index != -1)
        {
            Unlink_140D29920(&g_Spottables_1423A2A50, index);
            u64 wordOffset;
            _addcarry_u64(0, index * (sizeof(Node) / sizeof(u64)), 0, &wordOffset);
            u64 head;
            _addcarry_u64(0, g_Spottables_1423A2A50.free, 0, &head);
            u64 addr;
            _addcarry_u64(0, reinterpret_cast<u64>(g_Spottables_1423A2A50.data), 0, &addr);
            reinterpret_cast<Node*>(addr + wordOffset * sizeof(u64))->next = head;
            g_Spottables_1423A2A50.free = index;
        }
    }
    Manager& manager = g_Manager_165789460;
    EnterCriticalSection(manager.lock);
    int i = manager.Find(npc);
    if (i != -1 && manager.count > 0)
    {
        if (i != manager.count - 1)
            manager.items[i] = manager.items[manager.count - 1];
        --manager.count;
    }
    LeaveCriticalSection(manager.lock);
    if (npc->script.type & 0x8000000)
        ReleaseScript_140B34440(g_Script_14D4EA680->vm->shared + 0x4050, &npc->script);
    npc->script.value = nullptr;
    npc->script.type = 0x1000001;
    _ReadWriteBarrier();
    Release(npc->enemies);
    Release(npc->pathfinder);
    Release(npc->navigator);
    Release(npc->motor);
    Release(npc->localNavigator);
    Release(npc->moveProbe);
    Release(npc->senses);
    Release(npc->tactics);
    npc->lockMethods = g_Lock_1413AA328;
    DeleteCriticalSection(npc->lock);
    npc->queuedOutput.Destroy();
    DestroyOutput_140D0D0C0(&npc->OnSyncedMeleeBegin);
    DestroyOutput_140D0D0C0(&npc->OnScheduleChange);
    DestroyOutput_140D0D0C0(&npc->OnSpecialAttack);
    DestroyOutput_140D0D0C0(&npc->OnTakeWeapon);
    DestroyOutput_140D0D0C0(&npc->OnGiveWeapon);
    DestroyOutput_140D0D0C0(&npc->OnSawCorpse);
    DestroyOutput_140D0D0C0(&npc->OnFinishedAssault);
    DestroyOutput_140D0D0C0(&npc->OnEnterGoalRadius);
    DestroyOutput_140D0D0C0(&npc->OnFailedToPath);
    DestroyOutput_140D0D0C0(&npc->OnStateChange);
    DestroyOutput_140D0D0C0(&npc->OnWake);
    DestroyOutput_140D0D0C0(&npc->OnSleep);
    DestroyOutput_140D0D0C0(&npc->OnHearCombat);
    DestroyOutput_140D0D0C0(&npc->OnHearPlayer);
    DestroyOutput_140D0D0C0(&npc->OnLostPlayer);
    DestroyOutput_140D0D0C0(&npc->OnLostPlayerLOS);
    DestroyOutput_140D0D0C0(&npc->OnFoundPlayer);
    DestroyOutput_140D0D0C0(&npc->OnLostEnemy);
    DestroyOutput_140D0D0C0(&npc->OnLostEnemyLOS);
    DestroyOutput_140D0D0C0(&npc->OnGainEnemyLOS);
    DestroyOutput_140D0D0C0(&npc->OnNoticePotentialEnemy);
    DestroyOutput_140D0D0C0(&npc->OnCantSeeEnemy);
    DestroyOutput_140D0D0C0(&npc->OnSeeEnemy);
    DestroyOutput_140D0D0C0(&npc->OnFoundEnemy);
    DestroyOutput_140D0D0C0(&npc->OnDamaged);
    npc->regulatorMethods = g_Regulator_141510548;
    _ReadWriteBarrier();
    npc->squad = nullptr;
    npc->unreachable.DestroyOwned();
    npc->squadEnemyQueue.Destroy();
    npc->schedule = nullptr;
    npc->behaviors.Destroy();
    npc->methods = g_Character_14150EED8;
    ClearInventory_140CD4580(npc);
    npc->lastWeapon = nullptr;
    DestroyCharacter_140CC5120(npc);
}
} // namespace src_m7
