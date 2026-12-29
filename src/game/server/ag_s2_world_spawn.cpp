// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
// CWorld::Spawn: resets world entity origin/angles/movetype/bounds, sets effect flags, and runs world precache.
#include "tier0/platform.h"

namespace WorldSpawn
{
struct Vector
{
    float x, y, z;
};

struct BaseEntity
{
    void** vtbl;
    byte pad08[0x22c];
    u32 m_fEffects;        // +0x234
    byte pad238[0xf0];
    byte m_Collision[0x22c]; // +0x328
    Vector m_vecOrigin554; // +0x554
    byte pad560[0x724];
    s32 m_iFieldC84;       // +0xc84
};

extern "C" Vector g_vecZero_167215060;
extern "C" Vector g_vecAngleZero_167215070;
extern "C" void SetSolid_140B5DFD0(BaseEntity* self, s32 solid);
extern "C" void SetOrigin_140D02180(BaseEntity* self, const Vector* org);
extern "C" void SetAngles_140D02300(BaseEntity* self, const Vector* ang);
extern "C" void SetMoveType_140B61940(BaseEntity* self, s32 type);
extern "C" void SetCollisionBounds_140B73330(void* collision, const Vector* mins, const Vector* maxs);
extern "C" void WorldPrecache_140E56540(BaseEntity* self);

using NotifyFn = void (*)(BaseEntity*, void*);
} // namespace WorldSpawn

// @decomp va=0x140e56440 symbol=CWorld_Spawn_140E56440 status=cleaned name=CWorld::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CWorld_Spawn_140E56440(WorldSpawn::BaseEntity* self)
{
    using namespace WorldSpawn;
    if (g_vecZero_167215060.x != self->m_vecOrigin554.x ||
        g_vecZero_167215060.y != self->m_vecOrigin554.y ||
        g_vecZero_167215060.z != self->m_vecOrigin554.z)
    {
        SetSolid_140B5DFD0(self, 1);
        SetOrigin_140D02180(self, &g_vecZero_167215060);
    }
    SetAngles_140D02300(self, &g_vecAngleZero_167215070);
    SetMoveType_140B61940(self, 1);
    SetCollisionBounds_140B73330(self->m_Collision, &g_vecZero_167215060, &g_vecZero_167215060);

    u32 newFlags = self->m_fEffects | 0x200000u;
    if (self->m_fEffects != newFlags)
    {
        reinterpret_cast<NotifyFn>(self->vtbl[0x6f8 / 8])(self, &self->m_fEffects);
        self->m_fEffects = newFlags;
    }

    WorldPrecache_140E56540(self);
    self->m_iFieldC84 = 0x3fff;
}
