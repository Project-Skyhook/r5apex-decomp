#include "game/shared/studio_hitboxes.h"

namespace
{
struct Entity { struct Methods { void* pad[34]; byte* (*AsAnimating)(Entity*); }* methods; };
struct Renderable { struct Methods { void* pad[11]; void* (*Model)(Renderable*); }* methods; };
using StudioHitboxes::Wrapper;
extern "C" const byte g_EntityTag_141F30CF0;
extern "C" Entity* Resolve_141056980(void*, void*, const void*);
extern "C" Wrapper* GetModelWrap_1405A7500(byte*);
extern "C" void ScriptError_1408DDB70(const char*, ...);
}

// @decomp va=0x1408b42d0 symbol=GetHitboxGroup_1408B42D0 status=cleaned name=GetHitboxGroup subsys=client_entities
extern "C" DECOMP_NOINLINE int GetHitboxGroup_1408B42D0(void* instance, int index)
{
    Entity* entity;
    if (!instance || !(entity = Resolve_141056980(instance, instance, &g_EntityTag_141F30CF0)))
    {
        ScriptError_1408DDB70("Entity passed is not a valid entity");
        return -1;
    }
    auto* anim = entity->methods->AsAnimating(entity);
    if (!anim)
        return -1;
    Wrapper* wrapper = GetModelWrap_1405A7500(anim);
    auto* renderable = reinterpret_cast<Renderable*>(anim + 0x10);
    if (!renderable->methods->Model(renderable) || !wrapper || index < 0)
        return -1;
    return StudioHitboxes::GetGroup(wrapper, index);
}
