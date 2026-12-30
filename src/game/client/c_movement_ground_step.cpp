// @decomp-flags /d2SSAOptimizer-
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "game/shared/movement_ground_step.h"

using Layout = GroundStepLayout<0x1a6c, 0x266c, 0x118>;
using Movement = Layout::Movement;
extern "C" bool Move_CheckGround_140806CF0(Movement*, void*, Vector*, float, Vector);
extern "C" void Move_OnSlopeStep_1408161E0(Movement*, const Vector*);

// @decomp va=0x140806f20 symbol=Move_UpdateGroundStep_140806F20 status=cleaned name=Move_UpdateGroundStep subsys=client_entities
extern "C" DECOMP_NOINLINE bool Move_UpdateGroundStep_140806F20(Movement* self)
{
    return UpdateGroundStep<Layout>(self, Move_CheckGround_140806CF0, Move_OnSlopeStep_1408161E0);
}
