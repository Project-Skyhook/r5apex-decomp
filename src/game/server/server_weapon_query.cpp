#include "game/shared/weapon_script_query.h"

using namespace WeaponScriptQuery;

extern "C" void Weapon_GetKeyField_140C47E90(Variant*, const char*, const char*, const char*);

static FORCEINLINE __m128 ReadField(VM* vm)
{
    Variant result;
    Weapon_GetKeyField_140C47E90(&result, vm->args[1].Text(), nullptr, vm->args[2].Text());
    return _mm_loadu_ps(reinterpret_cast<const float*>(&result));
}

// @decomp va=0x140c83030 size=197 symbol=ScriptReadWeaponField_140C83030 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptReadWeaponField_140C83030(VM* vm)
{
    return PushResult(vm, ReadField(vm));
}
