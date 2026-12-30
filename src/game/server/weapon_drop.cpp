#include "tier0/platform.h"

namespace
{
struct Entity
{
    void** methods;
    u8 pad8[0x70];
    const char* className;
};
using IsWeapon = bool (*)(Entity*);
using DropWeapon = void (*)(Entity*, Entity*, void*, void*, void*, void*);
extern "C" const char g_EmptyStr_141324120[];
extern "C" void DevWarning_8ddb70(const char*, ...);
}

// @decomp va=0x140cd8250 size=130 symbol=WeaponDropCheck_140CD8250 status=cleaned name=WeaponDropCheck subsys=server_and_world
extern "C" DECOMP_NOINLINE void WeaponDropCheck_140CD8250(Entity* self, Entity* weapon)
{
    if (weapon && reinterpret_cast<IsWeapon>(weapon->methods[0x3c0 / 8])(weapon))
    {
        reinterpret_cast<DropWeapon>(self->methods[0xa00 / 8])(self, weapon, nullptr, nullptr, nullptr, nullptr);
        return;
    }
    const char* name = weapon ? (weapon->className ? weapon->className : g_EmptyStr_141324120) : "null";
    DevWarning_8ddb70("Entity for function Weapon_Drop needs to be a weapon but is %s instead\n", name);
}
