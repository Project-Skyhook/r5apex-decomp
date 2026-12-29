// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// Wave 2c server_and_world entity utilities.

#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace AgW2CMiscEntities
{

struct Vector
{
    float x, y, z;
};

struct CGlobalVars
{
    u8 pad00[0x10];
    float curtime;    // +0x10
    u8 pad14[0x28];
    s32 gameState3C;  // +0x3c
    u8 pad40[0x38];
    u8* pEdicts;      // +0x78
};

struct CTetherSlot
{
    u8 pad00[0x14];
    float m_flTimer;  // +0x14
    u8 pad18[0x08];
    u32 m_nId;        // +0x20
    u8 pad24[0x04];
};

struct CBaseEnt
{
    void** vtable;
    u8 pad08[0x50];
    s16 m_edict;           // +0x58
    u8 pad5A[0xa86];
    CBaseEnt* m_pOwnerAE0; // +0xae0
};

struct CClassDesc
{
    u8 pad00[0x25a];
    u16 m_wOffset25A;      // +0x25a
};

struct CTitanEnt
{
    u8 pad00[0x15a8];
    CClassDesc* m_pDesc15A8; // +0x15a8
    u8 pad15B0[0x11a0];
    s32 m_nKind2750;         // +0x2750
};

extern "C"
{
    extern CGlobalVars* gpGlobals_14D4EC368;
    void Dispatch47710_140C7D600(void* a, void* b, void* c, Vector* d);
    void Warning_1408DDB70(const char* fmt, ...);
}

static DECOMP_FORCEINLINE void NetworkStateChanged_Edict(CBaseEnt* ent)
{
    if (ent->m_edict != -1)
    {
        s64 idx = ent->m_edict;
        _InterlockedOr16(reinterpret_cast<volatile short*>(gpGlobals_14D4EC368->pEdicts + 0x40 + idx * 2), 0x200);
    }
}

// @decomp va=0x140c33110 symbol=Entity_MarkNetworkDirty_140C33110 status=cleaned name=sub_140c33110 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_MarkNetworkDirty_140C33110(CBaseEnt* self)
{
    if (reinterpret_cast<bool (*)(CBaseEnt*)>(self->vtable[0x2e8 / 8])(self))
    {
        CBaseEnt* target = reinterpret_cast<bool (*)(CBaseEnt*)>(self->vtable[0x2e8 / 8])(self) ? self : nullptr;
        NetworkStateChanged_Edict(target);
        return;
    }
    if (reinterpret_cast<bool (*)(CBaseEnt*)>(self->vtable[0x230 / 8])(self))
    {
        CBaseEnt* target = reinterpret_cast<bool (*)(CBaseEnt*)>(self->vtable[0x230 / 8])(self) ? self : nullptr;
        NetworkStateChanged_Edict(target);
        return;
    }
    if (reinterpret_cast<bool (*)(CBaseEnt*)>(self->vtable[0x2f8 / 8])(self))
    {
        NetworkStateChanged_Edict(self);
        return;
    }
    NetworkStateChanged_Edict(self->m_pOwnerAE0);
}

// @decomp va=0x140c47710 symbol=Wrapper47710_140C47710 status=cleaned name=sub_140c47710 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* Wrapper47710_140C47710(void* a, void* b, void* c)
{
    Vector tmp;
    Vector copy = tmp;
    Dispatch47710_140C7D600(a, b, c, &copy);
    return a;
}

// @decomp va=0x140cdfcb0 symbol=Entity_IsTetherValid_140CDFCB0 status=cleaned name=sub_140cdfcb0 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool Entity_IsTetherValid_140CDFCB0(u8* self, u32 tetherId)
{
    u32 slot = tetherId & 0xf;
    if (slot < 2)
    {
        CTetherSlot* p = reinterpret_cast<CTetherSlot*>(self + (s64(slot) + 0x94) * 40);
        if (p->m_nId == tetherId && p->m_flTimer > 0.0f)
            return true;
    }
    else
    {
        Warning_1408DDB70("Tether ID %d can never be valid", tetherId);
    }
    return false;
}

// @decomp va=0x140cd75d0 symbol=IsValidTitanTarget_140CD75D0 status=cleaned name=sub_140cd75d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool IsValidTitanTarget_140CD75D0(CBaseEnt* self, CTitanEnt* target)
{
    if (target && static_cast<u32>(target->m_nKind2750 - 1) > 4)
    {
        if (!reinterpret_cast<bool (*)(CBaseEnt*)>(self->vtable[0x2f0 / 8])(self))
        {
            CClassDesc* desc = target->m_pDesc15A8;
            const char* name = reinterpret_cast<const char*>(desc) + desc->m_wOffset25A + 0x6f8;
            if (strcmp(name, "titan") != 0)
                return false;
        }
        return static_cast<u32>(gpGlobals_14D4EC368->gameState3C - 1) > 1;
    }
    return false;
}

} // namespace AgW2CMiscEntities
