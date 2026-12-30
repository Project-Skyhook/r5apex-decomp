// @decomp-ltcg
#include "weapon_recoil_decay.h"
// @decomp-flags /fp:precise
// Source Engine: Weapon recoil pattern lookup for pitch/yaw kick (client and server).
#include "tier0/platform.h"

namespace
{
struct PatternStep
{
    float pitch;
    float yaw;
    float pad0;
    float pad1;
};

struct ViewkickPattern
{
    uint8_t pad_0000[0x20];
    int32_t m_numSteps;       // 0x20
    uint8_t pad_0024[0x8];
    PatternStep m_steps[64];   // 0x2c
};

static_assert(sizeof(ViewkickPattern) == 0x42c, "ViewkickPattern size");

struct ClientViewkickWeapon
{
    uint8_t pad_0000[0x1430];
    uint8_t m_flags;          // 0x1430
    uint8_t pad_1431[0x243];
    int32_t m_shotIndex;      // 0x1674
    uint8_t pad_1678[0x3b6];
    uint8_t m_bInvertYaw;     // 0x1a2e
    uint8_t pad_1a2f[0x475];
    int32_t m_patternIndex;   // 0x1ea4
    float m_pitchScale;       // 0x1ea8
    uint8_t pad_1eac[0x10];
    float m_yawScale;         // 0x1ebc
    uint8_t pad_1ec0[0x50];
    float m_stepDuration;     // 0x1f10
};

struct ServerViewkickWeapon
{
    uint8_t pad_0000[0x1320];
    uint8_t m_flags;          // 0x1320
    uint8_t pad_1321[0x243];
    int32_t m_shotIndex;      // 0x1564
    uint8_t pad_1568[0x436];
    uint8_t m_bInvertYaw;     // 0x199e
    uint8_t pad_199f[0x475];
    int32_t m_patternIndex;   // 0x1e14
    float m_pitchScale;       // 0x1e18
    uint8_t pad_1e1c[0x10];
    float m_yawScale;         // 0x1e2c
    uint8_t pad_1e30[0x50];
    float m_stepDuration;     // 0x1e80
};

extern "C" int g_numViewkickPatterns_14D4E6F5C;
extern "C" ViewkickPattern g_viewkickPatterns_1423950C0[];
struct RecoilGlobals { byte pad[0x28]; float simtime; };
extern "C" RecoilGlobals* g_pGlobals_14171F448;
extern "C" RecoilGlobals* g_pGlobals_14D4EC368;

static DECOMP_NOINLINE f32 Weapon_GetRecoilDecay_Cl_140a57480(const u8* self)
{
    return WeaponRecoilDecay<RecoilGlobals, g_pGlobals_14171F448, 0x1394, 0x18a4, 0x27e0, 0x19f1, 0x2a4c, 0x1310, 0x1304, 0x1f24, 0x1f28>(self);
}

static DECOMP_NOINLINE f32 Weapon_GetRecoilDecay_Sv_14101a210(const u8* self)
{
    return WeaponRecoilDecay<RecoilGlobals, g_pGlobals_14D4EC368, 0x1284, 0x1814, 0x2750, 0x1961, 0x29bc, 0x1200, 0x11f4, 0x1e94, 0x1e98>(self);
}
static FORCEINLINE const ViewkickPattern* GetPattern(int index)
{
    if (index < 0)
        return nullptr;
    if (index >= g_numViewkickPatterns_14D4E6F5C)
        return nullptr;
    return &g_viewkickPatterns_1423950C0[index];
}
} // namespace

// @decomp va=0x140a56460 size=239 symbol=Weapon_GetViewkickPatternOffset_Client_140A56460 status=cleaned name=Weapon_GetViewkickPatternOffset_Client subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float Weapon_GetViewkickPatternOffset_Client_140A56460(
    const ClientViewkickWeapon* self,
    int axis)
{
    int patternIdx = self->m_patternIndex;
    if (patternIdx != -1)
    {
        const ViewkickPattern* pattern = GetPattern(patternIdx);
        float stepDur = self->m_stepDuration;
        int shotIdx;
        if (stepDur <= 0.0f)
        {
            shotIdx = self->m_shotIndex;
        }
        else
        {
            float elapsed = Weapon_GetRecoilDecay_Cl_140a57480(reinterpret_cast<const u8*>(self));
            shotIdx = static_cast<int>(elapsed / stepDur);
        }
        int last = pattern->m_numSteps - 1;
        int clamped = (shotIdx < last) ? shotIdx : last;
        PatternStep step = pattern->m_steps[clamped];
        if (axis == 0)
            return step.yaw * self->m_pitchScale;
        return step.pitch * self->m_yawScale;
    }

    if (axis == 1)
    {
        if (self->m_bInvertYaw && (self->m_flags & 1))
            return -self->m_yawScale;
        return self->m_yawScale;
    }
    return self->m_pitchScale;
}

// @decomp va=0x141019450 size=239 symbol=Weapon_GetViewkickPatternOffset_Server_141019450 status=cleaned name=Weapon_GetViewkickPatternOffset_Server subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float Weapon_GetViewkickPatternOffset_Server_141019450(
    const ServerViewkickWeapon* self,
    int axis)
{
    int patternIdx = self->m_patternIndex;
    if (patternIdx != -1)
    {
        const ViewkickPattern* pattern = GetPattern(patternIdx);
        float stepDur = self->m_stepDuration;
        int shotIdx;
        if (stepDur <= 0.0f)
        {
            shotIdx = self->m_shotIndex;
        }
        else
        {
            float elapsed = Weapon_GetRecoilDecay_Sv_14101a210(reinterpret_cast<const u8*>(self));
            shotIdx = static_cast<int>(elapsed / stepDur);
        }
        int last = pattern->m_numSteps - 1;
        int clamped = (shotIdx < last) ? shotIdx : last;
        PatternStep step = pattern->m_steps[clamped];
        if (axis == 0)
            return step.yaw * self->m_pitchScale;
        return step.pitch * self->m_yawScale;
    }

    if (axis == 1)
    {
        if (self->m_bInvertYaw && (self->m_flags & 1))
            return -self->m_yawScale;
        return self->m_yawScale;
    }
    return self->m_pitchScale;
}
