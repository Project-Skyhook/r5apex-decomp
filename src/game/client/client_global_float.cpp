#include "vscript/script_numeric.h"

// ---------------------------------------------------------------------------
// Source Engine client script bindings: global float readers pushed from the client entity data block.
// ---------------------------------------------------------------------------

using namespace ScriptNumeric;

extern "C" const u8* g_entityData_14171F448;

static FORCEINLINE int ReadFloat(VM* vm, u32 offset)
{
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000004;
    result.number = *reinterpret_cast<const float*>(g_entityData_14171F448 + offset);
    return Push(vm, result);
}

// @decomp va=0x1407b08f0 symbol=SQ_GlobalFloat_1407B08F0 status=cleaned name=SQ_GlobalFloat_1407B08F0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_GlobalFloat_1407B08F0(VM* vm)
{
    return ReadFloat(vm, 0x2c);
}

// @decomp va=0x1408f9e70 symbol=SQ_GlobalFloat_1408F9E70 status=cleaned name=SQ_GlobalFloat_1408F9E70 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_GlobalFloat_1408F9E70(VM* vm)
{
    return ReadFloat(vm, 0x44);
}

// @decomp va=0x1408f9f10 symbol=SQ_GlobalFloat_1408F9F10 status=cleaned name=SQ_GlobalFloat_1408F9F10 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_GlobalFloat_1408F9F10(VM* vm)
{
    return ReadFloat(vm, 0x30);
}

// @decomp va=0x1408f9fb0 symbol=SQ_GlobalFloat_1408F9FB0 status=cleaned name=SQ_GlobalFloat_1408F9FB0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_GlobalFloat_1408F9FB0(VM* vm)
{
    return ReadFloat(vm, 0x10);
}
