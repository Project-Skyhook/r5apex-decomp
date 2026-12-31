// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <intrin.h>

namespace CombatCharacter
{
struct Entity;
extern "C" void CalcAbsolutePosition_140D00790(Entity*);
extern "C" void AngleVectors_14042C3A0(const Vector&, Vector*, Vector*, Vector*);

struct Entity
{
    byte base[0x230];
    unsigned flags;
    byte pad[0x450 - 0x234];
    Vector origin, angles;
    byte reserved[0x15fc - 0x468];
    Vector gunPosition;

    FORCEINLINE void UpdateTransform()
    {
        if (static_cast<byte>(flags >> 11) & 1)
            CalcAbsolutePosition_140D00790(this);
    }
    FORCEINLINE const Vector& GetOrigin()
    {
        UpdateTransform();
        return origin;
    }
};
}
using namespace CombatCharacter;

// @decomp va=0x140cdb890 size=396 symbol=WeaponShootPosition_140CDB890 status=cleaned name=CBaseCombatCharacter::vfunc_326 subsys=server_and_world
extern "C" DECOMP_NOINLINE Vector* WeaponShootPosition_140CDB890(Entity* entity, Vector* out)
{
    Vector forward, right, up;
    entity->UpdateTransform();
    AngleVectors_14042C3A0(entity->angles, &forward, &right, &up);
    const float z = entity->gunPosition.z;
    const float x = entity->gunPosition.x;
    _ReadBarrier();
    const Vector upOffset = up.Scale(z);
    const Vector rightOffset = right.Scale(x);
    const Vector forwardOffset = forward.Scale(entity->gunPosition.y);
    Vector result = entity->GetOrigin().Add(forwardOffset).Add(rightOffset).Add(upOffset);
    out->x = result.x;
    out->y = result.y;
    out->z = result.z;
    return out;
}
