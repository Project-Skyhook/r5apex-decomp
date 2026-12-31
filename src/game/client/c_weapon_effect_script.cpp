#include "vscript/script_numeric.h"
#include "tier0/pointer_bits.h"

namespace
{
using ScriptNumeric::Value;

static FORCEINLINE const char* Text(const Value& value)
{
    return reinterpret_cast<const char*>(value.object) + 0x40;
}

struct VM
{
    byte pad[0x54];
    int base;
    Value* args;
    byte reserved[0x18];
    int top;
};
static_assert(offsetof(VM, args) == offsetof(ScriptNumeric::VM, args), "VM argument base");
static_assert(offsetof(VM, top) == offsetof(ScriptNumeric::VM, top), "VM stack top");

extern "C" void TypeName_14109AED0(VM*, Value*, Value*);
extern "C" void SQVM_RaiseError(VM*, const char*, ...);
extern "C" void ClientWeapon_AttachAudioScoped_140A4E420(void*, void*, void*, const char*, uint8_t, uint8_t);

static FORCEINLINE void GetArg(Value& temp, VM* vm, int index, unsigned type, const char* expected, const char*& result)
{
    Value* args = vm->args;
    const Value& argument = args[index];
    if (argument.type != type)
    {
        Value& actual = temp;
        actual.type = 0x1000001;
        std::memset(reinterpret_cast<byte*>(&actual) + sizeof(actual.type), 0, sizeof(actual.tag) - sizeof(actual.type));
        actual.object = nullptr;
        TypeName_14109AED0(vm, args + index, &actual);
        SQVM_RaiseError(vm, "wrong argument type, expected '%s' got '%.50s'", expected, Text(actual));
        if ((actual.type & 0x8000000u) && --actual.object->refs == 0)
            actual.object->Release();
        return;
    }
    result = Text(argument);
}

static FORCEINLINE int Update(void* weapon, VM* vm, bool enabled)
{
    Value temp;
    int count = vm->top - vm->base;
    const char* first = nullptr;
    const char* second = nullptr;
    const char* name = nullptr;
    int flag = 0;
    GetArg(temp, vm, 1, 0x8000400, "asset", first);
    GetArg(temp, vm, 2, 0x8000400, "asset", second);
    GetArg(temp, vm, 3, 0x8000010, "string", name);
    if (count >= 5 && vm->args[4].type == 0x1000008)
        flag = vm->args[4].integer;
    ClientWeapon_AttachAudioScoped_140A4E420(weapon, const_cast<char*>(first), const_cast<char*>(second), name, enabled, flag != 0);
    return 0;
}
}

// @decomp va=0x140a4e670 size=474 symbol=UpdateEffectScript_140A4E670 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int UpdateEffectScript_140A4E670(void* weaponInput, VM* vm)
{
    void* weapon = PointerOps::ThroughCarry(weaponInput);
    return Update(weapon, vm, true);
}

// @decomp va=0x140a4e850 size=474 symbol=UpdateEffectScript_140A4E850 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int UpdateEffectScript_140A4E850(void* weaponInput, VM* vm)
{
    void* weapon = PointerOps::ThroughCarry(weaponInput);
    return Update(weapon, vm, false);
}
