// @decomp-ltcg
// @decomp-flags /d2SSAOptimizer- /fp:precise
// Server weapon networked field mutator (LTCG + SSAOpt- + fp:precise).

#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

struct GlobalVars_w3f_mel {
    u8 pad00[0x10];
    float curTime;
    u8 pad14[0x14];
    float realTime;
    u8 pad2c[0x4c];
    s16* changeFlags;
};

extern "C" {
    extern GlobalVars_w3f_mel* gpGlobals_w3f_mel;
    void __fastcall Wep_PreSync_w3f_mel(u8* self);
}

static __forceinline void MarkEdictChanged_w3f_mel(u8* ent) {
    s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
    if (idx != -1) {
        _InterlockedOr16(gpGlobals_w3f_mel->changeFlags + 32 + idx, 0x200);
    }
}

static __forceinline void SetNetFloat_w3f_mel(u8* ent, float* p, float val) {
    if (*p != val) {
        MarkEdictChanged_w3f_mel(ent);
        *p = val;
    }
}

static __forceinline void SetNetBool_w3f_mel(u8* ent, u8* p, u8 val) {
    if (*p != val) {
        MarkEdictChanged_w3f_mel(ent);
        *p = val;
    }
}

// @decomp va=0x14100e8c0 size=134 status=cleaned symbol=CWeaponX_UpdateThinkAndClearFlag_w3f
extern "C" DECOMP_NOINLINE void CWeaponX_UpdateThinkAndClearFlag_w3f(u8* self) {
    Wep_PreSync_w3f_mel(self);
    SetNetFloat_w3f_mel(self, reinterpret_cast<float*>(self + 0x11f8), gpGlobals_w3f_mel->realTime);
    SetNetBool_w3f_mel(self, self + 0x123a, 0);
}
