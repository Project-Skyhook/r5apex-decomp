#include "vscript/script_instance.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: SetEntityOption, SetEntityFlag, FindNamedEntity, and 1 more.
// ---------------------------------------------------------------------------

namespace ClientEntityBindings
{
using namespace ScriptBinding;
extern "C" const SQTypeTag g_EntityType_141F30CF0;
extern "C" const char g_ClientEntityOnly_141411520[];
extern "C" const char g_NotParticleSystem_141437580[];
extern "C" void* FindEntity_1407719C0(void*, const char*);
extern "C" void PushEntity_1405A90B0(VM*, void*);
extern "C" const byte g_EntityClass_142888A58;
extern "C" const byte g_ParticleSystemClass_142888D08;
extern "C" byte* DynamicCast_14119FA5C(void*, int, const void*, const void*, int);
extern "C" void UpdateParticles_1406437E0(byte*);

// @decomp va=0x1407b1c10 symbol=SetEntityOption_1407B1C10 status=cleaned name=SetEntityOption subsys=client_entities
extern "C" DECOMP_NOINLINE int SetEntityOption_1407B1C10(VM* vm)
{
    Value arg = vm->args[1];
    int enabled = vm->args[2].integer;
    void* entity = CastType(vm, &arg, &g_EntityType_141F30CF0);
    if (!entity)
        SQ_ReportError_1408DDB70("Is not an entity.\n");
    else
    {
        using Method = void (*)(void*, bool);
        (*static_cast<Method**>(entity))[0x610 / 8](entity, enabled != 0);
    }
    return Finish(vm, 0);
}

// @decomp va=0x1407b1c90 symbol=SetEntityFlag_1407B1C90 status=cleaned name=SetEntityFlag subsys=client_entities
extern "C" DECOMP_NOINLINE int SetEntityFlag_1407B1C90(VM* vm)
{
    Value arg = vm->args[1];
    int enabled = vm->args[2].integer;
    byte* entity = static_cast<byte*>(CastType(vm, &arg, &g_EntityType_141F30CF0));
    if (!entity)
        SQ_ReportError_1408DDB70("Bad entity parameter");
    else if (!entity[0x520])
        SQ_ReportError_1408DDB70(g_ClientEntityOnly_141411520);
    else
    {
        int& flags = *reinterpret_cast<int*>(entity + 0x394);
        if (enabled)
            flags |= 8;
        else
            flags &= ~8;
    }
    return Finish(vm, 0);
}

// @decomp va=0x1407b1e40 symbol=FindNamedEntity_1407B1E40 status=cleaned name=FindNamedEntity subsys=client_entities
extern "C" DECOMP_NOINLINE int FindNamedEntity_1407B1E40(VM* vm)
{
    Value arg = vm->args[1];
    const char* name = vm->args[2].stringObject;
    void* entity = CastType(vm, &arg, &g_EntityType_141F30CF0);
    PushEntity_1405A90B0(vm, FindEntity_1407719C0(entity, name + 0x40));
    return Finish(vm, 1);
}

// @decomp va=0x1408491d0 symbol=UpdateParticleSystem_1408491D0 status=cleaned name=UpdateParticleSystem subsys=client_entities
extern "C" DECOMP_NOINLINE int UpdateParticleSystem_1408491D0(VM* vm)
{
    Value arg = vm->args[1];
    void* entity = CastType(vm, &arg, &g_EntityType_141F30CF0);
    byte* particles = DynamicCast_14119FA5C(entity, 0, &g_EntityClass_142888A58, &g_ParticleSystemClass_142888D08, 0);
    if (!particles)
        SQ_ReportError_1408DDB70(g_NotParticleSystem_141437580);
    else
    {
        *reinterpret_cast<int*>(particles + 0xa04) = 1;
        UpdateParticles_1406437E0(particles);
    }
    return Finish(vm, 0);
}
}
