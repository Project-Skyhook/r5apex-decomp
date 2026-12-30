#include <intrin.h>
#include "tier0/platform.h"

namespace ClientWeaponMods
{
struct ScriptArray
{
    union { void* object; int number; };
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
    u8 reserved[0x2438];
    Mod mods[0x2100 / 8];
    u32 count;
};

extern "C" const char** g_modNames_164C7C978;
extern "C" void* g_Engine_14D415040;
extern "C" Weapon* FindWeapon_1408E3B70(const char*);
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" void* ScriptVM_140C44B60();
extern "C" void NewArray_1410570A0(void*, ScriptArray*, bool);
extern "C" void AppendString_141056C70(void*, void*, const char*);
}

using namespace ClientWeaponMods;

// @decomp va=0x1408b41c0 symbol=GetWeaponMods_Global_1408B41C0 status=cleaned name=GetWeaponMods_Global subsys=client_entities
extern "C" DECOMP_NOINLINE ScriptArray* GetWeaponMods_Global_1408B41C0(ScriptArray* out, const char* name)
{
    using Connected = bool (*)(void*);
    if (!(*reinterpret_cast<Connected**>(g_Engine_14D415040))[0x628 / 8](g_Engine_14D415040))
    {
        ScriptError_1408DDB70("Not connected to a server");
        out->count = 0x50000;
        out->number = 0;
        return out;
    }
    ScriptArray result;
    Weapon* weapon = FindWeapon_1408E3B70(name);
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
            AppendString_141056C70(vm, array, g_modNames_164C7C978[weapon->mods[i].index]);
        }
    }
    *out = result;
    return out;
}
