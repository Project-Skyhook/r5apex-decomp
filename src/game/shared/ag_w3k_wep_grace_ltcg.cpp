// @decomp-ltcg
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
// game/shared: weapon charge and switch-state helpers.
#include "tier0/platform.h"
#include <intrin.h>

namespace WepGraceW3K {

struct CBaseEntity {
    u8 pad00[0x58];
    s16 m_edictIndex;      // 0x058
    u8 pad5A[0x11DA];
    s32 m_state1234;       // 0x1234
    u8 pad1238[0x304];
    float m_flStart153C;   // 0x153C
    float m_flPrev1540;    // 0x1540
    float m_flCharge1544;  // 0x1544
    u8 pad1548[0x09];
    u8 m_flag1551;         // 0x1551
    u8 pad1552[0x526];
    u8 m_flag1A78;         // 0x1A78
    u8 pad1A79[0x22B];
    float m_flWindow1CA4;  // 0x1CA4
    u8 pad1CA8[0x22];
    u8 m_flag1CCA;         // 0x1CCA
    u8 pad1CCB;
    u8 m_flag1CCC;         // 0x1CCC
    u8 pad1CCD[0xA83];
    s32 m_mode2750;        // 0x2750
};

struct CGlobalVars {
    u8 pad00[0x28];
    float curtime;         // 0x28
    u8 pad2C[0x4C];
    u8* edictTable;        // 0x78
};

extern "C" {
void __fastcall sq_error_msg_1408DDB70_w3kg(const char* msg, ...);
extern CGlobalVars* g_pGlobals_14D4EC368_w3kg;
}

// Mirrors 0x140feab90 so LTCG keeps rcx live across the call site.
static DECOMP_NOINLINE bool IsInGraceWindow_Helper(CBaseEntity* self) {
    float start = self->m_flStart153C;
    bool active = (start > self->m_flPrev1540) && (start != 0.0f);
    if (!self->m_flag1CCC) {
        return false;
    }
    float win = self->m_flWindow1CA4;
    if (win > (g_pGlobals_14D4EC368_w3kg->curtime - start) || win <= 0.0f) {
        return active;
    }
    return false;
}

static DECOMP_FORCEINLINE void MarkEdictChanged(CBaseEntity* ent) {
    if (ent->m_edictIndex != -1) {
        _InterlockedOr16(
            reinterpret_cast<volatile short*>(
                g_pGlobals_14D4EC368_w3kg->edictTable + static_cast<s64>(ent->m_edictIndex) * 2 + 0x40),
            0x200);
    }
}

static DECOMP_FORCEINLINE bool IsCharging(CBaseEntity* self) {
    return static_cast<u32>(self->m_state1234 - 5) <= 1 ||
           IsInGraceWindow_Helper(self) ||
           self->m_flag1551 != 0;
}

} // namespace WepGraceW3K

using namespace WepGraceW3K;

extern "C" __declspec(dllexport) bool Keep_WepGraceW3K_Helper(CBaseEntity* e) {
    return IsInGraceWindow_Helper(e);
}

// @decomp va=0x141002fd0 size=126 status=cleaned symbol=Weapon_CanSwitchTo_w3k
extern "C" DECOMP_NOINLINE bool Weapon_CanSwitchTo_w3k(CBaseEntity* self, CBaseEntity* other) {
    if (!other) {
        return false;
    }
    s32 mode = self->m_mode2750;
    if (static_cast<u32>(mode - 1) > 4) {
        return true;
    }
    if (mode == 3) {
        return true;
    }
    if (static_cast<u32>(mode - 4) <= 1) {
        return true;
    }
    if (self->m_flag1A78 && self->m_state1234 == 0x11) {
        return true;
    }
    if (IsCharging(self) && self->m_flag1CCA) {
        if (static_cast<u32>(other->m_mode2750 - 4) <= 1) {
            return true;
        }
    }
    return false;
}

// @decomp va=0x1410136a0 size=247 status=cleaned symbol=Weapon_SetChargeFraction_w3k
extern "C" DECOMP_NOINLINE void Weapon_SetChargeFraction_w3k(CBaseEntity* self, float frac) {
    float win = self->m_flWindow1CA4;
    if (win == 0.0f) {
        sq_error_msg_1408DDB70_w3kg("Weapon does not have a charge fire mode");
        return;
    }
    if (IsCharging(self) && win > 0.0f) {
        float newStart = g_pGlobals_14D4EC368_w3kg->curtime - win * frac;
        if (self->m_flStart153C != newStart) {
            MarkEdictChanged(self);
            self->m_flStart153C = newStart;
        }
        return;
    }
    if (self->m_flCharge1544 != frac) {
        MarkEdictChanged(self);
        self->m_flCharge1544 = frac;
    }
}
