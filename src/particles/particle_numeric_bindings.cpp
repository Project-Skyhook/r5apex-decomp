#include "vscript/script_numeric.h"

// @decomp va=0x140bc9f60 symbol=SQ_EntityFloat_140BC9F60 status=matched name=sub_140bc9f60 subsys=particles
extern "C" DECOMP_NOINLINE int SQ_EntityFloat_140BC9F60(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::GetFloat(vm, [](void* entity) {
        return *reinterpret_cast<const float*>(static_cast<const u8*>(entity) + 0x24a8);
    });
}

// @decomp va=0x140bca010 symbol=SQ_EntityFloat_140BCA010 status=matched name=sub_140bca010 subsys=particles
extern "C" DECOMP_NOINLINE int SQ_EntityFloat_140BCA010(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::GetFloat(vm, [](void* entity) {
        return *reinterpret_cast<const float*>(static_cast<const u8*>(entity) + 0x24b4);
    });
}

// @decomp va=0x140bca240 symbol=SQ_EntityFloat_140BCA240 status=matched name=sub_140bca240 subsys=particles
extern "C" DECOMP_NOINLINE int SQ_EntityFloat_140BCA240(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::GetFloat(vm, [](void* entity) {
        return *reinterpret_cast<const float*>(static_cast<const u8*>(entity) + 0x24a4);
    });
}
