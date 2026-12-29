// Source Engine: Pushes active weapon mod name lists onto the script VM stack.
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

extern "C" const char** g_modNames_164C7C978;
extern "C" const char** g_modNames_165C4D1B8;
extern "C" void NewArray_141062040(VM*, int);
extern "C" void PushString_141061A50(VM*, const char*, int);
extern "C" void Append_1410621F0(VM*, int);
extern "C" u32 ActiveMask_140A3D840(u8*);
extern "C" u32 ActiveMask_141002860(u8*);

// @decomp va=0x140a58b80 symbol=PushWeaponModNames_140A58B80 status=cleaned name=Client_PushWeaponModNames subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int PushWeaponModNames_140A58B80(u8* weapon, VM* vm)
{
    NewArray_141062040(vm, 0);
    auto* data = *reinterpret_cast<u8**>(weapon + 0x16b8);
    u32 mask = ActiveMask_140A3D840(weapon);
    for (size_t i = 0; i < *reinterpret_cast<u32*>(data + 0x4538); ++i)
    {
        if (mask & (1u << i))
        {
            short index = *reinterpret_cast<short*>(data + 0x2438 + i * 8);
            PushString_141061A50(vm, g_modNames_164C7C978[index], -1);
            Append_1410621F0(vm, -2);
        }
    }
    return 1;
}

// @decomp va=0x14101bc00 symbol=PushWeaponModNames_14101BC00 status=cleaned name=Server_PushWeaponModNames subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int PushWeaponModNames_14101BC00(u8* weapon, VM* vm)
{
    NewArray_141062040(vm, 0);
    auto* data = *reinterpret_cast<u8**>(weapon + 0x15a8);
    u32 mask = ActiveMask_141002860(weapon);
    for (size_t i = 0; i < *reinterpret_cast<u32*>(data + 0x4550); ++i)
    {
        if (mask & (1u << i))
        {
            short index = *reinterpret_cast<short*>(data + 0x2450 + i * 8);
            PushString_141061A50(vm, g_modNames_165C4D1B8[index], -1);
            Append_1410621F0(vm, -2);
        }
    }
    return 1;
}
