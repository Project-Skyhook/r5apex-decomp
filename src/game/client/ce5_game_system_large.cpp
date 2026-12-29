#include "tier0/platform.h"
#include <intrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: AddGameSystem.
// ---------------------------------------------------------------------------

namespace ClientGameSystemSpawn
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
extern "C" SystemVector g_Systems_142319240;
extern "C" SystemVector g_FrameSystems_1422E4E38;
extern "C" byte g_SystemType_1428895E0[];
extern "C" byte g_FrameType_142889530[];
extern "C" void* RuntimeCast_14119FA5C(GameSystem*, int, void*, void*, int);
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

static FORCEINLINE void Grow(SystemVector& list, s64 extra)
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
        list.entries = static_cast<GameSystem**>(Memory()->Realloc(list.entries, list.capacity * sizeof(GameSystem*)));
    else
    {
        size_t bytes = list.capacity * sizeof(GameSystem*);
        list.entries = static_cast<GameSystem**>(Memory()->Alloc(bytes));
    }
}

static FORCEINLINE void Append(SystemVector& list, GameSystem* system)
{
    int index = list.count;
    u64 difference;
    _subborrow_u64(0, u64(s64(index + 1)), u64(list.capacity), &difference);
    s64 extra = s64(difference);
    if (extra > 0)
        Grow(list, extra);
    ++list.count;
    list.entries[index] = system;
}

// @decomp va=0x14083b150 symbol=AddGameSystem_14083B150 status=cleaned name=AddGameSystem subsys=client_entities
extern "C" DECOMP_NOINLINE void AddGameSystem_14083B150(GameSystem* system)
{
    Append(g_Systems_142319240, system);
    if (RuntimeCast_14119FA5C(system, 0, g_SystemType_1428895E0, g_FrameType_142889530, 0))
        Append(g_FrameSystems_1422E4E38, system);
}
}
