#include "vscript/script_instance.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: SetEntityVectors, GetPlayerValue, SetActiveParticleEntity.
// ---------------------------------------------------------------------------

namespace ClientPlayerBindings
{
using namespace ScriptBinding;
extern "C" const SQTypeTag g_EntityType_141F30CF0;
extern "C" void SetVectors_140774720(void*, const float*, const float*);
extern "C" int GetPlayerValue_14067B870(byte*);
extern "C" int g_ActiveParticleEntity_142348ABC;

static FORCEINLINE byte* GetPlayer(void* entity)
{
    using Method = byte* (*)(void*);
    return (*static_cast<Method**>(entity))[0x550 / 8](entity);
}

// @decomp va=0x1407af980 symbol=SetEntityVectors_1407AF980 status=cleaned name=SetEntityVectors subsys=client_entities
extern "C" DECOMP_NOINLINE int SetEntityVectors_1407AF980(VM* vm)
{
    const Value* args = vm->args;
    Value arg = args[1];
    void* entity = CastType(vm, &arg, &g_EntityType_141F30CF0);
    const float* vectors = reinterpret_cast<const float*>(args);
    SetVectors_140774720(entity, vectors + 9, vectors + 13);
    return Finish(vm, 0);
}

// @decomp va=0x1407afcc0 symbol=GetPlayerValue_1407AFCC0 status=cleaned name=GetPlayerValue subsys=client_entities
extern "C" DECOMP_NOINLINE int GetPlayerValue_1407AFCC0(VM* vm)
{
    Value arg = vm->args[1];
    void* entity = CastType(vm, &arg, &g_EntityType_141F30CF0);
    byte* player;
    int value = entity && (player = GetPlayer(entity)) ? GetPlayerValue_14067B870(player) : -1;
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x5000002;
    result.integer = value;
    return Push(vm, result);
}

// @decomp va=0x140849090 symbol=SetActiveParticleEntity_140849090 status=cleaned name=SetActiveParticleEntity subsys=client_entities
extern "C" DECOMP_NOINLINE int SetActiveParticleEntity_140849090(VM* vm)
{
    Value arg = vm->args[1];
    int* entity = static_cast<int*>(CastType(vm, &arg, &g_EntityType_141F30CF0));
    g_ActiveParticleEntity_142348ABC = entity ? entity[2] : -1;
    return Finish(vm, 0);
}
}
