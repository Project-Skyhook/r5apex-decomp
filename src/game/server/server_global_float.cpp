// Server script global float accessor helpers.
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

extern "C" const u8* g_entityData_14D4EC368;

static FORCEINLINE int ReadFloat(VM* vm, u32 offset)
{
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000004;
    result.number = *reinterpret_cast<const float*>(g_entityData_14D4EC368 + offset);
    return Push(vm, result);
}

// @decomp va=0x140c86490 symbol=SQ_GlobalFloat_140C86490 status=cleaned name=SQ_GlobalFloat subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GlobalFloat_140C86490(VM* vm)
{
    return ReadFloat(vm, 0x44);
}

// @decomp va=0x140c86530 symbol=SQ_GlobalFloat_140C86530 status=cleaned name=SQ_GlobalFloat subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GlobalFloat_140C86530(VM* vm)
{
    return ReadFloat(vm, 0x30);
}

// @decomp va=0x140c865d0 symbol=SQ_GlobalFloat_140C865D0 status=cleaned name=SQ_GlobalFloat subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GlobalFloat_140C865D0(VM* vm)
{
    return ReadFloat(vm, 0x10);
}
