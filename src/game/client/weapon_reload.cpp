// @decomp-ltcg
// @decomp-flags /fp:precise
#include "game/client/entity_root_parent.h"
#include "game/shared/entity_handle.h"
#include "tier0/pointer_bits.h"

namespace
{
struct ClientClock
{
    byte pad00[0x28];
    float curtime;
};

struct PlayerReload
{
    byte pad00[0x730];
    bool blocked;
    byte pad731[0x1764 - 0x731];
    s32 state;
    byte pad1768[0x28];
    float start;
    float end;
};

struct ClientReload
{
    byte pad00[0x1300];
    u32 owner;
    byte pad1304[4];
    float nextPrimary;
    float nextSecondary;
    byte pad1310[0x24];
    s32 clip;
    s32 reserve;
    byte pad133c[8];
    s32 state;
    byte pad1348[2];
    bool blocked;
    byte pad134b[0xfd];
    bool canReload;
    byte pad1449[0x164c - 0x1449];
    float graceStart;
    float graceEnd;
    byte pad1654[0x1661 - 0x1654];
    bool charging;
    byte pad1662[0x1d34 - 0x1662];
    float graceDuration;
    byte pad1d38[0x1d5c - 0x1d38];
    bool useGrace;
    byte pad1d5d[0x23f9 - 0x1d5d];
    bool allowZoomed;
    bool allowHip;
    bool allowDuringAction;
    byte pad23fc;
    bool requireBusy;
};

extern "C" {
extern ClientClock* g_pGlobals_14171F448;
int Weapon_CheckPlayer_A5A6A0(ClientReload*);
int Weapon_GetOwnerAmmo_Cl_140A5A830(ClientReload*);
float Zoom_140865D90(PlayerReload*);
}

// @decomp va=0x140a25f50 symbol=Grace_140A25F50 linkage=internal caller=IsBusy_140A50760 status=cleaned name=Weapon_IsInGraceWindow subsys=weapons_and_combat
static DECOMP_NOINLINE bool Grace_140A25F50(const ClientReload* self)
{
    const float start = self->graceStart;
    const bool active = start > self->graceEnd && start != 0.0f;
    if (self->useGrace)
    {
        const float duration = self->graceDuration;
        if ((g_pGlobals_14171F448->curtime - start < duration || !(duration > 0.0f)) && active)
            return true;
    }
    return false;
}

// @decomp va=0x140a50760 symbol=IsBusy_140A50760 linkage=internal caller=ClientWeapon_CanReload_1409F68B0 status=cleaned name=ClientWeapon_IsBusy subsys=weapons_and_combat
static DECOMP_NOINLINE bool IsBusy_140A50760(const ClientReload* self)
{
    const auto state = static_cast<u32>(self->state) - 5;
    return state <= 1 || Grace_140A25F50(self) || self->charging;
}

static FORCEINLINE PlayerReload* GetPlayer(u32 handle)
{
    if (!EntityHandles::IsAssigned(handle))
        return nullptr;

    const auto index = static_cast<u16>(_mm_cvtsi128_si32(_mm_cvtsi32_si128(handle)));
    const auto* base = g_entList_141f33f58;
    if ((base + index)->serial != handle >> 16)
        return nullptr;
    u8* entity = (base + index)->ent;

    if (!entity)
        return nullptr;
    using AsPlayer = PlayerReload* (*)(u8*);
    return PointerOps::ThroughCarry(*reinterpret_cast<AsPlayer**>(entity))[0x550 / 8](entity);
}
}

// @decomp va=0x1409f68b0 symbol=ClientWeapon_CanReload_1409F68B0 status=cleaned name=ClientWeapon_CanReload subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClientWeapon_CanReload_1409F68B0(ClientReload* self)
{
    if (!self->canReload)
        return false;

    const __m128 maximum = _mm_max_ss(_mm_load_ss(&self->nextPrimary), _mm_set_ss(self->nextSecondary));
    const __m128 now = _mm_set_ss(g_pGlobals_14171F448->curtime);
    if (!(_mm_cvtss_f32(now) >= _mm_cvtss_f32(maximum)))
    {
        const s32 state = self->state;
        if (state == 9)
        {
            if (!self->allowDuringAction)
                return false;
        }
        else if (state != 1 && state != 3)
        {
            return false;
        }
    }
    if (self->blocked)
        return false;

    const s32 clip = self->clip;
    if (!clip)
        return false;
    const s32 ammo = !Weapon_CheckPlayer_A5A6A0(self) ? self->reserve : Weapon_GetOwnerAmmo_Cl_140A5A830(self);
    if (clip + ammo == 0)
        return false;

    PlayerReload* owner = GetPlayer(self->owner);
    if (!owner || owner->blocked)
        return false;

    const float cur = g_pGlobals_14171F448->curtime;
    if (cur >= owner->start && owner->end >= cur)
        return false;

    const s32 ownerState = owner->state;
    if (ownerState != 0 && (static_cast<u32>(ownerState) - 6) > 3)
        return false;

    if (self->requireBusy && !IsBusy_140A50760(self))
        return false;

    if (Zoom_140865D90(PointerOps::ThroughCarry(owner)) < 1.0f)
    {
        if (!self->allowHip)
            return false;
    }
    else if (!self->allowZoomed)
        return false;
    return true;
}
