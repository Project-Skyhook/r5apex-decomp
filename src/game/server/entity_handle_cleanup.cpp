#include "mathlib/vector.h"
#include <intrin.h>
#include "game/server/entity_handle_lookup.h"
#include "tier1/utlvector.h"

using namespace ServerHandles;

namespace
{
static FORCEINLINE u8* Resolve(const u32& h)
{
    if (h == ~0u)
        return nullptr;
    int index = h == ~0u ? 0xffff : int(h & 0xffff);
    const auto& entry = g_EntInfoList_14241F1A8[index];
    if (entry.serial != h >> 16)
        return nullptr;
    return entry.entity;
}
}

extern "C" void ClearWeapon_140B69CC0(u8*, int, int);
extern "C" CUtlVector<u32>** g_TeamHandles_165C56A00;

// @decomp va=0x140dc89e0 size=111 symbol=ClearThreeHandledWeapons_140DC89E0 status=cleaned name=sub_140dc89e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ClearThreeHandledWeapons_140DC89E0(u8* self)
{
    u32* handles = reinterpret_cast<u32*>(self + 0x6390);
    for (s32 i = 0; i < 3; ++i)
    {
        u8* ent = Resolve(handles[i]);
        if (!ent)
            break;
        ClearWeapon_140B69CC0(ent, 0, 0);
    }
}

// @decomp va=0x140e477c0 size=160 symbol=PruneTeamHandles_140E477C0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void PruneTeamHandles_140E477C0(s32 team)
{
    auto* handles = g_TeamHandles_165C56A00[team];
    for (s32 i = handles->m_Size - 1; i >= 0; --i)
    {
        u8* entity = Resolve(handles->Base()[i]);
        if (!entity || (entity[0x230] & 1))
        {
            if (handles->m_Size > 0)
            {
                if (i != handles->m_Size - 1)
                    handles->Base()[i] = handles->Base()[handles->m_Size - 1];
                --handles->m_Size;
            }
        }
    }
}

namespace
{
struct Globals
{
    u8 reserved[0x78];
    u8* m_pEdicts;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" void SetCollisionFlags_140B72A90(u8*, u32);
extern "C" void SetMovement_140CFA4A0(u8*, int, int);

static FORCEINLINE void NetworkStateChanged_0200(u8* ent)
{
    s16 edict = *reinterpret_cast<s16*>(ent + 0x58);
    if (edict != -1)
    {
        short* flags = reinterpret_cast<short*>(gpGlobals_14D4EC368->m_pEdicts + static_cast<s64>(edict) * 2 + 0x40);
        _InterlockedOr16(flags, 0x0200);
    }
}
}

// @decomp va=0x140ce4f70 size=253 symbol=DetachAndClearSolid_140CE4F70 status=cleaned name=sub_140ce4f70 subsys=server_and_world
extern "C" DECOMP_NOINLINE void DetachAndClearSolid_140CE4F70(u8* self)
{
    const u32& parent = *reinterpret_cast<u32*>(self + 0x310);
    const bool attached = (self[0xc8] & 1) && self[0x308] == 0 && Resolve(parent);
    if (!attached && !Resolve(parent))
        return;

    void** vtbl = *reinterpret_cast<void***>(self);
    reinterpret_cast<void (*)(u8*, s32, s32)>(vtbl[0xf8 / 8])(self, 0, -1);
    u32 flags = *reinterpret_cast<u32*>(self + 0xc8);
    if (flags & 1u)
    {
        u32 next = flags & ~1u;
        if (flags != next)
        {
            NetworkStateChanged_0200(self);
            *reinterpret_cast<u32*>(self + 0xc8) = next;
        }
    }
    u8* col = self + 0x328;
    SetCollisionFlags_140B72A90(col, *reinterpret_cast<u32*>(col + 0x28) & ~4u);
    SetMovement_140CFA4A0(self, 0, 0);
}

extern "C" void BreakAt_140D52520(u8*, Vector*, float);
extern "C" void OnBreak_140D4FD80(u8*, u8*);

// @decomp va=0x140d4f4d0 size=189 status=cleaned subsys=server_and_world symbol=CBreakableSurface_vfunc_63
extern "C" DECOMP_NOINLINE s32 CBreakableSurface_vfunc_63(u8* self, u8* info)
{
    if (*reinterpret_cast<float*>(info + 0x50) > 0.0f)
    {
        Vector pos = *reinterpret_cast<Vector*>(info + 0x10);
        BreakAt_140D52520(self, &pos, *reinterpret_cast<float*>(info + 0x50));
    }
    u8* attacker;
    if (!self[0xC44] && *reinterpret_cast<s32*>(info + 0x4C) == 1)
    {
        _ReadBarrier();
        attacker = Resolve(*reinterpret_cast<u32*>(info + 0x2C));
    }
    else if (*reinterpret_cast<u32*>(info + 0x4C) & 0x20u)
    {
        _ReadBarrier();
        const u32& h = *reinterpret_cast<const u32*>(info + 0x2C);
        attacker = Resolve(h);
        if (h == ~0u)
            goto missing;
    }
    else
        return 0;
    goto found;
missing:
    _ReadBarrier();
    attacker = nullptr;
found:
    OnBreak_140D4FD80(self, attacker);
    return 0;
}
