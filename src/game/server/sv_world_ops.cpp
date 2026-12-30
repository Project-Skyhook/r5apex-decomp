// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <math.h>
#include <string.h>
#include "vscript/script_numeric.h"

// --- Merged from sv_world_ops.cpp ---
namespace ag_u0 {
// Server entity helpers (body transform application and item array initialization).

extern "C" u8* GetTransformMat_140B72D70(u8* col, u8* out);
extern "C" void ApplyTransform_140CB6970(u8* self, u16 idx, u8 flag, u8* arg, u8* mat);
extern "C" void InitItem_140C3BD90(void* item);

// @decomp va=0x140cb6f00 symbol=Entity_ApplyBodyTransform_140CB6F00 status=cleaned name=sub_140cb6f00 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_ApplyBodyTransform_140CB6F00(u8* self, u16 idx, u8 flag, u8* arg)
{
    struct __declspec(align(16)) Mat3x4 { u8 b[0x30]; };
    Mat3x4 mat;
    u8* src = GetTransformMat_140B72D70(self + 0x328, mat.b);
    *reinterpret_cast<__unaligned Mat3x4*>(&mat) = *reinterpret_cast<const __unaligned Mat3x4*>(src);
    ApplyTransform_140CB6970(self, idx, flag, arg, mat.b);
}

// @decomp va=0x140db7d10 symbol=CPlayer_InitItemArray_140DB7D10 status=cleaned name=sub_140db7d10 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* CPlayer_InitItemArray_140DB7D10(u8* self)
{
    u8* p = self;
    for (s64 n = 0x1b0; n; --n, p += 0x1dc)
        InitItem_140C3BD90(p);
    return self;
}
} // namespace ag_u0

// --- Merged from sv_world_ops_10.cpp ---
namespace ag_u1 {
// SetActiveWeaponPrimaryAmmoTotal: validates active weapon slot, clamps ammo to capacity, and marks edict changed.

namespace SetAmmoCDE960
{
struct GlobalVars
{
    byte pad00[0x78];
    byte* pEdicts; // +0x78
};

struct Weapon
{
    byte pad00[0x58];
    s16 m_iEdict;       // +0x58
    byte pad5A[0x11ce];
    s32 m_iAmmo1228;    // +0x1228
    byte pad122C[0x8a0];
    s32 m_iMaxAmmo1ACC; // +0x1acc
};

struct Inventory
{
    byte pad00[0x44];
    u32 m_hWeapons[3]; // +0x44
};

struct CEntInfo
{
    Weapon* m_pEntity;
    u32 m_SerialNumber;
    u32 pad0C;
    CEntInfo* m_pPrev;
    CEntInfo* m_pNext;
    byte pad20[0x10];
};

struct Character
{
    void** vtbl;
};

extern "C" GlobalVars* g_pGlobals_14D4EC368;
extern "C" CEntInfo g_EntInfoList_14241F1A8[];
extern "C" void Warn_1408DDB70(const char* fmt, ...);

using GetInventoryFn = Inventory* (*)(Character*);

static __forceinline Weapon* LookupEntity(u32 handle)
{
    if (handle == 0xffffffffu)
        return nullptr;
    u16 idx = static_cast<u16>(handle);
    u32 serial = handle >> 16;
    if (g_EntInfoList_14241F1A8[idx].m_SerialNumber != serial)
        return nullptr;
    return g_EntInfoList_14241F1A8[idx].m_pEntity;
}
} // namespace SetAmmoCDE960

// @decomp va=0x140cde960 symbol=SetActiveWeaponPrimaryAmmoTotal_140CDE960 status=cleaned name=sub_140cde960 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetActiveWeaponPrimaryAmmoTotal_140CDE960(
    SetAmmoCDE960::Character* self, s32 slot, s32 ammo)
{
    using namespace SetAmmoCDE960;
    if (static_cast<u32>(slot) >= 3)
    {
        Warn_1408DDB70("SetActiveWeaponPrimaryAmmoTotal: invalid active slot specified %d.", slot);
        return;
    }
    Inventory* inv = reinterpret_cast<GetInventoryFn>(self->vtbl[0xa58 / 8])(self);
    Weapon* wep = LookupEntity(inv->m_hWeapons[slot]);
    if (!wep)
    {
        Warn_1408DDB70("Character doesn't have an active weapon");
        return;
    }
    s32 maxAmmo = (wep->m_iMaxAmmo1ACC <= 0) ? 0 : wep->m_iMaxAmmo1ACC;
    s32 clamped = (static_cast<u32>(ammo) < static_cast<u32>(maxAmmo)) ? ammo : maxAmmo;
    if (wep->m_iAmmo1228 != clamped)
    {
        if (wep->m_iEdict != -1)
        {
            s64 idx = wep->m_iEdict;
            _InterlockedOr16(
                reinterpret_cast<short*>(g_pGlobals_14D4EC368->pEdicts + 0x40 + idx * 2), 0x200);
        }
        wep->m_iAmmo1228 = clamped;
    }
}
} // namespace ag_u1

// --- Merged from sv_world_ops_11.cpp ---
namespace ag_u2 {
// CTempEntTester::Spawn: locates the first registered temp-ent matching m_szPrefix or removes itself.

namespace TempEntTesterSpawn
{
struct GlobalVars
{
    byte pad00[0x10];
    float curtime;
};

struct TempEnt
{
    byte pad00[0x08];
    const char* m_pszName; // +0x08
    TempEnt* m_pNext;      // +0x10
};

struct Tester
{
    byte pad00[0x40];
    byte m_Edict[0xad0];   // +0x40
    TempEnt* m_pCurrent;   // +0xb10
    byte padB18[0x04];
    char m_szPrefix[1];    // +0xb1c
};

extern "C" TempEnt* g_pTempEntList_14D4EBF00;
extern "C" GlobalVars* g_pGlobals_14D4EC368;
extern "C" void BasePrecache_140B59DB0(Tester* self, u32 flags);
extern "C" void Strncpy_1411BD6D0(char* dst, const char* src, size_t n);
extern "C" char* Strlwr_1411C1878(char* s);
extern "C" char* Strstr_14119E548(const char* hay, const char* needle);
extern "C" void UTIL_Remove_140E37010(void* ent);
extern "C" void SetNextThink_140B5CEC0(Tester* self, float time, const char* ctx);
} // namespace TempEntTesterSpawn

// @decomp va=0x140d469e0 symbol=CTempEntTester_Spawn_140D469E0 status=cleaned name=CTempEntTester::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CTempEntTester_Spawn_140D469E0(TempEntTesterSpawn::Tester* self)
{
    using namespace TempEntTesterSpawn;
    BasePrecache_140B59DB0(self, 0x20);

    TempEnt* te = g_pTempEntList_14D4EBF00;
    self->m_pCurrent = te;
    while (te)
    {
        char buf[0x80];
        const char* name = te->m_pszName ? te->m_pszName : "Unnamed";
        Strncpy_1411BD6D0(buf, name, sizeof(buf));
        buf[sizeof(buf) - 1] = 0;
        Strlwr_1411C1878(buf);
        if (Strstr_14119E548(buf, self->m_szPrefix))
            break;
        te = self->m_pCurrent->m_pNext;
        self->m_pCurrent = te;
    }

    if (!self->m_pCurrent)
    {
        UTIL_Remove_140E37010(self->m_Edict);
        return;
    }

    SetNextThink_140B5CEC0(self, g_pGlobals_14D4EC368->curtime, nullptr);
}
} // namespace ag_u2

// --- Merged from sv_world_ops_12.cpp ---
namespace ag_u3 {
// CTraceFilterEntity::ShouldHitEntity: skips ignored entities, game-rules exclusions, and filtered owner-class matches.

namespace TraceFilterEntity
{
struct EntityData
{
    byte pad00[0x08];
    struct BaseEntity* m_pOwner;
};

struct BaseEntity
{
    void** vtbl;
    byte pad08[0x70];
    void* m_pClass78;     // +0x78
    byte pad80[0xa98];
    void* m_pFilterB18;   // +0xb18
    u8 m_bInvertB20;      // +0xb20
    byte padB21[0x511f];
    EntityData* m_pData;  // +0x5c40
};

struct GameRules
{
    void** vtbl;
};

struct Filter
{
    byte pad00[0xd0];
    void* m_pPassEntity;  // +0xd0
    BaseEntity* m_pOwner; // +0xd8
    u8 m_bUseGameRules;   // +0xe0
};

extern "C" GameRules* g_pGameRules_14D4EA6B0;
extern "C" void* g_pTargetClass_165D2D240;
extern "C" bool ShouldIgnore_140C416B0(void* pass, BaseEntity* ent);
extern "C" bool BaseShouldHit_140C41580(Filter* self, BaseEntity* ent, u32 contentsMask);

using ShouldCollideFn = bool (*)(GameRules*, BaseEntity*, BaseEntity*);
using IsPlayerFn = bool (*)(BaseEntity*);
} // namespace TraceFilterEntity

// @decomp va=0x140c41890 symbol=CTraceFilterEntity_ShouldHit_140C41890 status=cleaned name=CTraceFilterEntity::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CTraceFilterEntity_ShouldHit_140C41890(TraceFilterEntity::Filter* self, TraceFilterEntity::BaseEntity* ent, u32 contentsMask)
{
    using namespace TraceFilterEntity;
    if (!ent)
        return false;

    if (ShouldIgnore_140C416B0(self->m_pPassEntity, ent))
        return false;

    if (self->m_bUseGameRules && reinterpret_cast<ShouldCollideFn>(g_pGameRules_14D4EA6B0->vtbl[0x18 / 8])(g_pGameRules_14D4EA6B0, self->m_pOwner, ent))
        return false;

    if (reinterpret_cast<IsPlayerFn>(self->m_pOwner->vtbl[0x230 / 8])(self->m_pOwner))
    {
        BaseEntity* owner = self->m_pOwner;
        if (reinterpret_cast<IsPlayerFn>(owner->vtbl[0x230 / 8])(owner) && ent->m_pClass78 == g_pTargetClass_165D2D240)
        {
            void* filterKey = ent->m_pFilterB18;
            if (filterKey)
            {
                void* ownerKey = owner->m_pData->m_pOwner->m_pClass78;
                bool match = ent->m_bInvertB20 ? (filterKey != ownerKey) : (filterKey == ownerKey);
                if (match)
                    return false;
            }
        }
    }

    return BaseShouldHit_140C41580(self, ent, contentsMask);
}
} // namespace ag_u3

// --- Merged from sv_world_ops_13.cpp ---
namespace ag_u4 {
// Server entity and handle management helpers: weapon slot reset, active weapon
// ammo assignment, handle removal, state origin snapshots, collision relinking,
// notify lists, radius damage filtering, max health updates, and save-data ops.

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
} // namespace ag_u4

// --- Merged from sv_world_ops_14.cpp ---
namespace ag_u5 {
// Server player, team, weapon, and animation helpers: weapon removal by entity,
// stat clamping, team membership, client flags, touch checks, post-think sync,
// client stat replication, settings asset updates, and animation playback guards.

namespace AgS2BPlayerWeapons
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
    u8 pad00[0x34];
    s32 m_nMaxClients; // +0x34
    u8 pad38[0x40];
    u8* m_pEdicts;     // +0x78
};

struct CNetworkVarBase
{
    virtual void NetworkStateChanged(void* var) = 0;
};

struct CBaseEntity
{
    void** vtbl;
};

struct CUtlVecPtr
{
    u8** m_pMemory;    // +0x00
    s64 m_nCap;        // +0x08
    u64 pad10;
    s32 m_nCount;      // +0x18
};

struct CRecordingFlag
{
    u8 pad00[0x18];
    u8 m_bActive;
};

extern "C" CEntInfo g_EntInfoList_14241F1A8[];
extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" CRecordingFlag* g_pRecFlag_141724338;
extern "C" const char* g_statNames_14131B100[];

extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" s32 FindWeaponSlot_140B54740(CBaseEntity* player, CBaseEntity* weapon);
extern "C" const char* GetWeaponName_140B61E30(CBaseEntity* weapon);
extern "C" void TakeWeaponBySlot_140DC5C90(CBaseEntity* player, s32 a2, s32 slot, bool flag);
extern "C" void GrowPtrVec_1401EE690(CUtlVecPtr* vec, s32 grow);
extern "C" bool PlayerCheck_140CC9310(u8* player);
extern "C" void PlayerAction_140CFA4A0(u8* player, s32 mode, s32 arg);
extern "C" void PlayerPost_140CC8FC0(u8* player);
extern "C" s32 QueryPlayerScore_140C61620(s32 clientIdx);
extern "C" u8 QueryPlayerFlag_140C616D0(s32 clientIdx);
extern "C" bool SettingsChanged_140BE20E0(u8* self, s32 flag);
extern "C" void PlayFirstPersonAnimImpl_140DDB4C0(u8* player, const char* anim);
extern "C" void UpdatePlayerSlot_140DE21F0(u8* player);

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

static FORCEINLINE u8* GetPlayerByIndex(s32 idx)
{
    if (idx > 0 && idx <= gpGlobals_14D4EC368->m_nMaxClients && static_cast<s16>(idx) != -1)
    {
        u8* player = reinterpret_cast<u8**>(gpGlobals_14D4EC368->m_pEdicts + 0x3c040)[static_cast<s16>(idx)];
        if (player && *reinterpret_cast<s32*>(player + 0x6300) != 2)
            return player;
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
} // namespace AgS2BPlayerWeapons

// @decomp va=0x140dc5ff0 symbol=CPlayer_TakeWeaponByEntA_140DC5FF0 status=cleaned name=CPlayer::vfunc_336 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_TakeWeaponByEntA_140DC5FF0(AgS2BPlayerWeapons::CBaseEntity* self, AgS2BPlayerWeapons::CBaseEntity* ent)
{
    using namespace AgS2BPlayerWeapons;
    CBaseEntity* weapon;
    if (!ent || !(weapon = reinterpret_cast<CBaseEntity* (*)(CBaseEntity*)>(ent->vtbl[0x250 / 8])(ent)))
    {
        Warning_1408DDB70("No weapon passed into TakeWeaponByEnt\n");
        return;
    }
    s32 slot = FindWeaponSlot_140B54740(self, weapon);
    if (slot < 0)
    {
        Warning_1408DDB70("This player is not holding weapon %s\n", GetWeaponName_140B61E30(weapon));
        return;
    }
    TakeWeaponBySlot_140DC5C90(self, 0, slot, false);
}

// @decomp va=0x140dc6080 symbol=CPlayer_TakeWeaponByEntB_140DC6080 status=cleaned name=CPlayer::vfunc_337 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_TakeWeaponByEntB_140DC6080(AgS2BPlayerWeapons::CBaseEntity* self, AgS2BPlayerWeapons::CBaseEntity* ent)
{
    using namespace AgS2BPlayerWeapons;
    CBaseEntity* weapon;
    if (!ent || !(weapon = reinterpret_cast<CBaseEntity* (*)(CBaseEntity*)>(ent->vtbl[0x250 / 8])(ent)))
    {
        Warning_1408DDB70("No weapon passed into TakeWeaponByEnt\n");
        return;
    }
    s32 slot = FindWeaponSlot_140B54740(self, weapon);
    if (slot < 0)
    {
        Warning_1408DDB70("This player is not holding weapon %s\n", GetWeaponName_140B61E30(weapon));
        return;
    }
    TakeWeaponBySlot_140DC5C90(self, 0, slot, true);
}

// @decomp va=0x140dd5200 symbol=SetPlayerStat_140DD5200 status=cleaned name=sub_140dd5200 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetPlayerStat_140DD5200(u8* player, s32 index, s32 value)
{
    using namespace AgS2BPlayerWeapons;
    if (index < 0)
    {
        Warning_1408DDB70("Stat index %i is invalid", index);
        return;
    }
    if (index < 12)
    {
        if (index >= 1 && index < 7)
        {
            if (value > 0x7ff)
                value = 0x7ff;
        }
        else if (index >= 7)
        {
            if (value > 0x7ffff)
                value = 0x7ffff;
        }
        *reinterpret_cast<s32*>(player + 0x6308 + static_cast<s64>(index) * 4) = value;
        return;
    }
    if (index < 14)
    {
        Warning_1408DDB70("Stat %i (%s) is read-only", index, g_statNames_14131B100[index]);
        return;
    }
    Warning_1408DDB70("Stat index %i is invalid", index);
}

// @decomp va=0x140e13aa0 symbol=CTeam_AddPlayer_140E13AA0 status=cleaned name=CTeam::vfunc_283 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CTeam_AddPlayer_140E13AA0(u8* self, u8* player)
{
    using namespace AgS2BPlayerWeapons;
    CUtlVecPtr* vec = reinterpret_cast<CUtlVecPtr*>(self + 0xb30);
    const s32 idx = vec->m_nCount;
    GrowPtrVec_1401EE690(vec, 1);
    vec->m_pMemory[idx] = player;
    NetworkStateChanged_0200(self);
    if (g_pRecFlag_141724338->m_bActive)
        ++*reinterpret_cast<s32*>(self + 0xc90);
}

// @decomp va=0x140d570a0 symbol=GetPlayerFlags4_140D570A0 status=cleaned name=CServerGameDLL::vfunc_39 subsys=server_and_world
extern "C" DECOMP_NOINLINE void GetPlayerFlags4_140D570A0(
    void* self,
    s16 edict,
    u8* out0,
    u8* out1,
    u8* out2,
    u8* out3)
{
    using namespace AgS2BPlayerWeapons;
    *out0 = 0;
    *out1 = 0;
    *out2 = 0;
    *out3 = 0;
    if (edict == -1)
        return;

    u8** edicts = reinterpret_cast<u8**>(gpGlobals_14D4EC368->m_pEdicts + 0x3c040);
    u8* player = edicts[edict];
    if (!player)
        return;

    void** vtbl = *reinterpret_cast<void***>(player);
    if (!reinterpret_cast<bool (*)(u8*)>(vtbl[0x2e8 / 8])(player))
        return;

    *out0 = player[0x612c];
    *out1 = player[0x612d];
    *out2 = player[0x612e];
    *out3 = player[0x612f];
}

// @decomp va=0x140dbfd30 symbol=CPlayer_OnTouchCheck_140DBFD30 status=cleaned name=CPlayer::vfunc_130 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_OnTouchCheck_140DBFD30(u8* self, u8* other)
{
    using namespace AgS2BPlayerWeapons;
    if (other == ResolveHandle(*reinterpret_cast<u32*>(self + 0x3c4)))
        return;
    if (other[0x308] != 7 || other[0x354] != 6 || (other[0x350] & 8) != 0)
        return;
    u8* obj = *reinterpret_cast<u8**>(other + 0x3b8);
    if (!obj)
        return;
    void** vtbl = *reinterpret_cast<void***>(obj);
    if (reinterpret_cast<bool (*)(u8*)>(vtbl[0x38 / 8])(obj))
        self[0x62f8] = 1;
}

// @decomp va=0x140dbf660 symbol=CPlayer_PostThinkSync_140DBF660 status=cleaned name=CPlayer::vfunc_294 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_PostThinkSync_140DBF660(u8* self)
{
    using namespace AgS2BPlayerWeapons;
    if (PlayerCheck_140CC9310(self))
        PlayerAction_140CFA4A0(self, 2, 0);
    if ((u8(*reinterpret_cast<u32*>(self + 0xdbc) >> 4) & 1) && !self[0x6d54])
    {
        if (self[0x6d44])
        {
            NetworkStateChanged_0200(self);
            self[0x6d44] = 0;
        }
        if (self[0x6d45])
        {
            NetworkStateChanged_0200(self);
            self[0x6d45] = 0;
        }
    }
    PlayerPost_140CC8FC0(self);
}

// @decomp va=0x140dd7970 symbol=UpdatePlayerClientStats_140DD7970 status=cleaned name=sub_140dd7970 subsys=server_and_world
extern "C" DECOMP_NOINLINE void UpdatePlayerClientStats_140DD7970(u8* self)
{
    using namespace AgS2BPlayerWeapons;
    s32 score = QueryPlayerScore_140C61620(*reinterpret_cast<s16*>(self + 0x58) - 1);
    if (*reinterpret_cast<s32*>(self + 0x6354) != score)
    {
        NetworkStateChanged_0200(self);
        *reinterpret_cast<s32*>(self + 0x6354) = score;
    }
    u8 flag = QueryPlayerFlag_140C616D0(*reinterpret_cast<s16*>(self + 0x58) - 1);
    if (self[0x635c] != flag)
    {
        NetworkStateChanged_0200(self);
        self[0x635c] = flag;
    }
    s32 seq = (*reinterpret_cast<s32*>(self + 0x6358) + 1) % 256;
    if (*reinterpret_cast<s32*>(self + 0x6358) != seq)
    {
        NetworkStateChanged_0200(self);
        *reinterpret_cast<s32*>(self + 0x6358) = seq;
    }
}

// @decomp va=0x140dd6d40 symbol=ApplyPlayerSettingsAsset_140DD6D40 status=cleaned name=sub_140dd6d40 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ApplyPlayerSettingsAsset_140DD6D40(u8* self, void* asset, void* sub)
{
    using namespace AgS2BPlayerWeapons;
    if (*reinterpret_cast<void**>(self + 0x5df0) != asset)
    {
        reinterpret_cast<CNetworkVarBase*>(self + 0x5de0)->NetworkStateChanged(self + 0x5df0);
        *reinterpret_cast<void**>(self + 0x5df0) = asset;
    }
    if (*reinterpret_cast<void**>(self + 0x5ef8) != sub)
    {
        NetworkStateChanged_0200(self);
        *reinterpret_cast<void**>(self + 0x5ef8) = sub;
    }
    if (SettingsChanged_140BE20E0(self, 0))
    {
        *reinterpret_cast<u64*>(self + 0x163c) = 0;
        *reinterpret_cast<u32*>(self + 0x1638) = 0;
    }
    *reinterpret_cast<u32*>(self + 0x1634) = *reinterpret_cast<u32*>(self + 0x48c);
}

// @decomp va=0x140ddb740 symbol=PlayFirstPersonAnimation_140DDB740 status=cleaned name=sub_140ddb740 subsys=server_and_world
extern "C" DECOMP_NOINLINE void PlayFirstPersonAnimation_140DDB740(u8* player, const char* anim)
{
    using namespace AgS2BPlayerWeapons;
    if (!player || !reinterpret_cast<bool (*)(u8*)>((*reinterpret_cast<void***>(player))[0x2e8 / 8])(player))
    {
        Warning_1408DDB70("PlayFirstPersonAnimation(): Given entity is not a player\n");
        return;
    }
    if (!anim || !*anim)
    {
        Warning_1408DDB70("PlayFirstPersonAnimation(): No animation given\n");
        return;
    }
    PlayFirstPersonAnimImpl_140DDB4C0(player, anim);
}

// @decomp va=0x140de2590 symbol=UpdateAllPlayerSlots_140DE2590 status=cleaned name=sub_140de2590 subsys=server_and_world
extern "C" DECOMP_NOINLINE void UpdateAllPlayerSlots_140DE2590()
{
    using namespace AgS2BPlayerWeapons;
    for (s32 i = 1; i <= gpGlobals_14D4EC368->m_nMaxClients; ++i)
    {
        u8* player = GetPlayerByIndex(i);
        if (player)
            UpdatePlayerSlot_140DE21F0(player);
    }
}
} // namespace ag_u5

// --- Merged from sv_world_ops_15.cpp ---
namespace ag_u6 {
// Server world, physics, sound, string-table, and script helpers: mod type name
// lookup, client function registration, script-managed entity arrays, ambient
// generic sound hashing, pushed-entity checks, SquirrelRandomInt registration,
// pushable dispatch, bone cache reset, and configstring activation.

namespace AgS2BWorldScript
{
struct CGlobalVarsBase
{
    u8 pad00[0x78];
    u8* m_pEdicts; // +0x78
};

struct CSoundHashEntry
{
    u64 m_hash;
    u32 m_next;
    u32 pad0C;
    u64 pad10;
};

struct CPushedEntry
{
    u8* m_pEntity;
    u8 pad08[0x1a8];
};

static_assert(sizeof(CPushedEntry) == 0x1b0, "CPushedEntry stride");

struct CSqVMHolder
{
    u8 pad00[0x08];
    u8* m_pVM;   // +0x08
    u8 pad10[0x28];
    s32 m_nFlag; // +0x38
};

struct CManagedEntArray;

extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" s32 g_regState_1427B6928;
extern "C" u64 g_regCount_1427B6930;
extern "C" CManagedEntArray** g_managedArrays_165C56A00;
extern "C" s32 g_managedArrayCount_165C56A18;
extern "C" u8 g_soundTable_165E58260[];
extern "C" u8* g_pSoundStringTable_14D4ECC20;
extern "C" CSqVMHolder* g_pSqHolder_14D4EA680;
extern "C" u8* g_pStringMgr_14D4EC388;

extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" s32 RegisterClientFuncImpl_140E41B30(const char* nameA, const char* nameB, s32 a3, u8 a4, u64 a5);
extern "C" void DestroyArray_140BD59E0(CManagedEntArray* arr);
extern "C" bool PushApply_140D7E370(u8* self, CPushedEntry* entry, void* move, bool flag, void* a5);
extern "C" void RegisterSqFunc_1410987F0(u64 hash, void* fn);
extern "C" void SquirrelRandomInt_140C459D0();
extern "C" void PushableBase_140CF8B70(u8* self, s32 a2, u8* info);
extern "C" void BreakableBase_140D4BE50(u8* self, s32 a2, u8* info);
extern "C" void BaseVfuncCFD140_140CFD140(u8* self, u8* a2, u8* a3, u8* a4, u8 a5, u8 a6, u8 a7, u8 a8);
extern "C" void PostUpdate_140B4A6F0(u8* self);

static FORCEINLINE void NetworkStateChanged_0200(u8* ent)
{
    s16 edict = *reinterpret_cast<s16*>(ent + 0x58);
    if (edict != -1)
    {
        short* flags = reinterpret_cast<short*>(gpGlobals_14D4EC368->m_pEdicts + static_cast<s64>(edict) * 2 + 0x40);
        _InterlockedOr16(flags, 0x0200);
    }
}
} // namespace AgS2BWorldScript

// @decomp va=0x140c739d0 symbol=GetModTypeName_140C739D0 status=cleaned name=sub_140c739d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE const char* GetModTypeName_140C739D0(u8 type)
{
    switch (type)
    {
    case 2: return "float";
    case 1: return "int";
    case 8: return "enum";
    case 3: return "bool";
    case 4: return "string";
    case 5: return "asset";
    case 6: return "vector";
    case 7: return "weapon_string";
    case 9: return "<special>";
    default: return "";
    }
}

// @decomp va=0x140e43b20 symbol=RegisterClientFunction_140E43B20 status=cleaned name=sub_140e43b20 subsys=server_and_world
extern "C" DECOMP_NOINLINE void RegisterClientFunction_140E43B20(const char* name)
{
    using namespace AgS2BWorldScript;
    if (g_regState_1427B6928 < 1)
    {
        Warning_1408DDB70("Can't register '%s' - Haven't called BeginRegisteringFunctions().", name);
        return;
    }
    if (g_regState_1427B6928 > 2)
    {
        Warning_1408DDB70("Can't register '%s' - Already called BeginRegisteringFunctions(). Untyped functions are not supported for level scripts.", name);
        return;
    }
    s32 res = RegisterClientFuncImpl_140E41B30(name, name, 0, 0xff, 0);
    if (res == 2)
    {
        Warning_1408DDB70("Couldn't register '%s' - not enough room left in buffer", name);
        return;
    }
    if (res == 3)
    {
        Warning_1408DDB70("Client function '%s' already registered.", name);
        return;
    }
    if (res == 1)
    {
        Warning_1408DDB70("Client function '%s' name is too long.", name);
        return;
    }
    ++g_regCount_1427B6930;
}

// @decomp va=0x140e475b0 symbol=DestroyScriptManagedEntArray_140E475B0 status=cleaned name=sub_140e475b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void DestroyScriptManagedEntArray_140E475B0(s32 index)
{
    using namespace AgS2BWorldScript;
    if (index <= 0 || index >= g_managedArrayCount_165C56A18)
    {
        Warning_1408DDB70("DestroyScriptManagedEntArray: array %d is out of range", index);
        return;
    }
    CManagedEntArray* arr = g_managedArrays_165C56A00[index];
    if (!arr)
    {
        Warning_1408DDB70("DestroyScriptManagedEntArray: array %d does not exist", index);
        return;
    }
    DestroyArray_140BD59E0(arr);
    g_managedArrays_165C56A00[index] = nullptr;
}

// @decomp va=0x140cbdc60 symbol=AmbientGeneric_SetSoundName_140CBDC60 status=cleaned name=sub_140cbdc60 subsys=server_and_world
extern "C" DECOMP_NOINLINE void AmbientGeneric_SetSoundName_140CBDC60(u8* self, const char* soundName)
{
    using namespace AgS2BWorldScript;
    if (!soundName || !*soundName)
    {
        Warning_1408DDB70("Empty soundName specified for AmbientGeneric.");
        return;
    }

    u64 hash = 0xcbf29ce484222325ull;
    const char* p = soundName;
    while (*p)
    {
        u8 c = static_cast<u8>(*p);
        if (static_cast<u8>(c - 'A') <= 25)
            c = static_cast<u8>(c + 32);
        else if (c == '.')
            c = '_';
        hash = (hash * 0x100000001b3ull) ^ c;
        ++p;
    }

    const u32* buckets = reinterpret_cast<const u32*>(g_soundTable_165E58260 + 0x24a310);
    u32 idx = buckets[hash & 0x1fffu];
    for (;;)
    {
        CSoundHashEntry* entry = reinterpret_cast<CSoundHashEntry*>(g_soundTable_165E58260 + (static_cast<u64>(idx) * 3 + 0x82) * 8);
        if (entry->m_hash == hash)
            break;
        idx = entry->m_next;
        if (!idx)
            break;
    }

    void** vtbl = *reinterpret_cast<void***>(g_pSoundStringTable_14D4ECC20);
    u32 id = reinterpret_cast<u32 (*)(u8*, u64)>(vtbl[0x60 / 8])(g_pSoundStringTable_14D4ECC20, hash);
    if (id == 0xffffu)
    {
        vtbl = *reinterpret_cast<void***>(g_pSoundStringTable_14D4ECC20);
        id = reinterpret_cast<u32 (*)(u8*, bool, u64, u32)>(vtbl[0x58 / 8])(g_pSoundStringTable_14D4ECC20, true, hash, 0);
    }
    s32 soundIdx = (id == 0xffffu) ? -1 : static_cast<s32>(id);
    if (soundIdx < 0)
    {
        Warning_1408DDB70("Tried to set soundName %s for the AmbientGeneric, but the sound was not found in the network table.", soundName);
        return;
    }
    NetworkStateChanged_0200(self);
    *reinterpret_cast<s32*>(self + 0xb10) = soundIdx;
}

// @decomp va=0x140d7eb60 symbol=CPhysicsPushedEntities_TryApply_140D7EB60 status=cleaned name=CPhysicsPushedEntities::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CPhysicsPushedEntities_TryApply_140D7EB60(u8* self, void* move)
{
    using namespace AgS2BWorldScript;
    s32 i = *reinterpret_cast<s32*>(self + 0x40) - 1;
    *reinterpret_cast<s32*>(self + 0x48) = -1;
    for (; i >= 0; --i)
    {
        CPushedEntry* entry = &(*reinterpret_cast<CPushedEntry**>(self + 0x28))[i];
        if (!PushApply_140D7E370(self, entry, move, false, nullptr))
        {
            *reinterpret_cast<s32*>(self + 0x48) = i;
            return false;
        }
    }
    return true;
}

// @decomp va=0x140c459f0 symbol=RegisterSquirrelRandomInt_140C459F0 status=cleaned name=sub_140c459f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void RegisterSquirrelRandomInt_140C459F0()
{
    using namespace AgS2BWorldScript;
    CSqVMHolder* holder = g_pSqHolder_14D4EA680;
    if (holder->m_nFlag == 0)
    {
        const char* name = "SquirrelRandomInt";
        u64 hash = 0;
        for (const char* p = name; *p; ++p)
        {
            hash += static_cast<s8>(*p);
            hash *= 0x401;
            hash ^= (hash >> 6);
        }
        RegisterSqFunc_1410987F0(hash, &SquirrelRandomInt_140C459D0);
    }
    u8* shared = *reinterpret_cast<u8**>(holder->m_pVM + 0x60);
    *reinterpret_cast<void (**)(void)>(shared + 0x4390) = &SquirrelRandomInt_140C459D0;
}

// @decomp va=0x140d4d5b0 symbol=CPushable_Dispatch_140D4D5B0 status=cleaned name=CPushable::vfunc_180 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPushable_Dispatch_140D4D5B0(u8* self, s32 mode, u8* info)
{
    using namespace AgS2BWorldScript;
    u8* ent = *reinterpret_cast<u8**>(info + (mode == 0 ? 0xc0 : 0xb8));
    if (reinterpret_cast<bool (*)(u8*)>((*reinterpret_cast<void***>(ent))[0x2e8 / 8])(ent))
        PushableBase_140CF8B70(self, mode, info);
    else
        BreakableBase_140D4BE50(self, mode, info);
}

// @decomp va=0x140cc7490 symbol=ResetBoneCacheAndUpdate_140CC7490 status=cleaned name=shared_vfunc_cc7490 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ResetBoneCacheAndUpdate_140CC7490(
    u8* self,
    u8* a2,
    u8* a3,
    u8* a4,
    u8 a5,
    u8 a6,
    u8 a7,
    u8 a8)
{
    using namespace AgS2BWorldScript;
    BaseVfuncCFD140_140CFD140(self, a2, a3, a4, a5, a6, a7, a8);
    u8* obj = *reinterpret_cast<u8**>(self + 0xce8);
    if (obj)
    {
        for (s32 i = 0; static_cast<s64>(i) < *reinterpret_cast<s64*>(obj + 0x1500); ++i)
            *reinterpret_cast<s32*>(obj + 0x12c + static_cast<s64>(i) * 0x1c0) = -9999;
    }
    PostUpdate_140B4A6F0(self);
}

// @decomp va=0x140c94d80 size=119 symbol=EnvLight_TurnOn_140C94D80 status=cleaned name=sub_140c94d80 subsys=server_and_world
extern "C" DECOMP_NOINLINE void EnvLight_TurnOn_140C94D80(u8* self)
{
    using namespace AgS2BWorldScript;
    const char* name = *reinterpret_cast<const char**>(self + 0xb18);
    void* eng = g_pStringMgr_14D4EC388;
    s32 index = *reinterpret_cast<s32*>(self + 0xb10);
    void** methods = *reinterpret_cast<void***>(eng);
    if (!name)
    {
        _ReadBarrier();
        name = "m";
    }
    reinterpret_cast<void (*)(void*, s32, const char*)>(methods[0xd8 / 8])(
        eng, index, name);
    u32* p = reinterpret_cast<u32*>(self + 0x5b4);
    u32 next = *p & ~1u;
    if (*p != next)
    {
        NetworkStateChanged_0200(self);
        *p = next;
    }
}

// @decomp va=0x140c94e00 symbol=CommitStringAAndSetFlag_140C94E00 status=cleaned name=sub_140c94e00 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CommitStringAAndSetFlag_140C94E00(u8* self)
{
    using namespace AgS2BWorldScript;
    void** vtbl = *reinterpret_cast<void***>(g_pStringMgr_14D4EC388);
    reinterpret_cast<void (*)(u8*, u32, const char*)>(vtbl[0xd8 / 8])(
        g_pStringMgr_14D4EC388,
        *reinterpret_cast<u32*>(self + 0xb10),
        "a");
    u32 flags = *reinterpret_cast<u32*>(self + 0x5b4);
    u32 next = flags | 1u;
    if (flags != next)
    {
        NetworkStateChanged_0200(self);
        *reinterpret_cast<u32*>(self + 0x5b4) = next;
    }
}
} // namespace ag_u6

// --- Merged from sv_world_ops_16.cpp ---
namespace ag_u7 {
// Server trace filters, combat character and NPC helpers, helicopter think
// routines, vehicle eye position, studio header refresh, movie display
// precaching, and sub-object allocation helpers.

namespace AgS2CCombatAndFilters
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
    float m_flCurTime;  // +0x10
    u8 pad14[0x64];
    u8* m_pEdicts;      // +0x78
};

struct Vec3
{
    float x, y, z;
};

struct CHandle
{
    u32 m_Index;

    FORCEINLINE u8* Get() const;
};

extern "C" CEntInfo g_EntInfoList_14241F1A8[];
extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" u8* g_pMovieScreenTable_14D4ECC10;
extern "C" u8* g_pMovieTable_14D4ECAF8;
extern "C" u8 g_bIsClient_14D4E6F1B;
extern "C" u8* g_pHostState_14231B898;
extern "C" u8* g_pNPCTypeTable_165E4B850;
extern "C" u8* g_pModelInfo_14D4EC360;
extern "C" u8* g_pDebugOverlay_14D4ECC50;
extern "C" u8* g_pMemAlloc_14D40B538;
extern "C" const char g_EmptyStr_141324120[];

extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" void CalcAbsPos_140D00790(u8* self);
extern "C" bool ShouldHitBase_140C41160(u8* ent, s32 mask);
extern "C" bool IsChildOf_140C410E0(u8* ent, u8* other);
extern "C" bool ShouldHitGroup_140C41260(u8* ent, u8* skip, s32 mask, s32 group);
extern "C" Vec3* BaseGetEyePos_140B59A00(u8* self, Vec3* out);
extern "C" void ReleaseStudioHdr_140B468C0(u8* self);
extern "C" void DestroyStudioHdr_1405EBE90(u8* hdr);
extern "C" void LockStudioHdr_140B4F170(u8* self);
extern "C" void WeaponEvent_140FFCD40(u8* target, s32 id, float arg);
extern "C" void CombatCharThink_140CC8F20(u8* self);
extern "C" void CombatCharCleanup_140CC8FC0(u8* self);
extern "C" void SetNextThink_140B5CEC0(u8* self, float time, const char* ctx);
extern "C" void SetAbsVelocity_140D026B0(u8* self, const Vec3* vel);
extern "C" void BaseHeliThink_140E9EE40(u8* self);
extern "C" u8* CreateGlobalMemAlloc_140462930();
extern "C" void MemSet_14119FFD0(void* dst, s32 val, size_t n);
extern "C" u8* ConstructSubObj_140F0D520(u8* mem, u8* owner);
extern "C" void GoliathPost_140E99090(u8* self, bool on);
extern "C" void SetModelName_140B61AB0(u8* self, const char* model);
extern "C" void CAI_Combatant_Spawn_140EF3030(u8* self);

FORCEINLINE u8* CHandle::Get() const
{
    if (m_Index != 0xffffffffu)
    {
        const u32 idx = m_Index;
        CEntInfo* info = &g_EntInfoList_14241F1A8[static_cast<u16>(idx)];
        if (info->m_SerialNumber == (idx >> 16) && info->m_pEntity != nullptr)
            return info->m_pEntity;
    }
    return nullptr;
}

FORCEINLINE void NetworkStateChanged_0200(u8* ent)
{
    s16 edict = *reinterpret_cast<s16*>(ent + 0x58);
    if (edict != -1)
    {
        short* flags = reinterpret_cast<short*>(gpGlobals_14D4EC368->m_pEdicts + static_cast<s64>(edict) * 2 + 0x40);
        _InterlockedOr16(flags, 0x0200);
    }
}
} // namespace AgS2CCombatAndFilters

// @decomp va=0x140c412d0 symbol=BaseTraceShouldHit_140C412D0 status=cleaned name=sub_140c412d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool BaseTraceShouldHit_140C412D0(u8* ent, u8* skip, u8* owner, s32 mask, s32 group)
{
    if (!AgS2CCombatAndFilters::ShouldHitBase_140C41160(ent, mask))
        return false;
    if (owner && (*reinterpret_cast<u64*>(ent + 0xae8) & *reinterpret_cast<u64*>(owner + 0xae8)) == 0)
        return false;
    if (skip && AgS2CCombatAndFilters::IsChildOf_140C410E0(ent, skip))
        return false;
    return AgS2CCombatAndFilters::ShouldHitGroup_140C41260(ent, owner, mask, group);
}

// @decomp va=0x140c41400 symbol=CTraceFilterOnlyNPCsAndPlayer_ShouldHitEntity_140C41400 status=cleaned name=CTraceFilterOnlyNPCsAndPlayer::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CTraceFilterOnlyNPCsAndPlayer_ShouldHitEntity_140C41400(u8* self, u8* ent, s32 mask)
{
    if (!ent)
        return false;
    if (!(*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x230))(ent) &&
        !(*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x2e8))(ent))
        return false;
    return BaseTraceShouldHit_140C412D0(ent, *reinterpret_cast<u8**>(self + 0x10), *reinterpret_cast<u8**>(self + 0x18), mask, *reinterpret_cast<s32*>(self + 0x20));
}

// @decomp va=0x140c41480 symbol=CTraceFilterNoCombatCharacters_ShouldHitEntity_140C41480 status=cleaned name=CTraceFilterNoCombatCharacters::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CTraceFilterNoCombatCharacters_ShouldHitEntity_140C41480(u8* self, u8* ent, s32 mask)
{
    if (BaseTraceShouldHit_140C412D0(ent, *reinterpret_cast<u8**>(self + 0x10), *reinterpret_cast<u8**>(self + 0x18), mask, *reinterpret_cast<s32*>(self + 0x20)) &&
        ent &&
        (*reinterpret_cast<u8* (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x240))(ent) == nullptr &&
        (*reinterpret_cast<u8* (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x250))(ent) == nullptr)
    {
        if (!self[0x28] || (static_cast<u8>(~(*reinterpret_cast<u32*>(ent + 0x230) >> 25)) & 1) != 0)
            return true;
    }
    return false;
}

// @decomp va=0x140c44ae0 symbol=CPlayerVehicle_GetEyePos_140C44AE0 status=cleaned name=CPlayerVehicle::vfunc_149 subsys=server_and_world
extern "C" DECOMP_NOINLINE AgS2CCombatAndFilters::Vec3* CPlayerVehicle_GetEyePos_140C44AE0(u8* self, AgS2CCombatAndFilters::Vec3* out)
{
    if (*reinterpret_cast<s32*>(self + 0x1214) == 2)
    {
        if (u8(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
            AgS2CCombatAndFilters::CalcAbsPos_140D00790(self);
        AgS2CCombatAndFilters::Vec3 pos = *reinterpret_cast<AgS2CCombatAndFilters::Vec3*>(self + 0x450);
        pos.z += 13.0f;
        *out = pos;
        return out;
    }
    AgS2CCombatAndFilters::BaseGetEyePos_140B59A00(self, out);
    return out;
}

// @decomp va=0x140cc9710 symbol=RefreshStudioHdr_140CC9710 status=cleaned name=shared_vfunc_cc9710 subsys=server_and_world
extern "C" DECOMP_NOINLINE void RefreshStudioHdr_140CC9710(u8* self)
{
    if (self[0xdc0] != 0)
        AgS2CCombatAndFilters::ReleaseStudioHdr_140B468C0(self);
    u8* hdr = *reinterpret_cast<u8**>(self + 0xfd8);
    if (hdr)
    {
        AgS2CCombatAndFilters::DestroyStudioHdr_1405EBE90(hdr);
        *reinterpret_cast<u8**>(self + 0xfd8) = nullptr;
    }
    if ((*reinterpret_cast<u8* (**)(u8*, s32)>(*reinterpret_cast<u8**>(AgS2CCombatAndFilters::g_pModelInfo_14D4EC360) + 8))(
            AgS2CCombatAndFilters::g_pModelInfo_14D4EC360, *reinterpret_cast<s16*>(self + 0xde)))
        AgS2CCombatAndFilters::LockStudioHdr_140B4F170(self);
    hdr = *reinterpret_cast<u8**>(self + 0xfd8);
    if (hdr && *reinterpret_cast<u8**>(hdr + 8) != nullptr)
        (*reinterpret_cast<void (**)(u8*)>(*reinterpret_cast<u8**>(self) + 0x948))(self);
}

// @decomp va=0x140cdb6d0 symbol=CBaseCombatCharacter_TakeDamageShield_140CDB6D0 status=cleaned name=CBaseCombatCharacter::vfunc_354 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CBaseCombatCharacter_TakeDamageShield_140CDB6D0(u8* self, u8* dmgInfo)
{
    if (*reinterpret_cast<u32*>(self + 0x4a8) <= 0u && self[0x4a4] == 1)
        return 1;
    s32 dmg = static_cast<s32>(*reinterpret_cast<float*>(dmgInfo + 0x38));
    s32* pHealth = reinterpret_cast<s32*>(self + 0x48c);
    s32 next = *pHealth - dmg;
    if (*pHealth != next)
    {
        u8* ent = reinterpret_cast<u8*>(pHealth) - 0x48c;
        (*reinterpret_cast<void (**)(u8*, s32*)>(*reinterpret_cast<u8**>(ent) + 0x7b8))(ent, pHealth);
        *pHealth = next;
    }
    if (*pHealth < 0)
    {
        u8* ent = reinterpret_cast<u8*>(pHealth) - 0x48c;
        (*reinterpret_cast<void (**)(u8*, s32*)>(*reinterpret_cast<u8**>(ent) + 0x7b8))(ent, pHealth);
        *pHealth = 0;
    }
    return 1;
}

// @decomp va=0x140cdf510 symbol=CBaseCombatCharacter_Update_140CDF510 status=cleaned name=CBaseCombatCharacter::vfunc_294 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CBaseCombatCharacter_Update_140CDF510(u8* self)
{
    u8* obj = (*reinterpret_cast<u8* (**)(u8*)>(*reinterpret_cast<u8**>(self) + 0xa58))(self);
    u8* target = reinterpret_cast<AgS2CCombatAndFilters::CHandle*>(obj + 0x44)->Get();
    if (target)
        AgS2CCombatAndFilters::WeaponEvent_140FFCD40(target, 0x1d4, 0.0f);
    if (*reinterpret_cast<void (**)(u8*)>(self + 0x38) == AgS2CCombatAndFilters::CombatCharThink_140CC8F20)
    {
        *reinterpret_cast<void (**)(u8*)>(self + 0x38) = nullptr;
        AgS2CCombatAndFilters::SetNextThink_140B5CEC0(self, -1.0f, nullptr);
    }
    AgS2CCombatAndFilters::CombatCharCleanup_140CC8FC0(self);
}

// @decomp va=0x140d2f060 symbol=CBaseHelicopter_DecayThink_140D2F060 status=cleaned name=CBaseHelicopter::vfunc_489 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CBaseHelicopter_DecayThink_140D2F060(u8* self)
{
    (*reinterpret_cast<void (**)(u8*)>(*reinterpret_cast<u8**>(self) + 0x8a8))(self);
    AgS2CCombatAndFilters::SetNextThink_140B5CEC0(self, AgS2CCombatAndFilters::gpGlobals_14D4EC368->m_flCurTime + 0.1f, nullptr);
    AgS2CCombatAndFilters::Vec3 vel;
    vel.x = *reinterpret_cast<float*>(self + 0x3e8) * 1.02f;
    vel.y = *reinterpret_cast<float*>(self + 0x3ec) * 1.02f;
    vel.z = *reinterpret_cast<float*>(self + 0x3f0) * 1.02f;
    AgS2CCombatAndFilters::SetAbsVelocity_140D026B0(self, &vel);
}

// @decomp va=0x140d2f0f0 symbol=CBaseHelicopter_DrawDebug_140D2F0F0 status=cleaned name=CBaseHelicopter::vfunc_34 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CBaseHelicopter_DrawDebug_140D2F0F0(u8* self)
{
    if (*reinterpret_cast<void**>(self + 0x38) != nullptr && (*reinterpret_cast<u32*>(self + 0x5e0) & 0x4000u) != 0)
    {
        if (u8(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
            AgS2CCombatAndFilters::CalcAbsPos_140D00790(self);
        if (AgS2CCombatAndFilters::g_pDebugOverlay_14D4ECC50)
        {
            (*reinterpret_cast<void (**)(u8*, void*, void*, s32, s32, s32, bool, float)>(*reinterpret_cast<u8**>(AgS2CCombatAndFilters::g_pDebugOverlay_14D4ECC50) + 0x28))(
                AgS2CCombatAndFilters::g_pDebugOverlay_14D4ECC50, self + 0x450, self + 0x6650, 0, 0, 0xff, true, 0.0f);
        }
    }
    AgS2CCombatAndFilters::BaseHeliThink_140E9EE40(self);
}

// @decomp va=0x140d540d0 symbol=CloneSubObj_140D540D0 status=cleaned name=shared_vfunc_d540d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* CloneSubObj_140D540D0(u8* self)
{
    if (!AgS2CCombatAndFilters::g_pMemAlloc_14D40B538)
        AgS2CCombatAndFilters::g_pMemAlloc_14D40B538 = AgS2CCombatAndFilters::CreateGlobalMemAlloc_140462930();
    u8* mem = (*reinterpret_cast<u8* (**)(u8*, s32)>(*reinterpret_cast<u8**>(AgS2CCombatAndFilters::g_pMemAlloc_14D40B538) + 8))(
        AgS2CCombatAndFilters::g_pMemAlloc_14D40B538, 0x160);
    AgS2CCombatAndFilters::MemSet_14119FFD0(mem, 0, 0x160);
    u8* obj = mem ? AgS2CCombatAndFilters::ConstructSubObj_140F0D520(mem, self) : nullptr;
    obj[0xbc] = 0;
    return obj;
}

// @decomp va=0x140d6dea0 symbol=CMovieDisplay_Precache_140D6DEA0 status=cleaned name=CMovieDisplay::vfunc_24 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CMovieDisplay_Precache_140D6DEA0(u8* self)
{
    (*reinterpret_cast<void (**)(u8*, bool, const char*, s32, u64)>(*reinterpret_cast<u8**>(AgS2CCombatAndFilters::g_pMovieScreenTable_14D4ECC10) + 0x40))(
        AgS2CCombatAndFilters::g_pMovieScreenTable_14D4ECC10, true, "movie_display_screen", -1, 0);
    if (self[0xb17] != 0)
    {
        if (!AgS2CCombatAndFilters::g_bIsClient_14D4E6F1B && *reinterpret_cast<s32*>(AgS2CCombatAndFilters::g_pHostState_14231B898 + 0x6c) != 0)
            AgS2CCombatAndFilters::Warning_1408DDB70("Attempted to use \"%s\" which has not been precached", reinterpret_cast<const char*>(self + 0xbac));
        (*reinterpret_cast<void (**)(u8*, bool, const char*, s32, u64)>(*reinterpret_cast<u8**>(AgS2CCombatAndFilters::g_pMovieTable_14D4ECAF8) + 0x40))(
            AgS2CCombatAndFilters::g_pMovieTable_14D4ECAF8, true, reinterpret_cast<const char*>(self + 0xbac), -1, 0);
    }
}

// @decomp va=0x140d70f20 symbol=CNPC_Goliath_SetState_140D70F20 status=cleaned name=CNPC_Goliath::vfunc_448 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CNPC_Goliath_SetState_140D70F20(u8* self, bool on)
{
    if (on)
    {
        u8* p = *reinterpret_cast<u8**>(self + 0x5dd0);
        AgS2CCombatAndFilters::CGlobalVarsBase* gv = AgS2CCombatAndFilters::gpGlobals_14D4EC368;
        if (p && *reinterpret_cast<s32*>(p + 0x50) > 1)
        {
            s64 idx = *reinterpret_cast<s32*>(self + 0x5b40);
            struct NPCRow
            {
                u8 pad[0xbd4];
                float a;
                float b;
                u8 tail[0x1e10 - 0xbdc];
            };
            NPCRow* rows = reinterpret_cast<NPCRow*>(AgS2CCombatAndFilters::g_pNPCTypeTable_165E4B850);
            *reinterpret_cast<float*>(self + 0x5d14) = rows[idx].a + gv->m_flCurTime;
            rows = reinterpret_cast<NPCRow*>(AgS2CCombatAndFilters::g_pNPCTypeTable_165E4B850);
            *reinterpret_cast<float*>(self + 0x5d18) = rows[idx].b + gv->m_flCurTime;
        }
        *reinterpret_cast<float*>(self + 0x5d14) = gv->m_flCurTime + 2.5f;
    }
    AgS2CCombatAndFilters::GoliathPost_140E99090(self, on);
}

// @decomp va=0x140d72030 symbol=CNPC_SuperSpectre_Spawn_140D72030 status=cleaned name=CNPC_SuperSpectre::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CNPC_SuperSpectre_Spawn_140D72030(u8* self)
{
    (*reinterpret_cast<void (**)(u8*)>(*reinterpret_cast<u8**>(self) + 0xc0))(self);
    const char* mdl = *reinterpret_cast<const char**>(self + 0x68);
    AgS2CCombatAndFilters::SetModelName_140B61AB0(self, mdl ? mdl : AgS2CCombatAndFilters::g_EmptyStr_141324120);
    *reinterpret_cast<u32*>(self + 0x5bf8) |= 0x5460u;
    if (*reinterpret_cast<s32*>(self + 0x3a4) != 0xb)
    {
        AgS2CCombatAndFilters::NetworkStateChanged_0200(self);
        *reinterpret_cast<s32*>(self + 0x3a4) = 0xb;
    }
    *reinterpret_cast<s32*>(self + 0x5f20) = 0xc;
    AgS2CCombatAndFilters::CAI_Combatant_Spawn_140EF3030(self);
}
} // namespace ag_u7

// --- Merged from sv_world_ops_17.cpp ---
namespace ag_u8 {
// Server entity and world management helpers: index lookup, origin/angle
// snapping and syncing, entity flag toggles, trigger ignore flags, physics
// disablement, sky camera spawn/restore, team/message/pushable/sound entities.

namespace AgS2CEntityAndWorld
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
    float m_flCurTime;  // +0x10
    u8 pad14[0x64];
    u8* m_pEdicts;      // +0x78
};

struct Vec3
{
    float x, y, z;
};

struct CHandle
{
    u32 m_Index;

    FORCEINLINE u8* Get() const;
};

extern "C" CEntInfo g_EntInfoList_14241F1A8[];
extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" u8* g_pEngineServer_14D4EC388;
extern "C" u32 g_hActiveSkyCamera_141F071EC;
extern "C" const char g_EmptyStr_141324120[];

extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" void CalcAbsPos_140D00790(u8* self);
extern "C" s32 Stricmp_140466D30(const char* a, const char* b);
extern "C" float FloorOrRound_141201848(float x);
extern "C" bool ParseEntityAndVec_140D05180(u8* vm, u8** outEnt, Vec3* outVec, s32 a4);
extern "C" void SetEFlags_140B59DB0(u8* self, u32 bits);
extern "C" u8* FindTeamEntity_140D37240(void* unused, u8* start, const void* name, s32 a4, u8* other, void* a6);
extern "C" bool TeamCanAcceptPlayer_140D69590(u8* self, u8* player);
extern "C" void UTIL_Remove_140E37010(u8* networkable);
extern "C" void SetNextThink_140B5CEC0(u8* self, float time, const char* ctx);
extern "C" void PhysSetFlags_140B72A90(u8* phys, u32 flags);
extern "C" void PostDisablePhys_140BCCB00(u8* self);
extern "C" void EnablePhys_140D6AD00(u8* self);
extern "C" void CBreakable_Spawn_140D4B3D0(u8* self);
extern "C" void SetSolidType_140B72690(u8* phys, s32 solid);
extern "C" void SetMoveType_140CFA4A0(u8* self, s32 moveType, s32 moveCollide);
extern "C" void SetModelName_140B61AB0(u8* self, const char* model);
extern "C" s32 SkyRestore_140CF99B0(u8* self, u8* restore);
extern "C" void ImportantSoundBaseSpawn_140CFAA40(u8* self);
extern "C" void RelinkEntity_140D649B0(u8* self);

FORCEINLINE u8* CHandle::Get() const
{
    if (m_Index != 0xffffffffu)
    {
        const u32 idx = m_Index;
        CEntInfo* info = &g_EntInfoList_14241F1A8[static_cast<u16>(idx)];
        if (info->m_SerialNumber == (idx >> 16) && info->m_pEntity != nullptr)
            return info->m_pEntity;
    }
    return nullptr;
}

FORCEINLINE void NetworkStateChanged_0200(u8* ent)
{
    s16 edict = *reinterpret_cast<s16*>(ent + 0x58);
    if (edict != -1)
    {
        short* flags = reinterpret_cast<short*>(gpGlobals_14D4EC368->m_pEdicts + static_cast<s64>(edict) * 2 + 0x40);
        _InterlockedOr16(flags, 0x0200);
    }
}

FORCEINLINE void EdictAndFlag(u8* ent, s16 mask)
{
    s16 edict = *reinterpret_cast<s16*>(ent + 0x58);
    short* flags = reinterpret_cast<short*>(gpGlobals_14D4EC368->m_pEdicts + static_cast<s64>(edict) * 2 + 0x40);
    _InterlockedAnd16(flags, mask);
}

FORCEINLINE void EdictOrFlag(u8* ent, s16 mask)
{
    s16 edict = *reinterpret_cast<s16*>(ent + 0x58);
    short* flags = reinterpret_cast<short*>(gpGlobals_14D4EC368->m_pEdicts + static_cast<s64>(edict) * 2 + 0x40);
    _InterlockedOr16(flags, mask);
}
} // namespace AgS2CEntityAndWorld

// @decomp va=0x140c45af0 symbol=GetEntityByIndexChecked_140C45AF0 status=cleaned name=sub_140c45af0 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* GetEntityByIndexChecked_140C45AF0(s32 idx)
{
    if (idx < 0)
    {
        AgS2CEntityAndWorld::Warning_1408DDB70("Index must be greater than or equal to 0.\n");
        return nullptr;
    }
    if (idx >= 0x10000)
    {
        AgS2CEntityAndWorld::Warning_1408DDB70("Index must be less than %i.\n", 0x10000);
        return nullptr;
    }
    AgS2CEntityAndWorld::CEntInfo* info = &AgS2CEntityAndWorld::g_EntInfoList_14241F1A8[idx];
    if (!info || !info->m_pEntity)
        return nullptr;
    return info->m_pEntity;
}

// @decomp va=0x140d043b0 symbol=SnapVectorToGrid_140D043B0 status=cleaned name=sub_140d043b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SnapVectorToGrid_140D043B0(u8* self, AgS2CEntityAndWorld::Vec3* v)
{
    float invScale, scale;
    if ((*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(self) + 0x2e8))(self))
    {
        invScale = 0.125f;
        scale = 8.0f;
    }
    else
    {
        invScale = 0.03125f;
        scale = 32.0f;
    }
    v->x = static_cast<float>(static_cast<s32>(AgS2CEntityAndWorld::FloorOrRound_141201848(scale * v->x))) * invScale;
    v->y = static_cast<float>(static_cast<s32>(AgS2CEntityAndWorld::FloorOrRound_141201848(scale * v->y))) * invScale;
    v->z = static_cast<float>(static_cast<s32>(AgS2CEntityAndWorld::FloorOrRound_141201848(scale * v->z))) * invScale;
}

// @decomp va=0x140d04610 symbol=SetIgnoreTriggerFlags_140D04610 status=cleaned name=sub_140d04610 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetIgnoreTriggerFlags_140D04610(u8* self, u32 flags)
{
    if (flags != 0 && (flags & 7u) == 0)
    {
        const char* name = *reinterpret_cast<const char**>(self + 0x78);
        AgS2CEntityAndWorld::Warning_1408DDB70("Can't ignore triggers of type %i on ent %s\n", flags, name ? name : AgS2CEntityAndWorld::g_EmptyStr_141324120);
        return;
    }
    if (*reinterpret_cast<u32*>(self + 0x5a4) != flags)
    {
        AgS2CEntityAndWorld::NetworkStateChanged_0200(self);
        *reinterpret_cast<u32*>(self + 0x5a4) = flags;
    }
}

// @decomp va=0x140d05690 symbol=ScriptApplyVec_140D05690 status=cleaned name=sub_140d05690 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptApplyVec_140D05690(u8* vm)
{
    if (*reinterpret_cast<s32*>(vm + 4) < 2)
        return;
    u8* ent;
    AgS2CEntityAndWorld::Vec3 v;
    if (AgS2CEntityAndWorld::ParseEntityAndVec_140D05180(vm, &ent, &v, 0))
    {
        auto fn = *reinterpret_cast<void (**)(u8*, AgS2CEntityAndWorld::Vec3*, s32, s32, bool, bool, bool, bool)>(*reinterpret_cast<u8**>(ent) + 0x438);
        fn(ent, &v, 0, 0, true, true, false, true);
    }
}

// @decomp va=0x140d05e90 symbol=SyncAbsAngles_140D05E90 status=cleaned name=sub_140d05e90 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SyncAbsAngles_140D05E90(u8* self, const void* a2)
{
    if (u8(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
        AgS2CEntityAndWorld::CalcAbsPos_140D00790(self);
    AgS2CEntityAndWorld::Vec3 ang = *reinterpret_cast<AgS2CEntityAndWorld::Vec3*>(self + 0x45c);
    auto fn = *reinterpret_cast<void (**)(u8*, const void*, AgS2CEntityAndWorld::Vec3*, s32, bool, bool, bool, bool)>(*reinterpret_cast<u8**>(self) + 0x438);
    fn(self, a2, &ang, 0, true, false, false, true);
    AgS2CEntityAndWorld::SetEFlags_140B59DB0(self, 0x8000u);
}

// @decomp va=0x140d4d4c0 symbol=CPushable_Spawn_140D4D4C0 status=cleaned name=CPushable::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPushable_Spawn_140D4D4C0(u8* self)
{
    if (u8(*reinterpret_cast<u32*>(self + 0x5b4) >> 7) & 1)
    {
        AgS2CEntityAndWorld::CBreakable_Spawn_140D4B3D0(self);
        return;
    }
    (*reinterpret_cast<void (**)(u8*)>(*reinterpret_cast<u8**>(self) + 0xc0))(self);
    AgS2CEntityAndWorld::SetSolidType_140B72690(self + 0x328, 6);
    AgS2CEntityAndWorld::SetMoveType_140CFA4A0(self, 8, 0);
    const char* mdl = *reinterpret_cast<const char**>(self + 0x68);
    AgS2CEntityAndWorld::SetModelName_140B61AB0(self, mdl ? mdl : AgS2CEntityAndWorld::g_EmptyStr_141324120);
    (*reinterpret_cast<void (**)(u8*, s32)>(*reinterpret_cast<u8**>(self) + 0x568))(self, 0);
}

// @decomp va=0x140d69a10 symbol=CGamePlayerTeam_Use_140D69A10 status=cleaned name=CGamePlayerTeam::vfunc_128 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CGamePlayerTeam_Use_140D69A10(u8* self, u8* activator, u8* caller, s32 useType, s32 flags)
{
    (void)caller;
    (void)useType;
    if ((flags & 1) != 0 && AgS2CEntityAndWorld::TeamCanAcceptPlayer_140D69590(self, activator) && (*reinterpret_cast<u32*>(self + 0x5b4) & 1u) != 0)
        AgS2CEntityAndWorld::UTIL_Remove_140E37010(self + 0x40);
}

// @decomp va=0x140d69a60 symbol=CMessageEntity_Spawn_140D69A60 status=cleaned name=CMessageEntity::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CMessageEntity_Spawn_140D69A60(u8* self)
{
    AgS2CEntityAndWorld::SetNextThink_140B5CEC0(self, AgS2CEntityAndWorld::gpGlobals_14D4EC368->m_flCurTime + 0.1f, nullptr);
    u8 val = static_cast<u8>((*reinterpret_cast<u8*>(self + 0x5b4) & 1u) == 0);
    self[0xb20] = 0;
    self[0xb21] = 0;
    self[0xb22] = val;
}

// @decomp va=0x140d6ab80 symbol=DisablePhysicsToggle_140D6AB80 status=cleaned name=sub_140d6ab80 subsys=server_and_world
extern "C" DECOMP_NOINLINE void DisablePhysicsToggle_140D6AB80(u8* self)
{
    if (static_cast<u8>(~(*reinterpret_cast<u32*>(self + 0xc8) >> 5)) & 1)
    {
        if (*reinterpret_cast<s32*>(self + 0xb10) != 2)
        {
            u8* phys = self + 0x328;
            AgS2CEntityAndWorld::PhysSetFlags_140B72A90(phys, *reinterpret_cast<u32*>(phys + 0x28) | 4u);
        }
        AgS2CEntityAndWorld::SetEFlags_140B59DB0(self, 0x20u);
        u8* sub = *reinterpret_cast<u8**>(self + 0x3b8);
        if (sub)
        {
            (*reinterpret_cast<void (**)(u8*)>(*reinterpret_cast<u8**>(sub) + 0xb8))(sub);
            (*reinterpret_cast<void (**)(u8*, s32)>(*reinterpret_cast<u8**>(sub) + 0x48))(sub, 0);
        }
        AgS2CEntityAndWorld::PostDisablePhys_140BCCB00(self);
        *reinterpret_cast<s32*>(self + 0xb14) = 1;
        return;
    }
    AgS2CEntityAndWorld::EnablePhys_140D6AD00(self);
}

// @decomp va=0x140d6ac70 symbol=DisablePhysicsIfEnabled_140D6AC70 status=cleaned name=sub_140d6ac70 subsys=server_and_world
extern "C" DECOMP_NOINLINE void DisablePhysicsIfEnabled_140D6AC70(u8* self)
{
    if (static_cast<u8>(~(*reinterpret_cast<u32*>(self + 0xc8) >> 5)) & 1)
    {
        if (*reinterpret_cast<s32*>(self + 0xb10) != 2)
        {
            u8* phys = self + 0x328;
            AgS2CEntityAndWorld::PhysSetFlags_140B72A90(phys, *reinterpret_cast<u32*>(phys + 0x28) | 4u);
        }
        AgS2CEntityAndWorld::SetEFlags_140B59DB0(self, 0x20u);
        u8* sub = *reinterpret_cast<u8**>(self + 0x3b8);
        if (sub)
        {
            (*reinterpret_cast<void (**)(u8*)>(*reinterpret_cast<u8**>(sub) + 0xb8))(sub);
            (*reinterpret_cast<void (**)(u8*, s32)>(*reinterpret_cast<u8**>(sub) + 0x48))(sub, 0);
        }
        AgS2CEntityAndWorld::PostDisablePhys_140BCCB00(self);
        *reinterpret_cast<s32*>(self + 0xb14) = 1;
    }
}

// @decomp va=0x140d6adf0 symbol=ClearEntityFlag20_140D6ADF0 status=cleaned name=sub_140d6adf0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ClearEntityFlag20_140D6ADF0(u8* self)
{
    u32* pFlags = reinterpret_cast<u32*>(self + 0x234);
    u32 next = *pFlags & ~(1u << 20);
    if (*pFlags != next)
    {
        u8* ent = reinterpret_cast<u8*>(pFlags) - 0x234;
        auto fn = *reinterpret_cast<void (**)(u8*, u32*)>(*reinterpret_cast<u8**>(ent) + 0x6f8);
        fn(ent, pFlags);
        *pFlags = next;
    }
}

// @decomp va=0x140d6ae30 symbol=SetEntityFlag20_140D6AE30 status=cleaned name=sub_140d6ae30 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetEntityFlag20_140D6AE30(u8* self)
{
    u32* pFlags = reinterpret_cast<u32*>(self + 0x234);
    u32 next = *pFlags | (1u << 20);
    if (*pFlags != next)
    {
        u8* ent = reinterpret_cast<u8*>(pFlags) - 0x234;
        auto fn = *reinterpret_cast<void (**)(u8*, u32*)>(*reinterpret_cast<u8**>(ent) + 0x6f8);
        fn(ent, pFlags);
        *pFlags = next;
    }
}

// @decomp va=0x140d6b530 symbol=ShouldPushEntity_140D6B530 status=cleaned name=sub_140d6b530 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool ShouldPushEntity_140D6B530(void* unused, u8* ent, u32 flags)
{
    (void)unused;
    if (flags != 0)
    {
        if ((flags & 1u) != 0 && (*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x2e8))(ent))
            return false;
        if ((flags & 2u) != 0 && *reinterpret_cast<s16*>(ent + 0x58) != 0 && (*reinterpret_cast<u32*>(ent + 0x234) & 0x2000u) != 0)
            return false;
        if ((flags & 4u) != 0)
        {
            const char* name = *reinterpret_cast<const char**>(ent + 0x78);
            if (AgS2CEntityAndWorld::Stricmp_140466D30(name ? name : AgS2CEntityAndWorld::g_EmptyStr_141324120, "func_pushable") == 0)
                return false;
        }
    }
    return true;
}

// @decomp va=0x140e06540 symbol=CSkyCamera_Spawn_140E06540 status=cleaned name=CSkyCamera::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CSkyCamera_Spawn_140E06540(u8* self)
{
    if (u8(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
        AgS2CEntityAndWorld::CalcAbsPos_140D00790(self);
    s32 area = (*reinterpret_cast<s32 (**)(u8*, void*)>(*reinterpret_cast<u8**>(AgS2CEntityAndWorld::g_pEngineServer_14D4EC388) + 0x258))(
        AgS2CEntityAndWorld::g_pEngineServer_14D4EC388, self + 0x450);
    if (*reinterpret_cast<s32*>(self + 0xb1c) != area)
    {
        (*reinterpret_cast<void (**)(u8*, s32*)>(*reinterpret_cast<u8**>(self + 0xb10)))(self + 0xb10, reinterpret_cast<s32*>(self + 0xb1c));
        *reinterpret_cast<s32*>(self + 0xb1c) = area;
    }
    (*reinterpret_cast<void (**)(u8*)>(*reinterpret_cast<u8**>(self) + 0xc0))(self);
}

// @decomp va=0x140e06730 symbol=CSkyCamera_Restore_140E06730 status=cleaned name=CSkyCamera::vfunc_37 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CSkyCamera_Restore_140E06730(u8* self, u8* restore)
{
    s32 res = AgS2CEntityAndWorld::SkyRestore_140CF99B0(self, restore);
    bool isActive = false;
    auto startBlock = *reinterpret_cast<void (**)(u8*)>(*reinterpret_cast<u8**>(restore) + 0x28);
    startBlock(restore);
    auto readData = *reinterpret_cast<void (**)(u8*, bool*, s32, s32)>(*reinterpret_cast<u8**>(restore) + 0x80);
    readData(restore, &isActive, 1, 0);
    auto endBlock = *reinterpret_cast<void (**)(u8*)>(*reinterpret_cast<u8**>(restore) + 0x40);
    endBlock(restore);
    if (isActive)
    {
        if (self)
            AgS2CEntityAndWorld::g_hActiveSkyCamera_141F071EC = *reinterpret_cast<u32*>(self + 8);
        else
            AgS2CEntityAndWorld::g_hActiveSkyCamera_141F071EC = 0xffffffffu;
    }
    return res;
}

// @decomp va=0x140e067c0 symbol=GetTargetOriginA_140E067C0 status=cleaned name=sub_140e067c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* GetTargetOriginA_140E067C0(u8* self)
{
    if (*reinterpret_cast<s32*>(self + 0x14) < 0)
    {
        u8* ent = reinterpret_cast<AgS2CEntityAndWorld::CHandle*>(self)->Get();
        if (ent)
        {
            if (u8(*reinterpret_cast<u32*>(ent + 0x230) >> 11) & 1)
                AgS2CEntityAndWorld::CalcAbsPos_140D00790(ent);
            return ent + 0x450;
        }
    }
    return self + 0x18;
}

// @decomp va=0x140e06830 symbol=GetTargetOriginB_140E06830 status=cleaned name=sub_140e06830 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* GetTargetOriginB_140E06830(u8* self)
{
    if (*reinterpret_cast<s32*>(self + 0x14) == 8)
    {
        u8* ent = reinterpret_cast<AgS2CEntityAndWorld::CHandle*>(self)->Get();
        if (ent)
        {
            if (u8(*reinterpret_cast<u32*>(ent + 0x230) >> 11) & 1)
                AgS2CEntityAndWorld::CalcAbsPos_140D00790(ent);
            return ent + 0x450;
        }
    }
    return GetTargetOriginA_140E067C0(self);
}

// @decomp va=0x140e0af30 symbol=CImportantOnEntSound_Spawn_140E0AF30 status=cleaned name=CImportantOnEntSound::vfunc_21 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CImportantOnEntSound_Spawn_140E0AF30(u8* self)
{
    AgS2CEntityAndWorld::ImportantSoundBaseSpawn_140CFAA40(self);
    AgS2CEntityAndWorld::EdictAndFlag(self, ~0x10);
    AgS2CEntityAndWorld::RelinkEntity_140D649B0(self);
    AgS2CEntityAndWorld::EdictAndFlag(self, ~0x20);
    AgS2CEntityAndWorld::RelinkEntity_140D649B0(self);
    AgS2CEntityAndWorld::EdictOrFlag(self, 2);
}
} // namespace ag_u8

// --- Merged from sv_world_ops_18.cpp ---
namespace ag_u9 {
// Script mover movement/train queries, EntFire wrappers, event dispatchers,
// and UI image/table precache helpers.

namespace AgS2CScriptMoverAndEvents
{
struct CEntInfo
{
    u8* m_pEntity;      // +0x00
    u32 m_SerialNumber; // +0x08
    u8 reserved[0x24];
};
static_assert(sizeof(CEntInfo) == 0x30, "CEntInfo stride");

struct CHandle
{
    u32 m_Index;

    FORCEINLINE u8* Get() const;
};

extern "C" CEntInfo g_EntInfoList_14241F1A8[];
extern "C" u8* g_pUIImage_14D4EC4B8;
extern "C" u8* g_pUITable_14D4EC398;

extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" void* GetEntityName_140B61E30(u8* self);
extern "C" float GetTrainDistA_140C26D60(u8* self);
extern "C" float GetTrainDistB_140C24EB0(u8* self);
extern "C" void DoEntFire_140C46310(const char* target, const char* action, const char* value, float delay, u8* activator, u8* caller, bool now);
extern "C" void DoEntFireByHandle_140C46660(u32 handle, const char* action, const char* value, float delay, u8* activator, u8* caller, bool now);
extern "C" void DispatchEntEvent_140E06BD0(u32 mask, const void* a2, s32 a3, float a4, u8* a5, s32 a6, u8* a7);

FORCEINLINE u8* CHandle::Get() const
{
    if (m_Index != 0xffffffffu)
    {
        const u32 idx = m_Index;
        CEntInfo* info = &g_EntInfoList_14241F1A8[static_cast<u16>(idx)];
        if (info->m_SerialNumber == (idx >> 16) && info->m_pEntity != nullptr)
            return info->m_pEntity;
    }
    return nullptr;
}
} // namespace AgS2CScriptMoverAndEvents

// @decomp va=0x140c1f2f0 symbol=ScriptMoverLightweight_IsMovingA_140C1F2F0 status=cleaned name=ScriptMoverLightweight::vfunc_310 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool ScriptMoverLightweight_IsMovingA_140C1F2F0(u8* self)
{
    if (!self[0x15e0])
        return false;
    if (self[0x14d8])
        return false;
    if (self[0x15cc])
        return false;
    return static_cast<u32>(*reinterpret_cast<s32*>(self + 0x14dc) - 1) <= 4u;
}

// @decomp va=0x140c1f320 symbol=ScriptMoverLightweight_IsMovingB_140C1F320 status=cleaned name=ScriptMoverLightweight::vfunc_311 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool ScriptMoverLightweight_IsMovingB_140C1F320(u8* self)
{
    if (!self[0x15e0])
        return false;
    if (self[0x14d8])
        return false;
    if (self[0x15cc])
        return false;
    return static_cast<u32>(*reinterpret_cast<s32*>(self + 0x158c) - 1) <= 3u;
}

// @decomp va=0x140c1fa20 symbol=ScriptMover_GetDataPtr_140C1FA20 status=cleaned name=sub_140c1fa20 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* ScriptMover_GetDataPtr_140C1FA20(u8* self)
{
    if (!self[0x15cc])
        AgS2CScriptMoverAndEvents::Warning_1408DDB70("This function is only valid with physics-movement scriptmovers.\n");
    return self + 0x13d8;
}

// @decomp va=0x140c1faa0 symbol=ScriptMover_SetMode3Z_140C1FAA0 status=cleaned name=sub_140c1faa0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptMover_SetMode3Z_140C1FAA0(u8* self, float z)
{
    if (!self[0x15cc])
    {
        AgS2CScriptMoverAndEvents::Warning_1408DDB70("This function is only valid with physics-movement scriptmovers.\n");
        return;
    }
    *reinterpret_cast<s32*>(self + 0x13c0) = 3;
    *reinterpret_cast<float*>(self + 0x13d0) = z;
}

// @decomp va=0x140c1fe90 symbol=ScriptMover_SetMode1_140C1FE90 status=cleaned name=sub_140c1fe90 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptMover_SetMode1_140C1FE90(u8* self, float a, float b)
{
    if (!self[0x15cc])
        AgS2CScriptMoverAndEvents::Warning_1408DDB70("This function is only valid with physics-movement scriptmovers.\n");
    *reinterpret_cast<float*>(self + 0x1400) = a;
    *reinterpret_cast<float*>(self + 0x1404) = b;
    self[0x13f9] = 1;
}

// @decomp va=0x140c1fef0 symbol=ScriptMover_SetMode2_140C1FEF0 status=cleaned name=sub_140c1fef0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptMover_SetMode2_140C1FEF0(u8* self, float a, float b)
{
    if (!self[0x15cc])
        AgS2CScriptMoverAndEvents::Warning_1408DDB70("This function is only valid with physics-movement scriptmovers.\n");
    *reinterpret_cast<float*>(self + 0x1400) = a;
    *reinterpret_cast<float*>(self + 0x1404) = b;
    self[0x13f9] = 2;
}

// @decomp va=0x140c1ff50 symbol=ScriptMover_ClearMode_140C1FF50 status=cleaned name=sub_140c1ff50 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptMover_ClearMode_140C1FF50(u8* self)
{
    if (!self[0x15cc])
        AgS2CScriptMoverAndEvents::Warning_1408DDB70("This function is only valid with physics-movement scriptmovers.\n");
    self[0x13f9] = 0;
}

// @decomp va=0x140c24d90 symbol=ScriptMover_GetTrainNodeTime_140C24D90 status=cleaned name=sub_140c24d90 subsys=server_and_world
extern "C" DECOMP_NOINLINE float ScriptMover_GetTrainNodeTime_140C24D90(u8* self)
{
    if (*reinterpret_cast<s32*>(self + 0x14dc) != 4)
    {
        AgS2CScriptMoverAndEvents::Warning_1408DDB70("Mover %s is not moving to a train node\n", AgS2CScriptMoverAndEvents::GetEntityName_140B61E30(self));
        return 0.0f;
    }
    if (!reinterpret_cast<AgS2CScriptMoverAndEvents::CHandle*>(self + 0x1530)->Get())
    {
        AgS2CScriptMoverAndEvents::Warning_1408DDB70("Mover %s has no train node to move to anymore\n", AgS2CScriptMoverAndEvents::GetEntityName_140B61E30(self));
        return 0.0f;
    }
    return *reinterpret_cast<float*>(self + 0x153c);
}

// @decomp va=0x140c25080 symbol=ScriptMover_GetTrainParamA_140C25080 status=cleaned name=sub_140c25080 subsys=server_and_world
extern "C" DECOMP_NOINLINE float ScriptMover_GetTrainParamA_140C25080(u8* self)
{
    s32 state = *reinterpret_cast<s32*>(self + 0x14dc);
    if (state == 4)
        return AgS2CScriptMoverAndEvents::GetTrainDistA_140C26D60(self);
    if (state != 0)
    {
        AgS2CScriptMoverAndEvents::Warning_1408DDB70("Mover %s is not stopped or moving to a train node\n", AgS2CScriptMoverAndEvents::GetEntityName_140B61E30(self));
        return 0.0f;
    }
    return *reinterpret_cast<float*>(self + 0x1548);
}

// @decomp va=0x140c250d0 symbol=ScriptMover_GetTrainParamB_140C250D0 status=cleaned name=sub_140c250d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE float ScriptMover_GetTrainParamB_140C250D0(u8* self)
{
    s32 state = *reinterpret_cast<s32*>(self + 0x14dc);
    if (state == 4)
        return AgS2CScriptMoverAndEvents::GetTrainDistB_140C24EB0(self);
    if (state != 0)
    {
        AgS2CScriptMoverAndEvents::Warning_1408DDB70("Mover %s is not stopped or moving to a train node\n", AgS2CScriptMoverAndEvents::GetEntityName_140B61E30(self));
        return 0.0f;
    }
    return *reinterpret_cast<float*>(self + 0x154c);
}

// @decomp va=0x140c45ff0 symbol=PrecacheImage_140C45FF0 status=cleaned name=sub_140c45ff0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void PrecacheImage_140C45FF0(const char* name)
{
    if (!name || !*name)
    {
        AgS2CScriptMoverAndEvents::Warning_1408DDB70("Empty image name.\n");
        return;
    }
    (*reinterpret_cast<void (**)(u8*, bool, const char*, s32, u64)>(*reinterpret_cast<u8**>(AgS2CScriptMoverAndEvents::g_pUIImage_14D4EC4B8) + 0x40))(
        AgS2CScriptMoverAndEvents::g_pUIImage_14D4EC4B8, true, name, -1, 0);
}

// @decomp va=0x140c46070 symbol=PrecacheTable_140C46070 status=cleaned name=sub_140c46070 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 PrecacheTable_140C46070(const char* name)
{
    if (!name || !*name)
    {
        AgS2CScriptMoverAndEvents::Warning_1408DDB70("Empty table name.\n");
        return -1;
    }
    return (*reinterpret_cast<s32 (**)(u8*, bool, const char*, s32, u64)>(*reinterpret_cast<u8**>(AgS2CScriptMoverAndEvents::g_pUITable_14D4EC398) + 0x40))(
        AgS2CScriptMoverAndEvents::g_pUITable_14D4EC398, true, name, -1, 0);
}

// @decomp va=0x140c460c0 symbol=LookupTable_140C460C0 status=cleaned name=sub_140c460c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 LookupTable_140C460C0(const char* name)
{
    if (!name || !*name)
    {
        AgS2CScriptMoverAndEvents::Warning_1408DDB70("Empty table name.\n");
        return -1;
    }
    return (*reinterpret_cast<s32 (**)(u8*, const char*)>(*reinterpret_cast<u8**>(AgS2CScriptMoverAndEvents::g_pUITable_14D4EC398) + 0x48))(
        AgS2CScriptMoverAndEvents::g_pUITable_14D4EC398, name);
}

// @decomp va=0x140c465d0 symbol=DoEntFireDelayed_140C465D0 status=cleaned name=sub_140c465d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void DoEntFireDelayed_140C465D0(const char* target, const char* action, const char* value, float delay, u8* activator, u8* caller)
{
    if (!action || !*action)
    {
        AgS2CScriptMoverAndEvents::Warning_1408DDB70("DoEntFire was sent a null or empty action!");
        return;
    }
    AgS2CScriptMoverAndEvents::DoEntFire_140C46310(target, action, value, delay, activator, caller, false);
}

// @decomp va=0x140c46620 symbol=DoEntFireNow_140C46620 status=cleaned name=sub_140c46620 subsys=server_and_world
extern "C" DECOMP_NOINLINE void DoEntFireNow_140C46620(const char* target, const char* action, const char* value, u8* activator, u8* caller)
{
    if (!action || !*action)
    {
        AgS2CScriptMoverAndEvents::Warning_1408DDB70("DoEntFireNow was sent a null or empty action!");
        return;
    }
    AgS2CScriptMoverAndEvents::DoEntFire_140C46310(target, action, value, 0.0f, activator, caller, true);
}

// @decomp va=0x140c46c50 symbol=DoEntFireByInstanceHandleNow_140C46C50 status=cleaned name=sub_140c46c50 subsys=server_and_world
extern "C" DECOMP_NOINLINE void DoEntFireByInstanceHandleNow_140C46C50(u32 handle, const char* action, const char* value, u8* activator, u8* caller)
{
    if (!action || !*action)
    {
        AgS2CScriptMoverAndEvents::Warning_1408DDB70("DoEntFireByInstanceHandleNow was sent a null or empty action!");
        return;
    }
    AgS2CScriptMoverAndEvents::DoEntFireByHandle_140C46660(handle, action, value, 0.0f, activator, caller, true);
}

// @decomp va=0x140c46e90 symbol=DispatchEventSimple_140C46E90 status=cleaned name=sub_140c46e90 subsys=server_and_world
extern "C" DECOMP_NOINLINE void DispatchEventSimple_140C46E90(u32 a, u32 b, const void* c, float d, float e)
{
    AgS2CScriptMoverAndEvents::DispatchEntEvent_140E06BD0(a | b, c, static_cast<s32>(d), e, nullptr, 0, nullptr);
}

// @decomp va=0x140c46ed0 symbol=DispatchEventWithA5_140C46ED0 status=cleaned name=sub_140c46ed0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void DispatchEventWithA5_140C46ED0(u8* a5, u32 a, u32 b, const void* c, float d, float e)
{
    AgS2CScriptMoverAndEvents::DispatchEntEvent_140E06BD0(a | b, c, static_cast<s32>(d), e, a5, 0, nullptr);
}

// @decomp va=0x140c46f10 symbol=DispatchEventWithA7_140C46F10 status=cleaned name=sub_140c46f10 subsys=server_and_world
extern "C" DECOMP_NOINLINE void DispatchEventWithA7_140C46F10(u8* a7, u32 a, u32 b, const void* c, float d, float e)
{
    AgS2CScriptMoverAndEvents::DispatchEntEvent_140E06BD0(a | b, c, static_cast<s32>(d), e, nullptr, 0, a7);
}
} // namespace ag_u9

// --- Merged from sv_world_ops_19.cpp ---
namespace ag_u10 {
// Server entity spawn/precache, NPC/player callbacks, weapon slot, and state helpers.

namespace AgS2DBatch3
{
struct CEntInfo
{
    u8* m_pEntity;      // +0x00
    u32 m_SerialNumber; // +0x08
    u8 reserved[0x24];
};
static_assert(sizeof(CEntInfo) == 0x30, "CEntInfo stride");

struct CEntInfoExt
{
    u8* m_pEntity;      // +0x00
    u32 m_SerialNumber; // +0x08
    u8 pad0c[0x14];
    u8* m_pProp;        // +0x20
    const char* m_pName;// +0x28
};
static_assert(sizeof(CEntInfoExt) == 0x30, "CEntInfoExt stride");

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;  // +0x10
    u8 pad14[0x64];
    u8* m_pEdicts;      // +0x78
};

struct Vec3
{
    float x, y, z;
};

struct CUtlVectorHandle
{
    u32* m_pMemory;     // +0x00
    s64 m_nAllocCount;  // +0x08
    u8 pad10[0x08];
    s32 m_nSize;        // +0x18
};

extern "C" CEntInfo g_EntInfoList_14241F1A8[];
extern "C" CEntInfoExt g_EntInfoListExt_14241F1A0[];
extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" u8* g_pEngineServer_14D4EC388;
extern "C" u8* g_pModelInfo_14D40B328;
extern "C" u8 g_StringTable_1657893A8[];
extern "C" const char* g_pEditorRefModel_165C54D18;
extern "C" const char* g_pEmptyModel_165C4EAC8;
extern "C" u8 g_ModelListCount_165C54E18[];
extern "C" u8** g_ppModelList_165C54E00;
extern "C" u32 g_GlobalFlags_14D4ECF2C;
extern "C" bool g_bFlagZero_14D4ECF94;
extern "C" bool g_bSkipModelPrecache_14D4EBF4D;
extern "C" u8 g_vftable_14154DA00[];
extern "C" Vec3 g_Vec3Invalid_141F06DE0;
extern "C" Vec3 g_Vec3Fallback_167215060;
extern "C" u8 g_EventDataA_141725BC0[];
extern "C" u8 g_EventDataB_141729030[];
extern "C" u8* g_pDroneTypeTable_165E4B850;
extern "C" u8* g_pTraceStack_165C0AE08;
extern "C" s32 g_nTraceStackTop_165C0AE08;
extern "C" const char g_EmptyStr_141324120[];
extern "C" u8 g_ClientFlagsMask_165C4D210[];
extern "C" u8 g_ClientSlotDataA_165C4E230[];
extern "C" u8 g_ClientSlotDataB_165C4DA30[];

extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" s32 Stricmp_140466D30(const char* a, const char* b);
extern "C" s32 Atoi_1411ADD80(const char* str);
extern "C" void UtlVector_Grow_1401E9C50(CUtlVectorHandle* vec);
extern "C" void CalcAbsPos_140D00790(u8* self);
extern "C" void EntityFilterFallback_140EDB3F0(u8* self, u8* ent, u32 val);
extern "C" bool DroneCanAct_140E90AB0(u8* drone, bool flag);
extern "C" void DroneTrigger_140CA31C0(u8* comp);
extern "C" bool PassengerCheck_140C448D0(u8* self, u8* player);
extern "C" Vec3* ComputeFallbackOrigin_140CA4490(u8* self, Vec3* outVec);
extern "C" u16 ComputeFlagA_14046CD60(u8* arg);
extern "C" u16 ComputeFlagB_14046CD70(u8* arg);
extern "C" void RegisterScriptTable_140C6FE00(u8* sys, u8* table, s32 count);
extern "C" void PostSystemInit_140E51630(u8* sys);
extern "C" bool CheckTeamRelation_140BB6920(s32 teamA, s32 teamB);
extern "C" const char* LookupString_14047BDA0(u8* table, const char* str);
extern "C" const char* FindString_14047BD30(u8* table, const char* str);
extern "C" bool BaseKeyValue_140B5B2E0(u8* self, const char* key, const char* val);
extern "C" s32 GetPlayerIndex_140C61770(s32 slot);
extern "C" void GoliathDefault_140EDE470(u8* self, const s32* pDamage);
extern "C" s32 GetTargetIndex_140CCEBD0(u8* self, s32 kind);
extern "C" void GoliathStopMove_140F0C730(u8* comp);
extern "C" bool GetEntityFromVM_1410586E0(u8* vm, u8** outEnt);
extern "C" void EntResetA_140DBCDD0(u8* ent, s32 val);
extern "C" void EntResetB_140DBCB00(u8* ent, s32 val);
extern "C" s32 PushVMInt_141055B50(u8* vm, u8* val);
extern "C" void ClearOffhand_140CDA9F0(u8* self, s32 idx);
extern "C" void SetEFlags_140B59DB0(u8* self, u32 bits);
extern "C" void SetNextThink_140B5CEC0(u8* self, float time, const char* ctx);
extern "C" void GridStep_140D50BD0(u8* self, s32 x, s32 y, float delay);
extern "C" void GridThink_140D50E90(u8* self);
extern "C" void ImportantSoundBaseSpawn_140CFAA40(u8* self);
extern "C" void RelinkEntity_140D649B0(u8* self);
extern "C" void PlayerClearState_140DC7F40(u8* self, s32 a2, s32 a3, s32 a4);
extern "C" void PlayerExtraCleanup_140BEDD40(u8* self);
extern "C" void SetModelName_140CFDCC0(const char* model);
extern "C" void GetEntityCenter_140E457B0(Vec3* outVec, u8* ent);
extern "C" void UTIL_Remove_140E37010(u8* networkable);
extern "C" void SetSolidType_140B72690(u8* phys, s32 solid);
extern "C" void SetMoveType_140CFA4A0(u8* self, s32 moveType, s32 moveCollide);
extern "C" void AmbientGenericPostSpawn_140CFA810(u8* self);
extern "C" u8* FindWeaponByName_140B544E0(u8* inv, const char* name);
extern "C" void DroneStartAttack_140EBAE10(u8* self, float val);
extern "C" void GetPlayerStat_140C61490(s32 idx, s32* outStat);
extern "C" void VehicleLaunch_140C44810(u8* self);
extern "C" void BaseEntityCtor_140CE3770(u8* self, s32 a2);
extern "C" void PhysSetFlags_140B72A90(u8* phys, u32 flags);
extern "C" void PhysInitA_140B75090(u8* phys);
extern "C" void PhysInitB_140B74D70(u8* phys);
extern "C" void TriggerBaseEndTouch_140E27610(u8* self, u8* ent);
extern "C" s32 FindHandleIndex_140C7C040(u8* vec, const u32* pHandle);
extern "C" float GetDefaultWeaponStat_140ED5FF0(u8* self);
extern "C" const char* GetEntityClassname_140B61E30(u8* self);
extern "C" void PlayerFlagAct_140DDC860(u8* self, bool flag);
extern "C" void CtorBase_140D03E00(u8* self);
extern "C" void* GetSingleton_140462930();
extern "C" void AnimViewSetTarget_140DDA3A0(u8* self, u8* target);
extern "C" u8* GetWeaponFromSlot_140B544E0(u8* inv);
extern "C" s32 GetActiveSlot_140B545F0(u8* inv);
extern "C" void PlayerSetBool_140DD81C0(u8* player, bool val);
extern "C" void EntityFlagChanged_140C967F0(u8* self);
extern "C" bool CheckAddFlag_140DE8460(u8* self, u8* self2);
extern "C" void AddFlagFallback_140DBA430(u8* self, s32 val);
extern "C" void PlayerAction_140D31060(u8* player, u8* arg);
extern "C" bool CheckPlayerCond_140BABC00(u8* owner, u8* player);
extern "C" u8* GetTargetFromHandle_140FD89F0(u8* ent);

extern "C" u8 g_vftable_14154F508[];
extern "C" u8 g_vftable_1414DA970[];
extern "C" void* g_pSingleton_14D40B538;

FORCEINLINE u8* GetHandleEntity(u32 idx)
{
    if (idx != 0xffffffffu)
    {
        CEntInfo* info = &g_EntInfoList_14241F1A8[static_cast<u16>(idx)];
        if (info->m_SerialNumber == (idx >> 16))
            return info->m_pEntity;
    }
    return nullptr;
}

FORCEINLINE void EdictOrFlag0200(u8* ent)
{
    s16 edict = *reinterpret_cast<s16*>(ent + 0x58);
    if (edict != -1)
    {
        u8* edicts = gpGlobals_14D4EC368->m_pEdicts;
        _InterlockedOr16(reinterpret_cast<volatile short*>(edicts + 0x40 + edict * 2), 0x200);
    }
}

FORCEINLINE void EdictAndFlag(u8* ent, s16 mask)
{
    s16 edict = *reinterpret_cast<s16*>(ent + 0x58);
    u8* edicts = gpGlobals_14D4EC368->m_pEdicts;
    _InterlockedAnd16(reinterpret_cast<volatile short*>(edicts + 0x40) + edict, mask);
}

} // namespace AgS2DBatch3

// @decomp va=0x140c44a80 symbol=Vehicle_QueryPlayerPassenger_140C44A80 status=cleaned name=sub_140c44a80 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool Vehicle_QueryPlayerPassenger_140C44A80(u8* self, u8* ent)
{
    if ((*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x2e8))(ent))
    {
        u8* player = (*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x2e8))(ent) ? ent : nullptr;
        return AgS2DBatch3::PassengerCheck_140C448D0(self, player);
    }
    AgS2DBatch3::Warning_1408DDB70("Cannot query about non-player passenger!");
    return false;
}

// @decomp va=0x140cdb7f0 symbol=NPC_GetTeamRelation_140CDB7F0 status=cleaned name=sub_140cdb7f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 NPC_GetTeamRelation_140CDB7F0(u8* self, u8* other)
{
    if (!other)
        return 3;
    if ((*reinterpret_cast<s32 (**)(u8*)>(*reinterpret_cast<u8**>(other) + 0x1e8))(other) == 3)
        return 3;
    s32 otherTeam = *reinterpret_cast<s32*>(other + 0x594);
    if (otherTeam < 2)
        return 3;
    return AgS2DBatch3::CheckTeamRelation_140BB6920(*reinterpret_cast<s32*>(self + 0x594), otherTeam) ? 1 : 2;
}

// @decomp va=0x140cf9830 symbol=CacheDevModelNames_140CF9830 status=cleaned name=sub_140cf9830 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CacheDevModelNames_140CF9830()
{
    const char* s1 = AgS2DBatch3::LookupString_14047BDA0(AgS2DBatch3::g_StringTable_1657893A8, "mdl/dev/editor_ref.rmdl");
    AgS2DBatch3::g_pEditorRefModel_165C54D18 = (s1 && s1[0] != '\0') ? s1 : nullptr;
    const char* s2 = AgS2DBatch3::LookupString_14047BDA0(AgS2DBatch3::g_StringTable_1657893A8, "mdl/dev/empty_model.rmdl");
    AgS2DBatch3::g_pEmptyModel_165C4EAC8 = (s2 && s2[0] != '\0') ? s2 : nullptr;
}

// @decomp va=0x140d51090 symbol=Entity_ScheduleGridStep_140D51090 status=cleaned name=sub_140d51090 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_ScheduleGridStep_140D51090(u8* self, s32 x, s32 y)
{
    if (x >= 0 && x < *reinterpret_cast<s32*>(self + 0xc10) && y >= 0 && y < *reinterpret_cast<s32*>(self + 0xc14))
    {
        ++*reinterpret_cast<s32*>(self + 0xc4c);
        AgS2DBatch3::GridStep_140D50BD0(self, x, y, -1.0f);
        *reinterpret_cast<void**>(self + 0x38) = reinterpret_cast<void*>(&AgS2DBatch3::GridThink_140D50E90);
        AgS2DBatch3::SetNextThink_140B5CEC0(self, AgS2DBatch3::gpGlobals_14D4EC368->m_flCurTime, nullptr);
    }
}

// @decomp va=0x140d2a750 symbol=ImportantSound_Spawn_140D2A750 status=cleaned name=shared_vfunc_d2a750 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ImportantSound_Spawn_140D2A750(u8* self)
{
    AgS2DBatch3::ImportantSoundBaseSpawn_140CFAA40(self);
    AgS2DBatch3::EdictAndFlag(self, ~0x10);
    AgS2DBatch3::RelinkEntity_140D649B0(self);
    AgS2DBatch3::EdictAndFlag(self, ~0x20);
    AgS2DBatch3::RelinkEntity_140D649B0(self);
}

// @decomp va=0x140dc17f0 symbol=CPlayer_UpdateOnRemove_140DC17F0 status=cleaned name=CPlayer::vfunc_29 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_UpdateOnRemove_140DC17F0(u8* self)
{
    u8* eng = AgS2DBatch3::g_pEngineServer_14D4EC388;
    (*reinterpret_cast<void (**)(u8*, s32)>(*reinterpret_cast<u8**>(eng) + 0x1f0))(eng, *reinterpret_cast<s16*>(self + 0x58) - 1);
    AgS2DBatch3::PlayerClearState_140DC7F40(self, 0, 0, 0);
    if (*reinterpret_cast<u8*>(self + 0x6d24) != 0)
        AgS2DBatch3::PlayerExtraCleanup_140BEDD40(self);
    eng = AgS2DBatch3::g_pEngineServer_14D4EC388;
    (*reinterpret_cast<void (**)(u8*, s32)>(*reinterpret_cast<u8**>(eng) + 0x1f0))(eng, *reinterpret_cast<s16*>(self + 0x58) - 1);
}

// @decomp va=0x140deff60 symbol=CSimplePhysicsProp_Precache_140DEFF60 status=cleaned name=CSimplePhysicsProp::vfunc_24 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CSimplePhysicsProp_Precache_140DEFF60(u8* self)
{
    if (AgS2DBatch3::g_bSkipModelPrecache_14D4EBF4D)
        return;
    const char* name = *reinterpret_cast<const char**>(self + 0x68);
    if (!name)
    {
        name = AgS2DBatch3::LookupString_14047BDA0(AgS2DBatch3::g_StringTable_1657893A8, "mdl/error.rmdl");
        if (!name || name[0] == '\0')
            name = nullptr;
        *reinterpret_cast<const char**>(self + 0x68) = name;
    }
    AgS2DBatch3::SetModelName_140CFDCC0(name ? name : AgS2DBatch3::g_EmptyStr_141324120);
}

// @decomp va=0x140cbdc00 symbol=CAmbientGeneric_Spawn_140CBDC00 status=cleaned name=CAmbientGeneric::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CAmbientGeneric_Spawn_140CBDC00(u8* self)
{
    if (*reinterpret_cast<s32*>(self + 0xb10) <= 0)
    {
        AgS2DBatch3::UTIL_Remove_140E37010(self + 0x40);
        return;
    }
    AgS2DBatch3::SetSolidType_140B72690(self + 0x328, 0);
    AgS2DBatch3::SetMoveType_140CFA4A0(self, 0, 0);
    AgS2DBatch3::SetNextThink_140B5CEC0(self, -1.0f, nullptr);
    AgS2DBatch3::AmbientGenericPostSpawn_140CFA810(self);
}

// @decomp va=0x140cdeec0 symbol=SetActiveWeaponByName_140CDEEC0 status=cleaned name=sub_140cdeec0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetActiveWeaponByName_140CDEEC0(u8* self, u32 slot, const char* name)
{
    if (slot >= 3u)
    {
        AgS2DBatch3::Warning_1408DDB70("SetActiveWeaponByName: invalid active slot specified %d", slot);
        return;
    }
    u8* wep = AgS2DBatch3::FindWeaponByName_140B544E0(self + 0x1688, name);
    if (wep)
        (*reinterpret_cast<void (**)(u8*, u32, u8*)>(*reinterpret_cast<u8**>(self) + 0xa10))(self, slot, wep);
}

// @decomp va=0x140ddd040 symbol=AssertIsPlayerAndFlag_140DDD040 status=cleaned name=sub_140ddd040 subsys=server_and_world
extern "C" DECOMP_NOINLINE void AssertIsPlayerAndFlag_140DDD040(u8* ent, bool flag)
{
    if (ent && (*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x2e8))(ent))
    {
        AgS2DBatch3::PlayerFlagAct_140DDC860(ent, flag);
        return;
    }
    const char* name = AgS2DBatch3::GetEntityClassname_140B61E30(ent);
    AgS2DBatch3::Warning_1408DDB70("Given entity %s is not a player", name);
}

// @decomp va=0x140e31840 symbol=CTriggerAutoCrouch_EndTouch_140E31840 status=cleaned name=CTriggerAutoCrouch::vfunc_129 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CTriggerAutoCrouch_EndTouch_140E31840(u8* self, u8* ent)
{
    AgS2DBatch3::TriggerBaseEndTouch_140E27610(self, ent);
    u32 h = ent ? *reinterpret_cast<u32*>(ent + 8) : 0xffffffffu;
    if (AgS2DBatch3::FindHandleIndex_140C7C040(self + 0xc88, &h) != -1 && ent)
        (*reinterpret_cast<void (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x2e8))(ent);
}

// @decomp va=0x140d5ef40 symbol=CServerGameClients_SetBool_140D5EF40 status=cleaned name=CServerGameClients::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CServerGameClients_SetBool_140D5EF40(u8* self, s16 edict, bool val)
{
    if (edict == -1)
        return;
    u8* ent = *reinterpret_cast<u8**>(AgS2DBatch3::gpGlobals_14D4EC368->m_pEdicts + 0x3c040 + static_cast<s64>(edict) * 8);
    if (ent && (*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x2e8))(ent))
        AgS2DBatch3::PlayerSetBool_140DD81C0(ent, val);
}

// @decomp va=0x140dcc300 symbol=Filter_HasValidTarget_140DCC300 status=cleaned name=sub_140dcc300 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* Filter_HasValidTarget_140DCC300(u8* self, u8* obj, u8* result)
{
    u8* ent = AgS2DBatch3::GetHandleEntity(*reinterpret_cast<u32*>(obj + 0x67d4));
    if (ent && AgS2DBatch3::GetTargetFromHandle_140FD89F0(ent))
        return result;
    return nullptr;
}

// @decomp va=0x140cdac90 symbol=Weapon_DropAndRemove_140CDAC90 status=cleaned name=shared_vfunc_cdac90 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Weapon_DropAndRemove_140CDAC90(u8* self)
{
    u8* wep = AgS2DBatch3::GetWeaponFromSlot_140B544E0(self + 0x1688);
    if (wep)
    {
        (*reinterpret_cast<void (**)(u8*, u8*, u8*)>(*reinterpret_cast<u8**>(self) + 0x9f8))(self, self + 0x1688, wep);
        AgS2DBatch3::UTIL_Remove_140E37010(wep + 0x40);
    }
}

// @decomp va=0x140dba3d0 symbol=Entity_AppendOrFallback_140DBA3D0 status=cleaned name=sub_140dba3d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_AppendOrFallback_140DBA3D0(u8* self, s32 val)
{
    if (AgS2DBatch3::CheckAddFlag_140DE8460(self, self))
    {
        u64 count = *reinterpret_cast<u64*>(self + 0x6fc0);
        if (count < 1)
        {
            *reinterpret_cast<s32*>(self + 0x6fbc + count * 4) = val;
            ++*reinterpret_cast<u64*>(self + 0x6fc0);
        }
        return;
    }
    AgS2DBatch3::AddFlagFallback_140DBA430(self, val);
}

// @decomp va=0x140d0c9a0 symbol=HSQOBJECTSaveRestoreOps_Restore_140D0C9A0 status=cleaned name=HSQOBJECTSaveRestoreOps::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void HSQOBJECTSaveRestoreOps_Restore_140D0C9A0(u8* self, u8** pDest, u8* restore)
{
    u8* dest = *pDest;
    u8 hasObj = 0;
    (*reinterpret_cast<void (**)(u8*, u8*, s32, s32)>(*reinterpret_cast<u8**>(restore) + 0x80))(restore, &hasObj, 1, 0);
    if (hasObj != 0)
        (*reinterpret_cast<void (**)(u8*, u8*, s32)>(*reinterpret_cast<u8**>(restore) + 0x148))(restore, dest, 1);
}

// @decomp va=0x140db61c0 symbol=Entity_GetActiveSlotEntity_140DB61C0 status=cleaned name=sub_140db61c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* Entity_GetActiveSlotEntity_140DB61C0(u8* self)
{
    s32 slot = AgS2DBatch3::GetActiveSlot_140B545F0(self + 0x1688);
    if (static_cast<u32>(slot) >= 3u)
        return nullptr;
    u32 h = *reinterpret_cast<u32*>(self + 0x6390 + static_cast<s64>(slot) * 4);
    if (h != 0xffffffffu)
    {
        AgS2DBatch3::CEntInfo* info = &AgS2DBatch3::g_EntInfoList_14241F1A8[static_cast<u16>(h)];
        if (info->m_SerialNumber == (h >> 16))
            return info->m_pEntity;
    }
    return nullptr;
}

// @decomp va=0x140df9710 symbol=Entity_GetOverridePhys_140DF9710 status=cleaned name=shared_vfunc_df9710 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* Entity_GetOverridePhys_140DF9710(u8* self)
{
    s32 count = *reinterpret_cast<s32*>(self + 0x12f8);
    if (count != 0)
    {
        u8* list = (count > 0) ? *reinterpret_cast<u8**>(self + 0x1300) : nullptr;
        u8* target = AgS2DBatch3::GetHandleEntity(*reinterpret_cast<u32*>(list + 4));
        if (target)
            return *reinterpret_cast<u8**>(target + 0x3b8);
    }
    return *reinterpret_cast<u8**>(self + 0x3b8);
}

// @decomp va=0x140c96640 symbol=Entity_SetStateValue_140C96640 status=cleaned name=sub_140c96640 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Entity_SetStateValue_140C96640(u8* self, s32 val)
{
    if (*reinterpret_cast<s32*>(self + 0x64) != -1)
    {
        *reinterpret_cast<u8*>(self + 0x70) = 0;
        *reinterpret_cast<s32*>(self + 0x5c) = 0x2b;
        return 0x2b;
    }
    *reinterpret_cast<s32*>(self + 0x60) = -1;
    if (*reinterpret_cast<s32*>(self + 0x5c) != val)
    {
        AgS2DBatch3::EntityFlagChanged_140C967F0(self);
        *reinterpret_cast<s32*>(self + 0x5c) = val;
    }
    return val;
}

// @decomp va=0x140d27400 symbol=SingletonHolder_Release_140D27400 status=cleaned name=sub_140d27400 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SingletonHolder_Release_140D27400(u8* self)
{
    if (*reinterpret_cast<s32*>(self + 4) > 1)
    {
        void* s = AgS2DBatch3::g_pSingleton_14D40B538;
        if (!s)
        {
            s = AgS2DBatch3::GetSingleton_140462930();
            AgS2DBatch3::g_pSingleton_14D40B538 = s;
        }
        (*reinterpret_cast<void (**)(void*, void*)>(*reinterpret_cast<u8**>(s) + 0x28))(
            s, *reinterpret_cast<void**>(self + 0x10));
    }
    *reinterpret_cast<void**>(self + 0x10) = nullptr;
}

// @decomp va=0x140d78850 symbol=Entity_TogglePhysFlag8000_140D78850 status=cleaned name=sub_140d78850 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_TogglePhysFlag8000_140D78850(u8* self)
{
    if (!self)
        return;
    u8* phys = *reinterpret_cast<u8**>(self + 0x3b8);
    if (!phys)
        return;
    u16 flags = (*reinterpret_cast<u16 (**)(u8*)>(*reinterpret_cast<u8**>(phys) + 0xb0))(phys);
    flags ^= 0x8000u;
    (*reinterpret_cast<void (**)(u8*, u16)>(*reinterpret_cast<u8**>(phys) + 0xa8))(phys, flags);
}

// @decomp va=0x140dc52c0 symbol=AnimViewEntity_SetEntity_140DC52C0 status=cleaned name=sub_140dc52c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void AnimViewEntity_SetEntity_140DC52C0(u8* self, u8* ent)
{
    if (!ent)
    {
        AgS2DBatch3::Warning_1408DDB70("AnimViewEntity_SetEntity(): invalid entity specified\n");
        return;
    }
    u8* anim = (*reinterpret_cast<u8* (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x188))(ent);
    if (!anim)
    {
        AgS2DBatch3::Warning_1408DDB70("AnimViewEntity_SetEntity(): entity must be a CBaseAnimating\n");
        return;
    }
    AgS2DBatch3::AnimViewSetTarget_140DDA3A0(self, anim);
}
} // namespace ag_u10

// --- Merged from sv_world_ops_2.cpp ---
namespace ag_u11 {
// CalcScaledDamage: applies damage-type and custom-flag multipliers via target virtuals or fallback ConVars.

namespace ScaleDamageValue
{
struct ConVar
{
    byte pad00[0x68];
    float m_flValue; // +0x68
};

struct DamageInfo
{
    byte pad00[0x38];
    float m_flDamage;     // +0x38
    byte pad3C[0x10];
    u32 m_iDamageType;    // +0x4c
    byte pad50[0x0c];
    u32 m_iCustomFlags;   // +0x5c
};

struct Target
{
    void** vtbl;
};

extern "C" ConVar* g_pScaleA_1427BC228;
extern "C" ConVar* g_pScaleB_1427BC188;
extern "C" ConVar* g_pScaleC_1427BBFA8;
extern "C" u32 g_iMask_14D4E6F64;

using ScaleFn = float (*)(Target*);
} // namespace ScaleDamageValue

// @decomp va=0x140def930 symbol=CalcScaledDamage_140DEF930 status=cleaned name=sub_140def930 subsys=server_and_world
extern "C" DECOMP_NOINLINE float CalcScaledDamage_140DEF930(const ScaleDamageValue::DamageInfo* info, ScaleDamageValue::Target* target)
{
    using namespace ScaleDamageValue;
    u32 type = info->m_iDamageType;
    float dmg = info->m_flDamage;
    if (type & 2)
    {
        if (target)
            dmg *= reinterpret_cast<ScaleFn>(target->vtbl[0x18 / 8])(target);
        else
            dmg *= g_pScaleA_1427BC228->m_flValue;
    }
    if (info->m_iCustomFlags & g_iMask_14D4E6F64)
    {
        if (target)
            dmg *= reinterpret_cast<ScaleFn>(target->vtbl[0x20 / 8])(target);
        else
            dmg *= g_pScaleB_1427BC188->m_flValue;
    }
    if (type & 0x20)
    {
        if (target)
            dmg *= reinterpret_cast<ScaleFn>(target->vtbl[0x28 / 8])(target);
        else
            dmg *= g_pScaleC_1427BBFA8->m_flValue;
    }
    if ((type & 8) && target)
        dmg *= reinterpret_cast<ScaleFn>(target->vtbl[0x30 / 8])(target);
    return dmg;
}
} // namespace ag_u11

// --- Merged from sv_world_ops_20.cpp ---
namespace ag_u12 {
// Server entity filters, trace helpers, damage definitions, and handle utilities.

namespace AgS2DBatch1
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
    float m_flCurTime;  // +0x10
    u8 pad14[0x20];
    s32 m_nMaxClients;  // +0x34
    u8 pad38[0x40];
    u8* m_pEdicts;      // +0x78
};

struct Vec3
{
    float x, y, z;
};

struct CHandle
{
    u32 m_Index;
};

struct DamageDefTable
{
    u8* m_pData;        // +0x00
    u8 pad08[0x10];
    s32 m_nCount;       // +0x18
};

struct DamageDefEntry
{
    u8 data[0x120];
};
static_assert(sizeof(DamageDefEntry) == 0x120, "DamageDefEntry stride");

struct IntrusiveNode
{
    u8 pad00[0x1f0];
    IntrusiveNode* next; // +0x1f0
    IntrusiveNode* prev; // +0x1f8
};

struct DLinkNode
{
    u8 pad00[0x28];
    DLinkNode* next;     // +0x28
    DLinkNode* prev;     // +0x30
};

struct ThinkEntry
{
    u8 pad00[0x28];
    ThinkEntry* parent;  // +0x28
};

struct SlotItem
{
    u8 pad00[0x30];
    s32 handle;          // +0x30
    u8 active;           // +0x34
    u8 pad35[3];
};
static_assert(sizeof(SlotItem) == 0x38, "SlotItem stride");

extern "C" CEntInfo g_EntInfoList_14241F1A8[];
extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" u8* g_pEngineServer_14D4EC388;
extern "C" u8* g_pWeaponNameRegistry_14D4EC3A0;
extern "C" u8* g_pSaveRestoreBlockMgr_14D4EC360;
extern "C" u8* g_pActiveMessage_14D4ECAF0;
extern "C" u8* g_pServerFlags_14D4ECEF8;
extern "C" u8* g_pPrecacheSystem_14D40B2F8;
extern "C" u8 g_PrecacheTarget_142388608[];
extern "C" u8 g_ServerGameDLLState_1427BCB20[];
extern "C" u32 g_ServerGameDLLRingIdx_1427BCC68;
extern "C" bool g_bSkipRingRecord_14D4EBF1A;
extern "C" bool g_bForceAllow_14D4EBF4D;
extern "C" DamageDefTable g_DamageDefs_165C4D0E0;
extern "C" u8* g_pDefaultSlot_1427C0300;
extern "C" u8** g_ppClientSlots_165C56460;
extern "C" s32 g_nClientSlots_165C56478;
extern "C" SlotItem g_SlotItems_165C4EC30[];
extern "C" char g_IndentBuf_16A315C50[];
extern "C" s32 g_nMaxCmdArg_1417255D8;
extern "C" const char g_EmptyStr_141324120[];
extern "C" u8 g_ColorCorrectionType_142898A58[];
extern "C" u8 g_PostProcessType_14289C098[];
extern "C" u8 g_BaseEntityType_142895798[];

extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" void Error_140464C60(const char* fmt, ...);
extern "C" u8* FindEntityByClassname_140D37170(u8* self, u8* start, const char* cls);
extern "C" u8* DynamicCast_14119FA5C(u8* obj, s32 vfOffset, const void* srcType, const void* dstType, s32 isReference);
extern "C" void ParseVec3_14042C710(void* vm, void* arg, Vec3* out);
extern "C" void ParseVec2_14042C5D0(void* vm, Vec3* out);
extern "C" void SetAbsOrigin_140D018F0(u8* self, const Vec3* origin);
extern "C" void SetAbsAngles_140D02300(u8* self, const Vec3* angles);
extern "C" void SetLocalOrigin_140D01340(u8* self, const Vec3* origin);
extern "C" bool GetEntityFromVM_1410586E0(u8* vm, u8** outEnt);
extern "C" s32 AddEntLinkA_140C60B70(u8* self, u8* a2, u8* a3, s32 entIdx);
extern "C" s32 AddEntLinkB_140C60E80(u8* self, u8* a2, u8* a3, s32 entIdx);
extern "C" s32 PushVMInt_141055B50(u8* vm, u8* val);
extern "C" float ComputeScore_140CB1730(u8* self, u8* a, u8* b, bool flag);
extern "C" s32 RestoreBase_140CF99B0(u8* self);
extern "C" void OnRestoreCallback_140B4F170(u8* self);
extern "C" void UTIL_Remove_140E37010(u8* networkable);
extern "C" void SetEFlags_140B59DB0(u8* self, u32 bits);
extern "C" void SetNextThink_140B5CEC0(u8* self, float time, const char* ctx);
extern "C" void ThinkFallback_140C32590(u8* self);
extern "C" void WriteUBitLong_1401F9620(u8* buf, u32 val, s32 numBits);
extern "C" void PhysSetFlags_140B72A90(u8* phys, u32 flags);
extern "C" void PhysFlagsChanged_140B5E900(u8* self, s32 a2);
extern "C" s32 PusherCheck_140DD8960(u8* owner, u8* ent);
extern "C" void SetMoveType_140CFA4A0(u8* self, s32 moveType, s32 moveCollide);
extern "C" void SetSolidType_140B72690(u8* phys, s32 solid);
extern "C" bool TraceFilterHelper_140C412D0(u8* target, u8* p1, u8* p2, s32 contentsMask, s32 p5);
extern "C" void ClearThink_140CC8F20(u8* self);
extern "C" void PostThinkCancel_140CC8FC0(u8* self);
extern "C" s32 VMDispatch_140E45D90(u8* vm, s32 a2, s32 a3);
extern "C" bool IsExcludedEntity_140EFD860(u8* ent);
extern "C" void DroneStop_140D2A440(u8* comp);
extern "C" void DroneCleanup_140E868F0(u8* self);
extern "C" void CRC32_ProcessBuffer_14046DEE0(u32* crc, const void* buf, s32 len);
extern "C" void ScriptMoverCheckA_140C22B90(u8* self);
extern "C" void ScriptMoverCheckB_140C22C50(u8* self);
extern "C" s32 Atoi_1411ADD80(const char* str);
extern "C" float GetNextThinkDelay_140B875C0(u8* comp, float curTime);
extern "C" s32 InitRangeState_140CA1A40(u8* self, s32* outState);
extern "C" s32 GetTargetIndex_140CCEBD0(u8* self);
extern "C" void TriggerAtTarget_140CCED40(u8* self, s32 idx, float delay, float extra);
extern "C" bool ShouldSkipNPC_140D71BA0(u8* self);
extern "C" void OnHelicopterEvent_140B5CEC0(u8* self, float time, const char* ctx);
extern "C" void PlayerVehicleBase_140CC5200(u8* self);
extern "C" void RegisterVehiclePtr_140E5BD80(u8* self, u8** pSelf);
extern "C" const char* GetEntityClassname_140B61E30(u8* self);
extern "C" void PlayerAction_140DDCF50(u8* self);
extern "C" void UpdateBitField_1401F9C10(u8* field, u32 val, u32 mask);
extern "C" void SinCos_1403184D0(float rad, float* outSin, float* outCos);
extern "C" void DropshipCheck_140D2E0F0(u8* self);
extern "C" void Helper_140E389F0(u8* self, u8* ent);
extern "C" void Helper_140E04DC0(u8* a1, u8* a2, u8* a3, u8* self);

FORCEINLINE u8* GetHandleEntity(u32 idx)
{
    if (idx != 0xffffffffu)
    {
        CEntInfo* info = &g_EntInfoList_14241F1A8[static_cast<u16>(idx)];
        if (info->m_SerialNumber == (idx >> 16) && info->m_pEntity != nullptr)
            return info->m_pEntity;
    }
    return nullptr;
}

FORCEINLINE void EdictOrFlag0200(u8* ent)
{
    s16 edict = *reinterpret_cast<s16*>(ent + 0x58);
    if (edict != -1)
    {
        u8* edicts = gpGlobals_14D4EC368->m_pEdicts;
        _InterlockedOr16(reinterpret_cast<volatile short*>(edicts + 0x40 + edict * 2), 0x200);
    }
}

} // namespace AgS2DBatch1

// --- Clone clusters ---

// @decomp va=0x140c0fc20 symbol=SurvivalProp_GetWeaponName_140C0FC20 status=cleaned name=sub_140c0fc20 subsys=server_and_world
extern "C" DECOMP_NOINLINE const char* SurvivalProp_GetWeaponName_140C0FC20(u8* self)
{
    s32 idx = *reinterpret_cast<s32*>(self + 0x11fc);
    if (idx == 0xff)
    {
        AgS2DBatch1::Warning_1408DDB70(
            "Tried to get weapon name for survival prop with invalid weapon name index %d. "
            "Did you try and get a weapon name for a non-weapon survival prop?",
            idx);
        return AgS2DBatch1::g_EmptyStr_141324120;
    }
    if (idx == 0xffff)
        return AgS2DBatch1::g_EmptyStr_141324120;
    u8* reg = AgS2DBatch1::g_pWeaponNameRegistry_14D4EC3A0;
    return (*reinterpret_cast<const char* (**)(u8*, s32)>(*reinterpret_cast<u8**>(reg) + 0x50))(reg, idx);
}

// @decomp va=0x140ce0620 symbol=Filter_ActivePlayer_140CE0620 status=cleaned name=sub_140ce0620 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* Filter_ActivePlayer_140CE0620(u8* self, u8* obj, u8* result)
{
    u8* ent = (*reinterpret_cast<u8* (**)(u8*)>(*reinterpret_cast<u8**>(obj) + 0x188))(obj);
    if (ent && (*reinterpret_cast<u8*>(ent + 0xda0) == 0 ||
                (*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x2e8))(ent)))
        return result;
    return nullptr;
}

// @decomp va=0x140ddd0a0 symbol=AssertIsPlayerAndAct_140DDD0A0 status=cleaned name=sub_140ddd0a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void AssertIsPlayerAndAct_140DDD0A0(u8* ent)
{
    if (ent && (*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x2e8))(ent))
    {
        AgS2DBatch1::PlayerAction_140DDCF50(ent);
        return;
    }
    const char* name = AgS2DBatch1::GetEntityClassname_140B61E30(ent);
    AgS2DBatch1::Warning_1408DDB70("Given entity %s is not a player", name);
}

// @decomp va=0x140cc51b0 symbol=Entity_RestoreAndNotify_140CC51B0 status=cleaned name=shared_vfunc_cc51b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Entity_RestoreAndNotify_140CC51B0(u8* self)
{
    s32 res = AgS2DBatch1::RestoreBase_140CF99B0(self);
    u8* mgr = AgS2DBatch1::g_pSaveRestoreBlockMgr_14D4EC360;
    s32 idx = *reinterpret_cast<s16*>(self + 0xde);
    if ((*reinterpret_cast<void* (**)(u8*, s32)>(*reinterpret_cast<u8**>(mgr) + 8))(mgr, idx))
        AgS2DBatch1::OnRestoreCallback_140B4F170(self);
    return res;
}

// @decomp va=0x140c37a90 symbol=Projectile_SetOwner_140C37A90 status=cleaned name=sub_140c37a90 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Projectile_SetOwner_140C37A90(u8* self, u8* owner)
{
    *reinterpret_cast<u32*>(self + 0x30) = owner ? *reinterpret_cast<u32*>(owner + 8) : 0xffffffffu;
    if (owner)
    {
        u8* sub = (*reinterpret_cast<u8* (**)(u8*)>(*reinterpret_cast<u8**>(owner) + 0x250))(owner);
        if (sub)
            *reinterpret_cast<u16*>(self + 0x34) = *reinterpret_cast<u16*>(sub + 0x2948);
    }
}

// @decomp va=0x140c38c30 symbol=GetDamageDef_140C38C30 status=cleaned name=sub_140c38c30 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* GetDamageDef_140C38C30(s32 id)
{
    if (id >= 1 && id < AgS2DBatch1::g_DamageDefs_165C4D0E0.m_nCount)
        return AgS2DBatch1::g_DamageDefs_165C4D0E0.m_pData + static_cast<s64>(id) * sizeof(AgS2DBatch1::DamageDefEntry);
    AgS2DBatch1::Warning_1408DDB70("Invalid damage def id %d", id);
    return AgS2DBatch1::g_DamageDefs_165C4D0E0.m_pData;
}

// @decomp va=0x140cc4980 symbol=GetTargetFloat_140CC4980 status=cleaned name=sub_140cc4980 subsys=server_and_world
extern "C" DECOMP_NOINLINE void GetTargetFloat_140CC4980(u8* self, u8* obj, void* unused, float* outVal)
{
    u8* ent = (*reinterpret_cast<u8* (**)(u8*)>(*reinterpret_cast<u8**>(obj) + 0x188))(obj);
    if (*reinterpret_cast<u8*>(ent + 0xda1) != 0)
        *outVal = 1.0f;
    else
        *outVal = *reinterpret_cast<float*>(ent + 0xff4);
}

// @decomp va=0x140d7bcd0 symbol=CBoneFollower_SyncTransform_140D7BCD0 status=cleaned name=CBoneFollower::vfunc_176 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CBoneFollower_SyncTransform_140D7BCD0(u8* self, u8* src)
{
    AgS2DBatch1::Vec3 origin;
    AgS2DBatch1::Vec3 angles;
    (*reinterpret_cast<void (**)(u8*, AgS2DBatch1::Vec3*, AgS2DBatch1::Vec3*)>(*reinterpret_cast<u8**>(src) + 0x130))(
        src, &origin, &angles);
    AgS2DBatch1::SetLocalOrigin_140D01340(self, &origin);
    AgS2DBatch1::SetAbsOrigin_140D018F0(self, &angles);
}

// @decomp va=0x140cfc7d0 symbol=Entity_SetVariantIfNonPlayer_140CFC7D0 status=cleaned name=sub_140cfc7d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_SetVariantIfNonPlayer_140CFC7D0(u8* self, u8* variant)
{
    if (!(*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(self) + 0x2e8))(self))
    {
        s32 val = (*reinterpret_cast<s32*>(variant + 0x24) == 5) ? *reinterpret_cast<s32*>(variant + 0x10) : 0;
        (*reinterpret_cast<void (**)(u8*, s32)>(*reinterpret_cast<u8**>(self) + 0x3d8))(self, val);
    }
}

// @decomp va=0x140d8bb70 symbol=Entity_ClearPhysFlag1000_140D8BB70 status=cleaned name=sub_140d8bb70 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_ClearPhysFlag1000_140D8BB70(u8* self)
{
    u8* phys = *reinterpret_cast<u8**>(self + 0x3b8);
    if (!phys)
        return;
    u16 flags = (*reinterpret_cast<u16 (**)(u8*)>(*reinterpret_cast<u8**>(phys) + 0xb0))(phys);
    flags &= 0xefffu;
    (*reinterpret_cast<void (**)(u8*, u16)>(*reinterpret_cast<u8**>(phys) + 0xa8))(phys, flags);
}

// @decomp va=0x140cc90d0 symbol=Entity_CancelThinkAndCleanup_140CC90D0 status=cleaned name=shared_vfunc_cc90d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_CancelThinkAndCleanup_140CC90D0(u8* self)
{
    if (*reinterpret_cast<void**>(self + 0x38) == reinterpret_cast<void*>(&AgS2DBatch1::ClearThink_140CC8F20))
    {
        *reinterpret_cast<void**>(self + 0x38) = nullptr;
        AgS2DBatch1::SetNextThink_140B5CEC0(self, -1.0f, nullptr);
    }
    AgS2DBatch1::PostThinkCancel_140CC8FC0(self);
}

// @decomp va=0x140d104e0 symbol=IntrusiveList_PushFront_140D104E0 status=cleaned name=sub_140d104e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool IntrusiveList_PushFront_140D104E0(AgS2DBatch1::IntrusiveNode** head, AgS2DBatch1::IntrusiveNode* node)
{
    if (node->next || node->prev || *head == node)
        return false;
    if (*head)
        (*head)->prev = node;
    node->next = *head;
    *head = node;
    return true;
}

// @decomp va=0x140e5e140 symbol=Script_VMCall2_140E5E140 status=cleaned name=sub_140e5e140 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Script_VMCall2_140E5E140(u8* vm)
{
    s32 res = AgS2DBatch1::VMDispatch_140E45D90(vm, 0, 2);
    u8* state = *reinterpret_cast<u8**>(vm + 0x60);
    if (*reinterpret_cast<s32*>(state + 0x4438) != 0)
    {
        AgS2DBatch1::PushVMInt_141055B50(*reinterpret_cast<u8**>(state + 0x4428), vm);
        return -1;
    }
    return res;
}

// @decomp va=0x140d2aae0 symbol=Entity_CheckFilterOrExcluded_140D2AAE0 status=cleaned name=shared_vfunc_d2aae0 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool Entity_CheckFilterOrExcluded_140D2AAE0(u8* self, u8* a2, u8* ent)
{
    u8* filter = *reinterpret_cast<u8**>(self + 0x5a08);
    if (filter)
        return (*reinterpret_cast<bool (**)(u8*, u8*, u8*)>(*reinterpret_cast<u8**>(filter) + 0x18))(filter, a2, ent);
    if (ent && AgS2DBatch1::IsExcludedEntity_140EFD860(ent))
        return false;
    return true;
}

// @decomp va=0x140d6f5a0 symbol=CNPC_Drone_UpdateOnRemove_140D6F5A0 status=cleaned name=CNPC_Drone::vfunc_66 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CNPC_Drone_UpdateOnRemove_140D6F5A0(u8* self)
{
    AgS2DBatch1::DroneStop_140D2A440(self + 0x66a4);
    AgS2DBatch1::DroneCleanup_140E868F0(self);
    if ((*reinterpret_cast<u8*>(self + 0x230) & 1) == 0)
        AgS2DBatch1::UTIL_Remove_140E37010(self + 0x40);
}

// @decomp va=0x140e492c0 symbol=ExecServerCommand_140E492C0 status=cleaned name=sub_140e492c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ExecServerCommand_140E492C0(const char* cmd)
{
    u8* engine = AgS2DBatch1::g_pEngineServer_14D4EC388;
    if (!(*reinterpret_cast<bool (**)(u8*, const char*)>(*reinterpret_cast<u8**>(engine) + 0xc0))(engine, cmd))
        AgS2DBatch1::Warning_1408DDB70("Unable to execute server command '%s'. See console for more info.", cmd);
}

// @decomp va=0x140d666f0 symbol=Entity_DeactivatePhys_140D666F0 status=cleaned name=sub_140d666f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_DeactivatePhys_140D666F0(u8* self)
{
    if (*reinterpret_cast<u8*>(self + 0x11f0) != 0)
    {
        *reinterpret_cast<u8*>(self + 0x11f0) = 0;
        u8* phys = self + 0x328;
        AgS2DBatch1::PhysSetFlags_140B72A90(phys, *reinterpret_cast<u32*>(phys + 0x28) | 8u);
        *reinterpret_cast<u64*>(self + 0x38) = 0;
    }
}

// @decomp va=0x140cc49d0 symbol=GetTargetInt_140CC49D0 status=cleaned name=sub_140cc49d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void GetTargetInt_140CC49D0(u8* self, u8* obj, void* unused, s32* outVal)
{
    u8* ent = (*reinterpret_cast<u8* (**)(u8*)>(*reinterpret_cast<u8**>(obj) + 0x180))(obj);
    if (*reinterpret_cast<u8*>(ent + 0xda1) != 0)
        *outVal = 0;
    else
        *outVal = *reinterpret_cast<s32*>(ent + 0xda4);
}

// @decomp va=0x140ca1250 symbol=Entity_PushCooldown_140CA1250 status=cleaned name=sub_140ca1250 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_PushCooldown_140CA1250(u8* self, float delay)
{
    if (*reinterpret_cast<s32*>(self + 0x444) != 0)
    {
        float curTime = AgS2DBatch1::gpGlobals_14D4EC368->m_flCurTime;
        if (*reinterpret_cast<float*>(self + 0x43c) + 5.0f > curTime)
            *reinterpret_cast<float*>(self + 0x43c) = curTime + delay;
    }
}
} // namespace ag_u12

// --- Merged from sv_world_ops_21.cpp ---
namespace ag_u13 {
// Server game DLL/ents queries, save/restore ops, think/link list, and console helpers.

namespace AgS2DBatch2
{
struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;  // +0x10
    u8 pad14[0x64];
    u8* m_pEdicts;      // +0x78
};

struct DLinkNode
{
    u8 pad00[0x28];
    DLinkNode* next;    // +0x28
    DLinkNode* prev;    // +0x30
};

struct ThinkEntry
{
    u8 pad00[0x28];
    ThinkEntry* parent; // +0x28
};

struct SlotItem
{
    u8 pad00[0x30];
    s32 handle;         // +0x30
    u8 active;          // +0x34
    u8 pad35[3];
};
static_assert(sizeof(SlotItem) == 0x38, "SlotItem stride");

extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" u8* g_pEngineServer_14D4EC388;
extern "C" u8* g_pServerFlags_14D4ECEF8;
extern "C" u8* g_pPrecacheSystem_14D40B2F8;
extern "C" u8 g_PrecacheTarget_142388608[];
extern "C" bool g_bForceAllow_14D4EBF4D;
extern "C" u8** g_ppClientSlots_165C56460;
extern "C" s32 g_nClientSlots_165C56478;
extern "C" SlotItem g_SlotItems_165C4EC30[];
extern "C" char g_IndentBuf_16A315C50[];
extern "C" s32 g_nMaxCmdArg_1417255D8;
extern "C" const char g_EmptyStr_141324120[];

extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" void CRC32_ProcessBuffer_14046DEE0(u32* crc, const void* buf, s32 len);
extern "C" void ScriptMoverCheckA_140C22B90(u8* self);
extern "C" void ScriptMoverCheckB_140C22C50(u8* self);
extern "C" s32 Atoi_1411ADD80(const char* str);
extern "C" float GetNextThinkDelay_140B875C0(u8* comp, float curTime);
extern "C" void SetNextThink_140B5CEC0(u8* self, float time, const char* ctx);
extern "C" s32 InitRangeState_140CA1A40(u8* self, s32* outState);
extern "C" s32 GetTargetIndex_140CCEBD0(u8* self);
extern "C" void TriggerAtTarget_140CCED40(u8* self, s32 idx, float delay, float extra);
extern "C" bool ShouldSkipNPC_140D71BA0(u8* self);
extern "C" void SinCos_1403184D0(float rad, float* outSin, float* outCos);
extern "C" bool IsExcludedEntity_140EFD860(u8* ent);
extern "C" void PlayerVehicleBase_140CC5200(u8* self);
extern "C" void RegisterVehiclePtr_140E5BD80(u8* self, u8** pSelf);
extern "C" void DropshipCheck_140D2E0F0(u8* self);
extern "C" void Helper_140E389F0(u8* self, u8* ent);
extern "C" void Helper_140E04DC0(u8* a1, u8* a2, u8* a3, u8* self);

} // namespace AgS2DBatch2

// @decomp va=0x140d03d60 symbol=Entity_SetHandleAndSerial_140D03D60 status=cleaned name=shared_vfunc_d03d60 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_SetHandleAndSerial_140D03D60(u8* self, const u32* pHandle)
{
    u32 h = *pHandle;
    *reinterpret_cast<u32*>(self + 8) = h;
    s16 edict = *reinterpret_cast<s16*>(self + 0x58);
    if (edict != -1)
    {
        u8* edicts = AgS2DBatch2::gpGlobals_14D4EC368->m_pEdicts;
        *reinterpret_cast<u16*>(edicts + 0x10040 + static_cast<s64>(edict) * 2) = static_cast<u16>((h >> 16) & 0x3ff);
    }
}

// @decomp va=0x140d31700 symbol=Engine_QuitIfDedicated_140D31700 status=cleaned name=sub_140d31700 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Engine_QuitIfDedicated_140D31700()
{
    u8* engine = AgS2DBatch2::g_pEngineServer_14D4EC388;
    if ((*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(engine) + 0x18))(engine))
    {
        engine = AgS2DBatch2::g_pEngineServer_14D4EC388;
        (*reinterpret_cast<void (**)(u8*, const char*)>(*reinterpret_cast<u8**>(engine) + 0xb8))(engine, "quit\n");
    }
}

// @decomp va=0x140d57290 symbol=CServerGameDLL_GetClientFloat_140D57290 status=cleaned name=CServerGameDLL::vfunc_43 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CServerGameDLL_GetClientFloat_140D57290(u8* self, s32 idx, float* outVal)
{
    if (idx >= 0 && idx < AgS2DBatch2::g_nClientSlots_165C56478)
    {
        u8* client = AgS2DBatch2::g_ppClientSlots_165C56460[idx];
        if (client)
        {
            *outVal = *reinterpret_cast<float*>(client + 0xc88);
            return;
        }
    }
    *outVal = 0.0f;
}

// @decomp va=0x140c22d10 symbol=ScriptMover_ValidateAndRun_140C22D10 status=cleaned name=sub_140c22d10 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptMover_ValidateAndRun_140C22D10(u8* self)
{
    if (*reinterpret_cast<u8*>(self + 0x15cc) != 0)
    {
        AgS2DBatch2::Warning_1408DDB70("This function is not valid with physics-movement scriptmovers.\n");
        return;
    }
    AgS2DBatch2::ScriptMoverCheckA_140C22B90(self);
    AgS2DBatch2::ScriptMoverCheckB_140C22C50(self);
}

// @decomp va=0x140cbf620 symbol=Filter_NonFlagged_140CBF620 status=cleaned name=sub_140cbf620 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* Filter_NonFlagged_140CBF620(u8* self, u8* obj, u8* result)
{
    u8* ent = (*reinterpret_cast<u8* (**)(u8*)>(*reinterpret_cast<u8**>(obj) + 0x188))(obj);
    if (ent && *reinterpret_cast<u8*>(ent + 0xda1) == 0)
        return result;
    return nullptr;
}

// @decomp va=0x140cdb850 symbol=NPC_SetPriorityOverride_140CDB850 status=cleaned name=sub_140cdb850 subsys=server_and_world
extern "C" DECOMP_NOINLINE void NPC_SetPriorityOverride_140CDB850(u8* self, s32 priority)
{
    if (priority <= 0)
    {
        AgS2DBatch2::Warning_1408DDB70(
            "Priority(%d) must be greater than %d. Use ClearNPCPriorityOverride() to stop overriding AI priority",
            priority, 0);
        return;
    }
    if (priority >= 1000)
    {
        AgS2DBatch2::Warning_1408DDB70("Priority(%d) must be less than %d", priority, 1000);
        return;
    }
    *reinterpret_cast<s32*>(self + 0x167c) = priority;
}

// @decomp va=0x140d00430 symbol=ConCommand_SetMinVal_140D00430 status=cleaned name=sub_140d00430 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ConCommand_SetMinVal_140D00430(u8* cmd)
{
    const char* arg = (*reinterpret_cast<s32*>(cmd + 4) <= 1)
        ? AgS2DBatch2::g_EmptyStr_141324120
        : *reinterpret_cast<const char**>(cmd + 0x418);
    s32 val = AgS2DBatch2::Atoi_1411ADD80(arg);
    if (val <= 0)
        val = 1;
    AgS2DBatch2::g_nMaxCmdArg_1417255D8 = val;
}

// @decomp va=0x140d0ace0 symbol=Entity_SetPhysVelocityPair_140D0ACE0 status=cleaned name=sub_140d0ace0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_SetPhysVelocityPair_140D0ACE0(u8* self, float a, float b)
{
    u8* phys = *reinterpret_cast<u8**>(self + 0x3b8);
    if (phys)
        (*reinterpret_cast<void (**)(u8*, float*, float*)>(*reinterpret_cast<u8**>(phys) + 0xe8))(phys, &a, &b);
}

// @decomp va=0x140d35130 symbol=Entity_ScheduleComponentThink_140D35130 status=cleaned name=sub_140d35130 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_ScheduleComponentThink_140D35130(u8* self)
{
    AgS2DBatch2::SetNextThink_140B5CEC0(
        self,
        AgS2DBatch2::GetNextThinkDelay_140B875C0(
            self + 0xb10, AgS2DBatch2::gpGlobals_14D4EC368->m_flCurTime),
        nullptr);
}

// @decomp va=0x140ca7740 symbol=SlotHandle_Release_140CA7740 status=cleaned name=sub_140ca7740 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SlotHandle_Release_140CA7740(u8* self)
{
    s32 idx = *reinterpret_cast<s32*>(self + 0x10);
    if (idx != -1)
    {
        AgS2DBatch2::g_SlotItems_165C4EC30[idx].active = 0;
        AgS2DBatch2::g_SlotItems_165C4EC30[*reinterpret_cast<s32*>(self + 0x10)].handle = -1;
        *reinterpret_cast<s32*>(self + 0x10) = -1;
    }
}

// @decomp va=0x140cced00 symbol=Entity_TriggerIfValidTarget_140CCED00 status=cleaned name=sub_140cced00 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_TriggerIfValidTarget_140CCED00(u8* self)
{
    s32 idx = AgS2DBatch2::GetTargetIndex_140CCEBD0(self);
    if (idx != -1)
        AgS2DBatch2::TriggerAtTarget_140CCED40(self, idx, 0.2f, 0.0f);
}

// @decomp va=0x140d57220 symbol=CServerGameDLL_QueryClient_140D57220 status=cleaned name=CServerGameDLL::vfunc_45 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CServerGameDLL_QueryClient_140D57220(u8* self, s32 idx)
{
    if (idx >= AgS2DBatch2::g_nClientSlots_165C56478)
        return 0;
    u8* client = (idx >= 0) ? AgS2DBatch2::g_ppClientSlots_165C56460[idx] : nullptr;
    return (*reinterpret_cast<s32 (**)(u8*)>(*reinterpret_cast<u8**>(client) + 0x8e8))(client);
}

// @decomp va=0x140c96560 symbol=DLinkNode_SetNext_140C96560 status=cleaned name=sub_140c96560 subsys=server_and_world
extern "C" DECOMP_NOINLINE void DLinkNode_SetNext_140C96560(AgS2DBatch2::DLinkNode* self, AgS2DBatch2::DLinkNode* next)
{
    if (self->next)
        self->next->prev = nullptr;
    self->next = next;
    if (next)
    {
        if (next->prev)
            next->prev->next = nullptr;
        self->next->prev = self;
    }
}

// @decomp va=0x140cbf5c0 symbol=CIKSaveRestoreOps_Restore_140CBF5C0 status=cleaned name=CIKSaveRestoreOps::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CIKSaveRestoreOps_Restore_140CBF5C0(u8* self, u8** pDest, u8* restore)
{
    u8* dest = *pDest;
    u8 dummy;
    (*reinterpret_cast<void (**)(u8*, u8*, s32, s32)>(*reinterpret_cast<u8**>(restore) + 0x80))(restore, &dummy, 1, 0);
    *reinterpret_cast<u64*>(dest) = 0;
}

// @decomp va=0x140d711f0 symbol=NPC_GetSpecialFlag_140D711F0 status=cleaned name=sub_140d711f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 NPC_GetSpecialFlag_140D711F0(u8* self)
{
    bool ok = AgS2DBatch2::ShouldSkipNPC_140D71BA0(self);
    if (*reinterpret_cast<u8*>(self + 0x499) == 0 && ok)
        return 0x72;
    return 0;
}

// @decomp va=0x140d571f0 symbol=CServerGameDLL_GetClientInt_140D571F0 status=cleaned name=CServerGameDLL::vfunc_46 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CServerGameDLL_GetClientInt_140D571F0(u8* self, s32 idx)
{
    if (idx >= AgS2DBatch2::g_nClientSlots_165C56478)
        return 0;
    u8* client = (idx >= 0) ? AgS2DBatch2::g_ppClientSlots_165C56460[idx] : nullptr;
    return *reinterpret_cast<s32*>(client + 0xc64);
}

// @decomp va=0x140dd3e20 symbol=CPhysicsPlayerCallback_ShouldCollide_140DD3E20 status=cleaned name=CPhysicsPlayerCallback::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CPhysicsPlayerCallback_ShouldCollide_140DD3E20(u8* self, u8* obj)
{
    u8* ent = (*reinterpret_cast<u8* (**)(u8*)>(*reinterpret_cast<u8**>(obj) + 0x70))(obj);
    if (ent && *reinterpret_cast<u8*>(ent + 0x62f8) != 0)
        return 0;
    return 1;
}

// @decomp va=0x140cbcb80 symbol=GetRootThinkEntry_140CBCB80 status=cleaned name=sub_140cbcb80 subsys=server_and_world
extern "C" DECOMP_NOINLINE AgS2DBatch2::ThinkEntry* GetRootThinkEntry_140CBCB80(AgS2DBatch2::ThinkEntry** pEntry)
{
    AgS2DBatch2::ThinkEntry* cur = *pEntry;
    if (!cur)
        return nullptr;
    while (cur->parent)
        cur = cur->parent;
    return cur;
}

// @decomp va=0x140d2aa50 symbol=Filter_NotExcluded_140D2AA50 status=cleaned name=shared_vfunc_d2aa50 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool Filter_NotExcluded_140D2AA50(u8* self, u8* a2, u8* ent)
{
    if (ent && AgS2DBatch2::IsExcludedEntity_140EFD860(ent))
        return false;
    return true;
}

// @decomp va=0x140cbf5f0 symbol=Filter_CheckFlagOrGlobal_140CBF5F0 status=cleaned name=sub_140cbf5f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* Filter_CheckFlagOrGlobal_140CBF5F0(u8* self, u8* ent, u8* result)
{
    if ((*reinterpret_cast<u8*>(ent + 0xdc0) != 0 && *reinterpret_cast<u8*>(ent + 0xda1) == 0) ||
        AgS2DBatch2::g_bForceAllow_14D4EBF4D)
        return result;
    return nullptr;
}

// @decomp va=0x140d26730 symbol=CVarBitVecSaveRestoreOps_IsEmpty_140D26730 status=cleaned name=CVarBitVecSaveRestoreOps::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CVarBitVecSaveRestoreOps_IsEmpty_140D26730(u8* self, u32** pBits)
{
    u32* bits = *pBits;
    bits[0] &= 0xffu;
    for (s32 i = 0; i >= 0; --i)
    {
        if (bits[i] != 0)
            return false;
    }
    return true;
}

// @decomp va=0x140c97d60 symbol=CAI_SaveRestoreBlockHandler_ReadByte_140C97D60 status=cleaned name=CAI_SaveRestoreBlockHandler::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CAI_SaveRestoreBlockHandler_ReadByte_140C97D60(u8* self, u8* restore)
{
    u8 dummy;
    (*reinterpret_cast<void (**)(u8*, u8*, s32, s32)>(*reinterpret_cast<u8**>(restore) + 0x60))(restore, &dummy, 1, 0);
}

// @decomp va=0x140c0c390 symbol=CPrecacheRegister_Invoke_140C0C390 status=cleaned name=CPrecacheRegister::vfunc_4 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPrecacheRegister_Invoke_140C0C390(u8* self)
{
    u8* sys = AgS2DBatch2::g_pPrecacheSystem_14D40B2F8;
    (*reinterpret_cast<void (**)(u8*, void*, s32, s32)>(*reinterpret_cast<u8**>(sys) + 0x40))(
        sys, AgS2DBatch2::g_PrecacheTarget_142388608, 1, 0);
}

// @decomp va=0x140cb6950 symbol=PatchMaskBits_140CB6950 status=cleaned name=sub_140cb6950 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool PatchMaskBits_140CB6950(u8* self, u8* dst, u8* unused, const u8* patch)
{
    *reinterpret_cast<u16*>(dst + 0x1c) &= ~*reinterpret_cast<const u16*>(patch + 8);
    *reinterpret_cast<u16*>(dst + 0x1c) |= *reinterpret_cast<const u16*>(patch + 10);
    return true;
}

// @decomp va=0x140d87450 symbol=CFunctor3_Invoke_140D87450 status=cleaned name=CFunctor3::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CFunctor3_Invoke_140D87450(u8* self)
{
    using Fn = void (*)(u8*, void*, void*);
    Fn fn = *reinterpret_cast<Fn*>(self + 0x20);
    fn(*reinterpret_cast<u8**>(self + 0x28), self + 0x30, self + 0x3c);
}
} // namespace ag_u13

// --- Merged from sv_world_ops_22.cpp ---
namespace ag_u14 {
// World entities, triggers, props, lights, path tracks, animation, and spatial helpers.

namespace AgS2EBatch1
{
struct Vector
{
    float x;
    float y;
    float z;
};

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;  // +0x10
    u8 pad14[0x64];
    u8* m_pEdicts;      // +0x78
};

struct CEntInfo
{
    u8* m_pEntity;      // +0x00
    s32 m_SerialNumber; // +0x08
    s32 pad0C;
    u8* pad10;
    u8** m_ppHandleRef; // +0x18
};
static_assert(sizeof(CEntInfo) == 0x20, "CEntInfo stride");

struct CEntInfo48
{
    u8* m_pEntity;      // +0x00
    s32 m_SerialNumber; // +0x08
    u8 pad0C[0x24];
};
static_assert(sizeof(CEntInfo48) == 0x30, "CEntInfo48 stride");

struct TimeRangeSlot
{
    s32 id;             // +0x00
    float expireTime;   // +0x04
};
static_assert(sizeof(TimeRangeSlot) == 0x08, "TimeRangeSlot stride");

struct TetherEntry
{
    u8 pad00[0x14];
    float flExpire;     // +0x14
    u8 pad18[0x08];
    s32 id;             // +0x20
    u8 pad24[0x04];
};
static_assert(sizeof(TetherEntry) == 0x28, "TetherEntry stride");

struct TeamEntry
{
    u8 pad00[0xc88];
    float flValue;      // +0xc88
};

struct BaseHandle
{
    u32 val;
};

struct EntPtrBox
{
    u8* ptr;
};

struct SaveDataHolder
{
    u8 pad00[0x08];
    u8* pTarget;
};

struct ThinkData
{
    u8 pad00[0x0c];
    u32 flags;
};

struct EFlagsBits
{
    u32 b0_6 : 7;
    u32 b7 : 1;
    u32 rest : 24;
};

struct EntFlags230Bits
{
    u32 b0_10 : 11;
    u32 b11 : 1;
    u32 rest : 20;
};

struct NetVarU32_234
{
    u32 val;
    void Set(u32 v)
    {
        if (val != v)
        {
            u8* ent = reinterpret_cast<u8*>(this) - 0x234;
            (*reinterpret_cast<void (**)(u8*, u32*)>(*reinterpret_cast<u8**>(ent) + 0x6f8))(ent, &val);
            val = v;
        }
    }
};

struct NetVarFloat_210
{
    float val;
    void Set(float v)
    {
        if (val != v)
        {
            u8* ent = reinterpret_cast<u8*>(this) - 0x210;
            (*reinterpret_cast<void (**)(u8*, float*)>(*reinterpret_cast<u8**>(ent)))(ent, &val);
            val = v;
        }
    }
};

extern "C" bool g_bCheckCache_168590DFA;
extern "C" u32 g_hLastTarget_1427BCBAC;
extern "C" u8 g_TargetContext_167215060[];
extern "C" u8* g_pColorCorrectionVTable_1414D92F8[];
extern "C" u8* g_pHeliTable_165E4B850;
extern "C" u8* g_pFeatureFlag_1427B9698;
extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" s32 g_nShutdownHandlers_142364E98;
extern "C" u8** g_ppShutdownHandlers_142364E80;
extern "C" CEntInfo48 g_EntList_14241F1A8[];
extern "C" CEntInfo48* g_pWorldEntInfo_14271F1A8;
extern "C" s32 g_nClientSlots_165C56478;
extern "C" u8** g_ppClientSlots_165C56460;
extern "C" u8* g_pFilterTargetClass_14D4ECBB0;
extern "C" u8* g_pEngineServer_14D4EC388;

extern "C" bool InitCheck_140C710A0();
extern "C" void ApplyTarget_140DE4FE0(u8* a1, u8* a2, u8* a3, u8* ctx, u8* ctx2, float fl);
extern "C" bool IsTargetProtected_140CC9EA0(u8* self);
extern "C" void ColorCorrectionDtorBase_140BBF470(u8* self);
extern "C" void MemFree_14117FCF0(void* ptr, size_t sz);
extern "C" void BaseCharacterInit_140CC9790(u8* self);
extern "C" bool EntityExtraCheck_140BF5890(u8* self);
extern "C" void StartThinkState_140C324A0(u8* self, s32 mode);
extern "C" void ThinkTick_140C322E0(u8* self);
extern "C" void SetNextThink_140B5CEC0(u8* self, float time, const char* ctx);
extern "C" void LightEnable_140C94D80(u8* self);
extern "C" void LightDisable_140C94E00(u8* self);
extern "C" void NotifyHandler_140EDB3F0(u8* self, u8* arg, s32 code);
extern "C" void RunShutdownHandler_140BCB8A8(u8* handler);
extern "C" bool CheckSlotActive_140B51F80(u8* slot);
extern "C" void HandleSlotEvent_140DC8600(u8* self, u8* slot, u8* arg);
extern "C" void VehiclePusherVisit_140E3EEB0(u8* owner, u8* ent, u8* state);
extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" u8* BoneFollowerFallback_140CF8940(u8* self);
extern "C" void AttachEntityData_140E389F0(u8* self, u8* data);
extern "C" void UnlinkFromOwner_141055B50(u8* list, u8* self);
extern "C" void UpdateEntBounds_140D00790(u8* ent);
extern "C" void PushableUse_140B5D850(u8* self, s32 type, u8* a3, u8* a4, u8* a5, u8 flag);
extern "C" bool SpectreCanHandle_140ED66E0(u8* self);
extern "C" s32 SpectreHandle_140ED8760(u8* self);
extern "C" void SpectreDefaultHandler_140EF3480(u8* self, u8* data);

static inline u8* LookupEntByHandle(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    CEntInfo48* info = &g_EntList_14241F1A8[h & 0xFFFFu];
    if (static_cast<u32>(info->m_SerialNumber) != (h >> 16))
        return nullptr;
    return info->m_pEntity;
}

static inline void MarkEdictStateChanged(u8* self)
{
    s16 edict = *reinterpret_cast<s16*>(self + 0x58);
    if (edict != -1)
    {
        u8* edicts = gpGlobals_14D4EC368->m_pEdicts;
        _InterlockedOr16(reinterpret_cast<volatile short*>(edicts + 0x40 + static_cast<s64>(edict) * 2), 0x200);
    }
}
} // namespace AgS2EBatch1

// @decomp va=0x140cde380 symbol=CBaseCombatCharacter_PrecacheAttachments_140CDE380 status=cleaned name=CBaseCombatCharacter::vfunc_9 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CBaseCombatCharacter_PrecacheAttachments_140CDE380(u8* self)
{
    AgS2EBatch1::BaseCharacterInit_140CC9790(self);
    *reinterpret_cast<s32*>(self + 0x178c) =
        (*reinterpret_cast<s32 (**)(u8*, const char*)>(*reinterpret_cast<u8**>(self) + 0x1b0))(self, "PROPGUN");
    *reinterpret_cast<s32*>(self + 0x1790) =
        (*reinterpret_cast<s32 (**)(u8*, const char*)>(*reinterpret_cast<u8**>(self) + 0x1b0))(self, "PROPGUN_ALT");
}

// @decomp va=0x140de4b10 symbol=Entity_CanTriggerCheck_140DE4B10 status=cleaned name=sub_140de4b10 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool Entity_CanTriggerCheck_140DE4B10(u8* self)
{
    if (*reinterpret_cast<s32*>(AgS2EBatch1::g_pFeatureFlag_1427B9698 + 0x6c) == 0)
        return false;
    if (u8(*reinterpret_cast<u32*>(self + 0x234) >> 7) & 1)
        return false;
    if (*reinterpret_cast<s32*>(self + 0x6280) != 0)
        return false;
    if (*reinterpret_cast<u8*>(self + 0x5e3c) != 0)
        return false;
    return !AgS2EBatch1::EntityExtraCheck_140BF5890(self);
}

// @decomp va=0x140d4d540 symbol=CPushable_OnUse_140D4D540 status=cleaned name=CPushable::vfunc_173 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CPushable_OnUse_140D4D540(u8* self, u8 flag)
{
    AgS2EBatch1::PushableUse_140B5D850(self, 6, nullptr, nullptr, nullptr, flag);
    u8* phys = *reinterpret_cast<u8**>(self + 0x3b8);
    if (phys)
        (*reinterpret_cast<void (**)(u8*, float)>(*reinterpret_cast<u8**>(phys) + 0xc8))(phys, 30.0f);
    return true;
}

// @decomp va=0x140d720c0 symbol=CNPC_SuperSpectre_HandleEvent_140D720C0 status=cleaned name=CNPC_SuperSpectre::vfunc_402 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CNPC_SuperSpectre_HandleEvent_140D720C0(u8* self, u8* eventData)
{
    switch (*reinterpret_cast<s32*>(eventData))
    {
    case 0x6a:
        if ((*reinterpret_cast<u32*>(self + 0x5bfc) & 0xc00) == 0 &&
            AgS2EBatch1::SpectreCanHandle_140ED66E0(self) &&
            AgS2EBatch1::SpectreHandle_140ED8760(self) != 0)
        {
            return;
        }
        AgS2EBatch1::SpectreDefaultHandler_140EF3480(self, eventData);
        return;
    default:
        AgS2EBatch1::SpectreDefaultHandler_140EF3480(self, eventData);
        return;
    }
}


namespace AgS2EBatch2
{
struct Vector
{
    float x;
    float y;
    float z;
};

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;  // +0x10
    u8 pad14[0x64];
    u8* m_pEdicts;      // +0x78
};

struct CEntInfo48
{
    u8* m_pEntity;      // +0x00
    s32 m_SerialNumber; // +0x08
    u8 pad0C[0x24];
};
static_assert(sizeof(CEntInfo48) == 0x30, "CEntInfo48 stride");

struct SaveOpArg
{
    u8 pad00[0x14];
    s32 type;           // +0x14
};

struct EntityPair
{
    u8* pA;             // +0x00
    u8 pad08[0x18];
    u8 pad20[0x60];
    u8* pB;             // +0x80
};

struct EventVariant
{
    u8 pad00[0x10];
    union
    {
        u8* pPtr;
        u8 bVal;
        u32 uVal;
    };
    u8 pad18[0x0c];
    s32 type;           // +0x24
};

struct NetVarU32_234
{
    u32 val;
    void Set(u32 v)
    {
        if (val != v)
        {
            u8* ent = reinterpret_cast<u8*>(this) - 0x234;
            (*reinterpret_cast<void (**)(u8*, u32*)>(*reinterpret_cast<u8**>(ent) + 0x6f8))(ent, &val);
            val = v;
        }
    }
};

struct NetVarFloat_210
{
    float val;
    void Set(float v)
    {
        if (val != v)
        {
            u8* ent = reinterpret_cast<u8*>(this) - 0x210;
            (*reinterpret_cast<void (**)(u8*, float*)>(*reinterpret_cast<u8**>(ent)))(ent, &val);
            val = v;
        }
    }
};

extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" CEntInfo48 g_EntList_14241F1A8[];
extern "C" u8* g_pTraceEventTarget_1417292E8;
extern "C" u8* g_pEventSystem_14D4EA680;
extern "C" u8* g_pHeliTable_165E4B850;
extern "C" u8* g_pSurfaceCfg_141F25C38;
extern "C" u8* g_pStringTableMgr_141F105C0;
extern "C" u32 g_GlobalFlags_14D4ECF2C;
extern "C" bool g_bGlobalFlagSet_14D4ECF94;
extern "C" s32 g_nPairIndex_1423CAE08;
extern "C" u8* g_pPairArray_1423CADE8;
extern "C" u8 g_NetVarTable_169509820[];
extern "C" u8* g_pShakeMgr_14D4ECBF8;
extern "C" u8 g_DataBlock36_141725BC0[];
extern "C" u8 g_DataBlock52_141729030[];
extern "C" u8* g_pStringVTable_140C95670[];
extern "C" u8* g_pEntBaseVTable_140D03D60[];
extern "C" u8* g_pSoundscapeThink_140E0FF80;
extern "C" const char g_EmptyStr_141324120[];

extern "C" void EntityRemove_140E37010(u8* ent);
extern "C" void ThinkTickAlt_140C321B0(u8* self);
extern "C" void SetNextThink_140B5CEC0(u8* self, float time, const char* ctx);
extern "C" u8* GetSeqOwner_140B38A40(u8* self);
extern "C" s32 LookupSeq_140B41C30(u8* owner, s32 idx, u8 flag);
extern "C" s32 LookupAct_140B41910(u8* owner, s32 a2, s32 a3, s32* pFlag);
extern "C" void TriggerOutput_140D0D140(u8* self, u8* param, u8* activator, u8* caller, float delay);
extern "C" void TriggerOutputZero_140D0D600(u8* self, u8* activator, u8* caller, float delay);
extern "C" u64 GetEntityTag_140B5EB70(u8* self);
extern "C" void PostEvent_141055BF0(u8* sys, u8* target, u8* payload, s32 count, u8* a5, u8* a6);
extern "C" void NotifyMoveType_140D649B0(u8* self);
extern "C" void SetBoolFlagAndNotify_140DD4800(u8* self, bool bVal);
extern "C" void StringAssign_14047FA30(u8* str, const char* src, s64 len);
extern "C" bool BrushCheckUse_140D6B530(u8* self, u8* activator, s32 flags);
extern "C" void RegisterBlockA_140C6FE00(u8* self, u8* data, s32 size);
extern "C" void RegisterBlockB_140C6FC90(u8* self, u8* data, s32 size);
extern "C" s32 Stricmp_140466D30(const char* a, const char* b);
extern "C" u8* GetAwardTarget_140475760(u8* evt);
extern "C" void GrantAward_140E39880(u8* target, s32 idx);
extern "C" void UnlinkFromOwner_141055B50(u8* list, u8* self);
extern "C" void CheckPairCollision_140BCCF40(u8* a, u8* b, u8* state);
extern "C" bool CheckResourceValid_140BCB8C0(u8* self);
extern "C" void HealthKitBaseSpawn_140D664D0(u8* self);
extern "C" void BaseEntCtor_140CE3770(u8* self, bool bFlag);
extern "C" void SetBodyFlag_140B72A90(u8* comp, u32 val);
extern "C" void BodyInitA_140B75090(u8* comp);
extern "C" void BodyInitB_140B74D70(u8* comp);
extern "C" void SetEntEffects_140B59DB0(u8* self, u32 mask);
extern "C" void SetEntState_140CFA4A0(u8* self, s32 a, s32 b);
extern "C" void SetBodyMode_140B72690(u8* comp, s32 mode);
extern "C" void ThinkTick_140C322E0(u8* self);
extern "C" void StartThinkState_140C324A0(u8* self, s32 mode);
extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" void ThinkFunc_140E0FF80(u8* self);

static inline void MarkEdictStateChanged(u8* self)
{
    s16 edict = *reinterpret_cast<s16*>(self + 0x58);
    if (edict != -1)
    {
        u8* edicts = gpGlobals_14D4EC368->m_pEdicts;
        _InterlockedOr16(reinterpret_cast<volatile short*>(edicts + 0x40 + static_cast<s64>(edict) * 2), 0x200);
    }
}
} // namespace AgS2EBatch2

// @decomp va=0x140ccb100 symbol=Entity_LookupSeq_140CCB100 status=cleaned name=sub_140ccb100 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Entity_LookupSeq_140CCB100(u8* self, s32 idx)
{
    if (idx == -1)
        return -1;
    if (!AgS2EBatch2::GetSeqOwner_140B38A40(self))
        return -1;
    return AgS2EBatch2::LookupSeq_140B41C30(AgS2EBatch2::GetSeqOwner_140B38A40(self), idx, 0);
}

// @decomp va=0x140d74520 symbol=Entity_SetFlagAndMoveType4_140D74520 status=cleaned name=sub_140d74520 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_SetFlagAndMoveType4_140D74520(u8* self)
{
    if (*reinterpret_cast<u8*>(self + 0xb21) != 1)
    {
        AgS2EBatch2::MarkEdictStateChanged(self);
        *reinterpret_cast<u8*>(self + 0xb21) = 1;
    }
    if (*reinterpret_cast<s32*>(self + 0xec) != 4)
    {
        *reinterpret_cast<s32*>(self + 0xec) = 4;
        AgS2EBatch2::NotifyMoveType_140D649B0(self);
    }
}

// @decomp va=0x140d6b4e0 symbol=CTriggerBrush_Use_140D6B4E0 status=cleaned name=CTriggerBrush::vfunc_128 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CTriggerBrush_Use_140D6B4E0(u8* self, u8* activator, u8* caller, s32 useType, s32 flags)
{
    (void)caller;
    (void)useType;
    if ((flags & 1) == 0)
        return;
    if (!AgS2EBatch2::BrushCheckUse_140D6B530(self, activator, *reinterpret_cast<s32*>(self + 0xb88)))
        return;
    if ((*reinterpret_cast<u32*>(self + 0xb88) & 0x10) != 0)
        return;
    AgS2EBatch2::TriggerOutputZero_140D0D600(self + 0xb60, activator, self, 0.0f);
}

// @decomp va=0x140d52420 symbol=CBreakableSurface_IsPointInSlice_140D52420 status=cleaned name=CBreakableSurface::vfunc_17 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CBreakableSurface_IsPointInSlice_140D52420(u8* self, const AgS2EBatch2::Vector* v)
{
    float dx = *reinterpret_cast<float*>(self + 0xc20) * v->x;
    float limit = *reinterpret_cast<float*>(AgS2EBatch2::g_pSurfaceCfg_141F25C38 + 0x68);
    float dy = *reinterpret_cast<float*>(self + 0xc24) * v->y;
    float dz = *reinterpret_cast<float*>(self + 0xc28) * v->z;
    float dot = (dy + dx) + dz;
    return dot > -limit && limit > dot;
}

// @decomp va=0x140d03e70 symbol=Entity_StartSoundscapeThink_140D03E70 status=cleaned name=sub_140d03e70 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_StartSoundscapeThink_140D03E70(u8* self)
{
    *reinterpret_cast<void (**)(u8*)>(self + 0x38) = AgS2EBatch2::ThinkFunc_140E0FF80;
    AgS2EBatch2::SetNextThink_140B5CEC0(self, AgS2EBatch2::gpGlobals_14D4EC368->m_flCurTime + 0.1f, nullptr);
    AgS2EBatch2::SetEntEffects_140B59DB0(self, 0x20);
    u8* comp = self + 0x328;
    AgS2EBatch2::SetBodyFlag_140B72A90(comp, *reinterpret_cast<u32*>(comp + 0x28) | 4);
    AgS2EBatch2::SetEntState_140CFA4A0(self, 0, 0);
}

// @decomp va=0x140d44b10 symbol=CEnvShake_Spawn_140D44B10 status=cleaned name=CEnvShake::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CEnvShake_Spawn_140D44B10(u8* self)
{
    u8* mgr = AgS2EBatch2::g_pShakeMgr_14D4ECBF8;
    (*reinterpret_cast<void (**)(u8*, bool, const char*, s32, u64)>(*reinterpret_cast<u8**>(mgr) + 0x40))(
        mgr, true, "ShakeRopes", -1, 0);
    AgS2EBatch2::SetBodyMode_140B72690(self + 0x328, 0);
    AgS2EBatch2::SetEntState_140CFA4A0(self, 0, 0);
    if (*reinterpret_cast<u32*>(self + 0x5b4) & 1)
        *reinterpret_cast<s32*>(self + 0xb1c) = 0;
}


namespace AgS2EBatch3
{
struct Vector
{
    float x;
    float y;
    float z;
};

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;  // +0x10
    u8 pad14[0x30];
    float m_flIntervalPerTick; // +0x44
    u8 pad48[0x30];
    u8* m_pEdicts;      // +0x78
};

struct CEntInfo48
{
    u8* m_pEntity;      // +0x00
    s32 m_SerialNumber; // +0x08
    u8 pad0C[0x0c];
    u8** m_ppHandleRef; // +0x18
    u8 pad20[0x10];
};
static_assert(sizeof(CEntInfo48) == 0x30, "CEntInfo48 stride");

struct HeapNode
{
    u8* pItem;          // +0x00
    float flKey;        // +0x08
    u32 pad0C;
};
static_assert(sizeof(HeapNode) == 0x10, "HeapNode stride");

struct ListKey
{
    u16 bucket;         // +0x00
    u16 sortKey;        // +0x02
};

struct ListNode
{
    ListKey* pKey;      // +0x00
    ListNode* pNext;    // +0x08
};

struct BucketHead
{
    u64 pad00;
    ListNode* pFirst;   // +0x08
    BucketHead* pPrev;  // +0x10
    u64 pad18;
};
static_assert(sizeof(BucketHead) == 0x20, "BucketHead stride");

struct NamedNode
{
    NamedNode* pNext;   // +0x00
    const char* pszName; // +0x08
};

struct NotifyEntry
{
    u8* pA;             // +0x00
    u8* pB;             // +0x08
};
static_assert(sizeof(NotifyEntry) == 0x10, "NotifyEntry stride");

struct InitStruct
{
    u32 f00;
    float f04;
    float f08;
    float f0C;
    u64 q10;
    u32 d18;
    u8 pad1C[0x10];
    u64 q2C;
    u64 q34;
    u64 q3C;
    u64 q44;
    u64 q4C;
    u16 w54;
    u16 pad56;
    float f58;
    u32 pad5C;
};

struct RingBuf
{
    u8 pad00[0xc8];
    s32 ticks[32];      // +0xc8
};

struct IterState
{
    s32 step;           // +0x00
    u32 pad04;
    s32 index;          // +0x08
};

extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" CEntInfo48 g_EntList_14241F1A8[];
extern "C" CEntInfo48* g_pWorldEntInfo_14271F1A8;
extern "C" u8* g_pModelInfo_14D4EC360;
extern "C" u8* g_pEngineServer_14D4EC388;
extern "C" u8* g_pWorldEnt_14D4ECEF8;
extern "C" u8* g_pConVarA_1427BC048;
extern "C" u8* g_pConVarB_1427BBE68;
extern "C" volatile long g_RingHead_1423844A8;
extern "C" volatile long g_RingTail_1423844A4;
extern "C" u32 g_RingItems_1423744A0[];
extern "C" HeapNode g_HeapNodes_16953AED0[];
extern "C" u32 g_nStringTableCount_165C4D1C4;
extern "C" const char** g_ppStringTable_165C4D1B8;
extern "C" u16 g_WaypointId_141725748;
extern "C" u8 g_WaypointArgA_142895798[];
extern "C" u8 g_WaypointArgB_1428970D8[];
extern "C" u64 g_LastTickCount_1427BCC68;
extern "C" RingBuf g_TickRing_1427BCB20;
extern "C" BucketHead g_Buckets_16950D030[];
extern "C" BucketHead* g_pLastBucket_1695075D0;
extern "C" NamedNode* g_pNamedListHead_165C4EEF8;
extern "C" const char g_EmptyStr_141324120[];

extern "C" u8* GetWaypointMgr_140E36520();
extern "C" void RegisterWaypoint_140D37B30(u8* mgr, u8* ent);
extern "C" void PostWaypoint_14119FA5C(u8* ent, s32 a2, u8* a3, u8* a4, s32 a5);
extern "C" bool PlayerCanUpdate_140DBDF60(u8* self);
extern "C" void PlayerClearSlot_140DBE050(u8* self, s32 idx, bool bFlag);
extern "C" void PlayerFinalizeClear_140DBE610(u8* self);
extern "C" void EntUnlinkA_140BCC620(u8* ent);
extern "C" void EntUnlinkB_140BCCB00(u8* ent);
extern "C" void EntFree_140E37170(u8* ent);
extern "C" void EntityRemove_140E37010(u8* ent);
extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" void UpdateEntBounds_140D00790(u8* ent);
extern "C" void CalcLocalBounds_14042F4C0(u8* a1, u8* a2, u8* a3, u8* a4, u8* a5);
extern "C" void Mat3x4ToPos_14042AAA0(const u8* mat, Vector* out);
extern "C" void SlotEntAction_140FFCD40(u8* ent, s32 a2, float a3);
extern "C" s32 Stricmp_140466D30(const char* a, const char* b);
extern "C" void Strncpy_1411BD6D0(char* dst, const char* src, size_t n);
extern "C" bool TriggerKeyValueBase_140E27040(u8* self, const char* key, const char* val);
extern "C" u8* IterNext_140CA1A40(u8* self, IterState* state);
extern "C" bool TraceFilterCheck_140C412D0(u8* ent, u8* a2, u8* a3, s32 a4, s32 a5);
extern "C" void SetEntEffects_140B59DB0(u8* self, u32 mask);
extern "C" void SetNextThink_140B5CEC0(u8* self, float time, const char* ctx);
extern "C" void DrawBoxOverlay_140B77BC0(u8* mins, u8* maxs, float duration, bool bDepth, float alpha);
extern "C" void SaveCtxEnter_140BCF270(u8* buf, u8* self);
extern "C" void SaveCtxLeave_140BCF3D0(u8* buf);
extern "C" void EntThinkHelper_140B44880(u8* self, float val, bool bFlag);
extern "C" void SubStructInit_140D8EAF0(u8* p);
extern "C" void TriggerLookBaseA_140CFA810(u8* self);
extern "C" void TriggerLookBaseB_140E271F0(u8* self);
extern "C" void TriggerLookThink_140E298C0(u8* self);
extern "C" void SpriteOrientedDisable_140C32590(u8* self);
extern "C" bool LookupTargetEnt_1410586E0(u8* self, u8** outEnt);
extern "C" void SetBodyMode_140B72690(u8* comp, s32 mode);
extern "C" void UnlinkFromOwner_141055B50(u8* list, u8* self);
extern "C" void EntListStepA_140D64860(u8* ent);
extern "C" void EntListStepB_140D649B0(u8* ent);
extern "C" void NotifyVecChanged_140B5DFD0(u8* self, s32 mode);
extern "C" void ApplyVec_140D02180(u8* self, const Vector* v);
extern "C" u8* FindPlayerClass_140FB3590(const char* name);
extern "C" void Msg_140464C60(const char* fmt, ...);

static inline void MarkEdictStateChanged(u8* self)
{
    s16 edict = *reinterpret_cast<s16*>(self + 0x58);
    if (edict != -1)
    {
        u8* edicts = gpGlobals_14D4EC368->m_pEdicts;
        _InterlockedOr16(reinterpret_cast<volatile short*>(edicts + 0x40 + static_cast<s64>(edict) * 2), 0x200);
    }
}
} // namespace AgS2EBatch3

// @decomp va=0x140dfeb70 symbol=CPhysicsProp_CalcWorldSpaceBounds_140DFEB70 status=cleaned name=CPhysicsProp::vfunc_15 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPhysicsProp_CalcWorldSpaceBounds_140DFEB70(u8* self, u8* a2, u8* a3)
{
    if (!a2 || !a3)
        return;
    if (u8(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
        AgS2EBatch3::UpdateEntBounds_140D00790(self);
    AgS2EBatch3::CalcLocalBounds_14042F4C0(self + 0x400, self + 0x1434, self + 0x1440, a2, a3);
}

// @decomp va=0x140c619a0 symbol=Entity_GetModelFlagByte_140C619A0 status=cleaned name=sub_140c619a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Entity_GetModelFlagByte_140C619A0(u8* self)
{
    if (self == AgS2EBatch3::g_pWorldEnt_14D4ECEF8)
    {
        AgS2EBatch3::Warning_1408DDB70("Not valid with world ent.");
        return -1;
    }
    s32 modelIdx = *reinterpret_cast<s16*>(self + 0xde);
    u8* mgr = AgS2EBatch3::g_pModelInfo_14D4EC360;
    u8* pModel = (*reinterpret_cast<u8* (**)(u8*, s32)>(*reinterpret_cast<u8**>(mgr) + 8))(mgr, modelIdx);
    if (!pModel)
        return 0;
    u8* mgr2 = AgS2EBatch3::g_pModelInfo_14D4EC360;
    u8* pExtra = (*reinterpret_cast<u8* (**)(u8*, u8*)>(*reinterpret_cast<u8**>(mgr2) + 0xf8))(mgr2, pModel);
    if (!pExtra)
        return 0;
    return *reinterpret_cast<u8*>(pExtra + 0x180);
}

// @decomp va=0x140cc7ed0 symbol=Entity_GetTransformedVec_140CC7ED0 status=cleaned name=sub_140cc7ed0 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool Entity_GetTransformedVec_140CC7ED0(u8* self, s32 idx, AgS2EBatch3::Vector* outVec, AgS2EBatch3::Vector* inVec)
{
    u8 mat[0x30];
    if (!(*reinterpret_cast<bool (**)(u8*, s32, u8*)>(*reinterpret_cast<u8**>(self) + 0x920))(self, idx, mat))
        return false;
    AgS2EBatch3::Mat3x4ToPos_14042AAA0(mat, inVec);
    outVec->x = *reinterpret_cast<float*>(mat + 0x0c);
    outVec->y = *reinterpret_cast<float*>(mat + 0x1c);
    outVec->z = *reinterpret_cast<float*>(mat + 0x2c);
    return true;
}

// @decomp va=0x140cd5c00 symbol=Entity_InvokeSlotEntAction_140CD5C00 status=cleaned name=sub_140cd5c00 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_InvokeSlotEntAction_140CD5C00(u8* self, s32 slotIdx, s32 param, float fl)
{
    u8* pArr = (*reinterpret_cast<u8* (**)(u8*)>(*reinterpret_cast<u8**>(self) + 0xa58))(self);
    u32 h = *reinterpret_cast<u32*>(pArr + 0x44 + static_cast<s64>(slotIdx) * 4);
    if (h != 0xFFFFFFFFu)
    {
        auto* info = &AgS2EBatch3::g_EntList_14241F1A8[static_cast<u16>(h)];
        if (static_cast<u32>(info->m_SerialNumber) == (h >> 16) && info->m_pEntity)
            AgS2EBatch3::SlotEntAction_140FFCD40(info->m_pEntity, param, fl);
    }
}

// @decomp va=0x140ca1930 symbol=Entity_ContainsInList_140CA1930 status=cleaned name=sub_140ca1930 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool Entity_ContainsInList_140CA1930(u8* self, u8* target)
{
    AgS2EBatch3::IterState st;
    st.step = 0;
    st.pad04 = 0;
    st.index = -1;
    for (u8* cur = AgS2EBatch3::IterNext_140CA1A40(self, &st); cur != nullptr; cur = AgS2EBatch3::IterNext_140CA1A40(self, &st))
    {
        if (target == cur)
            return true;
        if (st.step == 4)
            break;
    }
    return false;
}

// @decomp va=0x140ce5370 symbol=Entity_DrawBoundsOverlay_140CE5370 status=cleaned name=sub_140ce5370 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_DrawBoundsOverlay_140CE5370(u8* self)
{
    if (*reinterpret_cast<s16*>(self + 0x58) == -1)
        return;
    if (u8(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
        AgS2EBatch3::UpdateEntBounds_140D00790(self);
    if (u8(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
        AgS2EBatch3::UpdateEntBounds_140D00790(self);
    AgS2EBatch3::DrawBoxOverlay_140B77BC0(self + 0x450, self + 0x45c, 20.0f, true, 0.0f);
}

// @decomp va=0x140cc8f20 symbol=Entity_SaveScopedUpdate_140CC8F20 status=cleaned name=sub_140cc8f20 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_SaveScopedUpdate_140CC8F20(u8* self)
{
    u8 ctx[0x1b0];
    AgS2EBatch3::SaveCtxEnter_140BCF270(ctx, self);
    (*reinterpret_cast<void (**)(u8*)>(*reinterpret_cast<u8**>(self) + 0x938))(self);
    AgS2EBatch3::EntThinkHelper_140B44880(self, *reinterpret_cast<float*>(self + 0xfe4), true);
    if (*reinterpret_cast<u8*>(self + 0xdc0) != 0)
        AgS2EBatch3::SetNextThink_140B5CEC0(self, AgS2EBatch3::gpGlobals_14D4EC368->m_flCurTime, nullptr);
    AgS2EBatch3::SaveCtxLeave_140BCF3D0(ctx);
}

// @decomp va=0x140d63c50 symbol=EntList_UpdateAll_140D63C50 status=cleaned name=sub_140d63c50 subsys=server_and_world
extern "C" DECOMP_NOINLINE void EntList_UpdateAll_140D63C50()
{
    u8* cur = nullptr;
    while (true)
    {
        u8** ppRef = nullptr;
        if (!cur)
        {
            ppRef = reinterpret_cast<u8**>(AgS2EBatch3::g_pWorldEntInfo_14271F1A8);
        }
        else
        {
            u32 h = *reinterpret_cast<u32*>(cur + 8);
            u32 idx = (h == 0xFFFFFFFFu) ? 0xFFFFu : (h & 0xFFFFu);
            auto* info = &AgS2EBatch3::g_EntList_14241F1A8[idx];
            if (info)
                ppRef = info->m_ppHandleRef;
        }
        if (!ppRef)
            break;
        cur = *ppRef;
        if (!cur)
            break;
        AgS2EBatch3::EntListStepA_140D64860(cur);
        AgS2EBatch3::EntListStepB_140D649B0(cur);
    }
}


namespace AgS2EBatch4
{
struct Vector
{
    float x;
    float y;
    float z;
};

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;  // +0x10
    u8 pad14[0x64];
    u8* m_pEdicts;      // +0x78
};

struct CEntInfo48
{
    u8* m_pEntity;      // +0x00
    s32 m_SerialNumber; // +0x08
    u8 pad0C[0x24];
};
static_assert(sizeof(CEntInfo48) == 0x30, "CEntInfo48 stride");

struct WeaponFieldResult
{
    const char* pszValue; // +0x00
    u8 pad08[0x06];
    u16 type;             // +0x0e
};
static_assert(sizeof(WeaponFieldResult) == 0x10, "WeaponFieldResult size");

struct FreeListNode
{
    u32 pad00;
    u16 prev;           // +0x04
    u16 next;           // +0x06
};
static_assert(sizeof(FreeListNode) == 0x08, "FreeListNode stride");

struct UtlVectorU32
{
    u32* pMem;          // +0x00
    s64 nAlloc;         // +0x08
    u64 pad10;
    s32 nCount;         // +0x18
    u32 pad1C;
};

struct NotifyEntry
{
    u8* pA;             // +0x00
    u8* pB;             // +0x08
};
static_assert(sizeof(NotifyEntry) == 0x10, "NotifyEntry stride");

struct EntSlot48
{
    u8 pad00[0x04];
    u32 flags;          // +0x04
    u8 pad08[0x10];
    s32 id;             // +0x18
    u8 pad1C[0x14];
};
static_assert(sizeof(EntSlot48) == 0x30, "EntSlot48 stride");

extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" CEntInfo48 g_EntList_14241F1A8[];
extern "C" u8* g_pModelInfo_14D4EC360;
extern "C" u8* g_pEngineServer_14D4EC388;
extern "C" u8* g_pConVarHeli_14241D1C8;
extern "C" u8* g_pRandomStream_14241D000[];
extern "C" u8* g_pHeliTable_165E4B850;
extern "C" u8* g_pAllocator_14D40B538;
struct NetVarEntry
{
    u8 pad00[0x0c];
    s32 type;           // +0x0c
    s32 offset;         // +0x10
    u8 pad14[0x0c];
};
static_assert(sizeof(NetVarEntry) == 0x20, "NetVarEntry stride");

extern "C" NetVarEntry g_NetVarTable_169509820[];
extern "C" u8* g_pNetVarOwner_1695075E8;
extern "C" s32 g_nGlobalListA_1423A2F38;
extern "C" u8** g_ppGlobalListA_1423A2F20;
extern "C" s32 g_nGlobalListB_165D2CC28;
extern "C" u8** g_ppGlobalListB_165D2CC10;
extern "C" u16 g_WaypointId_141725748;
extern "C" u16 g_TaskType_14172A654;
extern "C" u8 g_WaypointArgA_142895798[];
extern "C" u8 g_TasklistArgB_142896CE8[];
extern "C" UtlVectorU32 g_HandleVec_165C55770;
extern "C" const char* g_PrefNames_14131B670[];
extern "C" const char* g_PrefNamesEnd_14131B690[];
extern "C" u8* g_pDtorVTable_140D03D60[];
extern "C" u8 g_VariantCtx_1423A29D0[];
extern "C" const char g_EmptyStr_141324120[];

extern "C" void EntityRemove_140E37010(u8* ent);
extern "C" void SetNextThink_140B5CEC0(u8* self, float time, const char* ctx);
extern "C" void QueryWeaponField_140C47E90(WeaponFieldResult* out, const char* weapon, const char* mod, const char* field);
extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" u8* FindInventoryWeapon_140B544E0(u8* inv, const char* name);
extern "C" u8* GetWaypointMgr_140E36520();
extern "C" void RegisterWaypoint_140D37B30(u8* mgr, u8* ent);
extern "C" u8* PostWaypoint_14119FA5C(u8* ent, s32 a2, u8* a3, u8* a4, s32 a5);
extern "C" void TasklistPostInit_140E39180(u8* ent);
extern "C" void BuildEventCtx_140C37840(u8* ctx);
extern "C" void FireEventCtx_140DF2DB0(u8* self, u8* target, u8* ctx);
extern "C" void InitAnimData_140B4F170(u8* self);
extern "C" s32 FindAnimIndex_1401D7070(u8* data, const char* name);
extern "C" bool LookupTargetEnt_1410586E0(u8* self, u8** outEnt);
extern "C" void SetBodyFlag_140B72A90(u8* comp, u32 val);
extern "C" void UnlinkFromOwner_141055B50(u8* list, u8* self);
extern "C" void UpdateEntBounds_140D00790(u8* ent);
extern "C" void DrawBoxDebug_140E03E70(u8* mins, float dur, float dist);
extern "C" void AmmoPoolSetInternal_140BE84D0(u8* self, s32 type, s32 count);
extern "C" float Atan2Fast_1402FE780(const float* yx);
extern "C" u8* CreateAllocator_140462930();
extern "C" void AllocObjInit_1401B4BE0(u8* obj, s32 a2, s32 a3, s32 a4);
extern "C" void NotifyTarget_14101E1E0(u8* ent);
extern "C" void HandleVecRegister_140D36CF0(u8* ent, u8* ent2);
extern "C" void HandleVecGrow_1401E9C50(UtlVectorU32* vec, s64 needed);
extern "C" u8* GetBaseEntity_140B5E5F0(u8* ent);
extern "C" bool LookupNetVar_140C197B0(const char* name, s32* outIdx);
extern "C" bool TraceFilterCheck_140C412D0(u8* ent, u8* a2, u8* a3, s32 a4, s32 a5);
extern "C" void MeleeVfuncBase_140E99090(u8* self, bool bFlag);
extern "C" const char* GetEntityDebugName_140B61E30(u8* ent);
extern "C" void BaseEntDtor_140CE49C0(u8* self);
extern "C" u8* ResolveVariantTarget_141056980(u8* self, u8* variant, u8* ctx);
extern "C" void ApplyVariantInt_140D0B950(u8* target, s32 val);
} // namespace AgS2EBatch4

// @decomp va=0x140cc7e60 symbol=Entity_FindAnimIndex_140CC7E60 status=cleaned name=shared_vfunc_cc7e60 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Entity_FindAnimIndex_140CC7E60(u8* self, const char* name)
{
    if (!*reinterpret_cast<u8**>(self + 0xfd8))
    {
        s32 modelIdx = *reinterpret_cast<s16*>(self + 0xde);
        u8* mgr = AgS2EBatch4::g_pModelInfo_14D4EC360;
        if ((*reinterpret_cast<u8* (**)(u8*, s32)>(*reinterpret_cast<u8**>(mgr) + 8))(mgr, modelIdx))
            AgS2EBatch4::InitAnimData_140B4F170(self);
    }
    u8* data = *reinterpret_cast<u8**>(self + 0xfd8);
    if (data && *reinterpret_cast<u8**>(data + 8))
        return AgS2EBatch4::FindAnimIndex_1401D7070(data, name) + 1;
    return 0;
}

// @decomp va=0x140d79d40 symbol=Entity_TriggerChildren_140D79D40 status=cleaned name=sub_140d79d40 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_TriggerChildren_140D79D40(u8* self, u8* other)
{
    if (!other)
        return;
    if (!(*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(other) + 0x38))(other))
        return;
    u8* children[0x400];
    s32 count = (*reinterpret_cast<s32 (**)(u8*, u8**, s32)>(*reinterpret_cast<u8**>(self) + 0x5b8))(self, children, 0x400);
    for (s32 i = 0; i < count; ++i)
    {
        u8* child = children[i];
        (*reinterpret_cast<void (**)(u8*)>(*reinterpret_cast<u8**>(child) + 0xc0))(child);
    }
}


namespace AgS2EBatch5
{
struct Vector
{
    float x;
    float y;
    float z;
};

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;  // +0x10
    u8 pad14[0x2c];
    s32 m_nTickCount;   // +0x40
    u8 pad44[0x34];
    u8* m_pEdicts;      // +0x78
};

struct CEntInfo48
{
    u8* m_pEntity;      // +0x00
    s32 m_SerialNumber; // +0x08
    u8 pad0C[0x24];
};
static_assert(sizeof(CEntInfo48) == 0x30, "CEntInfo48 stride");

struct NetVarEntry
{
    u8 pad00[0x0c];
    s32 type;           // +0x0c
    s32 offset;         // +0x10
    u8 pad14[0x0c];
};
static_assert(sizeof(NetVarEntry) == 0x20, "NetVarEntry stride");

struct ScriptEntArray
{
    u8 pad00[0x18];
    s32 nLen;           // +0x18
};

struct HashSlot
{
    u64 key;            // +0x00
    u64 pad08;
    u8* value;          // +0x10
    u64 pad18;
};
static_assert(sizeof(HashSlot) == 0x20, "HashSlot stride");

struct HashTable
{
    u8 pad00[0x1000];
    HashSlot slots[1];
};

struct DLink
{
    u64 pad00;
    DLink* prev;        // +0x08
    DLink* next;        // +0x10
};

struct VariantData
{
    u8 pad00[0x10];
    float flVal;        // +0x10
    u8 pad14[0x10];
    s32 type;           // +0x24
};

struct SQRefObj
{
    u8** vtbl;          // +0x00
    s32 uiRef;          // +0x08
};

struct SQObject16
{
    u32 type;           // +0x00
    u32 pad04;
    union
    {
        s32 nVal;
        SQRefObj* pObj;
        u64 uVal;
    };
};
static_assert(sizeof(SQObject16) == 0x10, "SQObject16 size");

struct ContainerState
{
    u8* pMem;           // +0x00
    s64 nAlloc;         // +0x08
    s64 nGrow;          // +0x10
    s32 nCount;         // +0x18
};

struct NetVarU32_234
{
    u32 val;
    void Set(u32 v)
    {
        if (val != v)
        {
            u8* ent = reinterpret_cast<u8*>(this) - 0x234;
            (*reinterpret_cast<void (**)(u8*, u32*)>(*reinterpret_cast<u8**>(ent) + 0x6f8))(ent, &val);
            val = v;
        }
    }
};

extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" CEntInfo48 g_EntList_14241F1A8[];
extern "C" u8* g_pEngineServer_14D4EC388;
extern "C" u8 g_VariantCtx_1423A29D0[];
extern "C" s32 g_nScriptEntArrays_165C56A18;
extern "C" ScriptEntArray** g_ppScriptEntArrays_165C56A00;
extern "C" u8* g_pDebugMgr_14D4ECF30;
extern "C" u8 g_ListSentinel_165C55A00[];
extern "C" DLink* g_pListHead_165C559D8;
extern "C" DLink* g_pListTail_165C559E0;
extern "C" s64 g_nListCount_165C559F0;
extern "C" u8* g_pRandomStream_14241D000[];
extern "C" NetVarEntry g_NetVarTable_169509820[];
extern "C" u8* g_pNetVarOwner_1695075E8;
extern "C" HashTable g_HashTable_16723FB30;
extern "C" u8 g_DataBlock36_141725BC0[];
extern "C" u8 g_DataBlock52_141729030[];
extern "C" ContainerState g_Container_1423C8848;
extern "C" u8* g_pAllocator_14D40B538;
extern "C" u16 g_HashIndices_1423A8848[0x10000];

extern "C" void EntityRemove_140E37010(u8* ent);
extern "C" bool LookupTargetEnt_1410586E0(u8* self, u8** outEnt);
extern "C" u8* ResolveVariantTarget_141056980(u8* self, u8* variant, u8* ctx);
extern "C" void SetParent_140D650C0(u8* child, u8* parent, s32 attachment);
extern "C" void UnlinkFromOwner_141055B50(u8* list, u8* self);
extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" void ValidateScriptEntArray_140E477C0();
extern "C" void ApplyTargetVec_140DB85C0(u8* target, const Vector* vec);
extern "C" s32 GetOverlayId_140CDE450(u8* self);
extern "C" void UpdateEntBounds_140D00790(u8* ent);
extern "C" s32 CreateDebugOverlay_140F1B700(u8* mgr, u8* ent, u8* bounds, bool bFlag, u64 zero);
extern "C" void SetOverlayId_140CDE780(u8* self, s32 id);
extern "C" bool IsNodeInList_1402A0980(u8* self, DLink* node, u8* sentinel);
extern "C" bool ParseKeySection_140C966A0(u8* pOut, u8* self, s32 keyId);
extern "C" void InitColorEnt_140D8E420(u8* self);
extern "C" void SetSpecMode_140DBCB00(u8* self, s32 mode);
extern "C" void CloseSpecUI_140DBB8E0(u8* self, const char* name);
extern "C" bool LookupNetVar_140C197B0(const char* name, s32* outIdx);
extern "C" void HashLookupInvoke_140FB39C0(u8* val, s32 arg, s32 size, u8** out);
extern "C" void BuildEventCtx_140C37840(u8* ctx);
extern "C" void SendNetCounter_140DC5410(u8* self);
extern "C" float ComputePlayerVal_140872960(float a, float b, float c, u8* ptr, bool flag);
extern "C" void RegisterBlockA_140C6FE00(u8* self, u8* data, s32 size);
extern "C" void RegisterBlockB_140C6FC90(u8* self, u8* data, s32 size);
extern "C" u8* GetTransformMat_140B72D70(u8* comp, u8* outMat);
extern "C" void ApplyTransform_140CB6970(u8* self, u16 idx, u8 flag, u8* arg, u8* mat);
extern "C" s32 FindDataField_140B5CCB0(u8* self, const char* name);
extern "C" s32 AddDataField_140B5CD50(u8* self, const char* name);
extern "C" bool CheckParamValid_14033D9C0(u8* p);
extern "C" float SampleParamCurve_1401D6100(u8* p, s32 idx, u8* out);
extern "C" u8* CreateAllocator_140462930();

static inline void MarkEdictStateChanged(u8* self)
{
    s16 edict = *reinterpret_cast<s16*>(self + 0x58);
    if (edict != -1)
    {
        u8* edicts = gpGlobals_14D4EC368->m_pEdicts;
        _InterlockedOr16(reinterpret_cast<volatile short*>(edicts + 0x40 + static_cast<s64>(edict) * 2), 0x200);
    }
}
} // namespace AgS2EBatch5

// @decomp va=0x140cc5940 symbol=Entity_SampleCurveParam_140CC5940 status=cleaned name=sub_140cc5940 subsys=server_and_world
extern "C" DECOMP_NOINLINE float Entity_SampleCurveParam_140CC5940(u8* self, u8* pData, s32 idx)
{
    if (pData && AgS2EBatch5::CheckParamValid_14033D9C0(pData))
    {
        u8* pSub = *reinterpret_cast<u8**>(pData + 0x10);
        s32 count;
        if (!pSub)
            count = *reinterpret_cast<s32*>(*reinterpret_cast<u8**>(pData + 8) + 0xc0);
        else
            count = *reinterpret_cast<s32*>(pSub + 0x20);
        if (idx < count && idx >= 0)
            return AgS2EBatch5::SampleParamCurve_1401D6100(pData, idx, self + 0xd08);
    }
    return 0.1f;
}


namespace AgS2EBatch7
{
struct Vector
{
    float x;
    float y;
    float z;
};

struct Matrix3x4
{
    float m[3][4];
};

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;  // +0x10
    u8 pad14[0x64];
    u8* m_pEdicts;      // +0x78
};

struct CEntInfo48
{
    u8* m_pEntity;      // +0x00
    s32 m_SerialNumber; // +0x08
    u8 pad0C[0x24];
};
static_assert(sizeof(CEntInfo48) == 0x30, "CEntInfo48 stride");

struct ExceptionSlot
{
    const char* a;
    const char* b;
    const char* c;
};
static_assert(sizeof(ExceptionSlot) == 0x18, "ExceptionSlot stride");

struct RandomStream
{
    u8** vtbl;
};

struct NamePair
{
    const char* a;
    const char* b;
};

extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" CEntInfo48 g_EntList_14241F1A8[];
extern "C" u8* g_pModelInfo_14D4EC360;
extern "C" u8* g_pEngineServer_14D4EC388;
extern "C" u8 g_AllowPrecache_14D4E6F1B;
extern "C" u8* g_pServerFlags_14231B898;
extern "C" u32 g_ServerThreadId_1641E443C;
extern "C" s32 g_HealResourceCount_14D4EBF14;
extern "C" RandomStream g_Random_14241D000;
extern "C" u8* g_pPlayerTable_165E4B850;
extern "C" u32 g_HealthOffset_1423868A8;
extern "C" u8 g_HeliArgA_142895798[];
extern "C" u8 g_HeliArgB_1428986B8[];
extern "C" u8 g_ClassSymTable_1657893A8[];
extern "C" const char* g_TeamClassNames_1694FE798[4];
extern "C" const char g_EmptyStr_141324120[];
extern "C" u8 g_ScriptEntMap_1427AA4A8[];
extern "C" u16 g_ScriptMapCache_141725748;
extern "C" u8* g_pScriptNetDataGlobal_1695075E8;
extern "C" u8* g_pScriptVM_14D4EA680;
extern "C" u8* g_pClientVM_14D4D9700;
extern "C" u8 g_LightActive_14D4EBF4E;
extern "C" u8 g_LightDirty_14D4EBF4F;
extern "C" u8* g_pLightMgr_14D4ECBD0;
extern "C" float g_LightPos_16953AEC0[3];
extern "C" s32 g_ExceptionCount_14D4ECBA8;
extern "C" ExceptionSlot g_Exceptions_14D4EC4E0[64];
extern "C" u8 g_ExceptionPool_14241E5B0[];
extern "C" float g_DefaultDir_167215060[3];
extern "C" float g_CachedAim_16A321F78[3];

extern "C" u8 g_Vtbl_140B37EF0[];
extern "C" u8 g_Vtbl_140D03D60[];
extern "C" u8 g_Callback_140B388E0[];
extern "C" u8 g_FilterCb_140CA8820[];

extern "C" u32 __stdcall GetCurrentThreadId_141296978();

extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" void InitModel_140B4F170(u8* self);
extern "C" void RegisterModelCb_140B405D0(s32 flag, u8* cb, u8* data, s32 param, u8 bZero, u64 uZero, s32 iZero, s32 tag);
extern "C" bool CheckSlot_140DBD2B0(u8* self, u8* ent, u8 flag, s32 zero);
extern "C" void ApplySlot_140DBCDD0(u8* self, u8* ent);
extern "C" void UpdateSlot_140DBD0C0(u8* self);
extern "C" bool IsValidObj_14033D9C0(u8* obj);
extern "C" s32 GetObjCount_14033DD60(u8* obj);
extern "C" s32* GetObjEntry_14033DD80(u8* obj, s32 idx);
extern "C" s32 Stricmp_140466D30(const char* a, const char* b);
extern "C" void BaseCtor_140E269A0(u8* self);
extern "C" bool LookupTargetEnt_1410586E0(u8* self, u8** outEnt);
extern "C" void UnlinkFromOwner_141055B50(u8* list, u8* self);
extern "C" void UpdateEntBounds_140D00790(u8* ent);
extern "C" void SpriteBaseSpawn_140C31A90(u8* self);
extern "C" float Floorf_141201848(float x);
extern "C" void SetAbsAngles_140D018F0(u8* self, const Vector* ang);
extern "C" s32 AddHealResourceInternal_140D0B330(u8* ent, float a, float b, float c, u64 d, u64 e);
extern "C" void SetLaserTexture_140B61940(u8* self, s32 modelIdx);
extern "C" s32 CheckCond_140ED9040(u8* self);
extern "C" u8* FindEntityByName_140D37240(u8* self, u8* start, const char* name, u8* a4, u64 a5, u64 a6);
extern "C" void VehicleSetModel_140B61AB0(u8* self, const char* modelName);
extern "C" void VehicleInitSub_140B72690(u8* sub, s32 val);
extern "C" void VehicleRegister_140E5BD80(u8* self, u8** ppSelf);
extern "C" u8* PostSpawnHeli_14119FA5C(u8* ent, s32 a2, u8* a3, u8* a4, s32 a5);
extern "C" void HeliSetTarget_140CB12F0(u8* self, u8* ent);
extern "C" void PostPrecacheModel_140CFD4C0(s32 modelIdx);
extern "C" void EnableFlag22_140DE3350(u8* self, u8* same);
extern "C" void DisableFlag22_140DE34A0(u8* self, u8* same);
extern "C" const char* LookupSym_14047BD30(u8* tbl, const char* name);
extern "C" s32 GetPlayerSlotVal_140C61570(s32 entIdxMinus1);
extern "C" void ReportBoolResult_141061CD0(u8* self, s32 result);
extern "C" void MatrixInvert_14042B730(const Matrix3x4* in, Matrix3x4* out);
extern "C" void MatrixConcat_14042BF70(const Matrix3x4* a, const Matrix3x4* b, Matrix3x4* out);
extern "C" void StopSound_140CFA4A0(u8* self, s32 chan, u8* pZero);
extern "C" void ExitSpectatorUI_140DBCB00(u8* self, s32 zero);
extern "C" void HidePanel_140DBB8E0(u8* self, const char* panelName);
extern "C" void MapFind_140480190(u8* map, u16* outIdx, u8* key);
extern "C" void MapInsert_140480280(u8* map, u16* outIdx, u8* key);
extern "C" u8* GetScriptEntTable_140E36520();
extern "C" void ScriptBindHelper_140D37B30(u8* ent, u8* ent2);
extern "C" void ScriptUnbind_140E37170(u8* ent);
extern "C" u8* ResolveHandleObj_140FD89F0(u8* ent);
extern "C" void BaseReset_140CFA810(u8* self);
extern "C" void ResetSlotA_140B43590(u8* self, s32 idx);
extern "C" void ResetSlotB_140B43F00(u8* self, s32 idx);
extern "C" s32 FmtBuf_14047CBE0(char* dst, s64 maxLen, const char* fmt, ...);
extern "C" void ClearSub_140F63C90(u8* sub);
extern "C" void ResetAnim_140B5CEC0(u8* self, float fl, s32 zero);
extern "C" void LightDetach_140E37010(u8* sub);
extern "C" void LightMgrNotify_140D46650(u8* mgr);
extern "C" const char* InternString_14047BDA0(u8* pool, const char* str);
extern "C" void ScriptNetDataInit_140C181B0(u8* ent, s32 a, s32 b);
extern "C" void RunScriptCallback_1410559F0(u8* vm, const char* name);
extern "C" void QueryCone_140CAA6F0(u8* self, u8* cb, u8* a3, float a4, float dist, s32 count, u8* a7);
extern "C" void WeaponHelperA_140CFC820(u8* weapon, s32 team);
extern "C" void WeaponHelperB_141000CA0(u8* weapon, u8* owner, u8 flag);
extern "C" void WeaponHelperC_14101E1E0(u8* weapon);
extern "C" void SetLocalVel_140CD8070(u8* self, const Vector* vel);

static __forceinline void MarkEdictStateChanged(u8* self)
{
    s16 edict = *reinterpret_cast<s16*>(self + 0x58);
    if (edict != -1)
    {
        u8* edicts = gpGlobals_14D4EC368->m_pEdicts;
        _InterlockedOr16(reinterpret_cast<volatile short*>(edicts + 0x40 + static_cast<s64>(edict) * 2), 0x200);
    }
}

static inline u8* ResolveHandle(u32 handle)
{
    if (handle == 0xFFFFFFFFu)
        return nullptr;
    const CEntInfo48* info = &g_EntList_14241F1A8[static_cast<u16>(handle)];
    if (info->m_SerialNumber != static_cast<s32>(handle >> 16))
        return nullptr;
    return info->m_pEntity;
}

static inline s32 GetEntIndex(u8* ent)
{
    s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
    return (idx == -1) ? 0 : static_cast<s32>(idx);
}
} // namespace AgS2EBatch7

// @decomp va=0x140cb2030 symbol=Heli_SetPathNode_140CB2030 status=cleaned name=sub_140cb2030 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Heli_SetPathNode_140CB2030(u8* self, u8* arg)
{
    u8* node = AgS2EBatch7::PostSpawnHeli_14119FA5C(
        arg, 0, AgS2EBatch7::g_HeliArgA_142895798, AgS2EBatch7::g_HeliArgB_1428986B8, 0);
    if (node == nullptr)
    {
        AgS2EBatch7::Warning_1408DDB70("Argument is not a valid path node.");
        return;
    }
    *reinterpret_cast<u32*>(self + 0x666c) = *reinterpret_cast<u32*>(node + 8);
    AgS2EBatch7::HeliSetTarget_140CB12F0(self, node);
    *reinterpret_cast<u8*>(self + 0x66a8) = 1;
    float speed = *reinterpret_cast<float*>(node + 0x484);
    if (speed <= 0.0f)
        speed = *reinterpret_cast<float*>(self + 0x672c);
    *reinterpret_cast<float*>(self + 0x6728) = speed;
}

// @decomp va=0x140cdf910 symbol=Entity_ResetAllSlots_140CDF910 status=cleaned name=shared_vfunc_cdf910 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_ResetAllSlots_140CDF910(u8* self)
{
    AgS2EBatch7::BaseReset_140CFA810(self);
    for (s32 i = 0; i < 9; ++i)
        AgS2EBatch7::ResetSlotA_140B43590(self, i);
    for (s32 i = 0; i < 4; ++i)
        AgS2EBatch7::ResetSlotB_140B43F00(self, i);
    *reinterpret_cast<u32*>(self + 0x230) |= 0x2000000u;
    s32* pField = reinterpret_cast<s32*>(self + 0x17fc);
    if (*pField != 0)
    {
        AgS2EBatch7::MarkEdictStateChanged(self);
        *pField = 0;
    }
    *reinterpret_cast<u8*>(self + 0x5948) = 0;
}

// @decomp va=0x140c95440 symbol=CEnvLight_Spawn_140C95440 status=cleaned name=CEnvLight::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CEnvLight_Spawn_140C95440(u8* self)
{
    if (self != nullptr)
        AgS2EBatch7::LightDetach_140E37010(self + 0x40);
    if (static_cast<u8>(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
        AgS2EBatch7::UpdateEntBounds_140D00790(self);
    u8 active = *reinterpret_cast<u8*>(self + 0xb30);
    if (active != 0 || AgS2EBatch7::g_LightActive_14D4EBF4E == 0)
    {
        AgS2EBatch7::g_LightPos_16953AEC0[0] = *reinterpret_cast<float*>(self + 0x45c);
        AgS2EBatch7::g_LightPos_16953AEC0[1] = *reinterpret_cast<float*>(self + 0x460);
        AgS2EBatch7::g_LightPos_16953AEC0[2] = *reinterpret_cast<float*>(self + 0x464);
        AgS2EBatch7::g_LightDirty_14D4EBF4F = 1;
        AgS2EBatch7::g_LightActive_14D4EBF4E = active;
        if (AgS2EBatch7::g_pLightMgr_14D4ECBD0 != nullptr)
            AgS2EBatch7::LightMgrNotify_140D46650(AgS2EBatch7::g_pLightMgr_14D4ECBD0);
    }
}


namespace AgS2EBatch8
{
struct Vector
{
    float x;
    float y;
    float z;
};

struct Quaternion
{
    float x;
    float y;
    float z;
    float w;
};

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;    // +0x10
    u8 pad14[0x14];
    float m_flFrameTime;  // +0x28
    u8 pad2C[0x4c];
    u8* m_pEdicts;        // +0x78
};

struct CEntInfo48
{
    u8* m_pEntity;      // +0x00
    s32 m_SerialNumber; // +0x08
    u8 pad0C[0x24];
};
static_assert(sizeof(CEntInfo48) == 0x30, "CEntInfo48 stride");

struct NetVarEntry
{
    u8 pad00[0x0c];
    s32 type;           // +0x0c
    s32 offset;         // +0x10
    u8 pad14[0x0c];
};
static_assert(sizeof(NetVarEntry) == 0x20, "NetVarEntry stride");

struct SaveDataHolder
{
    u8 pad00[0x08];
    u8* pTarget;
};

struct VariantData
{
    u8 pad00[0x10];
    u8 payload[0x10];
};

extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" CEntInfo48 g_EntList_14241F1A8[];
extern "C" u8* g_pModelInfo_14D4EC360;
extern "C" u8* g_pEngineServer_14D4EC388;
extern "C" u8 g_AllowPrecache_14D4E6F1B;
extern "C" u8* g_pServerFlags_14231B898;
extern "C" u32 g_ServerThreadId_1641E443C;
extern "C" u8* g_pPlayerTable_165E4B850;
extern "C" u32 g_PlayerFloatOff_142386EB8;
extern "C" u8* g_pIntervalCfg_1423A3978;
extern "C" u8* g_pDebugOverlay_14D4ECC50;
extern "C" u8 g_HeliArgA_142895798[];
extern "C" u8 g_HeliArgB_1428986B8[];
extern "C" u8 g_VariantCtx_1423A29D0[];
extern "C" u8 g_SymTable_1657893A8[];
extern "C" u16 g_ScriptMapCache_141725748;
extern "C" NetVarEntry g_NetVarTable_169509820[];
struct ETableDesc
{
    u64 a;
    u32 b;
};

extern "C" ETableDesc g_ETableTypeDesc_141726B60;
extern "C" const char g_EmptyStr_141324120[];
extern "C" u8 g_ParticleFlag_14D4EBF4D;
extern "C" u8* g_pParticleSystem_14D4ECBF8;

extern "C" u32 __stdcall GetCurrentThreadId_141296978();

extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" s32 Stricmp_140466D30(const char* a, const char* b);
extern "C" const char* InternString_14047BDA0(u8* tbl, const char* str);
extern "C" void UpdateEntBounds_140D00790(u8* ent);
extern "C" void InitModel_140B4F170(u8* self);
extern "C" s32 LookupAttachment_1401D7130(u8* studio, const char* name);
extern "C" void GetAttachment_140CC72D0(u8* self, s32 idx, Vector* outOrg, Vector* outAng);
extern "C" u8* GetMoveParent_140FEA100(u8* self);
extern "C" Vector* GetFallbackVec_14088D090(Vector* out);
extern "C" void StateStepA_140CA26D0(u8* self, s32 val);
extern "C" void StateStepB_140CA2B10(u8* self, s32 val);
extern "C" void StateStepC_140CA2ED0(u8* self, float fl);
extern "C" void TailUpdate_140E88480(u8* sub);
extern "C" void PostPrecacheModel_140CFD4C0(s32 modelIdx);
extern "C" s32 PrecacheModel_140CFDCC0(const char* name);
extern "C" bool CheckSelfObs_140BCBC00(u8* self);
extern "C" void ObsClear_140DD4540(u8* self, u8* target, u8 flag);
extern "C" void ObsSetTargetRaw_140DBCDD0(u8* self, u8* target);
extern "C" bool Player_TryAssignSlot_140DBCEB0(u8* self, u8* ent, u8 force);
extern "C" const char* EntGetDebugName_140B61E30(u8* ent);
extern "C" void BaseTouch_140CF8940(u8* self, u8* other, u8* trace);
extern "C" const char* VariantToString_140C947A0(u8* variant);
extern "C" void FireOutput_140D0D140(u8* output, u8* variant, u8* activator, u8* caller, float delay);
extern "C" void QuatMult_14042E2F0(const Quaternion* a, const Quaternion* b, Quaternion* out);
extern "C" u8* IterFirst_140F02250(u8* map, u64* state);
extern "C" u8* IterNext_140F02310(u8* map, u64* state);
extern "C" void NotifyHandle_140E94180(u8* target, u8* ent, u8* a3, s32 size, u8* self);
extern "C" void SetTableCount_140BD4330(u8* tbl, s32 count);
extern "C" u8* GetScriptEntTable_140E36520();
extern "C" void SetAbsOrigin_140D01340(u8* ent, const Vector* origin);
extern "C" void SetAbsAngles_140D018F0(u8* ent, const Vector* angles);
extern "C" void ScriptBindHelper_140D37B30(u8* entry, u8* ent);
extern "C" s32 LookupNetVar_140B62790(u8* self, const char* name);
extern "C" bool LookupTargetEnt_1410586E0(u8* self, u8** outEnt);
extern "C" void UnlinkFromOwner_141055B50(u8* list, u8* self);
extern "C" void ReportBoolResult_141061CD0(u8* self, s32 result);
extern "C" void ReportStrResult_141061A50(u8* self, const char* str, s32 len);
extern "C" void SetNextThink_140B5CEC0(u8* self, float time, s32 zero);
extern "C" void BlockSetAlloc_140C8F810(u8* vec, s32 zero, s32 count);
extern "C" void Strncpy_1411BD6D0(char* dst, const char* src, s64 count);
extern "C" void ScaleVecApply_140D63820(u8* self, const Vector* v);
extern "C" void PathTrackBaseSpawn_140CE57B0(u8* self);
extern "C" void PhysBoxBaseVfunc_140D4BE50(u8* self, s32 a2, u8* a3);
extern "C" void PhysBoxTrigger_140D8BAC0(u8* self);
extern "C" u8* ResolveHandleObj_140FD89F0(u8* ent);
extern "C" void VecClampA_140D043B0(u8* self, Vector* v);
extern "C" void VecClampB_140D04470(Vector* v);
extern "C" void NotifyVecChanged_140B5DFD0(u8* self, s32 flag);
extern "C" void SetVecA_140D02180(u8* self, const Vector* v);
extern "C" void SetVecB_140D02300(u8* self, const Vector* v);
extern "C" u8* FindEntityByName_140D37240(u8* self, u8* start, const char* name, u8* a4, u64 a5, u64 a6);
extern "C" u8* PostSpawnHeli_14119FA5C(u8* ent, s32 a2, u8* a3, u8* a4, s32 a5);
extern "C" void HeliAttach_140CB1490(u8* self, u8* ent);
extern "C" u8* ResolveVariantTarget_141056980(u8* self, u8* variant, u8* ctx);
extern "C" s32 HandleListFind_140C7C040(u8* list, const u32* pHandle);
extern "C" bool CheckDebugMode_140D306B0(u8* mgr, const char* name, s32 bits);
extern "C" u8* NextMatchingEnt_140D304C0(u8* mgr, const char* name, u8* prev);
extern "C" s32 LookupParticleEffect_140E00CF0(const char* modelName);

static __forceinline void MarkEdictStateChanged(u8* self)
{
    s16 edict = *reinterpret_cast<s16*>(self + 0x58);
    if (edict != -1)
    {
        u8* edicts = gpGlobals_14D4EC368->m_pEdicts;
        _InterlockedOr16(reinterpret_cast<volatile short*>(edicts + 0x40 + static_cast<s64>(edict) * 2), 0x200);
    }
}

static __forceinline u8* ResolveHandle(u32 handle)
{
    if (handle == 0xFFFFFFFFu)
        return nullptr;
    const CEntInfo48* info = &g_EntList_14241F1A8[static_cast<u16>(handle)];
    if (info->m_SerialNumber != static_cast<s32>(handle >> 16))
        return nullptr;
    return info->m_pEntity;
}
} // namespace AgS2EBatch8

// @decomp va=0x140ccb5d0 symbol=Entity_ApplyScaledVec_140CCB5D0 status=cleaned name=sub_140ccb5d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_ApplyScaledVec_140CCB5D0(u8* self, const AgS2EBatch8::Vector* vec)
{
    AgS2EBatch8::Vector scaled;
    if (self != nullptr)
    {
        u8* sub = (*reinterpret_cast<u8* (**)(u8*)>(*reinterpret_cast<u8**>(self) + 0x240))(self);
        if (sub != nullptr)
        {
            float s = 0.25f / *reinterpret_cast<float*>(sub + 0x162c);
            scaled.x = s * vec->x;
            scaled.y = s * vec->y;
            scaled.z = s * vec->z;
            AgS2EBatch8::ScaleVecApply_140D63820(self, &scaled);
            return;
        }
    }
    scaled.x = vec->x * 0.0025f;
    scaled.y = vec->y * 0.0025f;
    scaled.z = vec->z * 0.0025f;
    AgS2EBatch8::ScaleVecApply_140D63820(self, &scaled);
}

// @decomp va=0x140d76760 symbol=CPathTrack_DrawDebug_140D76760 status=cleaned name=CPathTrack::vfunc_34 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPathTrack_DrawDebug_140D76760(u8* self)
{
    if ((*reinterpret_cast<u32*>(self + 0x5e0) & 0x24u) != 0)
    {
        u8* next = *reinterpret_cast<u8**>(self + 0xb10);
        if (next != nullptr)
        {
            if (static_cast<u8>(*reinterpret_cast<u32*>(next + 0x230) >> 11) & 1)
                AgS2EBatch8::UpdateEntBounds_140D00790(next);
            if (static_cast<u8>(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
                AgS2EBatch8::UpdateEntBounds_140D00790(self);
            u8* overlay = AgS2EBatch8::g_pDebugOverlay_14D4ECC50;
            if (overlay != nullptr)
            {
                (*reinterpret_cast<void (**)(u8*, u8*, u8*, s32, s32, s32, bool, float)>(
                    *reinterpret_cast<u8**>(overlay) + 0x28))(
                    overlay, self + 0x450, next + 0x450, 0xff, 0x64, 0x64, true, 0.0f);
            }
        }
    }
    AgS2EBatch8::PathTrackBaseSpawn_140CE57B0(self);
}
} // namespace ag_u14

// --- Merged from sv_world_ops_23.cpp ---
namespace ag_u15 {
// Server game interface overrides, trace filters, save/restore handlers, and debug utilities.

namespace AgS2EBatch1
{
struct Vector
{
    float x;
    float y;
    float z;
};

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;  // +0x10
    u8 pad14[0x64];
    u8* m_pEdicts;      // +0x78
};

struct CEntInfo
{
    u8* m_pEntity;      // +0x00
    s32 m_SerialNumber; // +0x08
    s32 pad0C;
    u8* pad10;
    u8** m_ppHandleRef; // +0x18
};
static_assert(sizeof(CEntInfo) == 0x20, "CEntInfo stride");

struct CEntInfo48
{
    u8* m_pEntity;      // +0x00
    s32 m_SerialNumber; // +0x08
    u8 pad0C[0x24];
};
static_assert(sizeof(CEntInfo48) == 0x30, "CEntInfo48 stride");

struct TimeRangeSlot
{
    s32 id;             // +0x00
    float expireTime;   // +0x04
};
static_assert(sizeof(TimeRangeSlot) == 0x08, "TimeRangeSlot stride");

struct TetherEntry
{
    u8 pad00[0x14];
    float flExpire;     // +0x14
    u8 pad18[0x08];
    s32 id;             // +0x20
    u8 pad24[0x04];
};
static_assert(sizeof(TetherEntry) == 0x28, "TetherEntry stride");

struct TeamEntry
{
    u8 pad00[0xc88];
    float flValue;      // +0xc88
};

struct BaseHandle
{
    u32 val;
};

struct EntPtrBox
{
    u8* ptr;
};

struct SaveDataHolder
{
    u8 pad00[0x08];
    u8* pTarget;
};

struct ThinkData
{
    u8 pad00[0x0c];
    u32 flags;
};

struct EFlagsBits
{
    u32 b0_6 : 7;
    u32 b7 : 1;
    u32 rest : 24;
};

struct EntFlags230Bits
{
    u32 b0_10 : 11;
    u32 b11 : 1;
    u32 rest : 20;
};

struct NetVarU32_234
{
    u32 val;
    void Set(u32 v)
    {
        if (val != v)
        {
            u8* ent = reinterpret_cast<u8*>(this) - 0x234;
            (*reinterpret_cast<void (**)(u8*, u32*)>(*reinterpret_cast<u8**>(ent) + 0x6f8))(ent, &val);
            val = v;
        }
    }
};

struct NetVarFloat_210
{
    float val;
    void Set(float v)
    {
        if (val != v)
        {
            u8* ent = reinterpret_cast<u8*>(this) - 0x210;
            (*reinterpret_cast<void (**)(u8*, float*)>(*reinterpret_cast<u8**>(ent)))(ent, &val);
            val = v;
        }
    }
};

extern "C" bool g_bCheckCache_168590DFA;
extern "C" u32 g_hLastTarget_1427BCBAC;
extern "C" u8 g_TargetContext_167215060[];
extern "C" u8* g_pColorCorrectionVTable_1414D92F8[];
extern "C" u8* g_pHeliTable_165E4B850;
extern "C" u8* g_pFeatureFlag_1427B9698;
extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" s32 g_nShutdownHandlers_142364E98;
extern "C" u8** g_ppShutdownHandlers_142364E80;
extern "C" CEntInfo48 g_EntList_14241F1A8[];
extern "C" CEntInfo48* g_pWorldEntInfo_14271F1A8;
extern "C" s32 g_nClientSlots_165C56478;
extern "C" u8** g_ppClientSlots_165C56460;
extern "C" u8* g_pFilterTargetClass_14D4ECBB0;
extern "C" u8* g_pEngineServer_14D4EC388;

extern "C" bool InitCheck_140C710A0();
extern "C" void ApplyTarget_140DE4FE0(u8* a1, u8* a2, u8* a3, u8* ctx, u8* ctx2, float fl);
extern "C" bool IsTargetProtected_140CC9EA0(u8* self);
extern "C" void ColorCorrectionDtorBase_140BBF470(u8* self);
extern "C" void MemFree_14117FCF0(void* ptr, size_t sz);
extern "C" void BaseCharacterInit_140CC9790(u8* self);
extern "C" bool EntityExtraCheck_140BF5890(u8* self);
extern "C" void StartThinkState_140C324A0(u8* self, s32 mode);
extern "C" void ThinkTick_140C322E0(u8* self);
extern "C" void SetNextThink_140B5CEC0(u8* self, float time, const char* ctx);
extern "C" void LightEnable_140C94D80(u8* self);
extern "C" void LightDisable_140C94E00(u8* self);
extern "C" void NotifyHandler_140EDB3F0(u8* self, u8* arg, s32 code);
extern "C" void RunShutdownHandler_140BCB8A8(u8* handler);
extern "C" bool CheckSlotActive_140B51F80(u8* slot);
extern "C" void HandleSlotEvent_140DC8600(u8* self, u8* slot, u8* arg);
extern "C" void VehiclePusherVisit_140E3EEB0(u8* owner, u8* ent, u8* state);
extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" u8* BoneFollowerFallback_140CF8940(u8* self);
extern "C" void AttachEntityData_140E389F0(u8* self, u8* data);
extern "C" void UnlinkFromOwner_141055B50(u8* list, u8* self);
extern "C" void UpdateEntBounds_140D00790(u8* ent);
extern "C" void PushableUse_140B5D850(u8* self, s32 type, u8* a3, u8* a4, u8* a5, u8 flag);
extern "C" bool SpectreCanHandle_140ED66E0(u8* self);
extern "C" s32 SpectreHandle_140ED8760(u8* self);
extern "C" void SpectreDefaultHandler_140EF3480(u8* self, u8* data);

static inline u8* LookupEntByHandle(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    CEntInfo48* info = &g_EntList_14241F1A8[h & 0xFFFFu];
    if (static_cast<u32>(info->m_SerialNumber) != (h >> 16))
        return nullptr;
    return info->m_pEntity;
}

static inline void MarkEdictStateChanged(u8* self)
{
    s16 edict = *reinterpret_cast<s16*>(self + 0x58);
    if (edict != -1)
    {
        u8* edicts = gpGlobals_14D4EC368->m_pEdicts;
        _InterlockedOr16(reinterpret_cast<volatile short*>(edicts + 0x40 + static_cast<s64>(edict) * 2), 0x200);
    }
}
} // namespace AgS2EBatch1

// @decomp va=0x140d2a360 symbol=CColorCorrectionSystem_Server_ScalarDeletingDtor_140D2A360 status=cleaned name=CColorCorrectionSystem_Server::vfunc_10 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CColorCorrectionSystem_Server_ScalarDeletingDtor_140D2A360(u8* self, u32 flags)
{
    *reinterpret_cast<void**>(self) = AgS2EBatch1::g_pColorCorrectionVTable_1414D92F8;
    *reinterpret_cast<u32*>(self + 0x18) = 0xFFFFFFFFu;
    AgS2EBatch1::ColorCorrectionDtorBase_140BBF470(self);
    if (flags & 1)
        AgS2EBatch1::MemFree_14117FCF0(self, 0x20);
    return self;
}

// @decomp va=0x140d58550 symbol=CServerGameDLL_OnShutdown_140D58550 status=cleaned name=CServerGameDLL::vfunc_7 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CServerGameDLL_OnShutdown_140D58550(u8* self, bool bActive)
{
    (void)self;
    if (bActive)
    {
        s64 n = AgS2EBatch1::g_nShutdownHandlers_142364E98;
        if (n > 0)
        {
            s64 i = 0;
            do
            {
                AgS2EBatch1::RunShutdownHandler_140BCB8A8(AgS2EBatch1::g_ppShutdownHandlers_142364E80[i]);
                ++i;
            } while (i < n);
        }
    }
}

// @decomp va=0x140d5aeb0 symbol=CServerGameEnts_GetEntityData_140D5AEB0 status=cleaned name=CServerGameEnts::vfunc_8 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* CServerGameEnts_GetEntityData_140D5AEB0(u8* self, s16 edictIdx)
{
    (void)self;
    u8* ent;
    if (edictIdx == -1)
    {
        ent = nullptr;
    }
    else
    {
        u8* edicts = AgS2EBatch1::gpGlobals_14D4EC368->m_pEdicts;
        ent = *reinterpret_cast<u8**>(edicts + 0x3c040 + static_cast<s64>(edictIdx) * 8);
    }
    if (u8(*reinterpret_cast<u32*>(ent + 0x230) >> 11) & 1)
        AgS2EBatch1::UpdateEntBounds_140D00790(ent);
    return ent + 0x450;
}

// @decomp va=0x140d41850 symbol=CTraceFilterPlayersNPCsPhysicsProps_ShouldHitEntity_140D41850 status=cleaned name=CTraceFilterPlayersNPCsPhysicsProps::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CTraceFilterPlayersNPCsPhysicsProps_ShouldHitEntity_140D41850(u8* self, u8* ent)
{
    (void)self;
    if (ent &&
        ((*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x2e8))(ent) ||
         (*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x230))(ent) ||
         *reinterpret_cast<u8**>(ent + 0x78) == AgS2EBatch1::g_pFilterTargetClass_14D4ECBB0))
    {
        return true;
    }
    return false;
}


namespace AgS2EBatch2
{
struct Vector
{
    float x;
    float y;
    float z;
};

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;  // +0x10
    u8 pad14[0x64];
    u8* m_pEdicts;      // +0x78
};

struct CEntInfo48
{
    u8* m_pEntity;      // +0x00
    s32 m_SerialNumber; // +0x08
    u8 pad0C[0x24];
};
static_assert(sizeof(CEntInfo48) == 0x30, "CEntInfo48 stride");

struct SaveOpArg
{
    u8 pad00[0x14];
    s32 type;           // +0x14
};

struct EntityPair
{
    u8* pA;             // +0x00
    u8 pad08[0x18];
    u8 pad20[0x60];
    u8* pB;             // +0x80
};

struct EventVariant
{
    u8 pad00[0x10];
    union
    {
        u8* pPtr;
        u8 bVal;
        u32 uVal;
    };
    u8 pad18[0x0c];
    s32 type;           // +0x24
};

struct NetVarU32_234
{
    u32 val;
    void Set(u32 v)
    {
        if (val != v)
        {
            u8* ent = reinterpret_cast<u8*>(this) - 0x234;
            (*reinterpret_cast<void (**)(u8*, u32*)>(*reinterpret_cast<u8**>(ent) + 0x6f8))(ent, &val);
            val = v;
        }
    }
};

struct NetVarFloat_210
{
    float val;
    void Set(float v)
    {
        if (val != v)
        {
            u8* ent = reinterpret_cast<u8*>(this) - 0x210;
            (*reinterpret_cast<void (**)(u8*, float*)>(*reinterpret_cast<u8**>(ent)))(ent, &val);
            val = v;
        }
    }
};

extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" CEntInfo48 g_EntList_14241F1A8[];
extern "C" u8* g_pTraceEventTarget_1417292E8;
extern "C" u8* g_pEventSystem_14D4EA680;
extern "C" u8* g_pHeliTable_165E4B850;
extern "C" u8* g_pSurfaceCfg_141F25C38;
extern "C" u8* g_pStringTableMgr_141F105C0;
extern "C" u32 g_GlobalFlags_14D4ECF2C;
extern "C" bool g_bGlobalFlagSet_14D4ECF94;
extern "C" s32 g_nPairIndex_1423CAE08;
extern "C" u8* g_pPairArray_1423CADE8;
extern "C" u8 g_NetVarTable_169509820[];
extern "C" u8* g_pShakeMgr_14D4ECBF8;
extern "C" u8 g_DataBlock36_141725BC0[];
extern "C" u8 g_DataBlock52_141729030[];
extern "C" u8* g_pStringVTable_140C95670[];
extern "C" u8* g_pEntBaseVTable_140D03D60[];
extern "C" u8* g_pSoundscapeThink_140E0FF80;
extern "C" const char g_EmptyStr_141324120[];

extern "C" void EntityRemove_140E37010(u8* ent);
extern "C" void ThinkTickAlt_140C321B0(u8* self);
extern "C" void SetNextThink_140B5CEC0(u8* self, float time, const char* ctx);
extern "C" u8* GetSeqOwner_140B38A40(u8* self);
extern "C" s32 LookupSeq_140B41C30(u8* owner, s32 idx, u8 flag);
extern "C" s32 LookupAct_140B41910(u8* owner, s32 a2, s32 a3, s32* pFlag);
extern "C" void TriggerOutput_140D0D140(u8* self, u8* param, u8* activator, u8* caller, float delay);
extern "C" void TriggerOutputZero_140D0D600(u8* self, u8* activator, u8* caller, float delay);
extern "C" u64 GetEntityTag_140B5EB70(u8* self);
extern "C" void PostEvent_141055BF0(u8* sys, u8* target, u8* payload, s32 count, u8* a5, u8* a6);
extern "C" void NotifyMoveType_140D649B0(u8* self);
extern "C" void SetBoolFlagAndNotify_140DD4800(u8* self, bool bVal);
extern "C" void StringAssign_14047FA30(u8* str, const char* src, s64 len);
extern "C" bool BrushCheckUse_140D6B530(u8* self, u8* activator, s32 flags);
extern "C" void RegisterBlockA_140C6FE00(u8* self, u8* data, s32 size);
extern "C" void RegisterBlockB_140C6FC90(u8* self, u8* data, s32 size);
extern "C" s32 Stricmp_140466D30(const char* a, const char* b);
extern "C" u8* GetAwardTarget_140475760(u8* evt);
extern "C" void GrantAward_140E39880(u8* target, s32 idx);
extern "C" void UnlinkFromOwner_141055B50(u8* list, u8* self);
extern "C" void CheckPairCollision_140BCCF40(u8* a, u8* b, u8* state);
extern "C" bool CheckResourceValid_140BCB8C0(u8* self);
extern "C" void HealthKitBaseSpawn_140D664D0(u8* self);
extern "C" void BaseEntCtor_140CE3770(u8* self, bool bFlag);
extern "C" void SetBodyFlag_140B72A90(u8* comp, u32 val);
extern "C" void BodyInitA_140B75090(u8* comp);
extern "C" void BodyInitB_140B74D70(u8* comp);
extern "C" void SetEntEffects_140B59DB0(u8* self, u32 mask);
extern "C" void SetEntState_140CFA4A0(u8* self, s32 a, s32 b);
extern "C" void SetBodyMode_140B72690(u8* comp, s32 mode);
extern "C" void ThinkTick_140C322E0(u8* self);
extern "C" void StartThinkState_140C324A0(u8* self, s32 mode);
extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" void ThinkFunc_140E0FF80(u8* self);

static inline void MarkEdictStateChanged(u8* self)
{
    s16 edict = *reinterpret_cast<s16*>(self + 0x58);
    if (edict != -1)
    {
        u8* edicts = gpGlobals_14D4EC368->m_pEdicts;
        _InterlockedOr16(reinterpret_cast<volatile short*>(edicts + 0x40 + static_cast<s64>(edict) * 2), 0x200);
    }
}
} // namespace AgS2EBatch2

// @decomp va=0x140d5f910 symbol=CServerGameClients_GetClientData_140D5F910 status=cleaned name=CServerGameClients::vfunc_9 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* CServerGameClients_GetClientData_140D5F910(u8* self, s16 edictIdx)
{
    (void)self;
    if (edictIdx != -1)
    {
        u8* edicts = AgS2EBatch2::gpGlobals_14D4EC368->m_pEdicts;
        u8* ent = *reinterpret_cast<u8**>(edicts + 0x3c040 + static_cast<s64>(edictIdx) * 8);
        if (ent && (*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x2e8))(ent))
            return ent + 0x5de0;
    }
    return nullptr;
}

// @decomp va=0x140d5af00 symbol=CServerGameEnts_AddEFlags_140D5AF00 status=cleaned name=CServerGameEnts::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CServerGameEnts_AddEFlags_140D5AF00(u8* self, s16 edictIdx, u32 addFlags)
{
    u8* ent = (*reinterpret_cast<u8* (**)(u8*, s16)>(*reinterpret_cast<u8**>(self) + 0x30))(self, edictIdx);
    if (ent)
    {
        auto* pVar = reinterpret_cast<AgS2EBatch2::NetVarU32_234*>(ent + 0x234);
        pVar->Set(pVar->val | addFlags);
    }
}

// @decomp va=0x140d0c930 symbol=HSQOBJECTSaveRestoreOps_Save_140D0C930 status=cleaned name=HSQOBJECTSaveRestoreOps::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void HSQOBJECTSaveRestoreOps_Save_140D0C930(u8* self, u8* pFieldData, u8* pSave)
{
    (void)self;
    u8* pObj = *reinterpret_cast<u8**>(pFieldData);
    bool bValid = (pObj != nullptr && *reinterpret_cast<u32*>(pObj) != 0x1000001u);
    (*reinterpret_cast<void (**)(u8*, bool*, s32)>(*reinterpret_cast<u8**>(pSave) + 0x70))(pSave, &bValid, 1);
    if (bValid)
        (*reinterpret_cast<void (**)(u8*, u8*, s32)>(*reinterpret_cast<u8**>(pSave) + 0x198))(pSave, pObj, 1);
}


namespace AgS2EBatch3
{
struct Vector
{
    float x;
    float y;
    float z;
};

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;  // +0x10
    u8 pad14[0x30];
    float m_flIntervalPerTick; // +0x44
    u8 pad48[0x30];
    u8* m_pEdicts;      // +0x78
};

struct CEntInfo48
{
    u8* m_pEntity;      // +0x00
    s32 m_SerialNumber; // +0x08
    u8 pad0C[0x0c];
    u8** m_ppHandleRef; // +0x18
    u8 pad20[0x10];
};
static_assert(sizeof(CEntInfo48) == 0x30, "CEntInfo48 stride");

struct HeapNode
{
    u8* pItem;          // +0x00
    float flKey;        // +0x08
    u32 pad0C;
};
static_assert(sizeof(HeapNode) == 0x10, "HeapNode stride");

struct ListKey
{
    u16 bucket;         // +0x00
    u16 sortKey;        // +0x02
};

struct ListNode
{
    ListKey* pKey;      // +0x00
    ListNode* pNext;    // +0x08
};

struct BucketHead
{
    u64 pad00;
    ListNode* pFirst;   // +0x08
    BucketHead* pPrev;  // +0x10
    u64 pad18;
};
static_assert(sizeof(BucketHead) == 0x20, "BucketHead stride");

struct NamedNode
{
    NamedNode* pNext;   // +0x00
    const char* pszName; // +0x08
};

struct NotifyEntry
{
    u8* pA;             // +0x00
    u8* pB;             // +0x08
};
static_assert(sizeof(NotifyEntry) == 0x10, "NotifyEntry stride");

struct InitStruct
{
    u32 f00;
    float f04;
    float f08;
    float f0C;
    u64 q10;
    u32 d18;
    u8 pad1C[0x10];
    u64 q2C;
    u64 q34;
    u64 q3C;
    u64 q44;
    u64 q4C;
    u16 w54;
    u16 pad56;
    float f58;
    u32 pad5C;
};

struct RingBuf
{
    u8 pad00[0xc8];
    s32 ticks[32];      // +0xc8
};

struct IterState
{
    s32 step;           // +0x00
    u32 pad04;
    s32 index;          // +0x08
};

extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" CEntInfo48 g_EntList_14241F1A8[];
extern "C" CEntInfo48* g_pWorldEntInfo_14271F1A8;
extern "C" u8* g_pModelInfo_14D4EC360;
extern "C" u8* g_pEngineServer_14D4EC388;
extern "C" u8* g_pWorldEnt_14D4ECEF8;
extern "C" u8* g_pConVarA_1427BC048;
extern "C" u8* g_pConVarB_1427BBE68;
extern "C" volatile long g_RingHead_1423844A8;
extern "C" volatile long g_RingTail_1423844A4;
extern "C" u32 g_RingItems_1423744A0[];
extern "C" HeapNode g_HeapNodes_16953AED0[];
extern "C" u32 g_nStringTableCount_165C4D1C4;
extern "C" const char** g_ppStringTable_165C4D1B8;
extern "C" u16 g_WaypointId_141725748;
extern "C" u8 g_WaypointArgA_142895798[];
extern "C" u8 g_WaypointArgB_1428970D8[];
extern "C" u64 g_LastTickCount_1427BCC68;
extern "C" RingBuf g_TickRing_1427BCB20;
extern "C" BucketHead g_Buckets_16950D030[];
extern "C" BucketHead* g_pLastBucket_1695075D0;
extern "C" NamedNode* g_pNamedListHead_165C4EEF8;
extern "C" const char g_EmptyStr_141324120[];

extern "C" u8* GetWaypointMgr_140E36520();
extern "C" void RegisterWaypoint_140D37B30(u8* mgr, u8* ent);
extern "C" void PostWaypoint_14119FA5C(u8* ent, s32 a2, u8* a3, u8* a4, s32 a5);
extern "C" bool PlayerCanUpdate_140DBDF60(u8* self);
extern "C" void PlayerClearSlot_140DBE050(u8* self, s32 idx, bool bFlag);
extern "C" void PlayerFinalizeClear_140DBE610(u8* self);
extern "C" void EntUnlinkA_140BCC620(u8* ent);
extern "C" void EntUnlinkB_140BCCB00(u8* ent);
extern "C" void EntFree_140E37170(u8* ent);
extern "C" void EntityRemove_140E37010(u8* ent);
extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" void UpdateEntBounds_140D00790(u8* ent);
extern "C" void CalcLocalBounds_14042F4C0(u8* a1, u8* a2, u8* a3, u8* a4, u8* a5);
extern "C" void Mat3x4ToPos_14042AAA0(const u8* mat, Vector* out);
extern "C" void SlotEntAction_140FFCD40(u8* ent, s32 a2, float a3);
extern "C" s32 Stricmp_140466D30(const char* a, const char* b);
extern "C" void Strncpy_1411BD6D0(char* dst, const char* src, size_t n);
extern "C" bool TriggerKeyValueBase_140E27040(u8* self, const char* key, const char* val);
extern "C" u8* IterNext_140CA1A40(u8* self, IterState* state);
extern "C" bool TraceFilterCheck_140C412D0(u8* ent, u8* a2, u8* a3, s32 a4, s32 a5);
extern "C" void SetEntEffects_140B59DB0(u8* self, u32 mask);
extern "C" void SetNextThink_140B5CEC0(u8* self, float time, const char* ctx);
extern "C" void DrawBoxOverlay_140B77BC0(u8* mins, u8* maxs, float duration, bool bDepth, float alpha);
extern "C" void SaveCtxEnter_140BCF270(u8* buf, u8* self);
extern "C" void SaveCtxLeave_140BCF3D0(u8* buf);
extern "C" void EntThinkHelper_140B44880(u8* self, float val, bool bFlag);
extern "C" void SubStructInit_140D8EAF0(u8* p);
extern "C" void TriggerLookBaseA_140CFA810(u8* self);
extern "C" void TriggerLookBaseB_140E271F0(u8* self);
extern "C" void TriggerLookThink_140E298C0(u8* self);
extern "C" void SpriteOrientedDisable_140C32590(u8* self);
extern "C" bool LookupTargetEnt_1410586E0(u8* self, u8** outEnt);
extern "C" void SetBodyMode_140B72690(u8* comp, s32 mode);
extern "C" void UnlinkFromOwner_141055B50(u8* list, u8* self);
extern "C" void EntListStepA_140D64860(u8* ent);
extern "C" void EntListStepB_140D649B0(u8* ent);
extern "C" void NotifyVecChanged_140B5DFD0(u8* self, s32 mode);
extern "C" void ApplyVec_140D02180(u8* self, const Vector* v);
extern "C" u8* FindPlayerClass_140FB3590(const char* name);
extern "C" void Msg_140464C60(const char* fmt, ...);

static inline void MarkEdictStateChanged(u8* self)
{
    s16 edict = *reinterpret_cast<s16*>(self + 0x58);
    if (edict != -1)
    {
        u8* edicts = gpGlobals_14D4EC368->m_pEdicts;
        _InterlockedOr16(reinterpret_cast<volatile short*>(edicts + 0x40 + static_cast<s64>(edict) * 2), 0x200);
    }
}
} // namespace AgS2EBatch3

// @decomp va=0x140d5ad90 symbol=CServerGameEnts_FreeContainingEntity_140D5AD90 status=cleaned name=CServerGameEnts::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CServerGameEnts_FreeContainingEntity_140D5AD90(u8* self, s16 edictIdx)
{
    (void)self;
    if (edictIdx == -1)
        return;
    s64 idx = static_cast<s64>(edictIdx);
    u8* edicts = AgS2EBatch3::gpGlobals_14D4EC368->m_pEdicts;
    u8* ent = *reinterpret_cast<u8**>(edicts + 0x3c040 + idx * 8);
    if (ent)
    {
        *reinterpret_cast<u8**>(edicts + 0x3c040 + idx * 8) = nullptr;
        *reinterpret_cast<u16*>(edicts + 0x40 + idx * 2) = 0;
        AgS2EBatch3::EntUnlinkA_140BCC620(ent);
        AgS2EBatch3::EntUnlinkB_140BCCB00(ent);
        AgS2EBatch3::EntFree_140E37170(ent);
    }
}


namespace AgS2EBatch4
{
struct Vector
{
    float x;
    float y;
    float z;
};

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;  // +0x10
    u8 pad14[0x64];
    u8* m_pEdicts;      // +0x78
};

struct CEntInfo48
{
    u8* m_pEntity;      // +0x00
    s32 m_SerialNumber; // +0x08
    u8 pad0C[0x24];
};
static_assert(sizeof(CEntInfo48) == 0x30, "CEntInfo48 stride");

struct WeaponFieldResult
{
    const char* pszValue; // +0x00
    u8 pad08[0x06];
    u16 type;             // +0x0e
};
static_assert(sizeof(WeaponFieldResult) == 0x10, "WeaponFieldResult size");

struct FreeListNode
{
    u32 pad00;
    u16 prev;           // +0x04
    u16 next;           // +0x06
};
static_assert(sizeof(FreeListNode) == 0x08, "FreeListNode stride");

struct UtlVectorU32
{
    u32* pMem;          // +0x00
    s64 nAlloc;         // +0x08
    u64 pad10;
    s32 nCount;         // +0x18
    u32 pad1C;
};

struct NotifyEntry
{
    u8* pA;             // +0x00
    u8* pB;             // +0x08
};
static_assert(sizeof(NotifyEntry) == 0x10, "NotifyEntry stride");

struct EntSlot48
{
    u8 pad00[0x04];
    u32 flags;          // +0x04
    u8 pad08[0x10];
    s32 id;             // +0x18
    u8 pad1C[0x14];
};
static_assert(sizeof(EntSlot48) == 0x30, "EntSlot48 stride");

extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" CEntInfo48 g_EntList_14241F1A8[];
extern "C" u8* g_pModelInfo_14D4EC360;
extern "C" u8* g_pEngineServer_14D4EC388;
extern "C" u8* g_pConVarHeli_14241D1C8;
extern "C" u8* g_pRandomStream_14241D000[];
extern "C" u8* g_pHeliTable_165E4B850;
extern "C" u8* g_pAllocator_14D40B538;
struct NetVarEntry
{
    u8 pad00[0x0c];
    s32 type;           // +0x0c
    s32 offset;         // +0x10
    u8 pad14[0x0c];
};
static_assert(sizeof(NetVarEntry) == 0x20, "NetVarEntry stride");

extern "C" NetVarEntry g_NetVarTable_169509820[];
extern "C" u8* g_pNetVarOwner_1695075E8;
extern "C" s32 g_nGlobalListA_1423A2F38;
extern "C" u8** g_ppGlobalListA_1423A2F20;
extern "C" s32 g_nGlobalListB_165D2CC28;
extern "C" u8** g_ppGlobalListB_165D2CC10;
extern "C" u16 g_WaypointId_141725748;
extern "C" u16 g_TaskType_14172A654;
extern "C" u8 g_WaypointArgA_142895798[];
extern "C" u8 g_TasklistArgB_142896CE8[];
extern "C" UtlVectorU32 g_HandleVec_165C55770;
extern "C" const char* g_PrefNames_14131B670[];
extern "C" const char* g_PrefNamesEnd_14131B690[];
extern "C" u8* g_pDtorVTable_140D03D60[];
extern "C" u8 g_VariantCtx_1423A29D0[];
extern "C" const char g_EmptyStr_141324120[];

extern "C" void EntityRemove_140E37010(u8* ent);
extern "C" void SetNextThink_140B5CEC0(u8* self, float time, const char* ctx);
extern "C" void QueryWeaponField_140C47E90(WeaponFieldResult* out, const char* weapon, const char* mod, const char* field);
extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" u8* FindInventoryWeapon_140B544E0(u8* inv, const char* name);
extern "C" u8* GetWaypointMgr_140E36520();
extern "C" void RegisterWaypoint_140D37B30(u8* mgr, u8* ent);
extern "C" u8* PostWaypoint_14119FA5C(u8* ent, s32 a2, u8* a3, u8* a4, s32 a5);
extern "C" void TasklistPostInit_140E39180(u8* ent);
extern "C" void BuildEventCtx_140C37840(u8* ctx);
extern "C" void FireEventCtx_140DF2DB0(u8* self, u8* target, u8* ctx);
extern "C" void InitAnimData_140B4F170(u8* self);
extern "C" s32 FindAnimIndex_1401D7070(u8* data, const char* name);
extern "C" bool LookupTargetEnt_1410586E0(u8* self, u8** outEnt);
extern "C" void SetBodyFlag_140B72A90(u8* comp, u32 val);
extern "C" void UnlinkFromOwner_141055B50(u8* list, u8* self);
extern "C" void UpdateEntBounds_140D00790(u8* ent);
extern "C" void DrawBoxDebug_140E03E70(u8* mins, float dur, float dist);
extern "C" void AmmoPoolSetInternal_140BE84D0(u8* self, s32 type, s32 count);
extern "C" float Atan2Fast_1402FE780(const float* yx);
extern "C" u8* CreateAllocator_140462930();
extern "C" void AllocObjInit_1401B4BE0(u8* obj, s32 a2, s32 a3, s32 a4);
extern "C" void NotifyTarget_14101E1E0(u8* ent);
extern "C" void HandleVecRegister_140D36CF0(u8* ent, u8* ent2);
extern "C" void HandleVecGrow_1401E9C50(UtlVectorU32* vec, s64 needed);
extern "C" u8* GetBaseEntity_140B5E5F0(u8* ent);
extern "C" bool LookupNetVar_140C197B0(const char* name, s32* outIdx);
extern "C" bool TraceFilterCheck_140C412D0(u8* ent, u8* a2, u8* a3, s32 a4, s32 a5);
extern "C" void MeleeVfuncBase_140E99090(u8* self, bool bFlag);
extern "C" const char* GetEntityDebugName_140B61E30(u8* ent);
extern "C" void BaseEntDtor_140CE49C0(u8* self);
extern "C" u8* ResolveVariantTarget_141056980(u8* self, u8* variant, u8* ctx);
extern "C" void ApplyVariantInt_140D0B950(u8* target, s32 val);
} // namespace AgS2EBatch4

// @decomp va=0x140d37db0 symbol=CNotifyList_RemovePair_140D37DB0 status=cleaned name=CNotifyList::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CNotifyList_RemovePair_140D37DB0(u8* self, u8* pA, u8* pB)
{
    for (s32 i = *reinterpret_cast<s32*>(self + 0x28) - 1; i >= 0; --i)
    {
        auto* arr = *reinterpret_cast<AgS2EBatch4::NotifyEntry**>(self + 0x10);
        if (arr[i].pA == pA && arr[i].pB == pB)
        {
            s32 n = *reinterpret_cast<s32*>(self + 0x28);
            if (n > 0)
            {
                if (i != n - 1)
                {
                    arr[i] = arr[n - 1];
                    n = *reinterpret_cast<s32*>(self + 0x28);
                }
                *reinterpret_cast<s32*>(self + 0x28) = n - 1;
            }
        }
    }
}

// @decomp va=0x140d7e1e0 symbol=CTraceFilterPushFinal_ShouldHitEntity_140D7E1E0 status=cleaned name=CTraceFilterPushFinal::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CTraceFilterPushFinal_ShouldHitEntity_140D7E1E0(u8* self, u8* ent, s32 contentsMask)
{
    if (*reinterpret_cast<u8*>(ent + 0x308) == 7)
    {
        u8* phys = *reinterpret_cast<u8**>(ent + 0x3b8);
        if (phys && (*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(phys) + 0x38))(phys))
            return false;
    }
    return AgS2EBatch4::TraceFilterCheck_140C412D0(
        ent,
        *reinterpret_cast<u8**>(self + 0x10),
        *reinterpret_cast<u8**>(self + 0x18),
        contentsMask,
        *reinterpret_cast<s32*>(self + 0x20));
}


namespace AgS2EBatch6
{
struct Vector
{
    float x;
    float y;
    float z;
};

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;  // +0x10
    u8 pad14[0x64];
    u8* m_pEdicts;      // +0x78
};

struct CEntInfo48
{
    u8* m_pEntity;      // +0x00
    s32 m_SerialNumber; // +0x08
    u8 pad0C[0x24];
};
static_assert(sizeof(CEntInfo48) == 0x30, "CEntInfo48 stride");

extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" CEntInfo48 g_EntList_14241F1A8[];
extern "C" u8* g_pEngineServer_14D4EC388;
extern "C" u8* g_pWorldEnt_14D4ECEF8;
extern "C" u8* g_pEventSystem_14D4EA680;
extern "C" u8* g_pEventTargetA_141729508;
extern "C" u8* g_pEventTargetB_141729528;
extern "C" u8 g_VariantCtx_1423A29D0[];
extern "C" u8 g_HeliArgA_142895798[];
extern "C" u8 g_HeliArgB_1428986B8[];
extern "C" u8* g_pStringPool_141724338;
extern "C" u8 g_SymTable_1657893A8[];
extern "C" u8 g_NamedList_165C4EEF0[];
extern "C" u8* g_pAllocator_14D40B538;
extern "C" const char g_EmptyStr_141324120[];

extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" void NotifyTarget_140F7ABF0(u8* target, s32 param);
extern "C" void SlotAction_140B6C460(u8* ent, s32 param);
extern "C" u64 GetEntityTag_140B5EB70(u8* self);
extern "C" void PostTimedEvent_140A1B090(u8* sys, u8* target, u64 zero, u64 tag, float fl);
extern "C" void PostEvent_141055BF0(u8* sys, u8* target, u8* payload, s32 count, u8* a5, u8* a6);
extern "C" void SendNetFloat_140DC5410(u8* self);
extern "C" s32 Stricmp_140466D30(const char* a, const char* b);
extern "C" bool IsClassMatch_140CE36B0(const char* expected, const char* actual);
extern "C" bool KeyValueBase_140B5B2E0(u8* self, const char* key, const char* val);
extern "C" void UnlinkFromOwner_141055B50(u8* list, u8* self);
extern "C" bool LookupTargetEnt_1410586E0(u8* self, u8** outEnt);
extern "C" void UpdateEntBounds_140D00790(u8* ent);
extern "C" bool CheckBoundsFlag_140BFD500(u8* ent, u8* bounds, s32 zero);
extern "C" void ReportBoolResult_141061CD0(u8* self, s32 result);
extern "C" void ReportStrResult_141061B50(u8* self, const char* str, s32 len);
extern "C" bool CheckVecProbe_140EBA610(u8* self, u8* a2, const Vector* pos);
extern "C" u8* ResolveVariantTarget_141056980(u8* self, u8* variant, u8* ctx);
extern "C" void ApplyVariantInt_140BE7E40(u8* target, u8* ent, s32 zero, s32 val);
extern "C" void SetTargetEnt_140B38440(u8* self, u8* ent);
extern "C" u8* FindEntityByClassname_140D37170(u8* self, u8* start, const char* classname);
extern "C" u8* FindEntityByName_140D37240(u8* self, u8* start, const char* name, u8* a4, u64 a5, u64 a6);
extern "C" u8* PostSpawnHeli_14119FA5C(u8* ent, s32 a2, u8* a3, u8* a4, s32 a5);
extern "C" void HeliAttach_140CB1490(u8* self, u8* ent);
extern "C" const char* VariantToString_140C947A0(u8* variant);
extern "C" float ComputePlayerVal4_140872630(float a, float b, float c, float d, u8* ptr, bool flag);
extern "C" bool TraceFilterProjectileBase_140C41890(u8* self, u8* ent, s32 mask);
extern "C" void FreeListRemoveAll_140C8DB80(u8* list);
extern "C" u8* CreateAllocator_140462930();
extern "C" const char* InternString_14047BDA0(u8* pool, const char* str);
extern "C" u8* NamedListFind_140CA3550(u8* self, const char* name);
extern "C" void NamedListAdd_140CA35C0(u8* list, const char* name);
extern "C" void ApplyTargetVec_140DB85C0(u8* target, const Vector* vec);
extern "C" void WeaponHelperA_140CFC820(u8* weapon, s32 team);
extern "C" void WeaponHelperB_141000CA0(u8* weapon, u8* owner, u8 flag);

static inline void MarkEdictStateChanged(u8* self)
{
    s16 edict = *reinterpret_cast<s16*>(self + 0x58);
    if (edict != -1)
    {
        u8* edicts = gpGlobals_14D4EC368->m_pEdicts;
        _InterlockedOr16(reinterpret_cast<volatile short*>(edicts + 0x40 + static_cast<s64>(edict) * 2), 0x200);
    }
}
} // namespace AgS2EBatch6

// @decomp va=0x140d5f970 symbol=CServerGameClients_CountSpectators_140D5F970 status=cleaned name=CServerGameClients::vfunc_19 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CServerGameClients_CountSpectators_140D5F970(u8* self)
{
    (void)self;
    s32 count = 0;
    for (s32 i = 0; ; ++i)
    {
        u8* eng = AgS2EBatch6::g_pEngineServer_14D4EC388;
        s32 maxClients = (*reinterpret_cast<s32 (**)(u8*)>(*reinterpret_cast<u8**>(eng) + 0x160))(eng);
        if (i >= maxClients)
            break;
        s16 idx = static_cast<s16>(i);
        if (idx != -2)
        {
            u8* edicts = AgS2EBatch6::gpGlobals_14D4EC368->m_pEdicts;
            u8* ent = *reinterpret_cast<u8**>(edicts + 0x3c048 + static_cast<s64>(idx) * 8);
            if (ent && (*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x2e8))(ent) &&
                *reinterpret_cast<s32*>(ent + 0x6280) != 0)
            {
                ++count;
            }
        }
    }
    return count;
}


namespace AgS2EBatch7
{
struct Vector
{
    float x;
    float y;
    float z;
};

struct Matrix3x4
{
    float m[3][4];
};

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;  // +0x10
    u8 pad14[0x64];
    u8* m_pEdicts;      // +0x78
};

struct CEntInfo48
{
    u8* m_pEntity;      // +0x00
    s32 m_SerialNumber; // +0x08
    u8 pad0C[0x24];
};
static_assert(sizeof(CEntInfo48) == 0x30, "CEntInfo48 stride");

struct ExceptionSlot
{
    const char* a;
    const char* b;
    const char* c;
};
static_assert(sizeof(ExceptionSlot) == 0x18, "ExceptionSlot stride");

struct RandomStream
{
    u8** vtbl;
};

struct NamePair
{
    const char* a;
    const char* b;
};

extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" CEntInfo48 g_EntList_14241F1A8[];
extern "C" u8* g_pModelInfo_14D4EC360;
extern "C" u8* g_pEngineServer_14D4EC388;
extern "C" u8 g_AllowPrecache_14D4E6F1B;
extern "C" u8* g_pServerFlags_14231B898;
extern "C" u32 g_ServerThreadId_1641E443C;
extern "C" s32 g_HealResourceCount_14D4EBF14;
extern "C" RandomStream g_Random_14241D000;
extern "C" u8* g_pPlayerTable_165E4B850;
extern "C" u32 g_HealthOffset_1423868A8;
extern "C" u8 g_HeliArgA_142895798[];
extern "C" u8 g_HeliArgB_1428986B8[];
extern "C" u8 g_ClassSymTable_1657893A8[];
extern "C" const char* g_TeamClassNames_1694FE798[4];
extern "C" const char g_EmptyStr_141324120[];
extern "C" u8 g_ScriptEntMap_1427AA4A8[];
extern "C" u16 g_ScriptMapCache_141725748;
extern "C" u8* g_pScriptNetDataGlobal_1695075E8;
extern "C" u8* g_pScriptVM_14D4EA680;
extern "C" u8* g_pClientVM_14D4D9700;
extern "C" u8 g_LightActive_14D4EBF4E;
extern "C" u8 g_LightDirty_14D4EBF4F;
extern "C" u8* g_pLightMgr_14D4ECBD0;
extern "C" float g_LightPos_16953AEC0[3];
extern "C" s32 g_ExceptionCount_14D4ECBA8;
extern "C" ExceptionSlot g_Exceptions_14D4EC4E0[64];
extern "C" u8 g_ExceptionPool_14241E5B0[];
extern "C" float g_DefaultDir_167215060[3];
extern "C" float g_CachedAim_16A321F78[3];

extern "C" u8 g_Vtbl_140B37EF0[];
extern "C" u8 g_Vtbl_140D03D60[];
extern "C" u8 g_Callback_140B388E0[];
extern "C" u8 g_FilterCb_140CA8820[];

extern "C" u32 __stdcall GetCurrentThreadId_141296978();

extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" void InitModel_140B4F170(u8* self);
extern "C" void RegisterModelCb_140B405D0(s32 flag, u8* cb, u8* data, s32 param, u8 bZero, u64 uZero, s32 iZero, s32 tag);
extern "C" bool CheckSlot_140DBD2B0(u8* self, u8* ent, u8 flag, s32 zero);
extern "C" void ApplySlot_140DBCDD0(u8* self, u8* ent);
extern "C" void UpdateSlot_140DBD0C0(u8* self);
extern "C" bool IsValidObj_14033D9C0(u8* obj);
extern "C" s32 GetObjCount_14033DD60(u8* obj);
extern "C" s32* GetObjEntry_14033DD80(u8* obj, s32 idx);
extern "C" s32 Stricmp_140466D30(const char* a, const char* b);
extern "C" void BaseCtor_140E269A0(u8* self);
extern "C" bool LookupTargetEnt_1410586E0(u8* self, u8** outEnt);
extern "C" void UnlinkFromOwner_141055B50(u8* list, u8* self);
extern "C" void UpdateEntBounds_140D00790(u8* ent);
extern "C" void SpriteBaseSpawn_140C31A90(u8* self);
extern "C" float Floorf_141201848(float x);
extern "C" void SetAbsAngles_140D018F0(u8* self, const Vector* ang);
extern "C" s32 AddHealResourceInternal_140D0B330(u8* ent, float a, float b, float c, u64 d, u64 e);
extern "C" void SetLaserTexture_140B61940(u8* self, s32 modelIdx);
extern "C" s32 CheckCond_140ED9040(u8* self);
extern "C" u8* FindEntityByName_140D37240(u8* self, u8* start, const char* name, u8* a4, u64 a5, u64 a6);
extern "C" void VehicleSetModel_140B61AB0(u8* self, const char* modelName);
extern "C" void VehicleInitSub_140B72690(u8* sub, s32 val);
extern "C" void VehicleRegister_140E5BD80(u8* self, u8** ppSelf);
extern "C" u8* PostSpawnHeli_14119FA5C(u8* ent, s32 a2, u8* a3, u8* a4, s32 a5);
extern "C" void HeliSetTarget_140CB12F0(u8* self, u8* ent);
extern "C" void PostPrecacheModel_140CFD4C0(s32 modelIdx);
extern "C" void EnableFlag22_140DE3350(u8* self, u8* same);
extern "C" void DisableFlag22_140DE34A0(u8* self, u8* same);
extern "C" const char* LookupSym_14047BD30(u8* tbl, const char* name);
extern "C" s32 GetPlayerSlotVal_140C61570(s32 entIdxMinus1);
extern "C" void ReportBoolResult_141061CD0(u8* self, s32 result);
extern "C" void MatrixInvert_14042B730(const Matrix3x4* in, Matrix3x4* out);
extern "C" void MatrixConcat_14042BF70(const Matrix3x4* a, const Matrix3x4* b, Matrix3x4* out);
extern "C" void StopSound_140CFA4A0(u8* self, s32 chan, u8* pZero);
extern "C" void ExitSpectatorUI_140DBCB00(u8* self, s32 zero);
extern "C" void HidePanel_140DBB8E0(u8* self, const char* panelName);
extern "C" void MapFind_140480190(u8* map, u16* outIdx, u8* key);
extern "C" void MapInsert_140480280(u8* map, u16* outIdx, u8* key);
extern "C" u8* GetScriptEntTable_140E36520();
extern "C" void ScriptBindHelper_140D37B30(u8* ent, u8* ent2);
extern "C" void ScriptUnbind_140E37170(u8* ent);
extern "C" u8* ResolveHandleObj_140FD89F0(u8* ent);
extern "C" void BaseReset_140CFA810(u8* self);
extern "C" void ResetSlotA_140B43590(u8* self, s32 idx);
extern "C" void ResetSlotB_140B43F00(u8* self, s32 idx);
extern "C" s32 FmtBuf_14047CBE0(char* dst, s64 maxLen, const char* fmt, ...);
extern "C" void ClearSub_140F63C90(u8* sub);
extern "C" void ResetAnim_140B5CEC0(u8* self, float fl, s32 zero);
extern "C" void LightDetach_140E37010(u8* sub);
extern "C" void LightMgrNotify_140D46650(u8* mgr);
extern "C" const char* InternString_14047BDA0(u8* pool, const char* str);
extern "C" void ScriptNetDataInit_140C181B0(u8* ent, s32 a, s32 b);
extern "C" void RunScriptCallback_1410559F0(u8* vm, const char* name);
extern "C" void QueryCone_140CAA6F0(u8* self, u8* cb, u8* a3, float a4, float dist, s32 count, u8* a7);
extern "C" void WeaponHelperA_140CFC820(u8* weapon, s32 team);
extern "C" void WeaponHelperB_141000CA0(u8* weapon, u8* owner, u8 flag);
extern "C" void WeaponHelperC_14101E1E0(u8* weapon);
extern "C" void SetLocalVel_140CD8070(u8* self, const Vector* vel);

static __forceinline void MarkEdictStateChanged(u8* self)
{
    s16 edict = *reinterpret_cast<s16*>(self + 0x58);
    if (edict != -1)
    {
        u8* edicts = gpGlobals_14D4EC368->m_pEdicts;
        _InterlockedOr16(reinterpret_cast<volatile short*>(edicts + 0x40 + static_cast<s64>(edict) * 2), 0x200);
    }
}

static inline u8* ResolveHandle(u32 handle)
{
    if (handle == 0xFFFFFFFFu)
        return nullptr;
    const CEntInfo48* info = &g_EntList_14241F1A8[static_cast<u16>(handle)];
    if (info->m_SerialNumber != static_cast<s32>(handle >> 16))
        return nullptr;
    return info->m_pEntity;
}

static inline s32 GetEntIndex(u8* ent)
{
    s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
    return (idx == -1) ? 0 : static_cast<s32>(idx);
}
} // namespace AgS2EBatch7

// @decomp va=0x140d56a80 symbol=AllocExceptionSlot_140D56A80 status=cleaned name=sub_140d56a80 subsys=server_and_world
extern "C" DECOMP_NOINLINE void AllocExceptionSlot_140D56A80(const char* a, const char* b, const char* c)
{
    s32 count = AgS2EBatch7::g_ExceptionCount_14D4ECBA8;
    if (count != 64)
    {
        AgS2EBatch7::ExceptionSlot* slot = &AgS2EBatch7::g_Exceptions_14D4EC4E0[AgS2EBatch7::g_ExceptionCount_14D4ECBA8++];
        slot->a = AgS2EBatch7::InternString_14047BDA0(AgS2EBatch7::g_ExceptionPool_14241E5B0, a);
        slot->b = AgS2EBatch7::InternString_14047BDA0(AgS2EBatch7::g_ExceptionPool_14241E5B0, b);
        slot->c = AgS2EBatch7::InternString_14047BDA0(AgS2EBatch7::g_ExceptionPool_14241E5B0, c);
        return;
    }
    AgS2EBatch7::Warning_1408DDB70("Unable to allocate exception.");
}


namespace AgS2EBatch8
{
struct Vector
{
    float x;
    float y;
    float z;
};

struct Quaternion
{
    float x;
    float y;
    float z;
    float w;
};

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;    // +0x10
    u8 pad14[0x14];
    float m_flFrameTime;  // +0x28
    u8 pad2C[0x4c];
    u8* m_pEdicts;        // +0x78
};

struct CEntInfo48
{
    u8* m_pEntity;      // +0x00
    s32 m_SerialNumber; // +0x08
    u8 pad0C[0x24];
};
static_assert(sizeof(CEntInfo48) == 0x30, "CEntInfo48 stride");

struct NetVarEntry
{
    u8 pad00[0x0c];
    s32 type;           // +0x0c
    s32 offset;         // +0x10
    u8 pad14[0x0c];
};
static_assert(sizeof(NetVarEntry) == 0x20, "NetVarEntry stride");

struct SaveDataHolder
{
    u8 pad00[0x08];
    u8* pTarget;
};

struct VariantData
{
    u8 pad00[0x10];
    u8 payload[0x10];
};

extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" CEntInfo48 g_EntList_14241F1A8[];
extern "C" u8* g_pModelInfo_14D4EC360;
extern "C" u8* g_pEngineServer_14D4EC388;
extern "C" u8 g_AllowPrecache_14D4E6F1B;
extern "C" u8* g_pServerFlags_14231B898;
extern "C" u32 g_ServerThreadId_1641E443C;
extern "C" u8* g_pPlayerTable_165E4B850;
extern "C" u32 g_PlayerFloatOff_142386EB8;
extern "C" u8* g_pIntervalCfg_1423A3978;
extern "C" u8* g_pDebugOverlay_14D4ECC50;
extern "C" u8 g_HeliArgA_142895798[];
extern "C" u8 g_HeliArgB_1428986B8[];
extern "C" u8 g_VariantCtx_1423A29D0[];
extern "C" u8 g_SymTable_1657893A8[];
extern "C" u16 g_ScriptMapCache_141725748;
extern "C" NetVarEntry g_NetVarTable_169509820[];
struct ETableDesc
{
    u64 a;
    u32 b;
};

extern "C" ETableDesc g_ETableTypeDesc_141726B60;
extern "C" const char g_EmptyStr_141324120[];
extern "C" u8 g_ParticleFlag_14D4EBF4D;
extern "C" u8* g_pParticleSystem_14D4ECBF8;

extern "C" u32 __stdcall GetCurrentThreadId_141296978();

extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" s32 Stricmp_140466D30(const char* a, const char* b);
extern "C" const char* InternString_14047BDA0(u8* tbl, const char* str);
extern "C" void UpdateEntBounds_140D00790(u8* ent);
extern "C" void InitModel_140B4F170(u8* self);
extern "C" s32 LookupAttachment_1401D7130(u8* studio, const char* name);
extern "C" void GetAttachment_140CC72D0(u8* self, s32 idx, Vector* outOrg, Vector* outAng);
extern "C" u8* GetMoveParent_140FEA100(u8* self);
extern "C" Vector* GetFallbackVec_14088D090(Vector* out);
extern "C" void StateStepA_140CA26D0(u8* self, s32 val);
extern "C" void StateStepB_140CA2B10(u8* self, s32 val);
extern "C" void StateStepC_140CA2ED0(u8* self, float fl);
extern "C" void TailUpdate_140E88480(u8* sub);
extern "C" void PostPrecacheModel_140CFD4C0(s32 modelIdx);
extern "C" s32 PrecacheModel_140CFDCC0(const char* name);
extern "C" bool CheckSelfObs_140BCBC00(u8* self);
extern "C" void ObsClear_140DD4540(u8* self, u8* target, u8 flag);
extern "C" void ObsSetTargetRaw_140DBCDD0(u8* self, u8* target);
extern "C" bool Player_TryAssignSlot_140DBCEB0(u8* self, u8* ent, u8 force);
extern "C" const char* EntGetDebugName_140B61E30(u8* ent);
extern "C" void BaseTouch_140CF8940(u8* self, u8* other, u8* trace);
extern "C" const char* VariantToString_140C947A0(u8* variant);
extern "C" void FireOutput_140D0D140(u8* output, u8* variant, u8* activator, u8* caller, float delay);
extern "C" void QuatMult_14042E2F0(const Quaternion* a, const Quaternion* b, Quaternion* out);
extern "C" u8* IterFirst_140F02250(u8* map, u64* state);
extern "C" u8* IterNext_140F02310(u8* map, u64* state);
extern "C" void NotifyHandle_140E94180(u8* target, u8* ent, u8* a3, s32 size, u8* self);
extern "C" void SetTableCount_140BD4330(u8* tbl, s32 count);
extern "C" u8* GetScriptEntTable_140E36520();
extern "C" void SetAbsOrigin_140D01340(u8* ent, const Vector* origin);
extern "C" void SetAbsAngles_140D018F0(u8* ent, const Vector* angles);
extern "C" void ScriptBindHelper_140D37B30(u8* entry, u8* ent);
extern "C" s32 LookupNetVar_140B62790(u8* self, const char* name);
extern "C" bool LookupTargetEnt_1410586E0(u8* self, u8** outEnt);
extern "C" void UnlinkFromOwner_141055B50(u8* list, u8* self);
extern "C" void ReportBoolResult_141061CD0(u8* self, s32 result);
extern "C" void ReportStrResult_141061A50(u8* self, const char* str, s32 len);
extern "C" void SetNextThink_140B5CEC0(u8* self, float time, s32 zero);
extern "C" void BlockSetAlloc_140C8F810(u8* vec, s32 zero, s32 count);
extern "C" void Strncpy_1411BD6D0(char* dst, const char* src, s64 count);
extern "C" void ScaleVecApply_140D63820(u8* self, const Vector* v);
extern "C" void PathTrackBaseSpawn_140CE57B0(u8* self);
extern "C" void PhysBoxBaseVfunc_140D4BE50(u8* self, s32 a2, u8* a3);
extern "C" void PhysBoxTrigger_140D8BAC0(u8* self);
extern "C" u8* ResolveHandleObj_140FD89F0(u8* ent);
extern "C" void VecClampA_140D043B0(u8* self, Vector* v);
extern "C" void VecClampB_140D04470(Vector* v);
extern "C" void NotifyVecChanged_140B5DFD0(u8* self, s32 flag);
extern "C" void SetVecA_140D02180(u8* self, const Vector* v);
extern "C" void SetVecB_140D02300(u8* self, const Vector* v);
extern "C" u8* FindEntityByName_140D37240(u8* self, u8* start, const char* name, u8* a4, u64 a5, u64 a6);
extern "C" u8* PostSpawnHeli_14119FA5C(u8* ent, s32 a2, u8* a3, u8* a4, s32 a5);
extern "C" void HeliAttach_140CB1490(u8* self, u8* ent);
extern "C" u8* ResolveVariantTarget_141056980(u8* self, u8* variant, u8* ctx);
extern "C" s32 HandleListFind_140C7C040(u8* list, const u32* pHandle);
extern "C" bool CheckDebugMode_140D306B0(u8* mgr, const char* name, s32 bits);
extern "C" u8* NextMatchingEnt_140D304C0(u8* mgr, const char* name, u8* prev);
extern "C" s32 LookupParticleEffect_140E00CF0(const char* modelName);

static __forceinline void MarkEdictStateChanged(u8* self)
{
    s16 edict = *reinterpret_cast<s16*>(self + 0x58);
    if (edict != -1)
    {
        u8* edicts = gpGlobals_14D4EC368->m_pEdicts;
        _InterlockedOr16(reinterpret_cast<volatile short*>(edicts + 0x40 + static_cast<s64>(edict) * 2), 0x200);
    }
}

static __forceinline u8* ResolveHandle(u32 handle)
{
    if (handle == 0xFFFFFFFFu)
        return nullptr;
    const CEntInfo48* info = &g_EntList_14241F1A8[static_cast<u16>(handle)];
    if (info->m_SerialNumber != static_cast<s32>(handle >> 16))
        return nullptr;
    return info->m_pEntity;
}
} // namespace AgS2EBatch8

// @decomp va=0x140c11390 symbol=CEntitySaveRestoreBlockHandler_RestoreTable_140C11390 status=cleaned name=CEntitySaveRestoreBlockHandler::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CEntitySaveRestoreBlockHandler_RestoreTable_140C11390(u8* self, u8* restore)
{
    (void)self;
    u8* tbl = (*reinterpret_cast<u8* (**)(u8*)>(*reinterpret_cast<u8**>(restore) + 0x170))(restore);
    s32 count;
    (*reinterpret_cast<void (**)(u8*, s32*, s32, s32)>(*reinterpret_cast<u8**>(restore) + 0x78))(restore, &count, 1, 0);
    AgS2EBatch8::SetTableCount_140BD4330(tbl, count);
    for (s32 i = 0; i < *reinterpret_cast<s32*>(tbl + 0x780); ++i)
    {
        (*reinterpret_cast<void (**)(u8*, const char*, u8*, s32, u64, u32)>(*reinterpret_cast<u8**>(restore) + 0x18))(
            restore, "ETABLE", tbl + 0x788 + static_cast<s64>(i) * 0x48, 0,
            AgS2EBatch8::g_ETableTypeDesc_141726B60.a, AgS2EBatch8::g_ETableTypeDesc_141726B60.b);
    }
}

// @decomp va=0x140c112b0 symbol=CEntitySaveRestoreBlockHandler_SaveTable_140C112B0 status=cleaned name=CEntitySaveRestoreBlockHandler::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CEntitySaveRestoreBlockHandler_SaveTable_140C112B0(u8* self, u8* save)
{
    (void)self;
    u8* tbl = (*reinterpret_cast<u8* (**)(u8*)>(*reinterpret_cast<u8**>(save) + 0x1b0))(save);
    s32 count = *reinterpret_cast<s32*>(tbl + 0x780);
    (*reinterpret_cast<void (**)(u8*, s32*, s32)>(*reinterpret_cast<u8**>(save) + 0x60))(save, &count, 1);
    for (s32 i = 0; i < count; ++i)
    {
        (*reinterpret_cast<void (**)(u8*, const char*, u8*, const void*, u64, u32)>(*reinterpret_cast<u8**>(save) + 0x28))(
            save, "ETABLE", tbl + 0x788 + static_cast<s64>(i) * 0x48, &AgS2EBatch8::g_ETableTypeDesc_141726B60,
            AgS2EBatch8::g_ETableTypeDesc_141726B60.a, AgS2EBatch8::g_ETableTypeDesc_141726B60.b);
    }
}

// @decomp va=0x140d309f0 symbol=UTIL_SetDebugBits_140D309F0 status=cleaned name=UTIL_SetDebugBits subsys=server_and_world
extern "C" DECOMP_NOINLINE void UTIL_SetDebugBits_140D309F0(u8* mgr, const char* name, u32 bits)
{
    bool bRemove = AgS2EBatch8::CheckDebugMode_140D306B0(mgr, name, static_cast<s32>(bits));
    u8* ent = AgS2EBatch8::NextMatchingEnt_140D304C0(mgr, name, nullptr);
    if (bRemove)
    {
        while (ent != nullptr)
        {
            u32 cur = *reinterpret_cast<u32*>(ent + 0x5e0);
            if ((cur & bits) != 0)
                *reinterpret_cast<u32*>(ent + 0x5e0) = cur & ~bits;
            ent = AgS2EBatch8::NextMatchingEnt_140D304C0(mgr, name, ent);
        }
    }
    else
    {
        while (ent != nullptr)
        {
            u32 cur = *reinterpret_cast<u32*>(ent + 0x5e0);
            if ((~cur & bits) != 0)
                *reinterpret_cast<u32*>(ent + 0x5e0) = cur | bits;
            ent = AgS2EBatch8::NextMatchingEnt_140D304C0(mgr, name, ent);
        }
    }
}
} // namespace ag_u15

// --- Merged from sv_world_ops_24.cpp ---
namespace ag_u16 {
// Player state, spectator UI, weapon slots, team data, script arrays, and container ops.

namespace AgS2EBatch1
{
struct Vector
{
    float x;
    float y;
    float z;
};

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;  // +0x10
    u8 pad14[0x64];
    u8* m_pEdicts;      // +0x78
};

struct CEntInfo
{
    u8* m_pEntity;      // +0x00
    s32 m_SerialNumber; // +0x08
    s32 pad0C;
    u8* pad10;
    u8** m_ppHandleRef; // +0x18
};
static_assert(sizeof(CEntInfo) == 0x20, "CEntInfo stride");

struct CEntInfo48
{
    u8* m_pEntity;      // +0x00
    s32 m_SerialNumber; // +0x08
    u8 pad0C[0x24];
};
static_assert(sizeof(CEntInfo48) == 0x30, "CEntInfo48 stride");

struct TimeRangeSlot
{
    s32 id;             // +0x00
    float expireTime;   // +0x04
};
static_assert(sizeof(TimeRangeSlot) == 0x08, "TimeRangeSlot stride");

struct TetherEntry
{
    u8 pad00[0x14];
    float flExpire;     // +0x14
    u8 pad18[0x08];
    s32 id;             // +0x20
    u8 pad24[0x04];
};
static_assert(sizeof(TetherEntry) == 0x28, "TetherEntry stride");

struct TeamEntry
{
    u8 pad00[0xc88];
    float flValue;      // +0xc88
};

struct BaseHandle
{
    u32 val;
};

struct EntPtrBox
{
    u8* ptr;
};

struct SaveDataHolder
{
    u8 pad00[0x08];
    u8* pTarget;
};

struct ThinkData
{
    u8 pad00[0x0c];
    u32 flags;
};

struct EFlagsBits
{
    u32 b0_6 : 7;
    u32 b7 : 1;
    u32 rest : 24;
};

struct EntFlags230Bits
{
    u32 b0_10 : 11;
    u32 b11 : 1;
    u32 rest : 20;
};

struct NetVarU32_234
{
    u32 val;
    void Set(u32 v)
    {
        if (val != v)
        {
            u8* ent = reinterpret_cast<u8*>(this) - 0x234;
            (*reinterpret_cast<void (**)(u8*, u32*)>(*reinterpret_cast<u8**>(ent) + 0x6f8))(ent, &val);
            val = v;
        }
    }
};

struct NetVarFloat_210
{
    float val;
    void Set(float v)
    {
        if (val != v)
        {
            u8* ent = reinterpret_cast<u8*>(this) - 0x210;
            (*reinterpret_cast<void (**)(u8*, float*)>(*reinterpret_cast<u8**>(ent)))(ent, &val);
            val = v;
        }
    }
};

extern "C" bool g_bCheckCache_168590DFA;
extern "C" u32 g_hLastTarget_1427BCBAC;
extern "C" u8 g_TargetContext_167215060[];
extern "C" u8* g_pColorCorrectionVTable_1414D92F8[];
extern "C" u8* g_pHeliTable_165E4B850;
extern "C" u8* g_pFeatureFlag_1427B9698;
extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" s32 g_nShutdownHandlers_142364E98;
extern "C" u8** g_ppShutdownHandlers_142364E80;
extern "C" CEntInfo48 g_EntList_14241F1A8[];
extern "C" CEntInfo48* g_pWorldEntInfo_14271F1A8;
extern "C" s32 g_nClientSlots_165C56478;
extern "C" u8** g_ppClientSlots_165C56460;
extern "C" u8* g_pFilterTargetClass_14D4ECBB0;
extern "C" u8* g_pEngineServer_14D4EC388;

extern "C" bool InitCheck_140C710A0();
extern "C" void ApplyTarget_140DE4FE0(u8* a1, u8* a2, u8* a3, u8* ctx, u8* ctx2, float fl);
extern "C" bool IsTargetProtected_140CC9EA0(u8* self);
extern "C" void ColorCorrectionDtorBase_140BBF470(u8* self);
extern "C" void MemFree_14117FCF0(void* ptr, size_t sz);
extern "C" void BaseCharacterInit_140CC9790(u8* self);
extern "C" bool EntityExtraCheck_140BF5890(u8* self);
extern "C" void StartThinkState_140C324A0(u8* self, s32 mode);
extern "C" void ThinkTick_140C322E0(u8* self);
extern "C" void SetNextThink_140B5CEC0(u8* self, float time, const char* ctx);
extern "C" void LightEnable_140C94D80(u8* self);
extern "C" void LightDisable_140C94E00(u8* self);
extern "C" void NotifyHandler_140EDB3F0(u8* self, u8* arg, s32 code);
extern "C" void RunShutdownHandler_140BCB8A8(u8* handler);
extern "C" bool CheckSlotActive_140B51F80(u8* slot);
extern "C" void HandleSlotEvent_140DC8600(u8* self, u8* slot, u8* arg);
extern "C" void VehiclePusherVisit_140E3EEB0(u8* owner, u8* ent, u8* state);
extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" u8* BoneFollowerFallback_140CF8940(u8* self);
extern "C" void AttachEntityData_140E389F0(u8* self, u8* data);
extern "C" void UnlinkFromOwner_141055B50(u8* list, u8* self);
extern "C" void UpdateEntBounds_140D00790(u8* ent);
extern "C" void PushableUse_140B5D850(u8* self, s32 type, u8* a3, u8* a4, u8* a5, u8 flag);
extern "C" bool SpectreCanHandle_140ED66E0(u8* self);
extern "C" s32 SpectreHandle_140ED8760(u8* self);
extern "C" void SpectreDefaultHandler_140EF3480(u8* self, u8* data);

static inline u8* LookupEntByHandle(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    CEntInfo48* info = &g_EntList_14241F1A8[h & 0xFFFFu];
    if (static_cast<u32>(info->m_SerialNumber) != (h >> 16))
        return nullptr;
    return info->m_pEntity;
}

static inline void MarkEdictStateChanged(u8* self)
{
    s16 edict = *reinterpret_cast<s16*>(self + 0x58);
    if (edict != -1)
    {
        u8* edicts = gpGlobals_14D4EC368->m_pEdicts;
        _InterlockedOr16(reinterpret_cast<volatile short*>(edicts + 0x40 + static_cast<s64>(edict) * 2), 0x200);
    }
}
} // namespace AgS2EBatch1

// @decomp va=0x140d10490 symbol=IntVec_RemoveAt_140D10490 status=cleaned name=sub_140d10490 subsys=server_and_world
extern "C" DECOMP_NOINLINE void IntVec_RemoveAt_140D10490(u8* self, s64 index)
{
    s64 count = *reinterpret_cast<s64*>(self + 0x40);
    s64 numToMove = count - index - 1;
    if (numToMove > 0)
    {
        u32* arr = reinterpret_cast<u32*>(self);
        memmove(&arr[index], &arr[index + 1], static_cast<size_t>(numToMove) * sizeof(u32));
        --(*reinterpret_cast<s64*>(self + 0x40));
    }
    else
    {
        *reinterpret_cast<s64*>(self + 0x40) = count - 1;
    }
}

// @decomp va=0x140e48fa0 symbol=Team_GetFloatValue_140E48FA0 status=cleaned name=sub_140e48fa0 subsys=server_and_world
extern "C" DECOMP_NOINLINE float Team_GetFloatValue_140E48FA0(s32 teamIdx)
{
    if (teamIdx >= 0 && teamIdx < AgS2EBatch1::g_nClientSlots_165C56478)
    {
        u8* team = AgS2EBatch1::g_ppClientSlots_165C56460[teamIdx];
        if (team)
            return *reinterpret_cast<float*>(team + 0xc88);
    }
    AgS2EBatch1::Warning_1408DDB70("Invalid team index %i", teamIdx);
    return 0.0f;
}


namespace AgS2EBatch2
{
struct Vector
{
    float x;
    float y;
    float z;
};

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;  // +0x10
    u8 pad14[0x64];
    u8* m_pEdicts;      // +0x78
};

struct CEntInfo48
{
    u8* m_pEntity;      // +0x00
    s32 m_SerialNumber; // +0x08
    u8 pad0C[0x24];
};
static_assert(sizeof(CEntInfo48) == 0x30, "CEntInfo48 stride");

struct SaveOpArg
{
    u8 pad00[0x14];
    s32 type;           // +0x14
};

struct EntityPair
{
    u8* pA;             // +0x00
    u8 pad08[0x18];
    u8 pad20[0x60];
    u8* pB;             // +0x80
};

struct EventVariant
{
    u8 pad00[0x10];
    union
    {
        u8* pPtr;
        u8 bVal;
        u32 uVal;
    };
    u8 pad18[0x0c];
    s32 type;           // +0x24
};

struct NetVarU32_234
{
    u32 val;
    void Set(u32 v)
    {
        if (val != v)
        {
            u8* ent = reinterpret_cast<u8*>(this) - 0x234;
            (*reinterpret_cast<void (**)(u8*, u32*)>(*reinterpret_cast<u8**>(ent) + 0x6f8))(ent, &val);
            val = v;
        }
    }
};

struct NetVarFloat_210
{
    float val;
    void Set(float v)
    {
        if (val != v)
        {
            u8* ent = reinterpret_cast<u8*>(this) - 0x210;
            (*reinterpret_cast<void (**)(u8*, float*)>(*reinterpret_cast<u8**>(ent)))(ent, &val);
            val = v;
        }
    }
};

extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" CEntInfo48 g_EntList_14241F1A8[];
extern "C" u8* g_pTraceEventTarget_1417292E8;
extern "C" u8* g_pEventSystem_14D4EA680;
extern "C" u8* g_pHeliTable_165E4B850;
extern "C" u8* g_pSurfaceCfg_141F25C38;
extern "C" u8* g_pStringTableMgr_141F105C0;
extern "C" u32 g_GlobalFlags_14D4ECF2C;
extern "C" bool g_bGlobalFlagSet_14D4ECF94;
extern "C" s32 g_nPairIndex_1423CAE08;
extern "C" u8* g_pPairArray_1423CADE8;
extern "C" u8 g_NetVarTable_169509820[];
extern "C" u8* g_pShakeMgr_14D4ECBF8;
extern "C" u8 g_DataBlock36_141725BC0[];
extern "C" u8 g_DataBlock52_141729030[];
extern "C" u8* g_pStringVTable_140C95670[];
extern "C" u8* g_pEntBaseVTable_140D03D60[];
extern "C" u8* g_pSoundscapeThink_140E0FF80;
extern "C" const char g_EmptyStr_141324120[];

extern "C" void EntityRemove_140E37010(u8* ent);
extern "C" void ThinkTickAlt_140C321B0(u8* self);
extern "C" void SetNextThink_140B5CEC0(u8* self, float time, const char* ctx);
extern "C" u8* GetSeqOwner_140B38A40(u8* self);
extern "C" s32 LookupSeq_140B41C30(u8* owner, s32 idx, u8 flag);
extern "C" s32 LookupAct_140B41910(u8* owner, s32 a2, s32 a3, s32* pFlag);
extern "C" void TriggerOutput_140D0D140(u8* self, u8* param, u8* activator, u8* caller, float delay);
extern "C" void TriggerOutputZero_140D0D600(u8* self, u8* activator, u8* caller, float delay);
extern "C" u64 GetEntityTag_140B5EB70(u8* self);
extern "C" void PostEvent_141055BF0(u8* sys, u8* target, u8* payload, s32 count, u8* a5, u8* a6);
extern "C" void NotifyMoveType_140D649B0(u8* self);
extern "C" void SetBoolFlagAndNotify_140DD4800(u8* self, bool bVal);
extern "C" void StringAssign_14047FA30(u8* str, const char* src, s64 len);
extern "C" bool BrushCheckUse_140D6B530(u8* self, u8* activator, s32 flags);
extern "C" void RegisterBlockA_140C6FE00(u8* self, u8* data, s32 size);
extern "C" void RegisterBlockB_140C6FC90(u8* self, u8* data, s32 size);
extern "C" s32 Stricmp_140466D30(const char* a, const char* b);
extern "C" u8* GetAwardTarget_140475760(u8* evt);
extern "C" void GrantAward_140E39880(u8* target, s32 idx);
extern "C" void UnlinkFromOwner_141055B50(u8* list, u8* self);
extern "C" void CheckPairCollision_140BCCF40(u8* a, u8* b, u8* state);
extern "C" bool CheckResourceValid_140BCB8C0(u8* self);
extern "C" void HealthKitBaseSpawn_140D664D0(u8* self);
extern "C" void BaseEntCtor_140CE3770(u8* self, bool bFlag);
extern "C" void SetBodyFlag_140B72A90(u8* comp, u32 val);
extern "C" void BodyInitA_140B75090(u8* comp);
extern "C" void BodyInitB_140B74D70(u8* comp);
extern "C" void SetEntEffects_140B59DB0(u8* self, u32 mask);
extern "C" void SetEntState_140CFA4A0(u8* self, s32 a, s32 b);
extern "C" void SetBodyMode_140B72690(u8* comp, s32 mode);
extern "C" void ThinkTick_140C322E0(u8* self);
extern "C" void StartThinkState_140C324A0(u8* self, s32 mode);
extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" void ThinkFunc_140E0FF80(u8* self);

static inline void MarkEdictStateChanged(u8* self)
{
    s16 edict = *reinterpret_cast<s16*>(self + 0x58);
    if (edict != -1)
    {
        u8* edicts = gpGlobals_14D4EC368->m_pEdicts;
        _InterlockedOr16(reinterpret_cast<volatile short*>(edicts + 0x40 + static_cast<s64>(edict) * 2), 0x200);
    }
}
} // namespace AgS2EBatch2

// @decomp va=0x140c42df0 symbol=Resource_ConsumeCost_140C42DF0 status=cleaned name=sub_140c42df0 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool Resource_ConsumeCost_140C42DF0(u8* self, s32* pAmount)
{
    s32 cost = *reinterpret_cast<s32*>(*reinterpret_cast<u8**>(self + 0x60) + 0x5ac);
    if (cost < 0)
    {
        *pAmount = 0;
        return false;
    }
    if (!AgS2EBatch2::CheckResourceValid_140BCB8C0(self))
    {
        *pAmount = 0;
        return false;
    }
    if (cost > *pAmount)
    {
        *pAmount = 0;
        return false;
    }
    *pAmount -= cost;
    return true;
}


namespace AgS2EBatch3
{
struct Vector
{
    float x;
    float y;
    float z;
};

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;  // +0x10
    u8 pad14[0x30];
    float m_flIntervalPerTick; // +0x44
    u8 pad48[0x30];
    u8* m_pEdicts;      // +0x78
};

struct CEntInfo48
{
    u8* m_pEntity;      // +0x00
    s32 m_SerialNumber; // +0x08
    u8 pad0C[0x0c];
    u8** m_ppHandleRef; // +0x18
    u8 pad20[0x10];
};
static_assert(sizeof(CEntInfo48) == 0x30, "CEntInfo48 stride");

struct HeapNode
{
    u8* pItem;          // +0x00
    float flKey;        // +0x08
    u32 pad0C;
};
static_assert(sizeof(HeapNode) == 0x10, "HeapNode stride");

struct ListKey
{
    u16 bucket;         // +0x00
    u16 sortKey;        // +0x02
};

struct ListNode
{
    ListKey* pKey;      // +0x00
    ListNode* pNext;    // +0x08
};

struct BucketHead
{
    u64 pad00;
    ListNode* pFirst;   // +0x08
    BucketHead* pPrev;  // +0x10
    u64 pad18;
};
static_assert(sizeof(BucketHead) == 0x20, "BucketHead stride");

struct NamedNode
{
    NamedNode* pNext;   // +0x00
    const char* pszName; // +0x08
};

struct NotifyEntry
{
    u8* pA;             // +0x00
    u8* pB;             // +0x08
};
static_assert(sizeof(NotifyEntry) == 0x10, "NotifyEntry stride");

struct InitStruct
{
    u32 f00;
    float f04;
    float f08;
    float f0C;
    u64 q10;
    u32 d18;
    u8 pad1C[0x10];
    u64 q2C;
    u64 q34;
    u64 q3C;
    u64 q44;
    u64 q4C;
    u16 w54;
    u16 pad56;
    float f58;
    u32 pad5C;
};

struct RingBuf
{
    u8 pad00[0xc8];
    s32 ticks[32];      // +0xc8
};

struct IterState
{
    s32 step;           // +0x00
    u32 pad04;
    s32 index;          // +0x08
};

extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" CEntInfo48 g_EntList_14241F1A8[];
extern "C" CEntInfo48* g_pWorldEntInfo_14271F1A8;
extern "C" u8* g_pModelInfo_14D4EC360;
extern "C" u8* g_pEngineServer_14D4EC388;
extern "C" u8* g_pWorldEnt_14D4ECEF8;
extern "C" u8* g_pConVarA_1427BC048;
extern "C" u8* g_pConVarB_1427BBE68;
extern "C" volatile long g_RingHead_1423844A8;
extern "C" volatile long g_RingTail_1423844A4;
extern "C" u32 g_RingItems_1423744A0[];
extern "C" HeapNode g_HeapNodes_16953AED0[];
extern "C" u32 g_nStringTableCount_165C4D1C4;
extern "C" const char** g_ppStringTable_165C4D1B8;
extern "C" u16 g_WaypointId_141725748;
extern "C" u8 g_WaypointArgA_142895798[];
extern "C" u8 g_WaypointArgB_1428970D8[];
extern "C" u64 g_LastTickCount_1427BCC68;
extern "C" RingBuf g_TickRing_1427BCB20;
extern "C" BucketHead g_Buckets_16950D030[];
extern "C" BucketHead* g_pLastBucket_1695075D0;
extern "C" NamedNode* g_pNamedListHead_165C4EEF8;
extern "C" const char g_EmptyStr_141324120[];

extern "C" u8* GetWaypointMgr_140E36520();
extern "C" void RegisterWaypoint_140D37B30(u8* mgr, u8* ent);
extern "C" void PostWaypoint_14119FA5C(u8* ent, s32 a2, u8* a3, u8* a4, s32 a5);
extern "C" bool PlayerCanUpdate_140DBDF60(u8* self);
extern "C" void PlayerClearSlot_140DBE050(u8* self, s32 idx, bool bFlag);
extern "C" void PlayerFinalizeClear_140DBE610(u8* self);
extern "C" void EntUnlinkA_140BCC620(u8* ent);
extern "C" void EntUnlinkB_140BCCB00(u8* ent);
extern "C" void EntFree_140E37170(u8* ent);
extern "C" void EntityRemove_140E37010(u8* ent);
extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" void UpdateEntBounds_140D00790(u8* ent);
extern "C" void CalcLocalBounds_14042F4C0(u8* a1, u8* a2, u8* a3, u8* a4, u8* a5);
extern "C" void Mat3x4ToPos_14042AAA0(const u8* mat, Vector* out);
extern "C" void SlotEntAction_140FFCD40(u8* ent, s32 a2, float a3);
extern "C" s32 Stricmp_140466D30(const char* a, const char* b);
extern "C" void Strncpy_1411BD6D0(char* dst, const char* src, size_t n);
extern "C" bool TriggerKeyValueBase_140E27040(u8* self, const char* key, const char* val);
extern "C" u8* IterNext_140CA1A40(u8* self, IterState* state);
extern "C" bool TraceFilterCheck_140C412D0(u8* ent, u8* a2, u8* a3, s32 a4, s32 a5);
extern "C" void SetEntEffects_140B59DB0(u8* self, u32 mask);
extern "C" void SetNextThink_140B5CEC0(u8* self, float time, const char* ctx);
extern "C" void DrawBoxOverlay_140B77BC0(u8* mins, u8* maxs, float duration, bool bDepth, float alpha);
extern "C" void SaveCtxEnter_140BCF270(u8* buf, u8* self);
extern "C" void SaveCtxLeave_140BCF3D0(u8* buf);
extern "C" void EntThinkHelper_140B44880(u8* self, float val, bool bFlag);
extern "C" void SubStructInit_140D8EAF0(u8* p);
extern "C" void TriggerLookBaseA_140CFA810(u8* self);
extern "C" void TriggerLookBaseB_140E271F0(u8* self);
extern "C" void TriggerLookThink_140E298C0(u8* self);
extern "C" void SpriteOrientedDisable_140C32590(u8* self);
extern "C" bool LookupTargetEnt_1410586E0(u8* self, u8** outEnt);
extern "C" void SetBodyMode_140B72690(u8* comp, s32 mode);
extern "C" void UnlinkFromOwner_141055B50(u8* list, u8* self);
extern "C" void EntListStepA_140D64860(u8* ent);
extern "C" void EntListStepB_140D649B0(u8* ent);
extern "C" void NotifyVecChanged_140B5DFD0(u8* self, s32 mode);
extern "C" void ApplyVec_140D02180(u8* self, const Vector* v);
extern "C" u8* FindPlayerClass_140FB3590(const char* name);
extern "C" void Msg_140464C60(const char* fmt, ...);

static inline void MarkEdictStateChanged(u8* self)
{
    s16 edict = *reinterpret_cast<s16*>(self + 0x58);
    if (edict != -1)
    {
        u8* edicts = gpGlobals_14D4EC368->m_pEdicts;
        _InterlockedOr16(reinterpret_cast<volatile short*>(edicts + 0x40 + static_cast<s64>(edict) * 2), 0x200);
    }
}
} // namespace AgS2EBatch3

// @decomp va=0x140dbea60 symbol=CPlayer_TryClearSlot_140DBEA60 status=cleaned name=CPlayer::vfunc_133 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_TryClearSlot_140DBEA60(u8* self)
{
    if (*reinterpret_cast<s32*>(AgS2EBatch3::g_pConVarA_1427BC048 + 0x6c) != 0)
    {
        u8* eng = AgS2EBatch3::g_pEngineServer_14D4EC388;
        if ((*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(eng) + 0x18))(eng))
            return;
        if (*reinterpret_cast<s32*>(AgS2EBatch3::g_pConVarB_1427BBE68 + 0x6c) == 0)
            return;
    }
    if (!AgS2EBatch3::PlayerCanUpdate_140DBDF60(self))
        return;
    AgS2EBatch3::PlayerClearSlot_140DBE050(self, -1, true);
    AgS2EBatch3::PlayerFinalizeClear_140DBE610(self);
}

// @decomp va=0x140cdacf0 symbol=Entity_TakeWeaponByEnt_140CDACF0 status=cleaned name=shared_vfunc_cdacf0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_TakeWeaponByEnt_140CDACF0(u8* self, u8* ent)
{
    if (ent)
    {
        u8* weapon = (*reinterpret_cast<u8* (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x250))(ent);
        if (weapon)
        {
            (*reinterpret_cast<void (**)(u8*, u8*, u8*)>(*reinterpret_cast<u8**>(self) + 0x9f8))(self, self + 0x1688, weapon);
            AgS2EBatch3::EntityRemove_140E37010(weapon + 0x40);
            return;
        }
    }
    AgS2EBatch3::Warning_1408DDB70("No weapon passed into TakeWeaponByEnt\n");
}

// @decomp va=0x140de4b60 symbol=TickRing_LookupTime_140DE4B60 status=cleaned name=sub_140de4b60 subsys=server_and_world
extern "C" DECOMP_NOINLINE float TickRing_LookupTime_140DE4B60(u8* a1, u8* a2, float targetTime)
{
    (void)a1;
    (void)a2;
    s64 head = static_cast<s64>(AgS2EBatch3::g_LastTickCount_1427BCC68);
    float target = targetTime + 0.001f;
    s32 idx = static_cast<s32>(head) - 1;
    s32 resultTick = AgS2EBatch3::g_TickRing_1427BCB20.ticks[idx & 0x1f];
    float interval = AgS2EBatch3::gpGlobals_14D4EC368->m_flIntervalPerTick;
    do
    {
        s32 tick = AgS2EBatch3::g_TickRing_1427BCB20.ticks[idx & 0x1f];
        if (target >= static_cast<float>(tick) * interval)
            break;
        resultTick = tick;
        --idx;
    } while (static_cast<u32>(static_cast<s32>(head) - idx) <= 32u);
    return static_cast<float>(resultTick) * interval;
}


namespace AgS2EBatch4
{
struct Vector
{
    float x;
    float y;
    float z;
};

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;  // +0x10
    u8 pad14[0x64];
    u8* m_pEdicts;      // +0x78
};

struct CEntInfo48
{
    u8* m_pEntity;      // +0x00
    s32 m_SerialNumber; // +0x08
    u8 pad0C[0x24];
};
static_assert(sizeof(CEntInfo48) == 0x30, "CEntInfo48 stride");

struct WeaponFieldResult
{
    const char* pszValue; // +0x00
    u8 pad08[0x06];
    u16 type;             // +0x0e
};
static_assert(sizeof(WeaponFieldResult) == 0x10, "WeaponFieldResult size");

struct FreeListNode
{
    u32 pad00;
    u16 prev;           // +0x04
    u16 next;           // +0x06
};
static_assert(sizeof(FreeListNode) == 0x08, "FreeListNode stride");

struct UtlVectorU32
{
    u32* pMem;          // +0x00
    s64 nAlloc;         // +0x08
    u64 pad10;
    s32 nCount;         // +0x18
    u32 pad1C;
};

struct NotifyEntry
{
    u8* pA;             // +0x00
    u8* pB;             // +0x08
};
static_assert(sizeof(NotifyEntry) == 0x10, "NotifyEntry stride");

struct EntSlot48
{
    u8 pad00[0x04];
    u32 flags;          // +0x04
    u8 pad08[0x10];
    s32 id;             // +0x18
    u8 pad1C[0x14];
};
static_assert(sizeof(EntSlot48) == 0x30, "EntSlot48 stride");

extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" CEntInfo48 g_EntList_14241F1A8[];
extern "C" u8* g_pModelInfo_14D4EC360;
extern "C" u8* g_pEngineServer_14D4EC388;
extern "C" u8* g_pConVarHeli_14241D1C8;
extern "C" u8* g_pRandomStream_14241D000[];
extern "C" u8* g_pHeliTable_165E4B850;
extern "C" u8* g_pAllocator_14D40B538;
struct NetVarEntry
{
    u8 pad00[0x0c];
    s32 type;           // +0x0c
    s32 offset;         // +0x10
    u8 pad14[0x0c];
};
static_assert(sizeof(NetVarEntry) == 0x20, "NetVarEntry stride");

extern "C" NetVarEntry g_NetVarTable_169509820[];
extern "C" u8* g_pNetVarOwner_1695075E8;
extern "C" s32 g_nGlobalListA_1423A2F38;
extern "C" u8** g_ppGlobalListA_1423A2F20;
extern "C" s32 g_nGlobalListB_165D2CC28;
extern "C" u8** g_ppGlobalListB_165D2CC10;
extern "C" u16 g_WaypointId_141725748;
extern "C" u16 g_TaskType_14172A654;
extern "C" u8 g_WaypointArgA_142895798[];
extern "C" u8 g_TasklistArgB_142896CE8[];
extern "C" UtlVectorU32 g_HandleVec_165C55770;
extern "C" const char* g_PrefNames_14131B670[];
extern "C" const char* g_PrefNamesEnd_14131B690[];
extern "C" u8* g_pDtorVTable_140D03D60[];
extern "C" u8 g_VariantCtx_1423A29D0[];
extern "C" const char g_EmptyStr_141324120[];

extern "C" void EntityRemove_140E37010(u8* ent);
extern "C" void SetNextThink_140B5CEC0(u8* self, float time, const char* ctx);
extern "C" void QueryWeaponField_140C47E90(WeaponFieldResult* out, const char* weapon, const char* mod, const char* field);
extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" u8* FindInventoryWeapon_140B544E0(u8* inv, const char* name);
extern "C" u8* GetWaypointMgr_140E36520();
extern "C" void RegisterWaypoint_140D37B30(u8* mgr, u8* ent);
extern "C" u8* PostWaypoint_14119FA5C(u8* ent, s32 a2, u8* a3, u8* a4, s32 a5);
extern "C" void TasklistPostInit_140E39180(u8* ent);
extern "C" void BuildEventCtx_140C37840(u8* ctx);
extern "C" void FireEventCtx_140DF2DB0(u8* self, u8* target, u8* ctx);
extern "C" void InitAnimData_140B4F170(u8* self);
extern "C" s32 FindAnimIndex_1401D7070(u8* data, const char* name);
extern "C" bool LookupTargetEnt_1410586E0(u8* self, u8** outEnt);
extern "C" void SetBodyFlag_140B72A90(u8* comp, u32 val);
extern "C" void UnlinkFromOwner_141055B50(u8* list, u8* self);
extern "C" void UpdateEntBounds_140D00790(u8* ent);
extern "C" void DrawBoxDebug_140E03E70(u8* mins, float dur, float dist);
extern "C" void AmmoPoolSetInternal_140BE84D0(u8* self, s32 type, s32 count);
extern "C" float Atan2Fast_1402FE780(const float* yx);
extern "C" u8* CreateAllocator_140462930();
extern "C" void AllocObjInit_1401B4BE0(u8* obj, s32 a2, s32 a3, s32 a4);
extern "C" void NotifyTarget_14101E1E0(u8* ent);
extern "C" void HandleVecRegister_140D36CF0(u8* ent, u8* ent2);
extern "C" void HandleVecGrow_1401E9C50(UtlVectorU32* vec, s64 needed);
extern "C" u8* GetBaseEntity_140B5E5F0(u8* ent);
extern "C" bool LookupNetVar_140C197B0(const char* name, s32* outIdx);
extern "C" bool TraceFilterCheck_140C412D0(u8* ent, u8* a2, u8* a3, s32 a4, s32 a5);
extern "C" void MeleeVfuncBase_140E99090(u8* self, bool bFlag);
extern "C" const char* GetEntityDebugName_140B61E30(u8* ent);
extern "C" void BaseEntDtor_140CE49C0(u8* self);
extern "C" u8* ResolveVariantTarget_141056980(u8* self, u8* variant, u8* ctx);
extern "C" void ApplyVariantInt_140D0B950(u8* target, s32 val);
} // namespace AgS2EBatch4

// @decomp va=0x140cdad60 symbol=Entity_TakeWeaponNoDelete_140CDAD60 status=cleaned name=sub_140cdad60 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* Entity_TakeWeaponNoDelete_140CDAD60(u8* self, const char* name)
{
    u8* weapon = AgS2EBatch4::FindInventoryWeapon_140B544E0(self + 0x1688, name);
    if (!weapon)
    {
        AgS2EBatch4::Warning_1408DDB70("TakeWeapon_NoDelete: '%s' not in inventory", name);
        return nullptr;
    }
    (*reinterpret_cast<void (**)(u8*, u8*, u8*)>(*reinterpret_cast<u8**>(self) + 0x9f8))(self, self + 0x1688, weapon);
    return weapon;
}

// @decomp va=0x140dd7390 symbol=Player_SetSkyCamera_140DD7390 status=cleaned name=sub_140dd7390 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_SetSkyCamera_140DD7390(u8* self, u8* ent)
{
    if (ent && !(*reinterpret_cast<u8* (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x1a8))(ent))
    {
        AgS2EBatch4::Warning_1408DDB70("Entity %s is not a skycamera\n", AgS2EBatch4::GetEntityDebugName_140B61E30(ent));
        return;
    }
    if (ent)
        *reinterpret_cast<u32*>(self + 0x6110) = *reinterpret_cast<u32*>(ent + 8);
    else
        *reinterpret_cast<u32*>(self + 0x6110) = 0xFFFFFFFFu;
}

// @decomp va=0x140d2a280 symbol=Random_FillVector_140D2A280 status=cleaned name=sub_140d2a280 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Random_FillVector_140D2A280(AgS2EBatch4::Vector* out, float lo, float hi)
{
    auto* rnd = reinterpret_cast<u8*>(AgS2EBatch4::g_pRandomStream_14241D000);
    out->x = (*reinterpret_cast<float (**)(u8*, float, float)>(*reinterpret_cast<u8**>(rnd) + 0x10))(rnd, lo, hi);
    out->y = (*reinterpret_cast<float (**)(u8*, float, float)>(*reinterpret_cast<u8**>(rnd) + 0x10))(rnd, lo, hi);
    out->z = (*reinterpret_cast<float (**)(u8*, float, float)>(*reinterpret_cast<u8**>(rnd) + 0x10))(rnd, lo, hi);
}

// @decomp va=0x140d12080 symbol=NetVar_SetFlagBit48_140D12080 status=cleaned name=sub_140d12080 subsys=server_and_world
extern "C" DECOMP_NOINLINE void NetVar_SetFlagBit48_140D12080(u32* pVar, bool bSet, s32 bit)
{
    u32 cur = *pVar;
    u32 withFlag = cur | 8u;
    if (cur != withFlag)
    {
        u8* owner = reinterpret_cast<u8*>(pVar) - 0x48;
        (*reinterpret_cast<void (**)(u8*, u32*)>(*reinterpret_cast<u8**>(owner)))(owner, pVar);
        cur = withFlag;
        *pVar = withFlag;
    }
    u32 mask = 1u << bit;
    u32 next = bSet ? (cur | mask) : (cur & ~mask);
    if (cur != next)
    {
        u8* owner = reinterpret_cast<u8*>(pVar) - 0x48;
        (*reinterpret_cast<void (**)(u8*, u32*)>(*reinterpret_cast<u8**>(owner)))(owner, pVar);
        *pVar = next;
    }
}


namespace AgS2EBatch5
{
struct Vector
{
    float x;
    float y;
    float z;
};

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;  // +0x10
    u8 pad14[0x2c];
    s32 m_nTickCount;   // +0x40
    u8 pad44[0x34];
    u8* m_pEdicts;      // +0x78
};

struct CEntInfo48
{
    u8* m_pEntity;      // +0x00
    s32 m_SerialNumber; // +0x08
    u8 pad0C[0x24];
};
static_assert(sizeof(CEntInfo48) == 0x30, "CEntInfo48 stride");

struct NetVarEntry
{
    u8 pad00[0x0c];
    s32 type;           // +0x0c
    s32 offset;         // +0x10
    u8 pad14[0x0c];
};
static_assert(sizeof(NetVarEntry) == 0x20, "NetVarEntry stride");

struct ScriptEntArray
{
    u8 pad00[0x18];
    s32 nLen;           // +0x18
};

struct HashSlot
{
    u64 key;            // +0x00
    u64 pad08;
    u8* value;          // +0x10
    u64 pad18;
};
static_assert(sizeof(HashSlot) == 0x20, "HashSlot stride");

struct HashTable
{
    u8 pad00[0x1000];
    HashSlot slots[1];
};

struct DLink
{
    u64 pad00;
    DLink* prev;        // +0x08
    DLink* next;        // +0x10
};

struct VariantData
{
    u8 pad00[0x10];
    float flVal;        // +0x10
    u8 pad14[0x10];
    s32 type;           // +0x24
};

struct SQRefObj
{
    u8** vtbl;          // +0x00
    s32 uiRef;          // +0x08
};

struct SQObject16
{
    u32 type;           // +0x00
    u32 pad04;
    union
    {
        s32 nVal;
        SQRefObj* pObj;
        u64 uVal;
    };
};
static_assert(sizeof(SQObject16) == 0x10, "SQObject16 size");

struct ContainerState
{
    u8* pMem;           // +0x00
    s64 nAlloc;         // +0x08
    s64 nGrow;          // +0x10
    s32 nCount;         // +0x18
};

struct NetVarU32_234
{
    u32 val;
    void Set(u32 v)
    {
        if (val != v)
        {
            u8* ent = reinterpret_cast<u8*>(this) - 0x234;
            (*reinterpret_cast<void (**)(u8*, u32*)>(*reinterpret_cast<u8**>(ent) + 0x6f8))(ent, &val);
            val = v;
        }
    }
};

extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" CEntInfo48 g_EntList_14241F1A8[];
extern "C" u8* g_pEngineServer_14D4EC388;
extern "C" u8 g_VariantCtx_1423A29D0[];
extern "C" s32 g_nScriptEntArrays_165C56A18;
extern "C" ScriptEntArray** g_ppScriptEntArrays_165C56A00;
extern "C" u8* g_pDebugMgr_14D4ECF30;
extern "C" u8 g_ListSentinel_165C55A00[];
extern "C" DLink* g_pListHead_165C559D8;
extern "C" DLink* g_pListTail_165C559E0;
extern "C" s64 g_nListCount_165C559F0;
extern "C" u8* g_pRandomStream_14241D000[];
extern "C" NetVarEntry g_NetVarTable_169509820[];
extern "C" u8* g_pNetVarOwner_1695075E8;
extern "C" HashTable g_HashTable_16723FB30;
extern "C" u8 g_DataBlock36_141725BC0[];
extern "C" u8 g_DataBlock52_141729030[];
extern "C" ContainerState g_Container_1423C8848;
extern "C" u8* g_pAllocator_14D40B538;
extern "C" u16 g_HashIndices_1423A8848[0x10000];

extern "C" void EntityRemove_140E37010(u8* ent);
extern "C" bool LookupTargetEnt_1410586E0(u8* self, u8** outEnt);
extern "C" u8* ResolveVariantTarget_141056980(u8* self, u8* variant, u8* ctx);
extern "C" void SetParent_140D650C0(u8* child, u8* parent, s32 attachment);
extern "C" void UnlinkFromOwner_141055B50(u8* list, u8* self);
extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" void ValidateScriptEntArray_140E477C0();
extern "C" void ApplyTargetVec_140DB85C0(u8* target, const Vector* vec);
extern "C" s32 GetOverlayId_140CDE450(u8* self);
extern "C" void UpdateEntBounds_140D00790(u8* ent);
extern "C" s32 CreateDebugOverlay_140F1B700(u8* mgr, u8* ent, u8* bounds, bool bFlag, u64 zero);
extern "C" void SetOverlayId_140CDE780(u8* self, s32 id);
extern "C" bool IsNodeInList_1402A0980(u8* self, DLink* node, u8* sentinel);
extern "C" bool ParseKeySection_140C966A0(u8* pOut, u8* self, s32 keyId);
extern "C" void InitColorEnt_140D8E420(u8* self);
extern "C" void SetSpecMode_140DBCB00(u8* self, s32 mode);
extern "C" void CloseSpecUI_140DBB8E0(u8* self, const char* name);
extern "C" bool LookupNetVar_140C197B0(const char* name, s32* outIdx);
extern "C" void HashLookupInvoke_140FB39C0(u8* val, s32 arg, s32 size, u8** out);
extern "C" void BuildEventCtx_140C37840(u8* ctx);
extern "C" void SendNetCounter_140DC5410(u8* self);
extern "C" float ComputePlayerVal_140872960(float a, float b, float c, u8* ptr, bool flag);
extern "C" void RegisterBlockA_140C6FE00(u8* self, u8* data, s32 size);
extern "C" void RegisterBlockB_140C6FC90(u8* self, u8* data, s32 size);
extern "C" u8* GetTransformMat_140B72D70(u8* comp, u8* outMat);
extern "C" void ApplyTransform_140CB6970(u8* self, u16 idx, u8 flag, u8* arg, u8* mat);
extern "C" s32 FindDataField_140B5CCB0(u8* self, const char* name);
extern "C" s32 AddDataField_140B5CD50(u8* self, const char* name);
extern "C" bool CheckParamValid_14033D9C0(u8* p);
extern "C" float SampleParamCurve_1401D6100(u8* p, s32 idx, u8* out);
extern "C" u8* CreateAllocator_140462930();

static inline void MarkEdictStateChanged(u8* self)
{
    s16 edict = *reinterpret_cast<s16*>(self + 0x58);
    if (edict != -1)
    {
        u8* edicts = gpGlobals_14D4EC368->m_pEdicts;
        _InterlockedOr16(reinterpret_cast<volatile short*>(edicts + 0x40 + static_cast<s64>(edict) * 2), 0x200);
    }
}
} // namespace AgS2EBatch5

// @decomp va=0x140e47860 symbol=Script_GetManagedEntArrayLen_140E47860 status=cleaned name=sub_140e47860 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Script_GetManagedEntArrayLen_140E47860(s32 arrayIdx)
{
    if (arrayIdx <= 0 || arrayIdx >= AgS2EBatch5::g_nScriptEntArrays_165C56A18)
    {
        AgS2EBatch5::Warning_1408DDB70("GetScriptManagedEntArrayLen: array %d is out of range", arrayIdx);
        return 0;
    }
    if (!AgS2EBatch5::g_ppScriptEntArrays_165C56A00[arrayIdx])
    {
        AgS2EBatch5::Warning_1408DDB70("GetScriptManagedEntArrayLen: array %d does not exist", arrayIdx);
        return 0;
    }
    AgS2EBatch5::ValidateScriptEntArray_140E477C0();
    return AgS2EBatch5::g_ppScriptEntArrays_165C56A00[arrayIdx]->nLen;
}

// @decomp va=0x140dbd6d0 symbol=Entity_AddPositiveSlotValues_140DBD6D0 status=cleaned name=sub_140dbd6d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_AddPositiveSlotValues_140DBD6D0(u8* self, float delta)
{
    u8* data = (*reinterpret_cast<u8* (**)(u8*)>(*reinterpret_cast<u8**>(self) + 0x18))(self);
    u8* list = *reinterpret_cast<u8**>(*reinterpret_cast<u8**>(data + 8) + 0x4c0);
    for (s32 i = 0; i < *reinterpret_cast<s32*>(list + 0x40); ++i)
    {
        u8* item = (*reinterpret_cast<u8***>(list + 0x38))[i];
        s32 base = *reinterpret_cast<s32*>(*reinterpret_cast<u8**>(item + 8) + 0x4fc);
        s32 off = *reinterpret_cast<s32*>(item + 0x78) & 0xfffff;
        float* pVal = reinterpret_cast<float*>(self + static_cast<s64>(base + off));
        if (*pVal > 0.0f)
            *pVal += delta;
    }
}

// @decomp va=0x140dbc640 symbol=Player_ExitSpectatorUI_140DBC640 status=cleaned name=sub_140dbc640 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_ExitSpectatorUI_140DBC640(u8* self)
{
    if (*reinterpret_cast<s32*>(self + 0x6280) == 0)
        return;
    AgS2EBatch5::SetSpecMode_140DBCB00(self, 0);
    AgS2EBatch5::CloseSpecUI_140DBB8E0(self, "specmenu");
    AgS2EBatch5::CloseSpecUI_140DBB8E0(self, "specgui");
    s32 val = *reinterpret_cast<s32*>(self + 0x4a8);
    if (val != 0)
    {
        s32 next = val - 1;
        if (val != next)
        {
            AgS2EBatch5::MarkEdictStateChanged(self);
            *reinterpret_cast<s32*>(self + 0x4a8) = next;
        }
    }
}

// @decomp va=0x140c01960 symbol=Player_ComputeScaledVal_140C01960 status=cleaned name=sub_140c01960 subsys=server_and_world
extern "C" DECOMP_NOINLINE float Player_ComputeScaledVal_140C01960(u8* player, float a, float b, float c)
{
    if (!player || !(*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(player) + 0x2e8))(player))
    {
        AgS2EBatch5::Warning_1408DDB70("First argument was not a player\n");
        return b;
    }
    return AgS2EBatch5::ComputePlayerVal_140872960(
        a, b, c, *reinterpret_cast<u8**>(player + 0x5f08), *reinterpret_cast<s32*>(player + 0x7b60) == 2);
}

// @decomp va=0x140d36900 symbol=Container_ResetAndClearHash_140D36900 status=cleaned name=sub_140d36900 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Container_ResetAndClearHash_140D36900()
{
    auto& c = AgS2EBatch5::g_Container_1423C8848;
    c.nCount = 0;
    if (c.nGrow >= 0)
    {
        if (c.pMem)
        {
            u8* alloc = AgS2EBatch5::g_pAllocator_14D40B538;
            if (!alloc)
            {
                alloc = AgS2EBatch5::CreateAllocator_140462930();
                AgS2EBatch5::g_pAllocator_14D40B538 = alloc;
            }
            (*reinterpret_cast<void (**)(u8*, u8*)>(*reinterpret_cast<u8**>(alloc) + 0x28))(alloc, c.pMem);
            c.pMem = nullptr;
        }
        c.nAlloc = 0;
    }
    for (s32 i = 0; i < 0x10000; ++i)
        AgS2EBatch5::g_HashIndices_1423A8848[i] = 0xFFFFu;
}


namespace AgS2EBatch7
{
struct Vector
{
    float x;
    float y;
    float z;
};

struct Matrix3x4
{
    float m[3][4];
};

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;  // +0x10
    u8 pad14[0x64];
    u8* m_pEdicts;      // +0x78
};

struct CEntInfo48
{
    u8* m_pEntity;      // +0x00
    s32 m_SerialNumber; // +0x08
    u8 pad0C[0x24];
};
static_assert(sizeof(CEntInfo48) == 0x30, "CEntInfo48 stride");

struct ExceptionSlot
{
    const char* a;
    const char* b;
    const char* c;
};
static_assert(sizeof(ExceptionSlot) == 0x18, "ExceptionSlot stride");

struct RandomStream
{
    u8** vtbl;
};

struct NamePair
{
    const char* a;
    const char* b;
};

extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" CEntInfo48 g_EntList_14241F1A8[];
extern "C" u8* g_pModelInfo_14D4EC360;
extern "C" u8* g_pEngineServer_14D4EC388;
extern "C" u8 g_AllowPrecache_14D4E6F1B;
extern "C" u8* g_pServerFlags_14231B898;
extern "C" u32 g_ServerThreadId_1641E443C;
extern "C" s32 g_HealResourceCount_14D4EBF14;
extern "C" RandomStream g_Random_14241D000;
extern "C" u8* g_pPlayerTable_165E4B850;
extern "C" u32 g_HealthOffset_1423868A8;
extern "C" u8 g_HeliArgA_142895798[];
extern "C" u8 g_HeliArgB_1428986B8[];
extern "C" u8 g_ClassSymTable_1657893A8[];
extern "C" const char* g_TeamClassNames_1694FE798[4];
extern "C" const char g_EmptyStr_141324120[];
extern "C" u8 g_ScriptEntMap_1427AA4A8[];
extern "C" u16 g_ScriptMapCache_141725748;
extern "C" u8* g_pScriptNetDataGlobal_1695075E8;
extern "C" u8* g_pScriptVM_14D4EA680;
extern "C" u8* g_pClientVM_14D4D9700;
extern "C" u8 g_LightActive_14D4EBF4E;
extern "C" u8 g_LightDirty_14D4EBF4F;
extern "C" u8* g_pLightMgr_14D4ECBD0;
extern "C" float g_LightPos_16953AEC0[3];
extern "C" s32 g_ExceptionCount_14D4ECBA8;
extern "C" ExceptionSlot g_Exceptions_14D4EC4E0[64];
extern "C" u8 g_ExceptionPool_14241E5B0[];
extern "C" float g_DefaultDir_167215060[3];
extern "C" float g_CachedAim_16A321F78[3];

extern "C" u8 g_Vtbl_140B37EF0[];
extern "C" u8 g_Vtbl_140D03D60[];
extern "C" u8 g_Callback_140B388E0[];
extern "C" u8 g_FilterCb_140CA8820[];

extern "C" u32 __stdcall GetCurrentThreadId_141296978();

extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" void InitModel_140B4F170(u8* self);
extern "C" void RegisterModelCb_140B405D0(s32 flag, u8* cb, u8* data, s32 param, u8 bZero, u64 uZero, s32 iZero, s32 tag);
extern "C" bool CheckSlot_140DBD2B0(u8* self, u8* ent, u8 flag, s32 zero);
extern "C" void ApplySlot_140DBCDD0(u8* self, u8* ent);
extern "C" void UpdateSlot_140DBD0C0(u8* self);
extern "C" bool IsValidObj_14033D9C0(u8* obj);
extern "C" s32 GetObjCount_14033DD60(u8* obj);
extern "C" s32* GetObjEntry_14033DD80(u8* obj, s32 idx);
extern "C" s32 Stricmp_140466D30(const char* a, const char* b);
extern "C" void BaseCtor_140E269A0(u8* self);
extern "C" bool LookupTargetEnt_1410586E0(u8* self, u8** outEnt);
extern "C" void UnlinkFromOwner_141055B50(u8* list, u8* self);
extern "C" void UpdateEntBounds_140D00790(u8* ent);
extern "C" void SpriteBaseSpawn_140C31A90(u8* self);
extern "C" float Floorf_141201848(float x);
extern "C" void SetAbsAngles_140D018F0(u8* self, const Vector* ang);
extern "C" s32 AddHealResourceInternal_140D0B330(u8* ent, float a, float b, float c, u64 d, u64 e);
extern "C" void SetLaserTexture_140B61940(u8* self, s32 modelIdx);
extern "C" s32 CheckCond_140ED9040(u8* self);
extern "C" u8* FindEntityByName_140D37240(u8* self, u8* start, const char* name, u8* a4, u64 a5, u64 a6);
extern "C" void VehicleSetModel_140B61AB0(u8* self, const char* modelName);
extern "C" void VehicleInitSub_140B72690(u8* sub, s32 val);
extern "C" void VehicleRegister_140E5BD80(u8* self, u8** ppSelf);
extern "C" u8* PostSpawnHeli_14119FA5C(u8* ent, s32 a2, u8* a3, u8* a4, s32 a5);
extern "C" void HeliSetTarget_140CB12F0(u8* self, u8* ent);
extern "C" void PostPrecacheModel_140CFD4C0(s32 modelIdx);
extern "C" void EnableFlag22_140DE3350(u8* self, u8* same);
extern "C" void DisableFlag22_140DE34A0(u8* self, u8* same);
extern "C" const char* LookupSym_14047BD30(u8* tbl, const char* name);
extern "C" s32 GetPlayerSlotVal_140C61570(s32 entIdxMinus1);
extern "C" void ReportBoolResult_141061CD0(u8* self, s32 result);
extern "C" void MatrixInvert_14042B730(const Matrix3x4* in, Matrix3x4* out);
extern "C" void MatrixConcat_14042BF70(const Matrix3x4* a, const Matrix3x4* b, Matrix3x4* out);
extern "C" void StopSound_140CFA4A0(u8* self, s32 chan, u8* pZero);
extern "C" void ExitSpectatorUI_140DBCB00(u8* self, s32 zero);
extern "C" void HidePanel_140DBB8E0(u8* self, const char* panelName);
extern "C" void MapFind_140480190(u8* map, u16* outIdx, u8* key);
extern "C" void MapInsert_140480280(u8* map, u16* outIdx, u8* key);
extern "C" u8* GetScriptEntTable_140E36520();
extern "C" void ScriptBindHelper_140D37B30(u8* ent, u8* ent2);
extern "C" void ScriptUnbind_140E37170(u8* ent);
extern "C" u8* ResolveHandleObj_140FD89F0(u8* ent);
extern "C" void BaseReset_140CFA810(u8* self);
extern "C" void ResetSlotA_140B43590(u8* self, s32 idx);
extern "C" void ResetSlotB_140B43F00(u8* self, s32 idx);
extern "C" s32 FmtBuf_14047CBE0(char* dst, s64 maxLen, const char* fmt, ...);
extern "C" void ClearSub_140F63C90(u8* sub);
extern "C" void ResetAnim_140B5CEC0(u8* self, float fl, s32 zero);
extern "C" void LightDetach_140E37010(u8* sub);
extern "C" void LightMgrNotify_140D46650(u8* mgr);
extern "C" const char* InternString_14047BDA0(u8* pool, const char* str);
extern "C" void ScriptNetDataInit_140C181B0(u8* ent, s32 a, s32 b);
extern "C" void RunScriptCallback_1410559F0(u8* vm, const char* name);
extern "C" void QueryCone_140CAA6F0(u8* self, u8* cb, u8* a3, float a4, float dist, s32 count, u8* a7);
extern "C" void WeaponHelperA_140CFC820(u8* weapon, s32 team);
extern "C" void WeaponHelperB_141000CA0(u8* weapon, u8* owner, u8 flag);
extern "C" void WeaponHelperC_14101E1E0(u8* weapon);
extern "C" void SetLocalVel_140CD8070(u8* self, const Vector* vel);

static __forceinline void MarkEdictStateChanged(u8* self)
{
    s16 edict = *reinterpret_cast<s16*>(self + 0x58);
    if (edict != -1)
    {
        u8* edicts = gpGlobals_14D4EC368->m_pEdicts;
        _InterlockedOr16(reinterpret_cast<volatile short*>(edicts + 0x40 + static_cast<s64>(edict) * 2), 0x200);
    }
}

static inline u8* ResolveHandle(u32 handle)
{
    if (handle == 0xFFFFFFFFu)
        return nullptr;
    const CEntInfo48* info = &g_EntList_14241F1A8[static_cast<u16>(handle)];
    if (info->m_SerialNumber != static_cast<s32>(handle >> 16))
        return nullptr;
    return info->m_pEntity;
}

static inline s32 GetEntIndex(u8* ent)
{
    s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
    return (idx == -1) ? 0 : static_cast<s32>(idx);
}
} // namespace AgS2EBatch7

// @decomp va=0x140dbc6c0 symbol=Player_ExitSpectatorUI_140DBC6C0 status=cleaned name=sub_140dbc6c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_ExitSpectatorUI_140DBC6C0(u8* self)
{
    if (*reinterpret_cast<s32*>(self + 0x6280) == 0)
        return;
    AgS2EBatch7::StopSound_140CFA4A0(self, 2, nullptr);
    if (*reinterpret_cast<s32*>(self + 0x6280) == 0)
        return;
    AgS2EBatch7::ExitSpectatorUI_140DBCB00(self, 0);
    AgS2EBatch7::HidePanel_140DBB8E0(self, "specmenu");
    AgS2EBatch7::HidePanel_140DBB8E0(self, "specgui");
    s32* pVal = reinterpret_cast<s32*>(self + 0x4a8);
    s32 cur = *pVal;
    if (cur != 0)
    {
        s32 next = cur - 1;
        if (cur != next)
        {
            AgS2EBatch7::MarkEdictStateChanged(self);
            *pVal = next;
        }
    }
}
} // namespace ag_u16

// --- Merged from sv_world_ops_25.cpp ---
namespace ag_u17 {
// Server red-black tree insertion, entity cache insertion, and script key-value setter.


namespace AgW2CRBTreeAndMaps
{

struct RBLinks
{
    u16 left;
    u16 right;
    u16 parent;
    u16 color;
};

struct StrKey
{
    const char* data;
    u8 pad08[0x10];
    size_t len;
};

struct StrRBNode
{
    u16 left;
    u16 right;
    u16 parent;
    u16 color;
    u8 key[0x20];
};

struct StrRBTree
{
    bool (*lessFunc)(const StrKey* a, const StrKey* b);
    StrRBNode* m_pElements;
    u8 pad10[0x10];
    u16 m_Root;
    u16 m_NumElements;
};

struct CacheRBNode
{
    u16 left;
    u16 right;
    u16 parent;
    u16 color;
    s32 key;
};

struct CacheRBTree
{
    bool (*lessFunc)(const s32* a, const s32* b);
    CacheRBNode* m_pElements;
    u8 pad10[0x10];
    u16 m_Root;
    u16 m_NumElements;
};

struct HandleObj
{
    u8 pad00[0x08];
    s32 id;
};

struct IMemAlloc
{
    virtual void Reserved0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};

struct Variant
{
    u64 value;
    u32 type;
    u32 flags;
};

struct ScriptVariant
{
    Variant data;
    int* refs;
};

static IMemAlloc* g_pMemAlloc;

extern "C"
{
    RBLinks* RBTreeLinks_140D289A0(void* tree, u16 idx);
    u16 RBTreeNewNode_140D287B0(void* tree);
    void RBTreeRebalance_140D296D0(void* tree, u16 idx);
    void CUtlString_Set_14047FA30(void* str, const char* src, size_t len);
    extern const char g_EmptyStr_141324120[];

    extern CacheRBTree g_EntityCache_1427BCBB8;
    u16 CacheRBTree_Find_140E5BBC0(CacheRBTree* tree, const s32* key);
    RBLinks* CacheRBTree_Links_140E7E3D0(CacheRBTree* tree, u16 idx);
    u16 CacheRBTree_NewNode_140E7E200(CacheRBTree* tree);
    void CacheRBTree_Rebalance_140E7F4C0(CacheRBTree* tree, u16 idx);

    IMemAlloc* CreateGlobalMemAlloc_140462930();
    void ReadVariant_1410598C0(ScriptNumeric::Value*, ScriptVariant*);
    bool SetValue_140B5C010(void*, const char*, const Variant&);
    void PushBool_141061CD0(ScriptNumeric::VM*, int);
    void Release_1405A8E60(ScriptVariant*);
    void Delete_14117FCF0(void*, size_t);
}

static FORCEINLINE IMemAlloc* MemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc;
}

// @decomp va=0x140d11e40 symbol=StrRBTree_Insert_140D11E40 status=cleaned name=sub_140d11e40 subsys=server_and_world
// Inserts a new CUtlString node into the red-black tree and copies the key string.
extern "C" DECOMP_NOINLINE u16 StrRBTree_Insert_140D11E40(StrRBTree* tree, const StrKey* key)
{
    u16 current = tree->m_Root;
    u16 parent = 0xffff;
    bool leftchild = false;

    while (current != 0xffff)
    {
        parent = current;
        bool less = tree->lessFunc(key, reinterpret_cast<const StrKey*>(&tree->m_pElements[current].key));
        RBLinks* links = RBTreeLinks_140D289A0(tree, current);
        if (less)
        {
            current = links->left;
            leftchild = true;
        }
        else
        {
            current = links->right;
            leftchild = false;
        }
    }

    u16 newNode = RBTreeNewNode_140D287B0(tree);
    StrRBNode* n = &tree->m_pElements[newNode];
    n->parent = parent;
    n->left = 0xffff;
    n->right = 0xffff;
    n->color = 0;

    if (parent != 0xffff)
    {
        if (leftchild)
            tree->m_pElements[parent].left = newNode;
        else
            tree->m_pElements[parent].right = newNode;
    }
    else
    {
        tree->m_Root = newNode;
    }

    RBTreeRebalance_140D296D0(tree, newNode);
    tree->m_NumElements++;

    u8* dst = tree->m_pElements[newNode].key;
    *reinterpret_cast<u64*>(dst + 0x00) = 0;
    *reinterpret_cast<u64*>(dst + 0x08) = 0;
    *reinterpret_cast<u64*>(dst + 0x10) = 0;
    *reinterpret_cast<u64*>(dst + 0x18) = 0;

    const char* s;
    if (key->len == 0)
        s = g_EmptyStr_141324120;
    else
        s = key->data;
    size_t len = 0;
    if (s)
        len = strlen(s) + 1;
    CUtlString_Set_14047FA30(dst, s, len);
    return newNode;
}

// @decomp va=0x140de3350 symbol=EntityCache_Insert_140DE3350 status=cleaned name=sub_140de3350 subsys=server_and_world
// Inserts an entity handle key into the global entity cache red-black tree if not already present.
extern "C" DECOMP_NOINLINE void EntityCache_Insert_140DE3350(u64 self, HandleObj* obj)
{
    s32& key = *reinterpret_cast<s32*>(&self);
    key = obj ? obj->id : -1;
    if (CacheRBTree_Find_140E5BBC0(&g_EntityCache_1427BCBB8, &key) != 0xffff)
        return;

    u16 current = g_EntityCache_1427BCBB8.m_Root;
    u16 parent = 0xffff;
    bool leftchild = false;

    while (current != 0xffff)
    {
        parent = current;
        bool less = g_EntityCache_1427BCBB8.lessFunc(&key, &g_EntityCache_1427BCBB8.m_pElements[current].key);
        RBLinks* links = CacheRBTree_Links_140E7E3D0(&g_EntityCache_1427BCBB8, current);
        if (less)
        {
            current = links->left;
            leftchild = true;
        }
        else
        {
            current = links->right;
            leftchild = false;
        }
    }

    u16 newNode = CacheRBTree_NewNode_140E7E200(&g_EntityCache_1427BCBB8);
    CacheRBNode* elems = g_EntityCache_1427BCBB8.m_pElements;
    CacheRBNode& node = elems[newNode];
    node.parent = parent;
    node.left = 0xffff;
    node.right = 0xffff;
    node.color = 0;

    if (parent != 0xffff)
    {
        if (leftchild)
            g_EntityCache_1427BCBB8.m_pElements[parent].left = newNode;
        else
            g_EntityCache_1427BCBB8.m_pElements[parent].right = newNode;
    }
    else
    {
        g_EntityCache_1427BCBB8.m_Root = newNode;
    }

    CacheRBTree_Rebalance_140E7F4C0(&g_EntityCache_1427BCBB8, newNode);
    g_EntityCache_1427BCBB8.m_NumElements++;
    g_EntityCache_1427BCBB8.m_pElements[newNode].key = key;
}

// @decomp va=0x140d19e20 symbol=ScriptSetKeyValue_140D19E20 status=cleaned name=sub_140d19e20 subsys=server_and_world
// Script native that sets a named entity key-value from a variant argument and pushes the boolean result.
extern "C" DECOMP_NOINLINE int ScriptSetKeyValue_140D19E20(ScriptNumeric::VM* vm)
{
    void* receiver;
    if (!ScriptNumeric::SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    ScriptVariant value;
    value.data.flags = 0;
    value.data.value = 0;
    value.refs = nullptr;
    __declspec(align(16)) union { __m128 vec; ScriptNumeric::Value arg; Variant data; } temp;
    temp.vec = _mm_loadu_ps(reinterpret_cast<const float*>(&vm->args[2]));
    ReadVariant_1410598C0(&temp.arg, &value);
    int status = 1;
    int* refs;
    if (value.data.flags & 1)
    {
        refs = static_cast<int*>(MemAlloc()->Alloc(sizeof(int)));
        _ReadWriteBarrier();
        value.refs = refs;
        *refs = 1;
    }
    else
    {
        refs = value.refs;
    }
    const char* key = vm->args[1].stringObject + 0x40;
    _mm_storeu_ps(reinterpret_cast<float*>(&temp.data), _mm_loadu_ps(reinterpret_cast<const float*>(&value.data)));
    PushBool_141061CD0(vm, SetValue_140B5C010(receiver, key, temp.data));
    if (refs && --*refs == 0)
    {
        Release_1405A8E60(&value);
        Delete_14117FCF0(value.refs, sizeof(int));
    }
    ScriptNumeric::SharedState* shared = vm->shared;
    if (shared->hasError)
    {
        ScriptNumeric::SQ_HandleError_141055B50(shared->errorHandler, vm);
        status = -1;
    }
    return status;
}

} // namespace AgW2CRBTreeAndMaps
} // namespace ag_u17

// --- Merged from sv_world_ops_26.cpp ---
namespace ag_u18 {
// Server entity handle resolution and traversal helpers.
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int s32;

struct CBaseEntity;
struct CEntInfo {
    CBaseEntity* m_pEntity;
    u32 m_serialNumber;
    u32 m_pad;
    CEntInfo* m_pPrev;
    CEntInfo* m_pNext;
    u64 m_pad20;
    u64 m_pad28;
};
static_assert(sizeof(CEntInfo) == 0x30, "CEntInfo size");

struct EdictTable {
    u8 pad0[0x78];
    u8* m_base;
};

extern "C" {
    extern CEntInfo g_entInfoList[]; // 0x14241f1a8
    extern u8* g_pGlobals_14d4ec368; // 0x14d4ec368
    extern u8 g_clsBase_142895798[]; // 0x142895798
    extern u8 g_clsTarget_14289aa08[]; // 0x14289aa08

    void __cdecl shared_vfunc_cf8940(void* self, void* a, void* b); // 0x140cf8940
    void __cdecl sub_14101e1e0(CBaseEntity* ent); // 0x14101e1e0
    CBaseEntity* __cdecl DynamicCast_Ent(CBaseEntity* p, u32 unused, void* src, void* dst, int isRef); // 0x14119fa5c
}

struct CBaseHandle {
    u32 m_Index;
    __forceinline CBaseEntity* Get() const {
        if (m_Index == 0xffffffffu)
            return nullptr;
        CEntInfo& e = g_entInfoList[m_Index & 0xffffu];
        return (e.m_serialNumber == (m_Index >> 16)) ? e.m_pEntity : nullptr;
    }
    __forceinline bool IsValid() const {
        if (m_Index == 0xffffffffu)
            return false;
        CEntInfo* e = &g_entInfoList[static_cast<u16>(m_Index)];
        return e->m_serialNumber == (m_Index >> 16) && e->m_pEntity != nullptr;
    }
    __forceinline CBaseEntity* GetNoInvalid() const {
        CEntInfo* e = &g_entInfoList[static_cast<u16>(m_Index)];
        return (e->m_serialNumber != (m_Index >> 16)) ? nullptr : e->m_pEntity;
    }
};

struct CBaseEntity {
    void** vtable;
    u8 pad0[0x308];
    CBaseHandle m_h310; // 0x310
    u8 pad1[0x8c];
    CBaseHandle m_hOwner; // 0x3a0
    u8 pad2[0xec];
    void (__fastcall* m_cb490)(CBaseEntity*, void*, void*); // 0x490
    u8 pad3[0x7fc];
    CBaseHandle m_hC94; // 0xc94
    u8 pad4[0x1d40];
    CBaseHandle m_h29d8; // 0x29d8
    u8 m_flag29dc; // 0x29dc
};

extern "C" {

// @decomp va=0x140d7c740 size=72 status=cleaned symbol=CBoneFollower_vfunc_130
void __fastcall CBoneFollower_vfunc_130(CBaseEntity* self, void* a, void* b) {
    if (CBaseEntity* o = self->m_hOwner.Get()) {
        reinterpret_cast<void(__fastcall*)(CBaseEntity*, void*, void*)>(o->vtable[0x410 / 8])(o, a, b);
        return;
    }
    shared_vfunc_cf8940(self, a, b);
}

// @decomp va=0x140d6ba60 size=71 status=cleaned symbol=CMoveHelperServer_vfunc_8
bool __fastcall CMoveHelperServer_vfunc_8(void* unused, CBaseHandle* pHandle) {
    EdictTable* globals = reinterpret_cast<EdictTable*>(g_pGlobals_14d4ec368);
    void* world = *reinterpret_cast<void**>(globals->m_base + 0x3c040);
    return pHandle->Get() == world;
}

// @decomp va=0x140cd9bd0 size=113 status=cleaned symbol=sub_140cd9bd0
void __fastcall sub_140cd9bd0(CBaseEntity* self, void* a, void* b, CBaseEntity* target, bool flag) {
    reinterpret_cast<void(__fastcall*)(CBaseEntity*, void*, void*, CBaseEntity*, bool)>(self->vtable[0x9f0 / 8])(self, a, b, target, flag);
    if (target->m_h29d8.Get() != self && target->m_flag29dc == 0) {
        sub_14101e1e0(target);
    }
}

// @decomp va=0x140e04dc0 size=122 status=cleaned symbol=sub_140e04dc0
void __fastcall sub_140e04dc0(CBaseEntity* self, void* a, void* b, CBaseEntity* stopAt) {
    CBaseEntity* cur = self;
    for (;;) {
        CBaseEntity* next = cur->m_hC94.Get();
        cur = DynamicCast_Ent(next, 0, &g_clsBase_142895798, &g_clsTarget_14289aa08, 0);
        if (!cur || cur == stopAt)
            break;
    }
}

} // extern "C"
} // namespace ag_u18

// --- Merged from sv_world_ops_27.cpp ---
namespace ag_u19 {
// Server entity virtual dispatch helpers using IsValid + GetNoInvalid handle checks.
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

struct CBaseEntity;
struct CEntInfo {
    CBaseEntity* m_pEntity;
    u32 m_serialNumber;
    u32 m_pad;
    u8 m_rest[0x20];
};
static_assert(sizeof(CEntInfo) == 0x30, "CEntInfo size");

extern "C" {
    extern CEntInfo g_entInfoList[]; // 0x14241f1a8
    void __cdecl sub_140b38a40(void* p); // 0x140b38a40
}

struct CBaseHandle {
    u32 m_Index;
    __forceinline bool IsValid() const {
        if (m_Index == 0xffffffffu)
            return false;
        CEntInfo* e = &g_entInfoList[static_cast<u16>(m_Index)];
        return e->m_serialNumber == (m_Index >> 16) && e->m_pEntity != nullptr;
    }
    __forceinline CBaseEntity* GetNoInvalid() const {
        CEntInfo* e = &g_entInfoList[static_cast<u16>(m_Index)];
        return (e->m_serialNumber != (m_Index >> 16)) ? nullptr : e->m_pEntity;
    }
};

struct CBaseEntity {
    void** vtable;
    u8 pad08[0x308];
    CBaseHandle m_h310; // 0x310
    u8 pad314[0x17c];
    void (__fastcall* m_cb490)(CBaseEntity*, void*, void*); // 0x490
};

extern "C" {

// @decomp va=0x140cf8940 size=133 status=cleaned symbol=shared_vfunc_cf8940
void __fastcall shared_vfunc_cf8940(CBaseEntity* self, void* a, void* b) {
    if (self->m_cb490)
        self->m_cb490(self, a, b);
    CBaseHandle h = self->m_h310;
    if (h.IsValid()) {
        CBaseEntity* o = h.GetNoInvalid();
        reinterpret_cast<void(__fastcall*)(CBaseEntity*, void*, void*)>(o->vtable[0x410 / 8])(o, a, b);
    }
}

// @decomp va=0x140cfc2d0 size=131 status=cleaned symbol=sub_140cfc2d0
void __fastcall sub_140cfc2d0(CBaseEntity* self) {
    CBaseHandle h = self->m_h310;
    if (!h.IsValid())
        return;
    CBaseEntity* owner = h.GetNoInvalid();
    void* res = reinterpret_cast<void*(__fastcall*)(CBaseEntity*)>(owner->vtable[0x188 / 8])(owner);
    if (res)
        sub_140b38a40(res);
    if (reinterpret_cast<void*(__fastcall*)(CBaseEntity*)>(self->vtable[0x188 / 8])(self))
        reinterpret_cast<void*(__fastcall*)(CBaseEntity*)>(self->vtable[0x188 / 8])(self);
}

} // extern "C"
} // namespace ag_u19
