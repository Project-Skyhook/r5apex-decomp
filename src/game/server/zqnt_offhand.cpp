#include <intrin.h>
// @decomp-ltcg
#include "vscript/script_instance.h"

namespace
{
using namespace ScriptBinding;
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void TypeName_14109AED0(VM*, Value*, Value*);
extern "C" int ScriptError_1410833A0(VM*, const char*, ...);

static FORCEINLINE const char* Name(VM* vm, int index)
{
    const char* result = nullptr;
    auto& arg = vm->args[index];
    if (arg.type != 0x08000010)
    {
        Value name;
        name.tag = 0x1000001;
        name.object = nullptr;
        TypeName_14109AED0(vm, &arg, &name);
        ScriptError_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", name.stringObject + 0x40);
        if ((name.type & 0x08000000) && !--name.object->refs)
            name.object->Release();
    }
    else
        result = arg.stringObject + 0x40;
    return result;
}
struct WeaponInfo;
struct Entity;
extern WeaponInfo* Lookup_140C72F60(const char*);
extern bool Mods_140C77A30(VM*, int, WeaponInfo*, unsigned*);
struct Globals { byte pad[0x3c]; int mode; };
struct WeaponData
{
    byte pad[0x1e8];
    u16 index;
    byte gap[0xf70 - 0x1ea];
    int fireMode;
    byte tail[0x1150 - 0xf74];
};
extern Globals* globals_14D4EC368;
extern void ApplyMods_140C76CE0(unsigned, WeaponInfo*, WeaponData*, bool, bool, int);
extern int GiveOffhand_140CDA4E0(Entity*, const char*, int, unsigned);

static FORCEINLINE int Count(VM* vm)
{
    return vm->top - *reinterpret_cast<int*>(vm->pad + 0x54);
}
}

// @decomp va=0x140cda680 symbol=ScriptGiveOffhand_140CDA680 status=cleaned name=ScriptGiveOffhand subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptGiveOffhand_140CDA680(Entity* self, VM* vm)
{
    const char* name = Name(vm, 1);
    int index = -1;
    const Value& arg = vm->args[2];
    if (arg.type & 0x04000000)
        index = arg.type == 0x05000004 ? int(arg.number) : arg.integer;
    if (!name || !*name)
    {
        Error_1408DDB70("Null string for weapon name");
        return 0;
    }
    WeaponInfo* info = Lookup_140C72F60(name);
    if (!info)
    {
        Error_1408DDB70("Can't find weapon [%s]. It may need to be precached.\n", name);
        return 0;
    }
    unsigned mods = 0;
    if (Count(vm) >= 4)
    {
        if (vm->args[3].type != 0x08000040)
        {
            Error_1408DDB70("Argument must be array of mod names.");
            return 0;
        }
        if (!Mods_140C77A30(vm, 4, info, &mods))
            Error_1408DDB70("Error calculating bitfield for mods on weapon '%s'. See console log for details.", name);
    }

    unsigned bits = mods;
    WeaponData data;
    data.index = 0xffff;
    ApplyMods_140C76CE0(bits, info, &data, globals_14D4EC368->mode == 3, globals_14D4EC368->mode == 2, 0);
    if (unsigned(data.fireMode - 1) > 4)
    {
        Error_1408DDB70("Weapon [%s] does not have an offhand fire mode", name);
        return 0;
    }
    if (unsigned(index) <= 5)
    {
        int result = GiveOffhand_140CDA4E0(self, name, index, bits);
        if (result)
        {
            const char* label = (const char*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)name));
            if (result == 2)
                Error_1408DDB70("Unable to give offhand weapon [%s] - Slot #%d already has a weapon.", label, index);
            else
            {
                const char* message;
                _addcarry_u64(0, 0, (u64)"Unable to give offhand weapon [%s] - This weapon is already equipped in another slot.", reinterpret_cast<u64*>(&message));
                if (result != 1)
                    _addcarry_u64(0, 0, (u64)"Unable to give offhand weapon [%s].", reinterpret_cast<u64*>(&message));
                Error_1408DDB70(message, label);
            }
        }
    }
    else
        Error_1408DDB70("Invalid offhand index [%d].  Range is [0, %d]", index, 5);
    return 0;
}
