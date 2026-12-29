// UpdateEnemyWithinRadiusEnumerator::EnumElement: filters enemy candidates by team/mask/distance and reports hits.
#include "tier0/platform.h"

namespace EnemyRadiusEnum
{
struct Vector
{
    float x, y, z;
};

struct BaseEntity
{
    void** vtbl;
    byte pad08[0x58c];
    u32 m_iTeamNum; // +0x594
    byte pad598[0x550];
    u64 m_iMaskAE8; // +0xae8
};

struct Enumerator
{
    byte pad00[0x08];
    BaseEntity* m_pOwner;   // +0x08
    float m_flRadiusSq;     // +0x10
    u32 m_iTeam;            // +0x14
    const Vector* m_pOrigin; // +0x18
};

extern "C" bool IsEnemyTeam_140BB6920(u32 teamA, u32 teamB);
extern "C" const Vector* GetCenter_140B38600(BaseEntity* ent);
extern "C" void ReportEnemy_140E94180(BaseEntity* owner, BaseEntity* enemy, const Vector* pos, u32 flags, void* unused);

using Bool1Fn = bool (*)(BaseEntity*, bool);
using Bool0Fn = bool (*)(BaseEntity*);
} // namespace EnemyRadiusEnum

// @decomp va=0x140cb5b10 symbol=UpdateEnemyWithinRadiusEnumerator_EnumElement_140CB5B10 status=cleaned name=UpdateEnemyWithinRadiusEnumerator::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool UpdateEnemyWithinRadiusEnumerator_EnumElement_140CB5B10(EnemyRadiusEnum::Enumerator* self, EnemyRadiusEnum::BaseEntity* ent)
{
    using namespace EnemyRadiusEnum;
    if (!IsEnemyTeam_140BB6920(self->m_iTeam, ent->m_iTeamNum))
        return true;

    if (reinterpret_cast<Bool1Fn>(ent->vtbl[0x6d0 / 8])(ent, true))
        return true;

    if (reinterpret_cast<Bool0Fn>(ent->vtbl[0x6e8 / 8])(ent))
        return true;

    if (!(ent->m_iMaskAE8 & self->m_pOwner->m_iMaskAE8))
        return true;

    const Vector* pos = GetCenter_140B38600(ent);
    const Vector* org = self->m_pOrigin;
    float dx = pos->x - org->x;
    float dy = pos->y - org->y;
    float dz = pos->z - org->z;
    if (dy * dy + dx * dx + dz * dz <= self->m_flRadiusSq)
        ReportEnemy_140E94180(self->m_pOwner, ent, pos, 7, nullptr);
    return true;
}
