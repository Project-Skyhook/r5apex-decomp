#include "game/shared/studio_hitboxes.h"

namespace
{
struct Animating { byte pad[0xde]; short modelIndex; };
struct Entity { struct Methods { void* pad[49]; Animating* (*AsAnimating)(Entity*); }* methods; };
struct ModelInfo
{
    struct Methods
    {
        void* pad;
        void* (*Model)(ModelInfo*, int);
    }* methods;
};
extern "C" ModelInfo* g_ModelInfo_14D4EC360;
using StudioHitboxes::Wrapper;
extern "C" const byte g_EntityTag_1423A29D0;
extern "C" Entity* SQUserData_CastType(void*, void*, const void*);
extern "C" Wrapper* CBaseEntity_EnsureObjFD8_140B38A40(Animating*);
extern "C" void DevWarning_8ddb70(const char*, ...);
}

// @decomp va=0x140c483f0 symbol=GetHitboxGroup_140C483F0 status=cleaned name=GetHitboxGroup subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetHitboxGroup_140C483F0(void* instance, int index)
{
    Entity* entity;
    if (!instance || !(entity = SQUserData_CastType(instance, instance, &g_EntityTag_1423A29D0)))
    {
        DevWarning_8ddb70("Entity passed is not a valid entity");
        return -1;
    }
    auto* anim = entity->methods->AsAnimating(entity);
    if (!anim)
        return -1;
    Wrapper* wrapper = CBaseEntity_EnsureObjFD8_140B38A40(anim);
    if (!g_ModelInfo_14D4EC360->methods->Model(g_ModelInfo_14D4EC360, anim->modelIndex) || !wrapper || index < 0)
        return -1;
    return StudioHitboxes::GetGroup(wrapper, index);
}
