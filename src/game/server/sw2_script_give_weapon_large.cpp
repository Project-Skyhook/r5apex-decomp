// Server script give weapon.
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
extern Value g_sqNullValue_142348B20;

static FORCEINLINE void PushNull(VM* vm)
{
    const u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    Value& slot = *reinterpret_cast<Value*>(address);
    if (g_sqNullValue_142348B20.type & 0x08000000)
        ++g_sqNullValue_142348B20.object->refs;
    ReplaceSlot(slot, g_sqNullValue_142348B20);
}

struct Server { byte pad[0x18]; int type; };
struct Weapon;
struct WeaponInfo;
struct Entity;
extern Server* server_14D4EA680;
extern WeaponInfo* Lookup_140C72F60(const char*);
extern bool Mods_140C77A30(VM*, int, WeaponInfo*, unsigned*);
extern Weapon* Give_140CD9740(Entity*, void*, byte, const char*, bool, bool, bool, unsigned);
extern Value* Instance_140B5EB70(Weapon*);
extern void Push_141065150(VM*, const Value*);

static FORCEINLINE int Count(VM* vm)
{
    return vm->top - *reinterpret_cast<int*>(vm->pad + 0x54);
}
}

// @decomp va=0x140cd94d0 symbol=ScriptGiveWeapon_140CD94D0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE Weapon* ScriptGiveWeapon_140CD94D0(Entity* self, VM* vm, void* context)
{
    const char* name = Name(vm, 1);
    WeaponInfo* info = Lookup_140C72F60(name);
    if (!info)
    {
        Error_1408DDB70("Couldn't find weapon info for classname '%s'.", name);
        return nullptr;
    }
    int index = -1;
    const Value& arg = vm->args[2];
    if (arg.type & 0x04000000)
        index = arg.type == 0x05000004 ? int(arg.number) : arg.integer;
    if (index != -2 && unsigned(index) >= 9)
    {
        Error_1408DDB70("Invalid weapon inventory slot index '%d' for weapon %s.", index, name);
        return nullptr;
    }
    unsigned mods = 0;
    if (Count(vm) >= 4)
    {
        if (vm->args[3].type != 0x08000040)
        {
            Error_1408DDB70("Argument must be array of mod names.");
            return nullptr;
        }
        if (!Mods_140C77A30(vm, 4, info, &mods))
            Error_1408DDB70("Error calculating bitfield for mods on weapon '%s'. See console log for details.", name);
    }

    int active = 1;
    if (Count(vm) >= 5 && vm->args[4].type == 0x01000008)
        active = vm->args[4].integer;
    Weapon* weapon = Give_140CD9740(self, context, byte(index), name, false, false, active != 0, mods);
    if (!weapon && server_14D4EA680->type == 0x01000001)
        Error_1408DDB70("Couldn't give weapon named '%s'", name);
    Value* instance = weapon ? Instance_140B5EB70(weapon) : nullptr;
    if (instance)
    {
        alignas(16) Value copy = *instance;
        Push_141065150(vm, &copy);
    }
    else
        PushNull(vm);
    return weapon;
}
