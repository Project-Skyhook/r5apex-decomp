// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include "tier0/pointer_bits.h"
#include "game/server/entity_list_iteration.h"

namespace
{
struct Projectile
{
    void** methods;
    byte pad08[0x230 - 8];
    u32 flags;
    byte pad234[0x3a0 - 0x234];
    u32 owner;
    byte pad3a4[0x3dc - 0x3a4];
    float velocity[3];
    byte pad3e8[0x450 - 0x3e8];
    float origin[3];
    byte pad45c[0x594 - 0x45c];
    u32 team;
    byte pad598[0x15f0 - 0x598];
    int damage, alternateDamage;
    byte pad15f8[0x1618 - 0x15f8];
    float blastRadius;
    byte pad161c[0x165c - 0x161c];
    float duration;
    byte pad1660[0x2388 - 0x1660];
    byte explosive;
    byte pad2389[0x2470 - 0x2389];
    float range;
};
static_assert(offsetof(Projectile, range) == 0x2470, "Projectile range offset");
}

extern "C" float DistanceToSegmentSquared_14042FAB0(const float* p, const float* a, const float* b, float* t);
extern "C" bool IsFriendlyTeam_Impl(u32 teamA, u32 teamB);
extern "C" void UpdateAbsPosition_140D00790(Projectile* ent);
extern "C" void CalcAbsoluteVelocity_140D00F10(Projectile* ent);

using ServerEntityIteration::g_EntList_14241F1A8;
extern "C" Projectile** g_Projectiles_1427D1440;
extern "C" int g_ProjectileCount_1427D1458;

static inline float FastSqrt(float x)
{
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x)));
}

// @decomp va=0x140c5d880 symbol=IsPlayerSafeFromProjectiles_Impl status=cleaned name=IsPlayerSafeFromProjectiles_Impl subsys=server_and_world
extern "C" DECOMP_NOINLINE bool IsPlayerSafeFromProjectiles_Impl(u8* playerInput, const float* pos)
{
    u8* player = PointerOps::ThroughCarry(playerInput);
    u32 team = *reinterpret_cast<u32*>(player + 0x594);
    if (team <= 1)
        return true;

    float height = *reinterpret_cast<float*>(player + 0x344) - *reinterpret_cast<float*>(player + 0x348);
    float radius = height * 2.5f;
    float radiusSq = radius * radius;

    using GetTeamFlagFn = int(__fastcall*)(u8*);
    using GetProjTypeFn = u32(__fastcall*)(Projectile*);
    int isSpecial = reinterpret_cast<GetTeamFlagFn>((*reinterpret_cast<void***>(player))[142])(player);

    Projectile** list = g_ProjectileCount_1427D1458 ? g_Projectiles_1427D1440 : nullptr;
    for (int i = 0; i < g_ProjectileCount_1427D1458; ++i)
    {
        Projectile* ent = list[i];
        if (IsFriendlyTeam_Impl(team, ent->team))
        {
            u32 ownerHandle = ent->owner;
            u8* owner;
            if (ownerHandle == ~0u || g_EntList_14241F1A8[u16(ownerHandle)].serial != (ownerHandle >> 16))
                owner = nullptr;
            else
                owner = g_EntList_14241F1A8[u16(ownerHandle)].m_pEntity;
            if (owner != player)
                continue;
        }

        if ((u8(ent->flags >> 11) & 1))
            UpdateAbsPosition_140D00790(ent);

        float* origin = ent->origin;
        pos = PointerOps::ThroughSimd(pos);
        float dx = _mm_cvtss_f32(_mm_sub_ss(_mm_set_ss(pos[0]), _mm_set_ss(origin[0])));
        float dy = pos[1] - origin[1];
        float dz = pos[2] - origin[2];

        if (ent->explosive && ent->duration > 0.0f)
        {
            int dmg;
            if (!isSpecial)
                dmg = ent->damage;
            else
                dmg = ent->alternateDamage;
            if (static_cast<float>(dmg) == 0.0f)
                continue;
            float blastRadius = ent->blastRadius;
            float distSq = (dy * dy + dx * dx) + dz * dz;
            if (blastRadius * blastRadius > distSq)
                return false;
        }
        else
        {
            if (reinterpret_cast<GetProjTypeFn>(ent->methods[61])(ent) != 3 &&
                reinterpret_cast<GetProjTypeFn>(ent->methods[61])(ent) != 4)
                continue;
            float distSq = (dy * dy + dx * dx) + dz * dz;
            if (distSq > 1000000.0f)
                continue;
            if ((u8(ent->flags >> 12) & 1))
                CalcAbsoluteVelocity_140D00F10(ent);
            float* vel = ent->velocity;
            float dot = (vel[0] * dx + vel[1] * dy) + vel[2] * dz;
            if (dot < 0.0f || FastSqrt(distSq) > ent->range)
                continue;
            float pt[3];
            pt[0] = vel[0] + origin[0];
            pt[1] = vel[1] + origin[1];
            pt[2] = vel[2] + origin[2];
            if (radiusSq > DistanceToSegmentSquared_14042FAB0(pos, origin, pt, nullptr))
                return false;
        }
    }

    return true;
}
