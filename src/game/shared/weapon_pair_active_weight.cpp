#include "tier0/platform.h"

namespace
{
struct Weapon
{
    u8 reserved[0x134a];
    bool active;
    u8 reserved134b[0xb1];
    int count;
};

struct Owner
{
    struct Methods
    {
        void* reserved[0x4b8 / sizeof(void*)];
        bool (*IsActive)(Owner*);
    }* methods;
};

static_assert(offsetof(Weapon, count) == 0x13fc, "Weapon count offset");
extern "C" void WeaponPair_140A61020(byte*, byte* volatile*, byte* volatile*);
}

// @decomp va=0x140a614a0 size=95 symbol=WeaponPair_ActiveWeight_140A614A0 status=cleaned name=WeaponPair_ActiveWeight subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float WeaponPair_ActiveWeight_140A614A0(byte* self)
{
    byte* primary;
    byte* secondary;
    WeaponPair_140A61020(self, &primary, &secondary);
    auto* weapon = reinterpret_cast<Weapon*>(primary);
    if (!weapon)
        return 0.0f;
    if (weapon->active)
        return 1.0f;
    auto* owner = reinterpret_cast<Owner*>(secondary);
    if (!owner)
        return 0.0f;
    if (owner->methods->IsActive(owner))
        return weapon->count > 0 ? 1.0f : 0.0f;
    return 0.0f;
}
