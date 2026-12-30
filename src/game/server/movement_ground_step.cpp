// @decomp-flags /d2SSAOptimizer-
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "game/shared/movement_ground_step.h"

using Layout = GroundStepLayout<0x5b00, 0x662c, 0x124>;
using Movement = Layout::Movement;
extern "C" bool Move_CheckGround_140B8B7C0(Movement*, void*, Vector*, float, Vector);
extern "C" void Move_OnSlopeStep_140B9AC40(Movement*, const Vector*);

// @decomp va=0x140b8b9f0 symbol=Move_UpdateGroundStep_140B8B9F0 status=cleaned name=Move_UpdateGroundStep subsys=particles
extern "C" DECOMP_NOINLINE bool Move_UpdateGroundStep_140B8B9F0(Movement* self)
{
    return UpdateGroundStep<Layout>(self, Move_CheckGround_140B8B7C0, Move_OnSlopeStep_140B9AC40);
}
