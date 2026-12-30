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
