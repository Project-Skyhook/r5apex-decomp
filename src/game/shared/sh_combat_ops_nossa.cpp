// @decomp-flags /d2SSAOptimizer-
// Consolidated Source Engine decompilation unit.
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>

// --- Merged from sh_combat_ops_nossa.cpp ---
namespace ag_u0 {
// Small combat/physics helper with non-SSA loop scheduling.


typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

struct Node_a8d2c0_w3d {
    u8 pad00[0x20];
    s32 m_x00;
    u8 pad24[0x0c];
    u32 m_flags;
};

// @decomp va=0x140a8d2c0 size=98 status=cleaned symbol=Phys_sub_a8d2c0_w3d
extern "C" DECOMP_NOINLINE void Phys_sub_a8d2c0_w3d(
    Node_a8d2c0_w3d* self, void* a, void* b, s32 count)
{
    u32 baseFlags = self->m_flags & ~2u;
    self->m_flags = baseFlags;
    void* pA = a ? a : b;
    void* pB = a ? b : nullptr;
    u32 elemFlags = a ? baseFlags : (baseFlags | 2u);
    if (count > 0) {
        u8* cur = reinterpret_cast<u8*>(self) + 0x20;
        for (s32 i = 0; i < count; ++i) {
            *reinterpret_cast<u32*>(cur + 0x10) = elemFlags;
            *reinterpret_cast<s32*>(cur) = 0;
            *reinterpret_cast<void**>(cur + 0x20) = pA;
            *reinterpret_cast<void**>(cur + 0x38) = pB;
            cur += 0x150;
        }
    }
}
} // namespace ag_u0

// --- Merged from sh_combat_ops_nossa_2.cpp ---
namespace ag_u1 {
// Server entity network flag mutator.


typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef long long s64;

#define DECOMP_NOINLINE __declspec(noinline)

struct CBaseEntity_w3e_tn {
    void** vftable;
    u32 m_hEnt;
    u8 pad0c[0x4c];
    s16 m_edict;
};

struct CGlobalVarsBase_w3e_tn {
    u8 pad00[0x10];
    float m_flCurTime;
    u8 pad14[0x64];
    u8* m_pEdicts;
};

extern "C" {
    extern CGlobalVarsBase_w3e_tn* gpGlobals_w3e_tn;
}

static __forceinline void MarkEdictChanged_w3e_tn(CBaseEntity_w3e_tn* ent) {
    s16 idx = ent->m_edict;
    if (idx != -1) {
        u16* pFlags = reinterpret_cast<u16*>(gpGlobals_w3e_tn->m_pEdicts + static_cast<s64>(idx) * 2 + 0x40);
        _InterlockedOr16(reinterpret_cast<short*>(pFlags), 0x200);
    }
}

static __forceinline void SetNetU32_w3e_tn(CBaseEntity_w3e_tn* ent, u32* p, u32 val) {
    if (*p != val) {
        MarkEdictChanged_w3e_tn(ent);
        *p = val;
    }
}

// @decomp va=0x14103c910 size=77 status=cleaned symbol=Entity_SetFlag5B4Bit6_w3e
extern "C" DECOMP_NOINLINE void Entity_SetFlag5B4Bit6_w3e(CBaseEntity_w3e_tn* self, bool on) {
    u32* p = reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0x5b4);
    if (on) {
        SetNetU32_w3e_tn(self, p, *p | (1u << 6));
    } else {
        SetNetU32_w3e_tn(self, p, *p & ~(1u << 6));
    }
}
} // namespace ag_u1

// --- Merged from sh_combat_ops_nossa_3.cpp ---
namespace ag_u2 {
// Server weapon network field mutator compiled without SSA optimization.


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
} // namespace ag_u2
