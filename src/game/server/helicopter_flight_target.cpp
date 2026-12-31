#include "mathlib/vector.h"
#include "game/server/entity_slot_handle.h"

namespace
{
struct HelicopterState
{
    u8 reserved0[0xe74];
    Vector orientation;
    u8 reserved1[0x6668 - 0xe80];
    ServerHandles::SlotHandle target;
};
extern "C" void GetAttachAngles_140CC95D0(HelicopterState*, Vector*, float);
extern "C" void AngleVectors_14042AE00(const Vector*, Vector*, Vector*);
extern "C" void SetLocalVel_140D025E0(HelicopterState*, const Vector*);
extern "C" void UpdateFlightTarget_140CB12F0(HelicopterState*, u8*);
}

// @decomp va=0x140d2d2c0 size=131 status=cleaned subsys=server_and_world symbol=Helicopter_UpdateFlightTarget_140D2D2C0
extern "C" DECOMP_NOINLINE void Helicopter_UpdateFlightTarget_140D2D2C0(HelicopterState* self)
{
    {
        struct { Vector angles; u32 reserved; Vector velocity; } vectors;
        GetAttachAngles_140CC95D0(self, &vectors.angles, 0.0f);
        AngleVectors_14042AE00(&vectors.angles, &self->orientation, &vectors.velocity);
        SetLocalVel_140D025E0(self, &vectors.velocity);
    }
    UpdateFlightTarget_140CB12F0(self, self->target.Resolve<false>());
}
