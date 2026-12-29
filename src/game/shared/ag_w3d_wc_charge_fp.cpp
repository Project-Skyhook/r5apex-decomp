// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise /d2SSAOptimizer-
// Client and server weapon charge-fraction clamp helpers.

#include <stddef.h>
#include <xmmintrin.h>

typedef unsigned char u8;

#define DECOMP_NOINLINE __declspec(noinline)

extern "C" {
    float GetCharge_cl_w3d(void* self);
    float GetCharge_sv_w3d(void* self);
}

// @decomp va=0x140a50aa0 size=87 status=cleaned symbol=Weapon_GetChargeFrac_cl_w3d
extern "C" DECOMP_NOINLINE float Weapon_GetChargeFrac_cl_w3d(u8* self) {
    if (*reinterpret_cast<float*>(self + 0x1d34) == 0.0f) {
        if (!(*reinterpret_cast<float*>(self + 0x1de8) > 0.0f && self[0x1df5])) {
            return 0.0f;
        }
    }
    float v = GetCharge_cl_w3d(self);
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(v), _mm_setzero_ps()), _mm_set_ss(1.0f)));
}

// @decomp va=0x141013640 size=87 status=cleaned symbol=Weapon_GetChargeFrac_sv_w3d
extern "C" DECOMP_NOINLINE float Weapon_GetChargeFrac_sv_w3d(u8* self) {
    if (*reinterpret_cast<float*>(self + 0x1ca4) == 0.0f) {
        if (!(*reinterpret_cast<float*>(self + 0x1d58) > 0.0f && self[0x1d65])) {
            return 0.0f;
        }
    }
    float v = GetCharge_sv_w3d(self);
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(v), _mm_setzero_ps()), _mm_set_ss(1.0f)));
}
