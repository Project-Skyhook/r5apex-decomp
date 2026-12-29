// @decomp-flags /fp:precise /sdl /GS- /d2SSAOptimizer-
// Server combat entity initialization and registration.
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerCombatState
{
struct CombatEntity
{
    void* methods;
    u32 handle, reserved;
    void* renderable;
    void* networkable;
    void* thinkable;
    void* unknown;
    byte data[0x1158 - 0x30];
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
extern "C" CombatEntityVector g_CombatEntities_165E4B878;
extern "C" byte g_Methods_1415A19D0[], g_Network_1415AB260[], g_Entry_1415AB278[], g_Slot_1415AB290[], g_State_1415A1090[];
extern "C" void InitBase_140CE3770(CombatEntity*, int);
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
        u64 result;
        _addcarry_u64(0, grow - previous % grow, previous, &result);
        return result;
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

struct Network
{
    void (**methods)(Network*, void*);
};
struct Globals { byte pad[0x78]; short* flags; };
extern "C" Globals* g_Globals_14D4EC368;
extern "C" float g_Vector_141F06DE0[];

template<typename T>
static FORCEINLINE T& Field(CombatEntity* self, int offset)
{
    return *reinterpret_cast<T*>(reinterpret_cast<byte*>(self) + offset);
}

template<typename T>
static FORCEINLINE void Initialize(T& value, T initial, size_t offset)
{
    value = initial;
    Network* state = reinterpret_cast<Network*>(reinterpret_cast<byte*>(&value) - offset);
    state->methods[0](state, &value);
}

static FORCEINLINE void Changed(CombatEntity* self)
{
    short index = Field<short>(self, 0x58);
    if (index != -1)
        _InterlockedOr16(g_Globals_14D4EC368->flags + 32 + index, 0x200);
}

template<typename T>
static FORCEINLINE void Set(CombatEntity* self, int offset, T value)
{
    if (Field<T>(self, offset) != value)
    {
        Changed(self);
        Field<T>(self, offset) = value;
    }
}

// @decomp va=0x140fd18c0 symbol=InitCombatEntity_140FD18C0 status=cleaned name=InitCombatEntity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE CombatEntity* InitCombatEntity_140FD18C0(CombatEntity* self)
{
    InitBase_140CE3770(self, 0);
    self->methods = g_Methods_1415A19D0;
    Field<void* volatile>(self, 0xb10) = g_Network_1415AB260;
    Initialize(Field<bool>(self, 0xb18), false, 8);
    Initialize(Field<int>(self, 0xb1c), 0, 12);
    Field<void* volatile>(self, 0xb38) = g_Entry_1415AB278;
    Field<void* volatile>(self, 0xb58) = g_Entry_1415AB278;
    Field<void* volatile>(self, 0xb78) = g_Entry_1415AB278;
    Field<void* volatile>(self, 0xb98) = g_Entry_1415AB278;
    Field<void* volatile>(self, 0xbb8) = g_Entry_1415AB278;
    Field<void* volatile>(self, 0xbd8) = g_Entry_1415AB278;
    Field<void* volatile>(self, 0xbf8) = g_Entry_1415AB278;
    Field<void* volatile>(self, 0xc18) = g_Entry_1415AB278;
    Field<void* volatile>(self, 0xc38) = g_Entry_1415AB278;
    Field<void* volatile>(self, 0xc58) = g_Entry_1415AB278;
    Field<void* volatile>(self, 0xc78) = g_Entry_1415AB278;
    Field<void* volatile>(self, 0xc98) = g_Entry_1415AB278;
    Field<void* volatile>(self, 0xcb8) = g_Entry_1415AB278;
    Field<void* volatile>(self, 0xcd8) = g_Entry_1415AB278;
    Field<void* volatile>(self, 0xcf8) = g_Entry_1415AB278;
    Field<void* volatile>(self, 0xd18) = g_Entry_1415AB278;
    int& field = Field<int>(self, 0xd3c);
    Network* n = reinterpret_cast<Network*>(reinterpret_cast<byte*>(&field) - 0x22c);
    auto methods = n->methods;
    field = 0;
    methods[0](n, &field);
    Initialize(Field<float>(self, 0xd40), 1.f, 0x230);
    Initialize(Field<int>(self, 0xd44), 0, 0x234);
    Field<int volatile>(self, 0xd48) = -1;
    Field<void* volatile>(self, 0xd50) = g_Slot_1415AB290;
    Field<int volatile>(self, 0xd58) = -1;
    Field<int volatile>(self, 0xd68) = 0;
    Field<void* volatile>(self, 0xd70) = g_Slot_1415AB290;
    Field<int volatile>(self, 0xd78) = -1;
    Field<int volatile>(self, 0xd88) = 0;
    Field<void* volatile>(self, 0xd90) = g_Slot_1415AB290;
    Field<int volatile>(self, 0xd98) = -1;
    Field<int volatile>(self, 0xda8) = 0;
    Field<void* volatile>(self, 0xdb0) = g_Slot_1415AB290;
    Field<int volatile>(self, 0xdb8) = -1;
    Field<int volatile>(self, 0xdc8) = 0;
    Field<void* volatile>(self, 0xdd0) = g_Slot_1415AB290;
    Field<int volatile>(self, 0xdd8) = -1;
    Field<int volatile>(self, 0xde8) = 0;
    Field<void* volatile>(self, 0xdf0) = g_Slot_1415AB290;
    Field<int volatile>(self, 0xdf8) = -1;
    Field<int volatile>(self, 0xe08) = 0;
    Field<void* volatile>(self, 0xe10) = g_Slot_1415AB290;
    Field<int volatile>(self, 0xe18) = -1;
    Field<int volatile>(self, 0xe28) = 0;
    Field<void* volatile>(self, 0xe30) = g_Slot_1415AB290;
    Field<int volatile>(self, 0xe38) = -1;
    Field<int volatile>(self, 0xe48) = 0;
    Field<int volatile>(self, 0xe54) = -1;
    Field<void* volatile>(self, 0xb10) = g_State_1415A1090;
    Field<s64 volatile>(self, 0xe64) = -1;
    Field<float volatile>(self, 0xe70) = 0.f;
    Field<float volatile>(self, 0xe78) = 0.f;
    _ReadWriteBarrier();
    Field<s64 volatile>(self, 0xf44) = 0;
    Field<void* volatile>(self, 0x1058) = &Field<byte>(self, 0x1078);
    Field<s64 volatile>(self, 0x1060) = 16;
    Field<s64 volatile>(self, 0x1068) = -1;
    Field<s64 volatile>(self, 0x1070) = 0;
    Field<s64 volatile>(self, 0x1138) = 0;
    Field<bool volatile>(self, 0x1144) = false;
    Set(self, 0xe60, 0);
    Set(self, 0xe6d, true);
    Set(self, 0xe70, 350.f);
    Set(self, 0xe78, 2.f);
    Set(self, 0xe7c, true);
    Changed(self);
    Field<float volatile>(self, 0xf44) = -1.f;
    _ReadWriteBarrier();
    Changed(self);
    Field<float>(self, 0xf48) = 1.f;
    Field<bool>(self, 0x1050) = true;
    Field<float>(self, 0x1148) = g_Vector_141F06DE0[0];
    Field<float>(self, 0x114c) = g_Vector_141F06DE0[1];
    Field<float>(self, 0x1150) = g_Vector_141F06DE0[2];
    Field<int>(self, 0x320) = 1;
    CombatEntityVector& list = g_CombatEntities_165E4B878;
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


