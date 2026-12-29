// Server AI get aim up and get aim right.
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Vector { float x, y, z; };
struct NPC
{
    struct Methods
    {
        void* reserved[310];
        Vector* (*GetAngles)(NPC*, Vector*);
    }* methods;
    byte pad[0x5c98 - 8];
    volatile float yaw, pitch;
};

extern "C" float Floor_141201848(float);
extern "C" void AngleVectors_14042C3A0(const Vector&, Vector*, Vector*, Vector*);
}

// @decomp va=0x140e89cf0 symbol=GetAimUp_140E89CF0 status=cleaned name=GetAimUp subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Vector* GetAimUp_140E89CF0(NPC* self, Vector* result)
{
    struct { Vector angles, base; } aim;
    const Vector* facing = self->methods->GetAngles(self, &aim.base);
    float yaw = self->yaw;
    aim.angles.x = self->pitch;
    float turns = (yaw + facing->y) / 360.0f;
    aim.angles.y = (turns - Floor_141201848(turns)) * 360.0f;
    aim.angles.z = 0;
    AngleVectors_14042C3A0(aim.angles, nullptr, nullptr, result);
    return result;
}

// @decomp va=0x140e89d80 symbol=GetAimRight_140E89D80 status=cleaned name=GetAimRight subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Vector* GetAimRight_140E89D80(NPC* self, Vector* result)
{
    struct { Vector angles, base; } aim;
    const Vector* facing = self->methods->GetAngles(self, &aim.base);
    float yaw = self->yaw;
    aim.angles.x = self->pitch;
    float turns = (yaw + facing->y) / 360.0f;
    aim.angles.y = (turns - Floor_141201848(turns)) * 360.0f;
    aim.angles.z = 0;
    AngleVectors_14042C3A0(aim.angles, nullptr, result, nullptr);
    return result;
}
