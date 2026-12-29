// Particles/script: ScriptDamageInfo vector scaling, copy, damage bits, and service toggle.
#include "vscript/script_instance.h"

using namespace ScriptBinding;

extern "C" const SQTypeTag g_DamageInfoType_142348D70;


extern "C" void ScaleDamageVector_140BB37C0(Value*, float, const float*);
extern "C" void CopyDamageVector_140B38AC0(void*, const float*);

struct ScriptService
{
    struct Methods
    {
        void* reserved[16];
        void (*Enable)(ScriptService*, int);
    }* methods;
};
extern "C" ScriptService* g_Service_14234A768;

// @decomp va=0x140bc6180 symbol=EnableService_bc6180 status=cleaned name=EnableService subsys=particles
extern "C" DECOMP_NOINLINE int EnableService_bc6180(VM* vm)
{
    g_Service_14234A768->methods->Enable(g_Service_14234A768, vm->args[1].integer != 0);
    return Finish(vm, 0);
}

// @decomp va=0x140bc4610 symbol=ScaleDamageVector_bc4610 status=cleaned name=ScaleDamageVector subsys=particles
extern "C" DECOMP_NOINLINE int ScaleDamageVector_bc4610(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    const Value& scale = args[2];
    float value = scale.type == 0x05000004 ? scale.number : float(scale.integer);
    Value* obj = arg.type == 0x01000001 ? nullptr : &arg;
    _ReadWriteBarrier();
    ScaleDamageVector_140BB37C0(obj, value, &args[3].tagLane + 1);
    return Finish(vm, 0);
}

// @decomp va=0x140bc46a0 symbol=CopyDamageVector_bc46a0 status=cleaned name=CopyDamageVector subsys=particles
extern "C" DECOMP_NOINLINE int CopyDamageVector_bc46a0(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_DamageInfoType_142348D70)))
    {
        u8* info = *static_cast<u8**>(instance);
        if (info)
            CopyDamageVector_140B38AC0(info, &args[2].tagLane + 1);
    }
    else
        SQ_ReportError_1408DDB70("first parameter is not a ScriptDamageInfo object");
    return Finish(vm, 0);
}

// @decomp va=0x140bc44e0 symbol=AddDamageBits_bc44e0 status=cleaned name=AddDamageBits subsys=particles
extern "C" DECOMP_NOINLINE int AddDamageBits_bc44e0(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    const Value& index = args[2];
    int value = index.type == 0x05000002 ? index.integer : int(index.number);
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_DamageInfoType_142348D70)))
    {
        u8* info = *static_cast<u8**>(instance);
        if (!info)
            SQ_ReportError_1408DDB70("Cannot set data on read-only damageinfo.");
        else
            *reinterpret_cast<int*>(info + 0x74) |= value;
    }
    else
        SQ_ReportError_1408DDB70("first parameter is not a ScriptDamageInfo object");
    return Finish(vm, 0);
}
