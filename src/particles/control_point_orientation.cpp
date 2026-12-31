#include "tier0/pointer_bits.h"
#include "particles/control_point_position.h"
#include <intrin.h>

using ParticleSys = ParticleStorage::ParticleCollection;

extern "C" void __fastcall sub_140b17e10(ParticleSys* p, s32 cp, bool flag, Vector* out);
extern "C" void __fastcall VectorVectors_14042BA20(const Vector* fwd, Vector* right, Vector* up);

// @decomp va=0x140ae16d0 symbol=C_OP_SetCPOrientationToDirection_vfunc_14 status=cleaned name=C_OP_SetCPOrientationToDirection::vfunc_14 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_SetCPOrientationToDirection_vfunc_14(u8* self, ParticleSys* sys)
{
    Vector fwd, right, up;
    sub_140b17e10(sys, *reinterpret_cast<s32*>(self + 0x70), true, &fwd);
    self = PointerOps::ThroughSimd(self);
    VectorVectors_14042BA20(&fwd, &right, &up);
    SetControlPointOrientation_1405A8BF0(sys, *reinterpret_cast<s32*>(self + 0x74), &fwd, &right, &up);
}
