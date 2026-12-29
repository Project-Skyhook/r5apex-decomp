#include "vscript/script_instance.h"

using namespace ScriptBinding;

extern "C" const SQTypeTag g_DamageInfoType_142348D70;
extern "C" const char g_InvalidDamageInfo_14143F260[];

// @decomp va=0x140bc4aa0 symbol=DamageInfo_SetFlags_bc4aa0 status=cleaned name=sub_140bc4aa0 subsys=particles
extern "C" DECOMP_NOINLINE int DamageInfo_SetFlags_bc4aa0(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    const Value& index = args[2];
    int value = index.type == 0x05000002 ? index.integer : int(index.number);
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_DamageInfoType_142348D70)))
    {
        u8* info = *static_cast<u8**>(instance);
        if (info)
            *reinterpret_cast<int*>(info + 0x5c) = value;
    }
    else
        SQ_ReportError_1408DDB70(g_InvalidDamageInfo_14143F260);
    return Finish(vm, 0);
}

// @decomp va=0x140bc48c0 symbol=DamageInfo_SetType_bc48c0 status=cleaned name=sub_140bc48c0 subsys=particles
extern "C" DECOMP_NOINLINE int DamageInfo_SetType_bc48c0(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    const Value& index = args[2];
    int value = index.type == 0x05000002 ? index.integer : int(index.number);
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_DamageInfoType_142348D70)))
    {
        u8* info = *static_cast<u8**>(instance);
        if (info)
            *reinterpret_cast<int*>(info + 0x60) = value;
    }
    else
        SQ_ReportError_1408DDB70(g_InvalidDamageInfo_14143F260);
    return Finish(vm, 0);
}

// @decomp va=0x140bc4a00 symbol=DamageInfo_AddFlags_bc4a00 status=cleaned name=sub_140bc4a00 subsys=particles
extern "C" DECOMP_NOINLINE int DamageInfo_AddFlags_bc4a00(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    const Value& index = args[2];
    int value = index.type == 0x05000002 ? index.integer : int(index.number);
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_DamageInfoType_142348D70)))
    {
        u8* info = *static_cast<u8**>(instance);
        if (info)
            *reinterpret_cast<int*>(info + 0x5c) |= value;
    }
    else
        SQ_ReportError_1408DDB70(g_InvalidDamageInfo_14143F260);
    return Finish(vm, 0);
}

// @decomp va=0x140bc4960 symbol=DamageInfo_RemoveFlags_bc4960 status=cleaned name=sub_140bc4960 subsys=particles
extern "C" DECOMP_NOINLINE int DamageInfo_RemoveFlags_bc4960(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    const Value& index = args[2];
    int value = index.type == 0x05000002 ? index.integer : int(index.number);
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_DamageInfoType_142348D70)))
    {
        u8* info = *static_cast<u8**>(instance);
        if (info)
            *reinterpret_cast<int*>(info + 0x5c) &= ~value;
    }
    else
        SQ_ReportError_1408DDB70(g_InvalidDamageInfo_14143F260);
    return Finish(vm, 0);
}

// @decomp va=0x140bc4580 symbol=DamageInfo_SetId_bc4580 status=cleaned name=sub_140bc4580 subsys=particles
extern "C" DECOMP_NOINLINE int DamageInfo_SetId_bc4580(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    const Value& index = args[2];
    int value = index.type == 0x05000002 ? index.integer : int(index.number);
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_DamageInfoType_142348D70)))
    {
        u8* info = *static_cast<u8**>(instance);
        *reinterpret_cast<int*>(info + 0x7c) = value;
    }
    else
        SQ_ReportError_1408DDB70(g_InvalidDamageInfo_14143F260);
    return Finish(vm, 0);
}

// @decomp va=0x140bc4bd0 symbol=DamageInfo_SetBool_bc4bd0 status=cleaned name=sub_140bc4bd0 subsys=particles
extern "C" DECOMP_NOINLINE int DamageInfo_SetBool_bc4bd0(VM* vm)
{
    const Value* args = vm->args;
    Value arg = args[1];
    int value = args[2].integer;
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_DamageInfoType_142348D70)))
    {
        u8* info = *static_cast<u8**>(instance);
        if (info)
            *reinterpret_cast<bool*>(info + 0x36) = value != 0;
    }
    else
        SQ_ReportError_1408DDB70(g_InvalidDamageInfo_14143F260);
    return Finish(vm, 0);
}
