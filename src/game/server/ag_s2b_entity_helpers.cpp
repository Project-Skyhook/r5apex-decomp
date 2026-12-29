// Server entity and handle management helpers: weapon slot reset, active weapon
// ammo assignment, handle removal, state origin snapshots, collision relinking,
// notify lists, radius damage filtering, max health updates, and save-data ops.
#include "tier0/platform.h"
#include <intrin.h>

namespace AgS2BEntityHelpers
{
struct CEntInfo
{
    u8* m_pEntity;      // +0x00
    u32 m_SerialNumber; // +0x08
    u8 reserved[0x24];
};

static_assert(sizeof(CEntInfo) == 0x30, "CEntInfo stride");

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    s32 m_flCurTime;   // +0x10 (raw dword copy)
    u8 pad14[0x64];
    u8* m_pEdicts;     // +0x78
};

struct CNotifyEntry
{
    u8* m_pListener;
    u8* m_pEntity;
};

struct CNotifyList
{
    u8 pad00[0x10];
    CNotifyEntry* m_pMemory; // +0x10
    u8 pad18[0x10];
    s32 m_nCount;            // +0x28
};

struct CHandleHolder
{
    u8 pad00[0x08];
    u32 m_handles[9];  // +0x08
};

struct CSaveDataField
{
    void** vtbl;         // +0x00
    u8 pad08[0x18];
    u8* m_pFirstEvent;   // +0x20
};

static_assert(sizeof(CSaveDataField) == 0x28, "CSaveDataField stride");

struct CSaveDataDesc
{
    u8 pad00[0x14];
    u16 m_fieldCount;    // +0x14
};

struct CSaveDataContext
{
    CSaveDataField* m_pFields; // +0x00
    u64 pad08;
    CSaveDataDesc* m_pDesc;    // +0x10
};

extern "C" CEntInfo g_EntInfoList_14241F1A8[];
extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;

extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" u16 InvalidWeaponIndex_140C73030();
extern "C" void SetAmmoLoaded_14101CBF0(u8* weapon, s32 ammo);
extern "C" void UTIL_Remove_140E37010(u8* ent);
extern "C" void CalcAbsPos_140D00790(u8* self);
extern "C" void PhysSetFlags_140B72A90(void* phys, u32 flags);
extern "C" void RelinkEntity_140D649B0(u8* self);
extern "C" void CleanupSub_140C32590(u8* sub);
extern "C" void ThinkD43CA0_140D43CA0(u8* self);
extern "C" bool BaseShouldHit_140C41580(u8* filter, u8* ent, s32 mask);
extern "C" void SetHealth_140D06240(u8* self, s32 health);

static FORCEINLINE u8* ResolveHandle(u32 handle)
{
    if (handle != 0xffffffffu)
    {
        const u32 value = handle;
        if (g_EntInfoList_14241F1A8[static_cast<u16>(value)].m_SerialNumber == (value >> 16))
            return g_EntInfoList_14241F1A8[static_cast<u16>(value)].m_pEntity;
    }
    return nullptr;
}

static FORCEINLINE void NetworkStateChanged_0200(u8* ent)
{
    s16 edict = *reinterpret_cast<s16*>(ent + 0x58);
    if (edict != -1)
    {
        short* flags = reinterpret_cast<short*>(gpGlobals_14D4EC368->m_pEdicts + static_cast<s64>(edict) * 2 + 0x40);
        _InterlockedOr16(flags, 0x0200);
    }
}
} // namespace AgS2BEntityHelpers

// @decomp va=0x140c11040 symbol=ResetWeaponSlots_140C11040 status=cleaned name=sub_140c11040 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ResetWeaponSlots_140C11040(u8* self)
{
    using namespace AgS2BEntityHelpers;
    if (*reinterpret_cast<s32*>(self + 0x11fc) != 0xff)
    {
        NetworkStateChanged_0200(self);
        *reinterpret_cast<s32*>(self + 0x11fc) = 0xff;
    }
    if (*reinterpret_cast<s32*>(self + 0x1200) != 0)
    {
        NetworkStateChanged_0200(self);
        *reinterpret_cast<s32*>(self + 0x1200) = 0;
    }
    *reinterpret_cast<u16*>(self + 0x1204) = InvalidWeaponIndex_140C73030();
}

// @decomp va=0x140cdea40 symbol=SetActiveWeaponPrimaryAmmoLoaded_140CDEA40 status=cleaned name=sub_140cdea40 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetActiveWeaponPrimaryAmmoLoaded_140CDEA40(u8* self, s32 slot, s32 ammo)
{
    using namespace AgS2BEntityHelpers;
    if (static_cast<u32>(slot) >= 3u)
    {
        Warning_1408DDB70("SetActiveWeaponPrimaryAmmoLoaded: invalid active slot specified %d.", slot);
        return;
    }
    void** vtbl = *reinterpret_cast<void***>(self);
    u8* inv = reinterpret_cast<u8* (*)(u8*)>(vtbl[0xa58 / 8])(self);
    u8* weapon = ResolveHandle(*reinterpret_cast<u32*>(inv + 0x44 + static_cast<s64>(slot) * 4));
    if (!weapon)
    {
        Warning_1408DDB70("Character doesn't have an active weapon");
        return;
    }
    SetAmmoLoaded_14101CBF0(weapon, ammo);
}

// @decomp va=0x140cd8140 symbol=RemoveIndexedHandle_140CD8140 status=cleaned name=sub_140cd8140 subsys=server_and_world
extern "C" DECOMP_NOINLINE void RemoveIndexedHandle_140CD8140(u8* self, AgS2BEntityHelpers::CHandleHolder* holder, u32 idx)
{
    using namespace AgS2BEntityHelpers;
    if (idx >= 9u)
        return;
    u8* ent = ResolveHandle(holder->m_handles[static_cast<s32>(idx)]);
    if (!ent)
        return;
    void** vtbl = *reinterpret_cast<void***>(self);
    reinterpret_cast<void (*)(u8*, AgS2BEntityHelpers::CHandleHolder*, u8*)>(vtbl[0x9f8 / 8])(self, holder, ent);
    UTIL_Remove_140E37010(ent + 0x40);
}

// @decomp va=0x140cde780 symbol=RecordStateAndAbsOrigin_140CDE780 status=cleaned name=sub_140cde780 subsys=server_and_world
extern "C" DECOMP_NOINLINE void RecordStateAndAbsOrigin_140CDE780(u8* self, s32 state)
{
    using namespace AgS2BEntityHelpers;
    s32 cur = *reinterpret_cast<s32*>(self + 0x1798);
    if (state != cur)
    {
        *reinterpret_cast<s32*>(self + 0x1794) = cur;
        *reinterpret_cast<s32*>(self + 0x1798) = state;
    }
    *reinterpret_cast<s32*>(self + 0x179c) = gpGlobals_14D4EC368->m_flCurTime;
    if (u8(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
        CalcAbsPos_140D00790(self);
    *reinterpret_cast<u32*>(self + 0x17a0) = *reinterpret_cast<u32*>(self + 0x450);
    *reinterpret_cast<u32*>(self + 0x17a4) = *reinterpret_cast<u32*>(self + 0x454);
    *reinterpret_cast<u32*>(self + 0x17a8) = *reinterpret_cast<u32*>(self + 0x458);
}

// @decomp va=0x140d8b9f0 symbol=ClearPhysBitAndRelink_140D8B9F0 status=cleaned name=sub_140d8b9f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ClearPhysBitAndRelink_140D8B9F0(u8* self)
{
    using namespace AgS2BEntityHelpers;
    u8* col = self + 0x328;
    PhysSetFlags_140B72A90(col, *reinterpret_cast<u32*>(col + 0x28) & ~4u);
    u32 flags = *reinterpret_cast<u32*>(self + 0xc8);
    if ((flags & 0x20u) != 0)
    {
        u32 next = flags & ~0x20u;
        if (flags != next)
        {
            NetworkStateChanged_0200(self);
            *reinterpret_cast<u32*>(self + 0xc8) = next;
        }
    }
    s16 edict = *reinterpret_cast<s16*>(self + 0x58);
    _InterlockedAnd16(reinterpret_cast<short*>(gpGlobals_14D4EC368->m_pEdicts + static_cast<s64>(edict) * 2 + 0x40), static_cast<short>(0xffbf));
    RelinkEntity_140D649B0(self);
}

// @decomp va=0x140df9610 symbol=SnapshotAbsOrigin_140DF9610 status=cleaned name=sub_140df9610 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SnapshotAbsOrigin_140DF9610(u8* self)
{
    using namespace AgS2BEntityHelpers;
    u32 flags = *reinterpret_cast<u32*>(self + 0xd8);
    u32 next = flags | (1u << 19);
    if (flags != next)
    {
        NetworkStateChanged_0200(self);
        *reinterpret_cast<u32*>(self + 0xd8) = next;
    }
    if (u8(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
        CalcAbsPos_140D00790(self);
    *reinterpret_cast<u32*>(self + 0x1324) = *reinterpret_cast<u32*>(self + 0x450);
    *reinterpret_cast<u32*>(self + 0x1328) = *reinterpret_cast<u32*>(self + 0x454);
    *reinterpret_cast<u32*>(self + 0x132c) = *reinterpret_cast<u32*>(self + 0x458);
}

// @decomp va=0x140d43bf0 symbol=ClearFlagAndStartThink_140D43BF0 status=cleaned name=sub_140d43bf0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ClearFlagAndStartThink_140D43BF0(u8* self)
{
    using namespace AgS2BEntityHelpers;
    u32 flags = *reinterpret_cast<u32*>(self + 0xc8);
    if ((flags & 0x20u) != 0)
    {
        u32 next = flags & ~0x20u;
        if (flags != next)
        {
            NetworkStateChanged_0200(self);
            *reinterpret_cast<u32*>(self + 0xc8) = next;
        }
    }
    s16 edict = *reinterpret_cast<s16*>(self + 0x58);
    _InterlockedAnd16(reinterpret_cast<short*>(gpGlobals_14D4EC368->m_pEdicts + static_cast<s64>(edict) * 2 + 0x40), static_cast<short>(0xffbf));
    RelinkEntity_140D649B0(self);
    u8* sub = *reinterpret_cast<u8**>(self + 0xbc8);
    if (sub)
        CleanupSub_140C32590(sub);
    *reinterpret_cast<s32*>(self + 0xb1c) = gpGlobals_14D4EC368->m_flCurTime;
    *reinterpret_cast<void (**)(u8*)>(self + 0x38) = &ThinkD43CA0_140D43CA0;
    ThinkD43CA0_140D43CA0(self);
}

// @decomp va=0x140d37fd0 symbol=CNotifyList_Notify_140D37FD0 status=cleaned name=CNotifyList::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CNotifyList_Notify_140D37FD0(
    AgS2BEntityHelpers::CNotifyList* self,
    u8* ent,
    s32 event,
    void* data)
{
    using namespace AgS2BEntityHelpers;
    if ((u8(*reinterpret_cast<u32*>(ent + 0x230) >> 6) & 1) == 0)
        return;
    for (s32 i = 0; i < self->m_nCount; ++i)
    {
        if (self->m_pMemory[i].m_pEntity == ent)
        {
            u8* listener = self->m_pMemory[i].m_pListener;
            void** vtbl = *reinterpret_cast<void***>(listener);
            reinterpret_cast<void (*)(u8*, u8*, s32, void*)>(vtbl[0x440 / 8])(listener, ent, event, data);
        }
    }
}

// @decomp va=0x140cdcc30 symbol=RadiusDamageFilter_ShouldHit_140CDCC30 status=cleaned name=RadiusDamage_TraceFilter::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool RadiusDamageFilter_ShouldHit_140CDCC30(u8* self, u8* ent, s32 mask)
{
    using namespace AgS2BEntityHelpers;
    if (ent && ent != *reinterpret_cast<u8**>(self + 0xd0))
    {
        if ((u8(*reinterpret_cast<u32*>(ent + 0x230) >> 21) & 1) == 0)
            return false;
        if (self[0xd8])
        {
            void** vtbl = *reinterpret_cast<void***>(ent);
            if (reinterpret_cast<bool (*)(u8*)>(vtbl[0x338 / 8])(ent))
                return false;
        }
    }
    return BaseShouldHit_140C41580(self, ent, mask);
}

// @decomp va=0x140d06400 symbol=SetMaxHealth_140D06400 status=cleaned name=sub_140d06400 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetMaxHealth_140D06400(u8* self, s32 maxHealth)
{
    using namespace AgS2BEntityHelpers;
    if (maxHealth <= 0)
    {
        Warning_1408DDB70("Tried to set max health <= 0");
        return;
    }
    if (maxHealth > 0x7ffff)
    {
        Warning_1408DDB70("Max health allowed is %d\n", 0x7ffff);
        return;
    }
    if (*reinterpret_cast<s32*>(self + 0x488) != maxHealth)
    {
        void** vtbl = *reinterpret_cast<void***>(self);
        reinterpret_cast<void (*)(u8*, void*)>(vtbl[0x7a0 / 8])(self, self + 0x488);
        *reinterpret_cast<s32*>(self + 0x488) = maxHealth;
    }
    if (maxHealth < *reinterpret_cast<s32*>(self + 0x48c))
        SetHealth_140D06240(self, maxHealth);
}

// @decomp va=0x140d0d8c0 symbol=CEventsSaveDataOps_Save_140D0D8C0 status=cleaned name=CEventsSaveDataOps::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CEventsSaveDataOps_Save_140D0D8C0(
    void* self,
    const AgS2BEntityHelpers::CSaveDataContext* ctx,
    u8* pSave)
{
    using namespace AgS2BEntityHelpers;
    (void)self;
    u16 count = ctx->m_pDesc->m_fieldCount;
    CSaveDataField* field = ctx->m_pFields;
    for (u16 i = 0; i < count; ++i, ++field)
    {
        u8* ev = field->m_pFirstEvent;
        s32 n = 0;
        while (ev)
        {
            ev = *reinterpret_cast<u8**>(ev + 0x48);
            ++n;
        }
        s32 out = n;
        void** vtbl = *reinterpret_cast<void***>(pSave);
        reinterpret_cast<void (*)(u8*, s32*, s32)>(vtbl[0x60 / 8])(pSave, &out, 1);
        reinterpret_cast<void (*)(CSaveDataField*, u8*)>(field->vtbl[0x08 / 8])(field, pSave);
    }
}
