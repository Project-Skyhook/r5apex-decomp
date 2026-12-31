// @decomp-ltcg
// @decomp-flags /fp:precise
#include "game/server/entity_slot_handle.h"

namespace
{
struct Globals
{
    byte pad[0x28];
    float curtime;
};

template<int State, int Window>
struct ChargeWeapon
{
    byte pad0[0x7fc];
    bool predicted;
    byte padPredicted[State - 0x7fd];
    int state;
    byte pad1[0x304];
    float startTime, previousTime, charge;
    byte pad2[9];
    bool charging;
    byte pad3[Window - State - 0x31e];
    float window, decay;
    byte pad4[12];
    float delay;
    byte pad5[16];
    bool grace;
    byte pad6[0x8b];
    float altRate;
    byte pad7[9];
    bool altActive;
};

using ServerWeapon = ChargeWeapon<0x1234, 0x1ca4>;
using ClientWeapon = ChargeWeapon<0x1344, 0x1d34>;
static_assert(offsetof(ServerWeapon, altRate) == 0x1d58, "Server charge layout");
static_assert(offsetof(ClientWeapon, altRate) == 0x1de8, "Client charge layout");

extern "C" Globals* globals_14D4EC368;
extern "C" float Weapon_GetAltChargeFraction_Server_141007420(ServerWeapon*);

static DECOMP_NOINLINE bool Weapon_IsInGraceWindow_Sv_140feab90(ServerWeapon* self)
{
    float start = self->startTime;
    bool active = (start > self->previousTime) && (start != 0.0f);
    if (self->grace)
    {
        float win = self->window;
        if ((globals_14D4EC368->curtime - start < win || !(win > 0.0f)) && active)
            return true;
    }
    return false;
}

static DECOMP_FORCEINLINE bool IsCharging(ServerWeapon* self)
{
    return (static_cast<u32>(self->state) - 5u) <= 1 ||
           Weapon_IsInGraceWindow_Sv_140feab90(self) ||
           self->charging != 0;
}

extern "C" Globals* globals_14171F448;
extern "C" float Weapon_GetAltChargeFraction_Client_140A435B0(ClientWeapon*);

static DECOMP_NOINLINE bool Weapon_IsInGraceWindow_Cl_140a25f50(ClientWeapon* self)
{
    float start = self->startTime;
    bool active = (start > self->previousTime) && (start != 0.0f);
    if (self->grace)
    {
        float win = self->window;
        if ((globals_14171F448->curtime - start < win || !(win > 0.0f)) && active)
            return true;
    }
    return false;
}

static DECOMP_FORCEINLINE bool IsCharging(ClientWeapon* self)
{
    return (static_cast<u32>(self->state) - 5u) <= 1 ||
           Weapon_IsInGraceWindow_Cl_140a25f50(self) ||
           self->charging != 0;
}

}

// @decomp va=0x141013470 size=274 status=cleaned subsys=weapons_and_combat symbol=Weapon_GetChargeFraction_Server_141013470
extern "C" DECOMP_NOINLINE float Weapon_GetChargeFraction_Server_141013470(ServerWeapon* self)
{
    if (self->altRate > 0.0f && self->altActive)
    {
        return Weapon_GetAltChargeFraction_Server_141007420(self);
    }
    float win = self->window;
    if (win > 0.0f && IsCharging(self))
    {
        return (globals_14D4EC368->curtime - self->startTime) / win;
    }
    if (IsCharging(self))
    {
        return 1.0f;
    }
    float decay = self->decay;
    if (decay <= 0.0f || (self->grace && self->startTime > self->previousTime))
    {
        return self->charge;
    }
    float raw = globals_14D4EC368->curtime - self->previousTime - self->delay;
    float elapsed = (raw < 0.f) ? 0.f : raw;
    float frac = self->charge - (elapsed / decay);
    if (frac <= 0.f)
        return 0.f;
    return frac;
}


// @decomp va=0x140a50850 size=274 status=cleaned subsys=weapons_and_combat symbol=Weapon_GetChargeFraction_Client_140A50850
extern "C" DECOMP_NOINLINE float Weapon_GetChargeFraction_Client_140A50850(ClientWeapon* self)
{
    if (self->altRate > 0.0f && self->altActive)
    {
        return Weapon_GetAltChargeFraction_Client_140A435B0(self);
    }
    float win = self->window;
    if (win > 0.0f && IsCharging(self))
    {
        return (globals_14171F448->curtime - self->startTime) / win;
    }
    if (IsCharging(self))
    {
        return 1.0f;
    }
    float decay = self->decay;
    if (decay <= 0.0f || (self->grace && self->startTime > self->previousTime))
    {
        return self->charge;
    }
    float raw = globals_14171F448->curtime - self->previousTime - self->delay;
    float elapsed = (raw < 0.f) ? 0.f : raw;
    float frac = self->charge - (elapsed / decay);
    if (frac <= 0.f)
        return 0.f;
    return frac;
}

extern "C" void DevWarning_8ddb70(const char*, ...);

// @decomp va=0x140a50b00 size=173 status=cleaned subsys=weapons_and_combat symbol=Weapon_SetChargeFraction_Client_140A50B00
extern "C" DECOMP_NOINLINE void Weapon_SetChargeFraction_Client_140A50B00(ClientWeapon* self, float fraction)
{
    float win = self->window;
    if (win == 0.0f)
    {
        DevWarning_8ddb70("Weapon does not have a charge fire mode");
        return;
    }
    if (!self->predicted)
    {
        DevWarning_8ddb70("Cannot be called on nonpredicted weapons from client script");
        return;
    }
    if (IsCharging(self) && win > 0.0f)
        self->startTime = globals_14171F448->curtime - win * fraction;
    else
        self->charge = fraction;
}

extern "C" bool EndAction_140A4C4F0(ClientWeapon*, bool, bool);

// @decomp va=0x140a4c410 size=54 status=cleaned subsys=weapons_and_combat symbol=Weapon_ResetCharge_Client_140A4C410
extern "C" DECOMP_NOINLINE bool Weapon_ResetCharge_Client_140A4C410(ClientWeapon* self)
{
    if (!IsCharging(self))
        return false;
    return EndAction_140A4C4F0(self, false, false);
}

extern "C" bool EndAction_14100F060(ServerWeapon*, bool, bool);

// @decomp va=0x14100f020 size=54 status=cleaned subsys=weapons_and_combat symbol=Weapon_ResetCharge_Server_14100F020
extern "C" DECOMP_NOINLINE bool Weapon_ResetCharge_Server_14100F020(ServerWeapon* self)
{
    if (!IsCharging(self))
        return false;
    return EndAction_14100F060(self, false, false);
}

namespace
{
struct EntTeamInfo
{
    u8 pad00[0x264];
    s32 state; // +0x264
};

struct TargetEnt
{
    byte reserved0[0x15a8];
    EntTeamInfo* info;
    byte reserved[0x2750 - 0x15b0];
    s32 state;
};

struct TargetWrap
{
    u8 pad00[0x44];
    u32 handle; // +0x44
};

struct CAI_CheckSelf
{
    struct Methods
    {
        void* reserved[0xa58 / sizeof(void*)];
        TargetWrap* (*GetTarget)(CAI_CheckSelf*);
    }* methods;
    u8 pad08[0xcfc];
    s32 mode;   // +0xd04
};

static_assert(offsetof(TargetEnt, info) == 0x15a8, "Target info offset");
static_assert(offsetof(TargetEnt, state) == 0x2750, "Target state offset");
static_assert(offsetof(CAI_CheckSelf, mode) == 0xd04, "Target mode offset");
}

// @decomp va=0x140e8e190 symbol=CAI_CheckTargetValid status=cleaned name=CAI_CheckTargetValid subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_CheckTargetValid(CAI_CheckSelf* self)
{
    const u32 mode = self->mode;
    if (mode >= 248u && mode <= 249u)
        return false;

    const u32 h = self->methods->GetTarget(self)->handle;
    TargetEnt* ent = nullptr;
    if (ServerHandles::IsAssigned(h))
    {
        const auto& entry = ServerHandles::g_EntInfoList_14241F1A8[u16(h)];
        if (entry.serial == (h >> 16))
            ent = reinterpret_cast<TargetEnt*>(entry.entity);
    }
    if (ent)
    {
        const s32 s = ent->state;
        if (s >= 1 && s <= 5)
        {
            const s32 ts = ent->info->state;
            if (ts != 3 && ts != 6)
                return false;
        }

        auto* weapon = reinterpret_cast<ServerWeapon*>(ent);
        if (weapon->window != 0.0f && IsCharging(weapon))
            return false;
    }
    return true;
}
