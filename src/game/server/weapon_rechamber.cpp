// @decomp-flags /d2SSAOptimizer-
#include "tier0/pointer_bits.h"

namespace
{
struct WeaponState
{
    virtual void Changed(void*) = 0;
};
}

extern "C" const char* Entity_GetDebugName_140B61E30(byte* entity);
extern "C" void Warning_1408DDB70(const char* format, ...);

// @decomp va=0x141013220 size=228 symbol=ForceRechamberMilestone_141013220 status=cleaned name=ForceRechamberMilestone subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ForceRechamberMilestone_141013220(byte* self, int milestone)
{
    if (!self[0x1961])
        return Warning_1408DDB70("ForceRechamberMilestone: Cannot force a rechamber on weapon '%s' that is not semi-auto.", Entity_GetDebugName_140B61E30(self));
    if (*reinterpret_cast<float*>(self + 0x1c90) <= 0.f)
        return Warning_1408DDB70("ForceRechamberMilestone: Cannot force a rechamber on weapon '%s' that does not have rechamber time.", Entity_GetDebugName_140B61E30(self));
    if (unsigned(milestone) >= 4)
        return Warning_1408DDB70("ForceRechamberMilestone: Rechamber milestone %i out of range ( 0 to %i ) on weapon '%s'.", milestone, 4, Entity_GetDebugName_140B61E30(self));

    byte& forced = self[0x1296];
    int& field = *reinterpret_cast<int*>(self + 0x12f0);
    if (forced != 1)
    {
        WeaponState* state = reinterpret_cast<WeaponState*>(self + 0x1258);
        state->Changed(&forced);
        forced = 1;
    }
    _ReadWriteBarrier();
    if (field != milestone)
    {
        WeaponState* state = reinterpret_cast<WeaponState*>(self + 0x1258);
        state->Changed(reinterpret_cast<int*>(PointerOps::ThroughSimd(self) + 0x12f0));
        *reinterpret_cast<int*>(self + 0x12f0) = milestone;
    }
}
