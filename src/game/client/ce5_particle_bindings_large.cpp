#include "vscript/script_instance.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: ScriptCreateEffect, ScriptBindEffect.
// ---------------------------------------------------------------------------

namespace ClientParticleBindings
{
using namespace ScriptBinding;
extern "C" const SQTypeTag g_EntityType_141F30CF0;
extern "C" int CreateEffect_1407FA040(void*, int, int, int);
extern "C" int CreateEffectAt_1407FA0E0(void*, int, int, int, const float*, const float*);
extern "C" void BindEffect_1407FB800(int, int, void*, int, int, const float*);

static FORCEINLINE int Number(const Value& value)
{
    return value.type == 0x5000002 ? value.integer : int(value.number);
}

// @decomp va=0x1408496e0 symbol=ScriptCreateEffect_1408496E0 status=cleaned name=ScriptCreateEffect subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptCreateEffect_1408496E0(VM* vm)
{
    const Value* args = vm->args;
    int attachment = Number(args[4]);
    int mode = Number(args[3]);
    int index = Number(args[2]);
    Value arg = args[1];
    void* entity = CastType(vm, &arg, &g_EntityType_141F30CF0);
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x5000002;
    result.integer = CreateEffectAt_1407FA0E0(entity, index, mode, attachment, reinterpret_cast<const float*>(args + 5) + 1, reinterpret_cast<const float*>(args + 6) + 1);
    return Push(vm, result);
}

// @decomp va=0x140849810 symbol=ScriptCreateEffect_140849810 status=cleaned name=ScriptCreateEffect subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptCreateEffect_140849810(VM* vm)
{
    const Value* args = vm->args;
    int attachment = Number(args[4]);
    int mode = Number(args[3]);
    int index = Number(args[2]);
    Value arg = args[1];
    void* entity = CastType(vm, &arg, &g_EntityType_141F30CF0);
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x5000002;
    result.integer = CreateEffect_1407FA040(entity, index, mode, attachment);
    return Push(vm, result);
}

// @decomp va=0x140848bf0 symbol=ScriptBindEffect_140848BF0 status=cleaned name=ScriptBindEffect subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptBindEffect_140848BF0(VM* vm)
{
    const Value* args = vm->args;
    int attachment = Number(args[5]);
    int mode = Number(args[4]);
    Value arg = args[3];
    void* entity = CastType(vm, &arg, &g_EntityType_141F30CF0);
    int point = Number(vm->args[2]);
    int effect = Number(vm->args[1]);
    BindEffect_1407FB800(effect, point, entity, mode, attachment, reinterpret_cast<const float*>(args + 6) + 1);
    return Finish(vm, 0);
}
}
