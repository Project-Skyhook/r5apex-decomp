// Client projectile initialization and registration.
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientProjectileSpawn
{
struct CombatEntity
{
    void* methods;
    u32 handle, reserved;
    void* renderable;
    void* networkable;
    void* thinkable;
    void* unknown;
    byte data[0x1328 - 0x30];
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
extern "C" CombatEntityVector g_CombatEntities_14233FEF8;
extern "C" byte g_Methods_1414ABAF8[], g_Render_1414B0DF0[], g_Network_1414A9900[];
extern "C" byte g_Think_1414AFF30[], g_Unknown_1414B1938[];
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

struct Clock
{
    virtual void Reserved() = 0;
    virtual int Tick() = 0;
};
struct Collision
{
    byte pad[0x28];
    int flags;
};
struct DistanceEntry { float distance; byte pad[12]; };

extern "C" float* g_Time_14171F448;
extern "C" Clock* g_Clock_14D415020;
extern "C" DistanceEntry g_Distances_1643F2B64[];
extern "C" void NotifyFlags_1407F12F0(Collision*);

template<typename T>
static FORCEINLINE T& Field(CombatEntity* self, int offset)
{
    return *reinterpret_cast<T*>(reinterpret_cast<byte*>(self) + offset);
}

// @decomp va=0x1409e3b30 symbol=InitCombatEntity_1409E3B30 status=cleaned name=InitCombatEntity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE CombatEntity* InitCombatEntity_1409E3B30(CombatEntity* self)
{
    InitBase_1405EB5A0(self);
    self->methods = g_Methods_1414ABAF8;
    self->renderable = g_Render_1414B0DF0;
    self->networkable = g_Network_1414A9900;
    self->thinkable = g_Think_1414AFF30;
    self->unknown = g_Unknown_1414B1938;
    self->index = -1;
    Field<u16>(self, 0x1528) = 0xffff;
    Field<void*>(self, 0x2508) = &Field<byte>(self, 0x2528);
    Field<volatile u64>(self, 0x2520) = 0;
    Field<volatile s64>(self, 0x2510) = 16;
    Field<volatile s64>(self, 0x2518) = -1;
    Field<volatile u64>(self, 0x2568) = 0;
    Field<volatile u64>(self, 0x2598) = 0x11cb22cb33cb4402ull;
    float* time = g_Time_14171F448;
    Field<volatile int>(self, 0x27dc) = 0;
    Field<volatile int>(self, 0x3b4) = 11;
    Field<volatile int>(self, 0x3b8) = 0x800;
    Field<volatile float>(self, 0x25d4) = -1.f;
    Field<volatile float>(self, 0x2788) = -1.f;
    float now = time[4];
    Field<int>(self, 0x1314) = 0;
    Field<float>(self, 0x24d0) = now;
    Field<float>(self, 0x1324) = now;
    Collision& collision = Field<Collision>(self, 0x458);
    int after = collision.flags | 0x1000;
    if (after != collision.flags)
    {
        int changed = collision.flags ^ after;
        collision.flags = after;
        if (changed & 0x80)
            NotifyFlags_1407F12F0(&collision);
    }
    CombatEntityVector& list = g_CombatEntities_14233FEF8;
    int index = list.count;
    s64 extra = s64(index + 1) - list.capacity;
    if (extra > 0)
        Grow(list, extra);
    ++list.count;
    list.entries[index] = self;
    Field<int>(self, 0x24e8) = g_Clock_14D415020->Tick();
    Field<bool>(self, 0x2504) = true;
    Field<float>(self, 0x804) = 1000000.f;
    g_Distances_1643F2B64[Field<u16>(self, 0x742)].distance = 1000000.f;
    return self;
}
}




