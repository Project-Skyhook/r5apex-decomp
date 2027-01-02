// @decomp-flags /d2SSAOptimizer-
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast

#include "tier0/platform.h"
#include <intrin.h>

namespace ParticleFloatField
{
struct DirtyList
{
    u8 reserved[0x40];
    volatile short flags[65536];
};

struct Server
{
    u8 reserved[0x78];
    DirtyList* dirty;
};

struct Entity;
extern "C" Server* g_Server_14D4EC368;

struct NetSlot48
{
    u64 pad00;     // +0x00
    s32 index;     // +0x08
    u8 pad0C[0x1C];
    Entity* owner; // +0x28
};
static_assert(sizeof(NetSlot48) == 0x30, "NetSlot48 size");

struct Entity
{
    u8 reserved[0x58];
    short index;
    u8 padding[0xB24 - 0x5A];
    s32 countB24;
    u8 padB28[0xB5C - 0xB28];
    s32 arrB5C[8];
    u8 padB7C[0xCFD - 0xB7C];
    volatile u8 suppressNotifications;
    u8 padCFE[0x11F8 - 0xCFE];
    NetSlot48 slots[9];
    u8 pad13A8[0x1404 - 0x13A8];
    // This setter views the word preceding the nine values as slot -1.
    f32 fieldWindow[10];
};
static_assert(offsetof(Entity, fieldWindow) == 0x1404, "Float field window");

extern "C" void Notify_140B5DFD0(Entity* self, int code);

// @decomp va=0x140b43930 size=130 status=cleaned symbol=Particle_SetNetFloat1408_140B43930 name=sub_140b43930 subsys=particles
extern "C" DECOMP_NOINLINE void Particle_SetNetFloat1408_140B43930(Entity* self, int index, f32 value)
{
    if (self->fieldWindow[1 + s64(index)] != value)
    {
        NetSlot48* slots = self->slots;
        s32 slotIdx = (index != -1) ? index : 0;
        short id = self->index;
        if (id != -1)
            _InterlockedOr16(&g_Server_14D4EC368->dirty->flags[id], 0x200);
        NetSlot48& slot = slots[slotIdx];
        slot.owner->fieldWindow[1 + s64(slot.index)] = value;
        Entity* owner = slot.owner;
        if (!owner->suppressNotifications)
            Notify_140B5DFD0(owner, 8);
    }
}
}
