// Server script global weapon mod array lookup.
#include <intrin.h>
#include "tier0/platform.h"

namespace ServerWeaponMods
{
struct ScriptArray
{
    void* object;
    u32 reserved;
    int count;

    FORCEINLINE ScriptArray() { count = 0; object = nullptr; }
};

struct Mod
{
    short index;
    u8 reserved[6];
};

struct Weapon
{
    u8 reserved[0x2450];
    Mod mods[0x2100 / 8];
    u32 count;
};

extern const char** g_modNames; // 0x165c4d1b8
extern "C" Weapon* FindWeapon_140C72F60(const char*);
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" void* ScriptVM_140C44B60();
extern "C" void NewArray_1410570A0(void*, ScriptArray*, bool);
extern "C" void AppendString_141056C70(void*, void*, const char*);
}

using namespace ServerWeaponMods;

// @decomp va=0x140c48310 symbol=GetWeaponMods_Global_140C48310 status=cleaned name=GetWeaponMods_Global subsys=server_and_world
extern "C" DECOMP_NOINLINE ScriptArray* GetWeaponMods_Global_140C48310(ScriptArray* out, const char* name)
{
    ScriptArray result;
    Weapon* weapon = FindWeapon_140C72F60(name);
    if (!weapon)
    {
        ScriptError_1408DDB70("GetWeaponMods_Global() - Could not find weapon with name '%s'", name ? name : "<<null>>");
        *out = result;
        return out;
    }

    result.count = 0;
    result.object = nullptr;
    void* vm = ScriptVM_140C44B60();
    NewArray_1410570A0(vm, &result, true);
    if (weapon->count > 0u)
    {
        u64 data;
        _addcarry_u64(0, reinterpret_cast<u64>(result.object), 0, &data);
        void* array = reinterpret_cast<void*>(data);
        for (size_t i = 0; i < weapon->count; ++i)
        {
            AppendString_141056C70(vm, array, g_modNames[weapon->mods[i].index]);
        }
    }
    *out = result;
    return out;
}
