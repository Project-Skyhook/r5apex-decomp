// Shared combat: initializes a combat entity and registers it in global lists.
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientCombatSpawn
{
struct CombatEntity
{
    void* methods;
    u32 handle, reserved;
    void* renderable;
    void* networkable;
    void* thinkable;
    void* unknown;
    byte data[0x1330 - 0x30];
    volatile int index;
};
struct CombatEntityVector
{
    CombatEntity** entries;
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
extern "C" CombatEntityVector g_CombatEntities_16570D728;
extern "C" byte g_Methods_1414AEE70[], g_Render_1414B1CB8[], g_Network_1414AA0E8[];
extern "C" byte g_Think_1414A98C8[], g_Unknown_1414AE438[];
extern "C" void InitBase_1405EB5A0(CombatEntity*);
extern "C" Allocator* g_Allocator_14D40B538;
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

static FORCEINLINE void Grow(CombatEntityVector& list, s64 extra)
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
        list.entries = static_cast<CombatEntity**>(Memory()->Realloc(list.entries, list.capacity * sizeof(CombatEntity*)));
    else
    {
        size_t bytes = list.capacity * sizeof(CombatEntity*);
        list.entries = static_cast<CombatEntity**>(Memory()->Alloc(bytes));
    }
}

extern "C" CombatEntityVector g_All_16434DC40;
extern "C" void Append_1401E97E0(CombatEntityVector*, CombatEntity* const*);

static FORCEINLINE int Find(const CombatEntityVector& list, CombatEntity* entity)
{
    for (int i = 0; i < list.count; ++i)
        if (list.entries[i] == entity)
            return i;
    return -1;
}

// @decomp va=0x1409c8d90 symbol=InitCombatEntity_1409C8D90 status=cleaned name=InitCombatEntity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE CombatEntity* InitCombatEntity_1409C8D90(CombatEntity* self)
{
    InitBase_1405EB5A0(self);
    self->methods = g_Methods_1414AEE70;
    self->renderable = g_Render_1414B1CB8;
    self->networkable = g_Network_1414AA0E8;
    self->thinkable = g_Think_1414A98C8;
    self->unknown = g_Unknown_1414AE438;
    self->index = -1;
    if (Find(g_All_16434DC40, self) == -1)
    {
        CombatEntity* member = self;
        Append_1401E97E0(&g_All_16434DC40, &member);
    }
    CombatEntityVector& list = g_CombatEntities_16570D728;
    int index = list.count;
    u64 difference;
    _subborrow_u64(0, u64(s64(index + 1)), u64(list.capacity), &difference);
    s64 extra = s64(difference);
    if (extra > 0)
        Grow(list, extra);
    ++list.count;
    list.entries[index] = self;
    return self;
}
}
