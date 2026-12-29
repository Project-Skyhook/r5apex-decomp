// @decomp-flags /volatile:iso
// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>

// --- Merged from zq2s_think_list.cpp ---
namespace src_m0 {
namespace
{
struct ThinkContext { byte pad[0x18]; int tick; int reserved; };
struct Entity
{
    void* methods;
    unsigned handle;
    byte pad[0x98 - 12];
    ThinkContext* contexts;
    byte gap[16];
    int count;
    byte gap2[16];
    int tick;
    byte gap3[0x230 - 0xc8];
    unsigned flags;
};
struct Entry { u16 index; int tick; };
struct List
{
    Entry* entries;
    s64 capacity;
    s64 growSize;
    int count;
};
struct Manager
{
    void* methods;
    u16 indices[0x10000];
    List list;
};
extern Manager manager_1423A8840;
extern void Remove_140D369B0(Manager*, int);

static DECOMP_NOINLINE int EarliestThink_140B5D060(Entity* entity)
{
    int next = entity->tick >= 0 ? entity->tick : -1;
    for (int i = 0; i < entity->count; ++i)
    {
        int tick = entity->contexts[i].tick;
        if (tick >= 0 && (tick < next || next == -1))
            next = tick;
    }
    return next;
}

struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void* Realloc(void*, size_t) = 0;
};
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_Allocator_14D40B538;
}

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

static FORCEINLINE void Grow(List& list, s64 extra)
{
    s64 grow = list.growSize;
    if (grow < 0)
        return;
    s64 needed = extra + list.capacity;
    s64 capacity = CalcCapacity(list.capacity, grow, needed);
    if (capacity < needed)
    {
        if (!capacity && needed < 0)
            --capacity;
        else
            while (capacity < needed)
                capacity = (capacity + needed) / 2;
    }
    list.capacity = capacity;
    if (list.entries)
        list.entries = static_cast<Entry*>(Memory()->Realloc(list.entries, list.capacity * sizeof(Entry)));
    else
    {
        size_t bytes = list.capacity * sizeof(Entry);
        list.entries = static_cast<Entry*>(Memory()->Alloc(bytes));
    }
}

}

// @decomp va=0x140d36a30 symbol=UpdateThinkList_140D36A30 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void UpdateThinkList_140D36A30(Manager*, Entity* entity)
{
    if (*reinterpret_cast<byte*>(&entity->flags) & 1 || entity->handle == 0xffffffff)
        return;
    int index = entity->handle & 65535;
    Manager& manager = manager_1423A8840;
    u32 active;
    _addcarry_u32(0, entity->flags >> 23, 0, &active);
    if ((entity->flags & 0xc00000) == 0xc00000)
    {
        Remove_140D369B0(&manager, index);
        return;
    }
    List& list = manager.list;
    if (manager.indices[unsigned(index)] == 0xffff)
    {
        int current = list.count;
        s64 extra = current + 1 - list.capacity;
        if (extra > 0)
            Grow(list, extra);
        ++list.count;
        manager.indices[index] = u16(current);
        list.entries[manager.indices[index]].index = u16(index);
        list.entries[manager.indices[index]].tick = 0;
        if (u8(entity->flags >> 23) & 1)
            list.entries[manager.indices[index]].tick = EarliestThink_140B5D060(entity);
    }
    else
    {
        u64 position;
        _addcarry_u64(0, manager.indices[unsigned(index)], 0, &position);
        if (u8(active) & 1)
            list.entries[position].tick = EarliestThink_140B5D060(entity);
        else
            list.entries[position].tick = 0;
    }
}
} // namespace src_m0

// --- Merged from zqnt_leveldown.cpp ---
namespace src_m1 {
namespace LevelShutdown
{
struct Allocator
{
    struct Methods { void* pad[5]; void (*Free)(Allocator*, void*); };
    Methods* methods;
};
extern Allocator* g_Allocator_14D40B538;
extern Allocator* GetAllocator_140462930();
struct List
{
    void* memory;
    __int64 capacity, growth;
    int size;
};
struct Buffer
{
    struct Owner { void* data; void (*Free)(Owner*, void*); };
    void* data;
    volatile __int64 size, unused;
    Owner* owner;
    void Reset()
    {
        if (data)
            owner->Free(owner, data);
        data = nullptr;
        size = 0;
    }
};
struct Entry { char pad[24]; unsigned short* flags; };
struct Manager { char pad[8]; int count; };
struct Globals { char pad[0x80]; Manager* manager; };
extern List g_Objects_142371A98;
extern void* g_Context_14D4ECC58;
extern void* g_Data_14D4E6F38;
extern char g_State_1427BCBE8[128], g_Owner_1427BCBB8;
extern bool g_Active_14D4ECC60, g_Loaded_168590DFA, g_Started_14D4E6FB8;
extern bool g_Processing_14D4E6F1B, g_Ready_14D40B3F9;
extern int g_Count_16950CFB8;
extern Buffer g_First_165D2CB40, g_Second_165D2CB60;
extern Entry g_Entries_142393940[2];
extern Globals* gpGlobals_14D4EC368;
extern void PreShutdown_14084BCE0(void*);
extern void Shutdown_140EFC2B0();
extern void Clear_140D36F60();
extern void Release_140D0DAC0();
extern void PostShutdown_1403CC638(void*);
extern void Cleanup_140D8EF70();
extern void Reset_140E5BC70(void*);
extern void Flush_14033F420(int);
extern void ResetManager_14033A620(Manager*);
}
using namespace LevelShutdown;

// @decomp va=0x140d585a0 symbol=ShutdownServerLevel status=cleaned name=CServerGameDLL::vfunc_8 subsys=server_and_world
extern "C" void ShutdownServerLevel(void*)
{
    for (int i = g_Objects_142371A98.size - 1; i >= 0; --i)
        PreShutdown_14084BCE0(static_cast<void**>(g_Objects_142371A98.memory)[i]);
    Shutdown_140EFC2B0();
    g_Context_14D4ECC58 = nullptr;
    Clear_140D36F60();
    Release_140D0DAC0();
    for (int i = g_Objects_142371A98.size - 1; i >= 0; --i)
        PostShutdown_1403CC638(static_cast<void**>(g_Objects_142371A98.memory)[i]);
    void* data = g_Data_14D4E6F38;
    if (data)
    {
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = GetAllocator_140462930();
        g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, data);
        g_Data_14D4E6F38 = nullptr;
    }
    Cleanup_140D8EF70();
    memset(g_State_1427BCBE8, 0, sizeof(g_State_1427BCBE8));
    Reset_140E5BC70(&g_Owner_1427BCBB8);
    if (g_Active_14D4ECC60)
    {
        g_First_165D2CB40.Reset();
        g_Second_165D2CB60.Reset();
    }
    g_Active_14D4ECC60 = false;
    g_Loaded_168590DFA = false;
    g_Count_16950CFB8 = 0;
    g_Started_14D4E6FB8 = false;
    for (Entry& entry : g_Entries_142393940)
        *entry.flags = 0;
    g_Processing_14D4E6F1B = false;
    Flush_14033F420(1);
    g_Ready_14D40B3F9 = false;
    Manager* manager = gpGlobals_14D4EC368->manager;
    if (manager && manager->count > 0)
        ResetManager_14033A620(manager);
}
} // namespace src_m1
