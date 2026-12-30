// @decomp-ltcg
// @decomp-flags /fp:precise
#include "vphysics/body_prediction.h"

using PhysicsPrediction::Body;

// @decomp va=0x140a88750 symbol=PredictBodyTransform_140A88750 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void PredictBodyTransform_140A88750(Body* body, float dt, Vector* position, Vector4D* rotation)
{
    PhysicsPrediction::PredictBodyTransform(body, dt, position, rotation);
}
