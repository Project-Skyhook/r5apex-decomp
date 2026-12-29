// @decomp-ltcg
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
// game/shared: Squirrel native weapon charge-state bindings.
#include "tier0/platform.h"

namespace SqWepW3KL {

struct CBaseEntity {
    u8 pad00[0x1234];
    s32 m_state1234;       // 0x1234
    u8 pad1238[0x304];
    float m_flStart153C;   // 0x153C
    float m_flPrev1540;    // 0x1540
    u8 pad1544[0x0D];
    u8 m_flag1551;         // 0x1551
    u8 pad1552[0x752];
    float m_flWindow1CA4;  // 0x1CA4
    u8 pad1CA8[0x24];
    u8 m_flag1CCC;         // 0x1CCC
};

struct CGlobalVars {
    u8 pad00[0x28];
    float curtime;         // 0x28
};

struct SQSharedState {
    u8 pad00[0x4428];
    void* errCtx;          // 0x4428
    u8 pad4430[8];
    s32 errFlag;           // 0x4438
};

struct SQVM {
    u8 pad00[0x60];
    SQSharedState* sharedstate; // 0x60
};

extern "C" {
bool __fastcall sq_getentity_1410586E0_w3ksq(SQVM* vm, CBaseEntity** out);
void __fastcall sq_throwerror_141055B50_w3ksq(void* ctx, SQVM* vm);
void __fastcall sq_pushbool_141061CD0_w3ksq(SQVM* vm, s32 b);
void __fastcall sq_error_msg_1408DDB70_w3ksq(const char* msg, ...);
void __fastcall sub_14100F060_w3ksq(CBaseEntity* ent, s32 a, s32 b);
extern CGlobalVars* g_pGlobals_14D4EC368_w3ksq;
}

// Mirrors 0x140feab90 so LTCG keeps rcx live across the call site.
static DECOMP_NOINLINE bool IsInGraceWindow_Helper(CBaseEntity* self) {
    float start = self->m_flStart153C;
    bool active = (start > self->m_flPrev1540) && (start != 0.0f);
    if (!self->m_flag1CCC) {
        return false;
    }
    float win = self->m_flWindow1CA4;
    if (win > (g_pGlobals_14D4EC368_w3ksq->curtime - start) || win <= 0.0f) {
        return active;
    }
    return false;
}

static DECOMP_FORCEINLINE s32 CheckSqResult(SQVM* vm, s32 ret) {
    SQSharedState* ss = vm->sharedstate;
    if (ss->errFlag == 0) {
        return ret;
    }
    sq_throwerror_141055B50_w3ksq(ss->errCtx, vm);
    return -1;
}

} // namespace SqWepW3KL

using namespace SqWepW3KL;

extern "C" __declspec(dllexport) bool Keep_SqWepW3KL_Helper(CBaseEntity* e) {
    return IsInGraceWindow_Helper(e);
}

// @decomp va=0x141022c30 size=116 status=cleaned symbol=SQ_WeaponStopCharge_w3k
extern "C" DECOMP_NOINLINE s32 SQ_WeaponStopCharge_w3k(SQVM* vm) {
    CBaseEntity* ent;
    if (sq_getentity_1410586E0_w3ksq(vm, &ent)) {
        u32 st = static_cast<u32>(ent->m_state1234 - 5);
        if (st <= 1 || IsInGraceWindow_Helper(ent) || ent->m_flag1551) {
            sub_14100F060_w3ksq(ent, 0, 0);
        }
        return CheckSqResult(vm, 0);
    }
    return -1;
}

// @decomp va=0x141026fe0 size=177 status=cleaned symbol=SQ_WeaponIsCharging_w3k
extern "C" DECOMP_NOINLINE s32 SQ_WeaponIsCharging_w3k(SQVM* vm) {
    CBaseEntity* ent;
    if (!sq_getentity_1410586E0_w3ksq(vm, &ent)) {
        return -1;
    }
    s32 ret = 1;
    s32 charging;
    float win = ent->m_flWindow1CA4;
    if (win == 0.0f) {
        sq_error_msg_1408DDB70_w3ksq("Weapon does not have a charge fire mode");
        charging = 0;
    } else {
        u32 st = static_cast<u32>(ent->m_state1234 - 5);
        charging = (st <= 1 || IsInGraceWindow_Helper(ent) || ent->m_flag1551) ? 1 : 0;
    }
    sq_pushbool_141061CD0_w3ksq(vm, charging);
    SQSharedState* ss = vm->sharedstate;
    if (ss->errFlag != 0) {
        sq_throwerror_141055B50_w3ksq(ss->errCtx, vm);
        ret = -1;
    }
    return ret;
}
