// @decomp-flags /d2SSAOptimizer-
// Server entity network flag mutator.

#include <stddef.h>
#include <stdint.h>
#include <intrin.h>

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
