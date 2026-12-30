// @decomp-flags /fp:precise
#include "mathlib/vector.h"

namespace
{
struct Manager { byte pad[0x100]; void* defs; };
struct Particle;
struct Matrix;
extern "C" Manager* g_Manager_14D4E6D68;
extern "C" u16 Find_140B1C900(void*, const char*);
extern "C" void* Lookup_140B1C8A0(void*, u16);
extern "C" Particle* Create_140903FC0(void*, void*, int, int, Vector, u64, bool, Matrix*);
}

// @decomp va=0x140904290 symbol=CreateParticleByName_140904290 status=cleaned name=CreateParticleByName subsys=client_entities
extern "C" DECOMP_NOINLINE Particle* CreateParticleByName_140904290(void* owner, const char* name, int attach, int index, const Vector& origin, Matrix* matrix, u64 visibility)
{
    auto defs = g_Manager_14D4E6D68->defs;
    u16 id = Find_140B1C900(defs, name);
    if (id != 0xffff)
        if (auto def = Lookup_140B1C8A0(defs, id))
            return Create_140903FC0(owner, def, attach, index, origin, visibility, false, matrix);
    return nullptr;
}

namespace
{
struct Attachments
{
    struct Methods { void* slots[26]; int (*Find)(Attachments*, const char*); }* methods;
};
struct Animated { byte pad[0x10]; Attachments attachments; };
struct Entity
{
    struct Methods { void* slots[34]; Animated* (*AsAnimated)(Entity*); }* methods;
};
struct Effects { void* table; Entity* entity; };
extern "C" Vector g_defaultVector_167215060;
}

static FORCEINLINE Particle* CreateForIndex(Effects* owner, const char* name, int attach, int index)
{
    Vector origin = g_defaultVector_167215060;
    auto defs = g_Manager_14D4E6D68->defs;
    u16 id = Find_140B1C900(defs, name);
    if (id != 0xffff)
        if (auto def = Lookup_140B1C8A0(defs, id))
            return Create_140903FC0(owner, def, attach, index, origin, ~0ull, false, nullptr);
    return nullptr;
}

// @decomp va=0x140903ea0 symbol=CreateParticleAtAttachment_140903EA0 status=cleaned name=CreateParticleAtAttachment subsys=client_entities
extern "C" DECOMP_NOINLINE Particle* CreateParticleAtAttachment_140903EA0(Effects* owner, const char* name, int attach, const char* point)
{
    Entity* entity = owner->entity;
    if (!entity || !entity->methods->AsAnimated(entity))
        return nullptr;
    auto& attachments = entity->methods->AsAnimated(entity)->attachments;
    int index = attachments.methods->Find(&attachments, point);
    if (index != -1)
    {
        return CreateForIndex(owner, name, attach, index);
    }
    return nullptr;
}
