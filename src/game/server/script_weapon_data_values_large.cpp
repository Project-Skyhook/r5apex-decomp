// Server script weapon data value lookup helpers.
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

extern "C" u32 g_group_142388368;
extern "C" u32 g_field_142387ECC;
extern "C" u32 g_field_142387CAC;

// @decomp va=0x140e6e000 symbol=SQ_WeaponDataValue_140E6E000 status=cleaned name=SQ_WeaponDataValue subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_WeaponDataValue_140E6E000(VM* vm)
{
    return GetFloat(vm, [](void* weapon)
    {
        u8* data = *reinterpret_cast<u8**>(static_cast<u8*>(weapon) + 0x5f08);
        return *reinterpret_cast<float*>(data + g_field_142387ECC + g_group_142388368 + 8);
    });
}

// @decomp va=0x140e6e0c0 symbol=SQ_WeaponDataValue_140E6E0C0 status=cleaned name=SQ_WeaponDataValue subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_WeaponDataValue_140E6E0C0(VM* vm)
{
    return GetFloat(vm, [](void* weapon)
    {
        u8* data = *reinterpret_cast<u8**>(static_cast<u8*>(weapon) + 0x5f08);
        return *reinterpret_cast<float*>(data + g_field_142387CAC + g_group_142388368 + 8);
    });
}
