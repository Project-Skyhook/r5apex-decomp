#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Entity { struct Methods { void* pad[34]; byte* (*AsAnimating)(Entity*); }* methods; };
struct Renderable { struct Methods { void* pad[11]; void* (*Model)(Renderable*); }* methods; };
struct Hitbox { int bone, group; byte pad[0x24]; };
struct HitboxSet { int name, count, offset; };
struct Header { byte pad[0xb4]; int offset; };
struct Wrapper { void* table; Header* header; };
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
    Header* header = wrapper->header;
    auto* set = reinterpret_cast<HitboxSet*>(reinterpret_cast<byte*>(header) + static_cast<const volatile Header*>(header)->offset);
    if (index >= (set ? set->count : 0))
        return -1;
    auto* boxes = reinterpret_cast<Hitbox*>(reinterpret_cast<byte*>(set) + set->offset);
    auto* boxInput = set ? &boxes[index] : nullptr;
    u64 boxBits;
    _addcarry_u64(0, reinterpret_cast<u64>(boxInput), 0, &boxBits);
    decltype(boxInput) box = reinterpret_cast<decltype(boxInput)>(boxBits);
    return box->group;
}
