// @decomp-flags /d2SSAOptimizer-
// Server weapon network field mutator compiled without SSA optimization.

#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

struct GlobalVars_w3f_wn {
    u8 pad00[0x78];
    s16* changeFlags;
};

extern "C" {
    extern GlobalVars_w3f_wn* gpGlobals_w3f_wn;
}

// @decomp va=0x14101cc50 size=74 status=cleaned symbol=CWeaponX_UpdateClampedAmmo_w3f
extern "C" DECOMP_NOINLINE void CWeaponX_UpdateClampedAmmo_w3f(u8* self) {
    s32 val = *reinterpret_cast<s32*>(self + 0x1ac8);
    if (val <= 0) {
        val = 0;
    }
    if (*reinterpret_cast<s32*>(self + 0x1224) != val) {
        s16 idx = *reinterpret_cast<s16*>(self + 0x58);
        if (idx != -1) {
            _InterlockedOr16(gpGlobals_w3f_wn->changeFlags + 32 + idx, 0x200);
        }
        *reinterpret_cast<s32*>(self + 0x1224) = val;
    }
}
