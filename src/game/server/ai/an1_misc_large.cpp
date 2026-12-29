// Server AI init components and aim at origin.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
struct Entity
{
    byte pad[0x230];
    unsigned flags;
    byte pad2[0x450 - 0x234];
    float origin[3];
};
extern "C" bool BaseCreateComponents_140CE4CD0(Entity*);
extern "C" bool CreateComponents_140EB88F0(Entity*);
extern "C" void CalcAbsPosition_140D00790(Entity*);
extern "C" void AimAt_140EBBFD0(Entity*, Entity*, const float*);
}

// @decomp va=0x140eb64d0 symbol=InitComponents_140EB64D0 status=cleaned name=InitComponents subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool InitComponents_140EB64D0(Entity* npc)
{
    if (!BaseCreateComponents_140CE4CD0(npc))
        return false;
    return CreateComponents_140EB88F0(npc);
}

// @decomp va=0x140ebbc30 symbol=AimAtOrigin_140EBBC30 status=cleaned name=AimAtOrigin subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AimAtOrigin_140EBBC30(Entity* npc, Entity* target)
{
    if (static_cast<byte>(target->flags >> 11) & 1)
        CalcAbsPosition_140D00790(target);
    AimAt_140EBBFD0(npc, target, target->origin);
}
