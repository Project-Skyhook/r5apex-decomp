// Source Engine: Script getters for weapon key-value lookups and custom activity values.
#include "vscript/script_instance.h"

using namespace ScriptBinding;

extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" float Activity_141000B10(void*);
extern "C" int Lookup_140A4E4E0(void*, const char*, const char*, const char*);

// @decomp va=0x140a67e50 symbol=SQ_LookupWeaponValue_140A67E50 status=cleaned name=SQ_LookupWeaponValue subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_LookupWeaponValue_140A67E50(VM* vm)
{
    void* self;
    if (!SQ_GetReceiver_1410586E0(vm, &self))
        return -1;
    Value* args = vm->args;
    Value result;
    auto* text3 = args[3].stringObject + 0x40;
    auto* text2 = args[2].stringObject + 0x40;
    auto* text1 = args[1].stringObject + 0x40;
    memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x5000002;
    result.integer = Lookup_140A4E4E0(self, text1, text2, text3);
    return Push(vm, result);
}

// @decomp va=0x141024870 symbol=SQ_CustomActivityValue_141024870 status=cleaned name=SQ_GetCustomActivityValue subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_CustomActivityValue_141024870(VM* vm)
{
    void* self;
    if (!SQ_GetReceiver_1410586E0(vm, &self))
        return -1;
    float value;
    if (*reinterpret_cast<int*>(static_cast<u8*>(self) + 0x1244) == -1)
    {
        Warning_1408DDB70("Weapon is not in a custom activity");
        value = 0.0f;
    }
    else
        value = Activity_141000B10(self);
    Value result;
    memset(&result.object, 0, sizeof(result.object));
    result.number = value;
    result.tag = 0x5000004;
    return Push(vm, result);
}
