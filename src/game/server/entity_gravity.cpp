// @decomp-flags /fp:precise
#include "mathlib/vector.h"

extern "C" void CalcAbsoluteVelocity_140D00F10(u8*);
extern "C" void SetVelocity_140D01D90(u8*, const Vector*);
extern "C" void EntFinalizeMove_140BCCFC0(u8*);
extern "C" u8* g_pGravityConVar_14231ED78;

// @decomp va=0x140d80be0 size=215 symbol=Ent_ApplyGravityDrop_140D80BE0 status=cleaned name=ApplyGravityDrop subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_ApplyGravityDrop_140D80BE0(u8* self, float dt)
{
    float grav = (*reinterpret_cast<float (**)(u8*)>(*reinterpret_cast<u8**>(self) + 0x4f8))(self);
    float scale;
    if (grav == 0.0f)
        scale = 1.0f;
    else
        scale = (*reinterpret_cast<float (**)(u8*)>(*reinterpret_cast<u8**>(self) + 0x4f8))(self);
    if (u8(*reinterpret_cast<u32*>(self + 0x230) >> 12) & 1)
        CalcAbsoluteVelocity_140D00F10(self);
    {
        Vector velocity = *reinterpret_cast<Vector*>(self + 0x3dc);
        double g = *reinterpret_cast<float*>(g_pGravityConVar_14231ED78 + 0x68);
        velocity.z = static_cast<float>(velocity.z - g * (scale * 0.5) * dt);
        SetVelocity_140D01D90(self, &velocity);
    }
    return EntFinalizeMove_140BCCFC0(self);
}
