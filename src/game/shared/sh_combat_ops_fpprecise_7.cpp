// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include <stddef.h>
#include <stdint.h>
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from sh_combat_ops_fpprecise_22.cpp ---
namespace ag_u0 {
// Floating-point precise weapon helper.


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
} // namespace ag_u0

// --- Merged from sh_combat_ops_fpprecise_23.cpp ---
namespace ag_u1 {
// Particle initializer flag helper matched under /fp:precise.

typedef unsigned char u8;
typedef unsigned int u32;

#define DECOMP_NOINLINE __declspec(noinline)

struct CInitSeqCP_w3d {
    u8 pad00[0x78];
    u8 m_bLocal;
    u8 pad79[0x07];
    float m_vec[3];
};

extern "C" {
    float g_refVec_SeqCP_w3d[3];
}

// @decomp va=0x140ab7160 size=96 status=cleaned symbol=C_INIT_SequenceFromCP_vfunc7_w3d
extern "C" DECOMP_NOINLINE u32 C_INIT_SequenceFromCP_vfunc7_w3d(CInitSeqCP_w3d* self) {
    bool diff = !(g_refVec_SeqCP_w3d[0] == self->m_vec[0] &&
                  g_refVec_SeqCP_w3d[1] == self->m_vec[1] &&
                  g_refVec_SeqCP_w3d[2] == self->m_vec[2]);
    u32 flags = 0x200u;
    if (diff) {
        flags = 0x205u;
    }
    if (self->m_bLocal == 1) {
        flags |= 2u;
    }
    return flags;
}
} // namespace ag_u1

// --- Merged from sh_combat_ops_fpprecise_24.cpp ---
namespace ag_u2 {
// game/shared: weapon owner active charge check.

namespace WcHandlesFpW3L {

struct SvEntInfo {
    u8* m_pEntity;
    u32 m_serialNumber;
    u32 m_pad;
    u8 m_rest[0x20];
};
static_assert(sizeof(SvEntInfo) == 0x30, "SvEntInfo size");

extern "C" extern SvEntInfo g_svEntList_14241f1a8_w3lfp[];

static FORCEINLINE u8* ResolveSvHandleCheck(u32 handle) {
    u32 tmp;
    _addcarry_u32(0, handle, 0, &tmp);
    if (handle != 0xFFFFFFFFu) {
        SvEntInfo& e = g_svEntList_14241f1a8_w3lfp[static_cast<u16>(handle)];
        if (e.m_serialNumber == (handle >> 16)) {
            return e.m_pEntity;
        }
    }
    return nullptr;
}

} // namespace WcHandlesFpW3L

using namespace WcHandlesFpW3L;

// @decomp va=0x14101cf60 size=90 status=cleaned symbol=Weapon_OwnerHasActiveCharge_w3l
extern "C" DECOMP_NOINLINE bool Weapon_OwnerHasActiveCharge_w3l(u8* weapon) {
    u8* owner = ResolveSvHandleCheck(*reinterpret_cast<u32*>(weapon + 0x11f0));
    if (owner && *reinterpret_cast<float*>(owner + 0x15e8) != 0.0f) {
        return *reinterpret_cast<float*>(owner + 0x15e4) > -1.0f;
    }
    return false;
}
} // namespace ag_u2
