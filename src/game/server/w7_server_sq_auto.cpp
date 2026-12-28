#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

extern "C" void SQ_PushInt_141061C70(VM*, int);
extern "C" void SQ_PushFloat_141061C10(VM*, float);
extern "C" void SQ_PushString_141061A50(VM*, const char*, int);

static FORCEINLINE int SQ_Finish(VM* vm, int count)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return count;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

extern "C" bool NativeBool_140b550f0(void*);
extern "C" bool NativeBool_140bf8fd0(void*);
extern "C" f32 NativeFlt_1408eb730(void*);
extern "C" f32 g_flt_14d4ebf28;
extern "C" s32 NativeIntFromU32_140c61770(u32);
extern "C" s32 NativeInt_1408eb6a0(void*);
extern "C" s32 NativeInt_140cdfb00(void*);
extern "C" void*** g_pObj_14d4ec388;

// @decomp va=0x140d19160 symbol=SQ_Auto_140d19160 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Auto_140d19160(VM* vm)
{
    return GetInt(vm, [](void* p) { return static_cast<s32>(*reinterpret_cast<u8*>(static_cast<u8*>(p) + 0x308)); });
}

// @decomp va=0x140d20c90 symbol=SQ_Auto_140d20c90 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Auto_140d20c90(VM* vm)
{
    return GetInt(vm, [](void* p) { return static_cast<s32>(NativeBool_140b550f0(p)); });
}

// @decomp va=0x140d25f20 symbol=SQ_Auto_140d25f20 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Auto_140d25f20(VM* vm)
{
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000004;
    result.number = g_flt_14d4ebf28;
    return Push(vm, result);
}

// @decomp va=0x140e6aa70 symbol=SQ_Auto_140e6aa70 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Auto_140e6aa70(VM* vm)
{
    return GetFloat(vm, [](void*) { return 1.0f; });
}

// @decomp va=0x140e72bf0 symbol=SQ_Auto_140e72bf0 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Auto_140e72bf0(VM* vm)
{
    void* ent;
    if (!SQ_GetReceiver_1410586E0(vm, &ent))
        return -1;
    u16 idx = *reinterpret_cast<u16*>(static_cast<u8*>(ent) + 0x58);
    const char* s = reinterpret_cast<const char*(*)(void*, u16)>((*g_pObj_14d4ec388)[0x410 / 8])(g_pObj_14d4ec388, idx);
    SQ_PushString_141061A50(vm, s, -1);
    return SQ_Finish(vm, 1);
}
