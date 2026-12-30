// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>
#include <stddef.h>

namespace AnimationState
{
struct NetworkOwner
{
    void (**vtable)(NetworkOwner*, void*);
};

template<typename T, size_t OwnerOffset>
struct NetworkField
{
    T value;

    FORCEINLINE void Clear()
    {
        if (value != T(0))
        {
            NetworkOwner* network = reinterpret_cast<NetworkOwner*>(reinterpret_cast<u8*>(this) - OwnerOffset);
            network->vtable[0](network, this);
            value = T(0);
        }
    }
};

struct Owner
{
    u8 pad0[0x230];
    u32 flags230;
    u8 pad234[0x22C];
    u32 val460;
    u8 pad464[0x958];
    u32 flagsDBC;
    u8 padDC0[0x430];
    u32 layerCount;
    u8 pad11F4[0x489C];
    NetworkOwner network;
    u8 pad5A98[0x238];
    NetworkField<u8, 0x240> flag5CD0;
    u8 pad5CD1[3];
    NetworkField<float, 0x244> fl5CD4;
    NetworkField<u8, 0x248> flag5CD8;
    NetworkField<u8, 0x249> flag5CD9;
    u8 pad5CDA[6];
    NetworkField<u8, 0x250> flag5CE0;
    NetworkField<u8, 0x251> flag5CE1;
    u8 pad5CE2[2];
    NetworkField<float, 0x254> fl5CE4;
    NetworkField<u8, 0x258> flag5CE8;
    FORCEINLINE bool NeedsAbsolutePosition() const
    {
        return (flags230 & (1u << 11)) != 0;
    }
};

#pragma pack(push, 1)
struct State
{
    u8 initialized;
    u8 b1;
    u8 b2;
    u8 pad3[5];
    u8 b8;
    u8 pad9[0x0F];
    u8 b18;
    u8 pad19[7];
    u64 q20;
    u64 q28;
    u64 q30;
    u32 d38;
    u8 pad3C[4];
    u64 q40;
    u64 q48;
    u64 q50;
    u8 pad58[9];
    u8 b61;
    u8 pad62[2];
    u64 q64;
    float fl6C;
    u32 d70;
    u8 pad74[4];
    u32 d78;
    u32 d7C;
    u8 pad80[0x24];
    u32 dA4;
    u64 qA8;
    u8 bB0;
    u8 padB1[3];
    u32 dB4;
    u8 bB8;
    u8 padB9[3];
    u32 dBC;
    u8 bC0;
    u8 padC1[0x0F];
    u8 bD0;
    u8 padD1[0x0B];
    float flDC;
    u16 wE0;
    u16 slots[37];
    u32 d12C;
    u64 q130;
    u32 d138;
    u8 b13C;
    u8 pad13D[3];
    u32 d140;
    u8 b144;
    u8 b145;
    u8 b146;
    u8 pad147[5];
    u8 b14C;
    u8 pad14D[0x73];
    Owner* owner;
};
#pragma pack(pop)

static_assert(sizeof(State) == 0x1C8, "Animation state size");
static_assert(offsetof(Owner, network) == 0x5A90, "Network owner offset");
static_assert(offsetof(Owner, layerCount) == 0x11F0, "Layer count offset");

extern "C" void CalcAbsolutePosition_140D00790(Owner*);
extern "C" void ResetAnimationLayer_140F7B650(State*, int);

// @decomp va=0x140f7a790 symbol=InitObj1C8_140f7a790 status=cleaned name=InitializeAnimationState subsys=particles
extern "C" DECOMP_NOINLINE State* InitObj1C8_140f7a790(State* self, Owner* owner)
{
    for (int i = 0; i < 37; ++i)
        self->slots[i] = 0xFFFFu;

    self->owner = owner;
    self->initialized = 0;
    self->b18 = 0;
    self->q20 = 0;
    self->q28 = 0;
    self->q30 = 0;
    self->d38 = 0;
    self->q40 = 0;
    self->q48 = 0;
    self->q50 = 0;
    self->d70 = 0;
    self->dA4 = 0;
    self->d78 = 0;

    if (owner->NeedsAbsolutePosition())
        CalcAbsolutePosition_140D00790(owner);

    // Snapshot the owner before resetting its networked animation fields.
    const u32 previous = owner->val460;
    _ReadBarrier();
    self->d7C = previous;
    self->qA8 = 0;

    self->owner->flag5CD0.Clear();
    self->owner->flag5CD9.Clear();
    self->owner->fl5CD4.Clear();
    self->owner->flag5CD8.Clear();

    self->bB0 = 1;
    self->dB4 = 0x360;
    self->bB8 = 0;
    self->dBC = 0;
    self->bC0 = 0;
    self->bD0 = 0;
    self->wE0 = 0;
    self->flDC = -10.0f;
    self->d12C = 0;
    self->q130 = 0xFFFFFFFFFFFFFFFFull;
    self->d138 = 0xFFFFFFFFu;
    self->b13C = 0;
    self->d140 = 0xFFFFFFFFu;
    self->b144 = 0;
    self->b1 = 0;
    self->b2 = 0;
    self->b8 = 0;
    self->q64 = 0;
    self->b61 = 1;

    self->owner->flag5CE8.Clear();
    self->owner->flag5CE0.Clear();
    self->owner->flag5CE1.Clear();
    self->owner->fl5CE4.Clear();

    self->fl6C = 1.0f;
    self->b145 = static_cast<u8>((owner->flagsDBC >> 7) & 1u);
    self->b146 = 0;
    self->b14C = 0;

    self->owner->layerCount = 9;
    for (int i = 0; i < 9; ++i)
        ResetAnimationLayer_140F7B650(self, i);

    self->initialized = 1;
    return self;
}
} // namespace AnimationState
