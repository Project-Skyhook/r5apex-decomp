#include "mathlib/vector.h"
#include <intrin.h>

struct ParticleSys;

extern "C" void __fastcall sub_140b17e10(ParticleSys* p, s32 cp, bool flag, Vector* out);
extern "C" void __fastcall sub_14042ba20(const Vector* fwd, Vector* right, Vector* up);
extern "C" void __fastcall sub_1405a8bf0(ParticleSys* p, s32 cp, const Vector* fwd, const Vector* right, const Vector* up);

// @decomp va=0x140ae16d0 symbol=C_OP_SetCPOrientationToDirection_vfunc_14 status=cleaned name=C_OP_SetCPOrientationToDirection::vfunc_14 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_SetCPOrientationToDirection_vfunc_14(u8* self, ParticleSys* sys)
{
    Vector fwd, right, up;
    sub_140b17e10(sys, *reinterpret_cast<s32*>(self + 0x70), true, &fwd);
    const __m128i address = _mm_cvtsi64_si128(reinterpret_cast<s64>(self));
    self = reinterpret_cast<u8*>(_mm_cvtsi128_si64(address));
    sub_14042ba20(&fwd, &right, &up);
    sub_1405a8bf0(sys, *reinterpret_cast<s32*>(self + 0x74), &fwd, &right, &up);
}
