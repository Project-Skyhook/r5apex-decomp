// @decomp-flags /fp:precise
// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from sh_combat_ops_ltcg_fpprecise_6.cpp ---
namespace ag_u0 {
// Source Engine game/shared: client weapon charge-fire state query and setter helpers.

namespace
{
struct WeaponCli_cf
{
    u8 pad00[0x7fc];
    u8 isPredicted;      // +0x7fc
    u8 pad7fd[0xb47];
    s32 state;           // +0x1344
    u8 pad1348[0x308];
    u32 chargeTimeStamp; // +0x1650
    f32 chargeFrac;      // +0x1654
    u8 pad1658[0x09];
    u8 flag1661;         // +0x1661
    u8 pad1662[0x6d2];
    f32 chargeTime;      // +0x1d34
};

struct GlobalTime_cf
{
    u8 pad00[0x28];
    u32 curTime;
};

extern "C" GlobalTime_cf* g_pGlobals_14171f448;
extern "C" void Weapon_Warn_1408ddb70(const char* fmt, ...);

static volatile u64 g_cf_sink;

static DECOMP_NOINLINE bool Cli_IsCharging_140a25f50(WeaponCli_cf* self)
{
    g_cf_sink = reinterpret_cast<u64>(self);
    return g_cf_sink != 0;
}

static __forceinline bool Cli_IsNotCharging(WeaponCli_cf* self)
{
    return (static_cast<u32>(self->state - 5) > 1u)
        && !Cli_IsCharging_140a25f50(self)
        && (self->flag1661 == 0);
}
} // namespace

extern "C" __declspec(dllexport) bool KeepCliCharging_140a25f50(WeaponCli_cf* self)
{
    return Cli_IsCharging_140a25f50(self);
}

// @decomp va=0x140a50800 symbol=CliCharge_IsActive_140a50800 status=cleaned name=sub_140a50800 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CliCharge_IsActive_140a50800(WeaponCli_cf* self)
{
    if (self->chargeTime == 0.0f)
    {
        Weapon_Warn_1408ddb70("Weapon does not have a charge fire mode");
        return false;
    }
    return !Cli_IsNotCharging(self);
}

// @decomp va=0x140a50bb0 symbol=CliCharge_SetFrac_140a50bb0 status=cleaned name=sub_140a50bb0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CliCharge_SetFrac_140a50bb0(WeaponCli_cf* self, f32 frac)
{
    if (self->chargeTime == 0.0f)
    {
        Weapon_Warn_1408ddb70("Weapon does not have a charge fire mode");
        return;
    }
    if (!self->isPredicted)
    {
        Weapon_Warn_1408ddb70("Cannot be called on nonpredicted weapons from client script");
        return;
    }
    self->chargeFrac = frac;
    self->chargeTimeStamp = g_pGlobals_14171f448->curTime;
}
} // namespace ag_u0

// --- Merged from sh_combat_ops_ltcg_fpprecise_7.cpp ---
namespace ag_u1 {
// game/shared: Squirrel native weapon charge-state bindings.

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
} // namespace ag_u1

// --- Merged from sh_combat_ops_ltcg_fpprecise_8.cpp ---
namespace ag_u2 {
// game/shared: weapon charge and switch-state helpers.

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
} // namespace ag_u2

// --- Merged from sh_combat_ops_ltcg_fpprecise_9.cpp ---
namespace ag_u3 {
// Source Engine: Combat target-relative angle projection using Atan2Turns (LTCG).

extern "C" {
    extern const __m128 g_Sign_141312B70;
    extern const __m128 g_Quarter_141312C50;
    extern const __m128 g_Eighth_1415BD340;
    extern const __m128d C15_1415BDE20, C13_1415BD6C0, C11_1415BDE90, C9_1415BD890;
    extern const __m128d C7_1415BDEA0, C5_1415BD8A0, C3_1415BDEC0, C1_1415BD8D0;
}

static DECOMP_NOINLINE __m128 Atan2Turns_1402FE780(const float* input)
{
    __m128 y = _mm_loadu_ps(input);
    __m128 x = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(y), 0x4e));
    __m128 signY = _mm_and_ps(g_Sign_141312B70, y);
    __m128 sign = _mm_xor_ps(_mm_and_ps(g_Sign_141312B70, x), signY);
    x = _mm_xor_ps(sign, x);
    __m128d t = _mm_cvtps_pd(_mm_div_ps(_mm_sub_ps(y, x), _mm_add_ps(x, y)));
    __m128d t2 = _mm_mul_pd(t, t);
    __m128d t4 = _mm_mul_pd(t2, t2);
    __m128d t8 = _mm_mul_pd(t4, t4);
    __m128d a = _mm_add_pd(_mm_mul_pd(C15_1415BDE20, t2), C13_1415BD6C0);
    __m128d b = _mm_add_pd(_mm_mul_pd(C11_1415BDE90, t2), C9_1415BD890);
    __m128d c = _mm_add_pd(_mm_mul_pd(C7_1415BDEA0, t2), C5_1415BD8A0);
    __m128d d = _mm_add_pd(_mm_mul_pd(C3_1415BDEC0, t2), C1_1415BD8D0);
    __m128d hi = _mm_add_pd(_mm_mul_pd(a, t4), b);
    __m128d lo = _mm_add_pd(_mm_mul_pd(c, t4), d);
    __m128d value = _mm_mul_pd(_mm_add_pd(_mm_mul_pd(hi, t8), lo), t);
    __m128 angle = _mm_sub_ps(_mm_cvtpd_ps(value), g_Eighth_1415BD340);
    return _mm_add_ps(_mm_xor_ps(angle, sign), _mm_xor_ps(g_Quarter_141312C50, signY));
}

static FORCEINLINE float Atan2Rad_w6c(float y, float x)
{
    __m128 v = _mm_shuffle_ps(_mm_set_ss(y), _mm_set_ss(x), 0);
    return _mm_cvtss_f32(Atan2Turns_1402FE780((const float*)&v)) * 6.2831854820251465f;
}

struct Vec3_fba { float x, y, z; };

// @decomp va=0x140fbaaa0 symbol=ProjectTargetAngles_fbaaa0 status=cleaned name=sub_140fbaaa0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ProjectTargetAngles_fbaaa0(
    Vec3_fba* out, const Vec3_fba* target, const Vec3_fba* origin, const Vec3_fba* fwd, const Vec3_fba* right, const Vec3_fba* up, float fovDeg)
{
    float dx = target->x - origin->x;
    float dy = target->y - origin->y;
    float dz = target->z - origin->z;
    float z = dx * fwd->x + dy * fwd->y + dz * fwd->z;
    if (z <= 0.0f)
        return false;
    float halfFov = fovDeg * 0.5f;
    float x = dx * right->x + dy * right->y + dz * right->z;
    float y = -(dx * up->x + dy * up->y + dz * up->z);
    out->x = Atan2Rad_w6c(x, z) / halfFov;
    out->y = Atan2Rad_w6c(y, z) / halfFov;
    out->z = 0.0f;
    return true;
}

extern "C" __declspec(dllexport) bool __keep_ProjectTargetAngles_fbaaa0(
    Vec3_fba* out, const Vec3_fba* target, const Vec3_fba* origin, const Vec3_fba* fwd, const Vec3_fba* right, const Vec3_fba* up, float fovDeg)
{
    return ProjectTargetAngles_fbaaa0(out, target, origin, fwd, right, up, fovDeg);
}
extern "C" __declspec(dllexport) __m128 __keep_Atan2Turns_1402FE780(const float* input)
{
    return Atan2Turns_1402FE780(input);
}
} // namespace ag_u3
