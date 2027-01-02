#include "tier0/platform.h"
#include <cassert>
namespace {
struct ClientEntInfo { void* pEntity; s32 serial; u8 reserved[20]; };
struct WeaponSettings { u8 pad[0x268]; int ammoType; };
struct AmmoOwner
{
    u8 pad[0x1ec8];
    u32 ammoPoolCount[8];
    u8 reserved[0x219c - 0x1ee8];
    u32 ammoPoolCapacity;
};
static_assert(offsetof(AmmoOwner, ammoPoolCapacity) == 0x219c, "Ammo pool capacity offset");
struct C_WeaponX_S5E {
    u8 pad[0x1300];
    u32 ownerHandle;
    u8 pad1304[0x34];
    u32 clip;
    u8 pad133C[0x16b8 - 0x133c];
    WeaponSettings* settings;
    u8 pad16C0[0x1b5c - 0x16c0];
    s32 maxClipSize;
};
extern "C" ClientEntInfo g_ClientEntList_141F33F58[];
static FORCEINLINE AmmoOwner* ResolveOwner(u32 h) {
    if (h != ~0u) {
        auto& e = g_ClientEntList_141F33F58[static_cast<u16>(h)];
        return e.serial == s32(h >> 16) ? static_cast<AmmoOwner*>(e.pEntity) : nullptr;
    }
    return nullptr;
}
}

// @decomp va=0x140a5a710 symbol=SetWeaponAmmo_140A5A710 status=cleaned name=sub_140a5a710 subsys=weapons_and_combat
extern "C" void SetWeaponAmmo_140A5A710(C_WeaponX_S5E* self, int32_t mode, uint32_t val)
{
    if (mode == 0)
    {
        int32_t rawMax = self->maxClipSize;
        uint32_t maxClip = rawMax > 0 ? static_cast<uint32_t>(rawMax) : 0u;
        self->clip = (val < maxClip) ? val : maxClip;
        return;
    }
    // The caller validates the player owner. The weapon settings select one of eight pools.
    AmmoOwner* owner = ResolveOwner(self->ownerHandle);
    assert(owner && self->settings);
    int64_t idx = self->settings->ammoType;
    assert(idx >= 0 && idx < 8);
    if (owner->ammoPoolCount[idx] != val)
    {
        uint32_t cap = owner->ammoPoolCapacity;
        owner->ammoPoolCount[idx] = (val < cap) ? val : cap;
    }
}
