// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"

namespace GameMovementLeaves
{

struct Vec3
{
    f32 x, y, z;
};

struct PlayerState
{
    u8   pad_00[0x1A6C];
    f32  m_flMaxDist_1A6C;
    u8   pad_1A70[0x628];
    Vec3 m_vecAccum_2098;
    u8   pad_20A4[0x5C8];
    Vec3 m_vecGroundNormal_266C;
};

struct GameMovement
{
    u8           pad_00[0x08];
    PlayerState* m_pPlayer;
};

static FORCEINLINE f32 Dot(Vec3 a, const Vec3& b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static FORCEINLINE f32 MinF(f32 a, f32 b)
{
    return (a < b) ? a : b;
}

// @decomp va=0x1408161e0 symbol=GameMovement_SubtractGroundNormal status=cleaned name=GameMovement::SubtractGroundNormal subsys=client_entities
extern "C" DECOMP_NOINLINE void GameMovement_SubtractGroundNormal(GameMovement* self, const Vec3* dir)
{
    PlayerState* p = self->m_pPlayer;
    f32 d = Dot(p->m_vecGroundNormal_266C, *dir);
    f32 amt = MinF(p->m_flMaxDist_1A6C, d);
    Vec3 n = p->m_vecGroundNormal_266C;
    p->m_vecAccum_2098.x -= n.x * amt;
    p->m_vecAccum_2098.y -= n.y * amt;
    p->m_vecAccum_2098.z -= n.z * amt;
}

} // namespace GameMovementLeaves
