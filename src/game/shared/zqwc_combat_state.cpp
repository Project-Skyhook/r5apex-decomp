// Client combat entity initialization and registration.
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientCombatState
{
struct CombatEntity
{
    void* methods;
    u32 handle, reserved;
    void* renderable;
    void* networkable;
    void* thinkable;
    void* unknown;
    byte data[0x1000 - 0x30];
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
extern "C" CombatEntityVector g_CombatEntities_16570C600;
extern "C" byte g_Methods_1414AB310[], g_Render_1414B1B08[], g_Network_1414AEDA8[];
extern "C" byte g_Think_1414B1900[], g_Unknown_1414AED90[];
extern "C" void InitBase_1406161B0(CombatEntity*);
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

extern "C" byte g_State_1414BBAF8[], g_Entry_1414BBAE0[], g_Slot_1414BBAC8[];
extern "C" void* Clear_14119FFD0(void*, int, size_t);

template<typename T>
static FORCEINLINE T& Field(CombatEntity* self, int offset)
{
    return *reinterpret_cast<T*>(reinterpret_cast<byte*>(self) + offset);
}

// @decomp va=0x140a0e5a0 symbol=InitCombatEntity_140A0E5A0 status=cleaned name=InitCombatEntity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE CombatEntity* InitCombatEntity_140A0E5A0(CombatEntity* self)
{
    InitBase_1406161B0(self);
    self->methods = g_Methods_1414AB310;
    self->renderable = g_Render_1414B1B08;
    self->networkable = g_Network_1414AEDA8;
    self->thinkable = g_Think_1414B1900;
    self->unknown = g_Unknown_1414AED90;
    Field<void* volatile>(self, 0xa00) = g_State_1414BBAF8;
    Field<bool>(self, 0xa08) = false;
    Field<int>(self, 0xa0c) = 0;
    Field<void* volatile>(self, 0xa28) = g_Entry_1414BBAE0;
    Field<void* volatile>(self, 0xa48) = g_Entry_1414BBAE0;
    Field<void* volatile>(self, 0xa68) = g_Entry_1414BBAE0;
    Field<void* volatile>(self, 0xa88) = g_Entry_1414BBAE0;
    Field<void* volatile>(self, 0xaa8) = g_Entry_1414BBAE0;
    Field<void* volatile>(self, 0xac8) = g_Entry_1414BBAE0;
    Field<void* volatile>(self, 0xae8) = g_Entry_1414BBAE0;
    Field<void* volatile>(self, 0xb08) = g_Entry_1414BBAE0;
    Field<void* volatile>(self, 0xb28) = g_Entry_1414BBAE0;
    Field<void* volatile>(self, 0xb48) = g_Entry_1414BBAE0;
    Field<void* volatile>(self, 0xb68) = g_Entry_1414BBAE0;
    Field<void* volatile>(self, 0xb88) = g_Entry_1414BBAE0;
    Field<void* volatile>(self, 0xba8) = g_Entry_1414BBAE0;
    Field<void* volatile>(self, 0xbc8) = g_Entry_1414BBAE0;
    Field<void* volatile>(self, 0xbe8) = g_Entry_1414BBAE0;
    Field<void* volatile>(self, 0xc08) = g_Entry_1414BBAE0;
    Field<int volatile>(self, 0xc2c) = 0;
    Field<s64 volatile>(self, 0xc30) = 0x3f800000;
    Field<int volatile>(self, 0xc38) = -1;
    Field<void* volatile>(self, 0xc40) = g_Slot_1414BBAC8;
    Field<int volatile>(self, 0xc48) = -1;
    Field<void* volatile>(self, 0xc60) = g_Slot_1414BBAC8;
    Field<int volatile>(self, 0xc68) = -1;
    Field<void* volatile>(self, 0xc80) = g_Slot_1414BBAC8;
    Field<int volatile>(self, 0xc88) = -1;
    Field<void* volatile>(self, 0xca0) = g_Slot_1414BBAC8;
    Field<int volatile>(self, 0xca8) = -1;
    Field<void* volatile>(self, 0xcc0) = g_Slot_1414BBAC8;
    Field<int volatile>(self, 0xcc8) = -1;
    Field<void* volatile>(self, 0xce0) = g_Slot_1414BBAC8;
    Field<int volatile>(self, 0xce8) = -1;
    Field<void* volatile>(self, 0xd00) = g_Slot_1414BBAC8;
    Field<int volatile>(self, 0xd08) = -1;
    Field<void* volatile>(self, 0xd20) = g_Slot_1414BBAC8;
    Field<int volatile>(self, 0xd28) = -1;
    Field<int volatile>(self, 0xd44) = -1;
    Field<s64 volatile>(self, 0xd4c) = -1;
    Field<s64 volatile>(self, 0xe38) = 0;
    Field<int volatile>(self, 0xd48) = 0;
    Field<bool volatile>(self, 0xd55) = true;
    Field<float volatile>(self, 0xd58) = 350.f;
    Field<float volatile>(self, 0xd60) = 2.f;
    Field<bool volatile>(self, 0xd64) = true;
    Field<float volatile>(self, 0xe2c) = -1.f;
    Field<float volatile>(self, 0xe30) = 1.f;
    Clear_14119FFD0(&Field<byte>(self, 0xe40), 0, 0x1c0);
    CombatEntityVector& list = g_CombatEntities_16570C600;
    int index = list.count;
    u64 difference;
    _subborrow_u64(0, u64(s64(index + 1)), u64(list.capacity), &difference);
    s64 extra = s64(difference);
    if (extra > 0)
        Grow(list, extra);
    ++list.count;
    list.entries[index] = self;
    Field<bool>(self, 0x780) = true;
    return self;
}
}




