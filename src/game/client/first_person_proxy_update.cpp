#include "tier0/wide_bits.h"
#include <cstddef>
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct FirstPersonProxy
{
    byte reserved[0x3d0];
    int current;
    byte reserved3D4[0x50];
    unsigned ownerHandle;
    byte reserved428[0xf28];
    int previous;
};
struct Player
{
    struct Methods
    {
        void* reserved[151];
        bool (*IsPlayer)(Player*);
    }* methods;
    byte reserved08[0x3a8a];
    bool needsUpdate;
};
struct Owner
{
    struct Methods
    {
        void* reserved[170];
        Player* (*GetPlayer)(Owner*);
    }* methods;
};
static_assert(offsetof(FirstPersonProxy, previous) == 0x1350, "Previous state layout");

struct Slot
{
    Owner* entity;
    unsigned serial;
    byte pad[20];
};

static_assert(sizeof(Slot) == 32, "Entity slot stride");
extern "C" Slot g_Entities_141F33F58[];

static FORCEINLINE Owner* Resolve(const unsigned& raw)
{
    const unsigned handle = raw;
    if (handle != ~0u)
    {
        const unsigned index = static_cast<u16>(handle);
        const u64 base = WideOps::ThroughCarry(reinterpret_cast<u64>(g_Entities_141F33F58));
        const u64 offset = WideOps::ThroughCarry(static_cast<u64>(index) * sizeof(Slot));
        const auto& slot = *reinterpret_cast<const Slot*>(base + offset);
        if (slot.serial == (handle >> 16))
            return slot.entity;
    }
    return nullptr;
}

extern "C" void BasePostDataUpdate_1405F5FC0(FirstPersonProxy*, int, float, float);
extern "C" void PlayerUpdate_1406838D0(Player*);
}

// @decomp va=0x1409c96d0 symbol=C_FirstPersonProxy_PostDataUpdate_1409C96D0 status=cleaned name=C_FirstPersonProxy::vfunc_9 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_FirstPersonProxy_PostDataUpdate_1409C96D0(FirstPersonProxy* self, int type, float oldTime, float newTime)
{
    BasePostDataUpdate_1405F5FC0(self, type, oldTime, newTime);
    if (self->previous != self->current)
    {
        if (auto* owner = Resolve(self->ownerHandle))
        {
            auto* player = owner->methods->GetPlayer(owner);
            if (player && player->methods->IsPlayer(player) && player->needsUpdate)
                PlayerUpdate_1406838D0(player);
        }
        self->previous = self->current;
    }
}
