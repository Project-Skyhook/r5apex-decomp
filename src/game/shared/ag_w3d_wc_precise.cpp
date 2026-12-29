// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// Floating-point precise weapon helper.

#include <stddef.h>
#include <stdint.h>

typedef unsigned char u8;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

struct Weapon_5c770_w3d_fp {
    u8 pad00[0x1ab8];
    const u8* m_pB;
    const u8* m_pA;
};

extern "C" {
    u8 g_flagA_5c770_w3d_fp;
    u8 g_flagB_5c770_w3d_fp;
    u8 g_arg_5c770_w3d_fp;

    void Weapon_Do5c770_w3d_fp(void* self, float v, float v2);
    void Weapon_Post5c770_w3d_fp(const u8* pObj, void* arg, s32 zero);
}

// @decomp va=0x140a5c770 size=106 status=cleaned symbol=Weapon_sub5c770_w3d
extern "C" DECOMP_NOINLINE void Weapon_sub5c770_w3d(Weapon_5c770_w3d_fp* self, float v) {
    Weapon_Do5c770_w3d_fp(self, v, v);
    if (g_flagA_5c770_w3d_fp && !g_flagB_5c770_w3d_fp) {
        return;
    }
    const u8* p = nullptr;
    if (v < 1.0f) {
        p = self->m_pA;
        if (*p) {
            Weapon_Post5c770_w3d_fp(p, &g_arg_5c770_w3d_fp, 0);
            return;
        }
    }
    p = self->m_pB;
    if (*p) {
        Weapon_Post5c770_w3d_fp(p, &g_arg_5c770_w3d_fp, 0);
    }
}
