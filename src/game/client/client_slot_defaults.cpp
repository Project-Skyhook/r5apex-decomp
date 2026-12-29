// @decomp-flags /volatile:iso
#include "mathlib/vector.h"
#include <utility>

// ---------------------------------------------------------------------------
// Source Engine client state helpers: default slot, slot list, and motion initialization.
// ---------------------------------------------------------------------------

extern "C" const u8 g_clientTable_141424C20[];
extern "C" const u8 g_clientTable_14142B240[];
extern "C" const u8 g_clientTable_1414589D0[];
extern "C" const u8 g_clientTable_141458D60[];
extern "C" Vector g_defaultVector_167215060;

namespace
{
struct ClientState
{
    const u8* table;
    int handle;
    const u8* secondary;
    u16 index;
    u64 data[4];
    u8 reserved40[0x10];
    u64 link;
    u8 reserved58[0xc8];
    u64 handles[5];
    u8 reserved148[0x240];
    u64 context;
    u8 reserved390[8];
    u8 active;
    float scale;
};

#pragma pack(push, 4)
struct ClientSlot
{
    const u8* table;
    u8 active;
    u8 padding[7];
    u64 data;
    u8 enabled;
    u64 values[3];
    u32 reserved;
};
#pragma pack(pop)

struct ClientSlotList
{
    const u8* table;
    u64 data;
    int type;
    int reserved;
    ClientSlot slots[7];
    u32 count;
    u32 mask;
    u64 storage;
};
static_assert(sizeof(ClientSlot) == 0x38, "Client slot stride");
static_assert(offsetof(ClientSlotList, slots) == 0x18, "Client slot offset");

static FORCEINLINE void InitSlot(volatile ClientSlot& slot)
{
    slot.table = g_clientTable_141458D60;
    slot.active = 0;
    slot.data = 0;
    slot.enabled = 0;
    slot.values[2] = 0;
    slot.values[1] = 0;
    slot.values[0] = 0;
}

template<size_t... I>
static FORCEINLINE void InitSlots(volatile ClientSlot* slots, std::index_sequence<I...>*)
{
    int unused[] = { (InitSlot(slots[I]), 0)... };
    (void)unused;
}

struct ClientMotion
{
    u8 base[0x3adc];
    int handle;
    u8 active;
    Vector vectors[3];
    int state;
    float time;
    u16 flags;
    int count;
    float weight;
    float lastTime;
    int index;
};

static FORCEINLINE void ResetVector(Vector& vec)
{
    vec.x = g_defaultVector_167215060.x;
    vec.y = g_defaultVector_167215060.y;
    vec.z = g_defaultVector_167215060.z;
}
}

// @decomp va=0x140769830 symbol=ClientState_InitDefaults status=cleaned name=ClientState_InitDefaults subsys=client_entities
extern "C" DECOMP_NOINLINE ClientState* ClientState_InitDefaults(ClientState* self)
{
    volatile ClientState& s = *self;
    s.handle = -1;
    s.table = g_clientTable_141424C20;
    s.secondary = g_clientTable_14142B240;
    s.handles[0] = ~u64(0);
    s.handles[1] = ~u64(0);
    s.handles[2] = ~u64(0);
    s.handles[3] = ~u64(0);
    s.handles[4] = ~u64(0);
    s.data[0] = 0;
    s.data[1] = 0;
    s.data[2] = 0;
    s.index = 0xffff;
    s.link = 0;
    s.context = 0;
    s.active = 0;
    s.data[3] = 0;
    s.scale = 1.0f;
    return self;
}

// @decomp va=0x140898b10 symbol=ClientSlotList_Init status=cleaned name=ClientSlotList_Init subsys=client_entities
extern "C" DECOMP_NOINLINE ClientSlotList* ClientSlotList_Init(ClientSlotList* self)
{
    volatile ClientSlotList& s = *self;
    s.type = 10;
    s.table = g_clientTable_1414589D0;
    s.data = 0;
    InitSlots(s.slots, static_cast<std::make_index_sequence<7>*>(nullptr));
    s.mask = 15;
    s.storage = 0;
    s.count = 0;
    return self;
}

// @decomp va=0x140868f80 symbol=ClientMotion_Reset status=cleaned name=ClientMotion_Reset subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientMotion_Reset(ClientMotion* self)
{
    self->handle = -1;
    self->active = 0;
    ResetVector(self->vectors[0]);
    ResetVector(self->vectors[1]);
    ResetVector(self->vectors[2]);
    self->state = 0;
    self->time = -1.0f;
    self->flags = 0;
    self->count = 0;
    self->weight = 0.5f;
    self->lastTime = -1.0f;
    self->index = 0;
}
