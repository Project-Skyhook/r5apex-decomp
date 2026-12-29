// Server AI CNPC_Flyer helper: ?get yaw velocity@flyer@ai flyer@@qeba?au angular velocity@2@xz.
#include "tier0/platform.h"

namespace AIFlyer
{
struct AngularVelocity
{
    float pitch, yaw, roll;
};
struct Flyer
{
    byte base[0x6680];
    float yawVelocity;

    AngularVelocity GetYawVelocity() const;
};

// @decomp va=0x140ec1f70 symbol=?GetYawVelocity@Flyer@AIFlyer@@QEBA?AUAngularVelocity@2@XZ status=cleaned name=CNPC_Flyer::vfunc_310 subsys=ai_and_nav
DECOMP_NOINLINE AngularVelocity Flyer::GetYawVelocity() const
{
    return {0.0f, yawVelocity, 0.0f};
}
}

