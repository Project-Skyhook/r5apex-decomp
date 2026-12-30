// Shared combat templates, container cleanup, and paired client/server helpers.

#include "tier0/platform.h"
#include <intrin.h>

#define VTABLE_PAD_16_SCT(p) \
    virtual void p##0() = 0; virtual void p##1() = 0; virtual void p##2() = 0; virtual void p##3() = 0; \
    virtual void p##4() = 0; virtual void p##5() = 0; virtual void p##6() = 0; virtual void p##7() = 0; \
    virtual void p##8() = 0; virtual void p##9() = 0; virtual void p##a() = 0; virtual void p##b() = 0; \
    virtual void p##c() = 0; virtual void p##d() = 0; virtual void p##e() = 0; virtual void p##f() = 0;

// ============================================================================
// CUtlRBTree<T, int> Rebalance
// ============================================================================

struct RBNode32_20_SCT
{
    s32 m_Left;             // +0x00
    s32 m_Right;            // +0x04
    s32 m_Parent;           // +0x08
    s32 m_Tag;              // +0x0c
    u8 pad_10[0x10];        // stride 0x20
};

struct CUtlRBTree32_20_SCT
{
    u64 pad_00;
    RBNode32_20_SCT* m_pElements; // +0x08
    s64 m_nAllocCount;      // +0x10
    s64 m_nGrowSize;        // +0x18
    s32 m_Root;             // +0x20
    s32 m_NumElements;      // +0x24
    s32 m_FirstFree;        // +0x28
    s32 m_LastAlloc;        // +0x2c
};

extern "C" RBNode32_20_SCT* RBTree32_20_Links_SCT(CUtlRBTree32_20_SCT* tree, s32 elem);
extern "C" void RBTree32_20_RotateLeft_SCT(CUtlRBTree32_20_SCT* tree, s32 elem);
extern "C" void RBTree32_20_RotateRight_SCT(CUtlRBTree32_20_SCT* tree, s32 elem);

// @decomp va=0x140a6d8f0 symbol=CUtlRBTree32_20_InsertRebalance_140a6d8f0 status=cleaned name=sub_140a6d8f0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CUtlRBTree32_20_InsertRebalance_140a6d8f0(CUtlRBTree32_20_SCT* self, s32 elem)
{
    while (elem != self->m_Root && RBTree32_20_Links_SCT(self, RBTree32_20_Links_SCT(self, elem)->m_Parent)->m_Tag == 0)
    {
        s32 parent = RBTree32_20_Links_SCT(self, elem)->m_Parent;
        s32 grandparent = RBTree32_20_Links_SCT(self, parent)->m_Parent;
        s32 gpLeft = RBTree32_20_Links_SCT(self, RBTree32_20_Links_SCT(self, parent)->m_Parent)->m_Left;
        RBNode32_20_SCT* gpNode = RBTree32_20_Links_SCT(self, grandparent);
        if (gpLeft == parent)
        {
            s32 uncle = gpNode->m_Right;
            if (RBTree32_20_Links_SCT(self, uncle)->m_Tag == 0)
            {
                self->m_pElements[parent].m_Tag = 1;
                self->m_pElements[uncle].m_Tag = 1;
                self->m_pElements[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (RBTree32_20_Links_SCT(self, RBTree32_20_Links_SCT(self, elem)->m_Parent)->m_Right == elem)
                {
                    elem = parent;
                    RBTree32_20_RotateLeft_SCT(self, elem);
                    parent = RBTree32_20_Links_SCT(self, elem)->m_Parent;
                    grandparent = RBTree32_20_Links_SCT(self, parent)->m_Parent;
                }
                self->m_pElements[parent].m_Tag = 1;
                self->m_pElements[grandparent].m_Tag = 0;
                RBTree32_20_RotateRight_SCT(self, grandparent);
            }
        }
        else
        {
            s32 uncle = gpNode->m_Left;
            if (RBTree32_20_Links_SCT(self, uncle)->m_Tag == 0)
            {
                self->m_pElements[parent].m_Tag = 1;
                self->m_pElements[uncle].m_Tag = 1;
                self->m_pElements[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (RBTree32_20_Links_SCT(self, RBTree32_20_Links_SCT(self, elem)->m_Parent)->m_Left == elem)
                {
                    elem = parent;
                    RBTree32_20_RotateRight_SCT(self, elem);
                    parent = RBTree32_20_Links_SCT(self, elem)->m_Parent;
                    grandparent = RBTree32_20_Links_SCT(self, parent)->m_Parent;
                }
                self->m_pElements[parent].m_Tag = 1;
                self->m_pElements[grandparent].m_Tag = 0;
                RBTree32_20_RotateLeft_SCT(self, grandparent);
            }
        }
    }
    self->m_pElements[self->m_Root].m_Tag = 1;
}

// ============================================================================
// INT_FAM 00: Median-of-three sort helpers (4x 138B)
// ============================================================================

struct SortPred_SCT
{
    void* m_pCtx;
};

extern "C" bool SortCmpA_Cl_SCT(SortPred_SCT* pred, void** a, void** b);
extern "C" bool SortCmpB_Cl_SCT(SortPred_SCT* pred, void** a, void** b);
extern "C" bool SortCmpA_Sv_SCT(SortPred_SCT* pred, void** a, void** b);
extern "C" bool SortCmpB_Sv_SCT(SortPred_SCT* pred, void** a, void** b);

template <bool (*CmpFn)(void**, void**, void**)>
static DECOMP_FORCEINLINE void Med3Unchecked_SCT(void** first, void** mid, void** last, void* pred)
{
    if (CmpFn(&pred, mid, first))
    {
        void* tmp = *mid;
        *mid = *first;
        *first = tmp;
    }
    if (CmpFn(&pred, last, mid))
    {
        void* tmp = *last;
        *last = *mid;
        *mid = tmp;
        if (CmpFn(&pred, mid, first))
        {
            void* tmp2 = *mid;
            *mid = *first;
            *first = tmp2;
        }
    }
}

// ============================================================================
// INT_FAM 01 & 03: Push weapon mod name arrays to Squirrel VM (2x 235B + 2x 187B)
// ============================================================================

struct ModDefSlot_SCT
{
    s16 m_nNameIdx;
    u8 pad_02[6];
};

struct WeaponModList_Cl_SCT
{
    u8 pad_00[0x2438];
    ModDefSlot_SCT m_Mods[0x420];
    s32 m_nNumMods; // +0x4538
};

struct WeaponModList_Sv_SCT
{
    u8 pad_00[0x2450];
    ModDefSlot_SCT m_Mods[0x420];
    s32 m_nNumMods; // +0x4550
};

struct ProjectileMods_Cl_SCT
{
    u8 pad_00[0x1310];
    u32 m_nModBits;                 // +0x1310
    u8 pad_1314[0x1c];
    WeaponModList_Cl_SCT* m_pData;  // +0x1330
};

struct ProjectileMods_Sv_SCT
{
    u8 pad_00[0x120c];
    u32 m_nModBits;                 // +0x120c
    u8 pad_1210[0x18];
    WeaponModList_Sv_SCT* m_pData;  // +0x1228
};

struct WeaponMods_Cl_SCT
{
    u8 pad_00[0x168c];
    u32 m_nModBits;                 // +0x168c
    u8 pad_1690[0x28];
    WeaponModList_Cl_SCT* m_pData;  // +0x16b8
    u8 m_ModKey[0x10];              // +0x16c0
    u8 pad_16d0[0x1a0];
    u8 m_ModCache[0x10];            // +0x1870
    u8 pad_1880[0x115a];
    u16 m_nCachedId;                // +0x29da
    u8 m_bCachedId;                 // +0x29dc
};

struct WeaponMods_Sv_SCT
{
    u8 pad_00[0x157c];
    u32 m_nModBits;                 // +0x157c
    u8 pad_1580[0x28];
    WeaponModList_Sv_SCT* m_pData;  // +0x15a8
    u8 m_ModKey[0x10];              // +0x15b0
    u8 pad_15c0[0x220];
    u8 m_ModCache[0x10];            // +0x17e0
    u8 pad_17f0[0x115a];
    u16 m_nCachedId;                // +0x294a
    u8 m_bCachedId;                 // +0x294c
};

extern "C" void sq_newarray_SCT(void* v, s32 size);
extern "C" void sq_pushstring_SCT(void* v, const char* s, s32 len);
extern "C" void sq_arrayappend_SCT(void* v, s32 idx);
extern "C" u32 WeaponGetActiveMods_Cl_SCT(WeaponMods_Cl_SCT* self);
extern "C" u32 WeaponGetActiveMods_Sv_SCT(WeaponMods_Sv_SCT* self);
extern "C" const char** g_pModNames_Cl_SCT;
extern "C" const char** g_pModNames_Sv_SCT;

// ============================================================================
// INT_FAM 02 & 18: Scalar deleting destructors (8x 52B + 2x 62B)
// ============================================================================

extern "C" void OperatorDeleteSized_SCT(void* ptr, u64 size);
extern "C" void Dtor_716530_SCT(void* self);
extern "C" void Dtor_a6cc10_SCT(void* self);
extern "C" void Dtor_4c3050_SCT(void* self);
extern "C" void Dtor_a817a0_SCT(void* self);
extern "C" void Dtor_fbc820_SCT(void* self);
extern "C" void Dtor_fea740_SCT(void* self);
extern "C" void Dtor_e012d0_SCT(void* self);
extern "C" void* g_Vtbl_9dc4a0_SCT[];
extern "C" void* g_Vtbl_fa4850_SCT[];

// ============================================================================
// INT_FAM 04: Reverse CUtlVector element cleanup (2x 175B)
// ============================================================================

struct GlobalMemAllocObj_SCT
{
    void** m_pVtbl;
};

struct PurgeElem_Cl_SCT
{
    u8 pad_00[0x1ac0];
    void* m_pSub;
};

struct PurgeVec_Cl_SCT
{
    PurgeElem_Cl_SCT* m_pMemory; // +0x00
    u8 pad_08[0x10];
    s32 m_Size;                  // +0x18
};

struct PurgeElem_Sv_SCT
{
    u8 pad_00[0x1e08];
    void* m_pSub;
};

struct PurgeVec_Sv_SCT
{
    PurgeElem_Sv_SCT* m_pMemory; // +0x00
    u8 pad_08[0x10];
    s32 m_Size;                  // +0x18
};

extern "C" GlobalMemAllocObj_SCT g_MemAllocObj_SCT;
extern "C" void CleanupSub_473210_SCT(void* p);

// ============================================================================
// INT_FAM 05: Weapon script callback invocation with shared seed (2x 148B)
// ============================================================================

struct IUniformRandomStream_SCT
{
    virtual void SetSeed(s32 seed) = 0;
};

struct ScriptArgEnt_SCT
{
    void* m_pEnt;
    u32 m_nPad08;
    u32 m_nType;
};

struct WeaponCb_SCT
{
    u8 pad_00[0x1768];
    void* m_pCbA;   // +0x1768
    u64 pad_1770;
    void* m_pCbB;   // +0x1778
};

extern "C" s32 g_nPredSeed_SCT;
extern "C" s32 g_nPredLineA_SCT;
extern "C" s32 g_nPredLineB_SCT;
extern "C" IUniformRandomStream_SCT* g_pRandomStream_SCT;
extern "C" void* g_pClientScriptVM_SCT;
extern "C" s32 SharedSeedFileLineHash_SCT(s32 seed, s32 line, s32 extra);
extern "C" void* C_BaseEntity_GetScriptInstance_SCT(void* self);
extern "C" void CallScriptFunc_SCT(void* vm, void* fn, ScriptArgEnt_SCT* args, s32 nargs, void* ret, void* a6);

// ============================================================================
// INT_FAM 06: Mutex-cached weapon mod handle lookup (2x 145B)
// ============================================================================

union SpinLock_SCT
{
    struct
    {
        volatile long m_nLock;
        u32 m_nOwner;
    };
    volatile u64 m_nRaw;
};

extern "C" SpinLock_SCT g_ModCacheLock_SCT;
extern "C" u8 g_ModCacheTable_SCT[0x60];
extern "C" u32 (*g_pfnGetCurrentThreadId_SCT)();
extern "C" void LockSlow_4630a0_SCT(SpinLock_SCT* lock);
extern "C" void LookupModId_480280_SCT(void* table, u16* out, void* key);

// ============================================================================
// INT_FAM 07 & 17: Client (6x 42B) and Server (3x 45B) EHANDLE::Get()
// ============================================================================

struct ClEntInfo_SCT
{
    void* m_pEntity;
    u32 m_SerialNumber;
    u8 pad_0c[0x14]; // stride 0x20
};

struct SvEntInfo_SCT
{
    void* m_pEntity;
    u32 m_SerialNumber;
    u8 pad_0c[0x24]; // stride 0x30
};

extern "C" ClEntInfo_SCT g_ClEntityList_SCT[];
extern "C" SvEntInfo_SCT g_SvEntityList_SCT[];

static DECOMP_FORCEINLINE void* ResolveClEHandle_SCT(const u32& rh)
{
    u32 h = rh;
    if (h != 0xFFFFFFFFu)
    {
        if (g_ClEntityList_SCT[(u16)h].m_SerialNumber == (h >> 16))
            return g_ClEntityList_SCT[(u16)h].m_pEntity;
    }
    return nullptr;
}

static DECOMP_FORCEINLINE void* ResolveSvEHandle_SCT(const u32& rh)
{
    u32 h = rh;
    if (h != 0xFFFFFFFFu)
    {
        if (g_SvEntityList_SCT[(u16)h].m_SerialNumber == (h >> 16))
            return g_SvEntityList_SCT[(u16)h].m_pEntity;
    }
    return nullptr;
}

// @decomp va=0x1409c81e0 symbol=C_PredictedFirstPersonProxy_GetEnt_1409c81e0 status=cleaned name=C_PredictedFirstPersonProxy::vfunc_54 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_PredictedFirstPersonProxy_GetEnt_1409c81e0(u8* self)
{
    return ResolveClEHandle_SCT(*(u32*)(self + 0x1330));
}

// @decomp va=0x1409dfb10 symbol=ClEHandle_Get_1409dfb10 status=cleaned name=sub_1409dfb10 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* ClEHandle_Get_1409dfb10(u8* self)
{
    return ResolveClEHandle_SCT(*(u32*)(self + 0x2864));
}

// @decomp va=0x1409e8f50 symbol=ClEHandle_Get_1409e8f50 status=cleaned name=sub_1409e8f50 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* ClEHandle_Get_1409e8f50(u8* self)
{
    return ResolveClEHandle_SCT(*(u32*)(self + 0x1328));
}

// @decomp va=0x140a413d0 symbol=ClEHandle_Get_140a413d0 status=cleaned name=sub_140a413d0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* ClEHandle_Get_140a413d0(u8* self)
{
    return ResolveClEHandle_SCT(*(u32*)(self + 0x6400));
}

// @decomp va=0x140a4d3c0 symbol=ClEHandle_Get_140a4d3c0 status=cleaned name=sub_140a4d3c0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* ClEHandle_Get_140a4d3c0(u8* self)
{
    return ResolveClEHandle_SCT(*(u32*)(self + 0x1300));
}

// @decomp va=0x140a506a0 symbol=ClEHandle_Get_140a506a0 status=cleaned name=sub_140a506a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* ClEHandle_Get_140a506a0(u8* self)
{
    return ResolveClEHandle_SCT(*(u32*)(self + 0x1698));
}

// @decomp va=0x140f92600 symbol=CPredictedFirstPersonProxy_GetEnt_140f92600 status=cleaned name=CPredictedFirstPersonProxy::vfunc_30 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CPredictedFirstPersonProxy_GetEnt_140f92600(u8* self)
{
    return ResolveSvEHandle_SCT(*(u32*)(self + 0x11f0));
}

// @decomp va=0x140fea810 symbol=CWeaponX_GetEnt_140fea810 status=cleaned name=CWeaponX::vfunc_185 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CWeaponX_GetEnt_140fea810(u8* self)
{
    return ResolveSvEHandle_SCT(*(u32*)(self + 0x29e0));
}

// @decomp va=0x141038280 symbol=SvEHandle_Get_141038280 status=cleaned name=sub_141038280 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* SvEHandle_Get_141038280(u8* self)
{
    return ResolveSvEHandle_SCT(*(u32*)(self + 0x6664));
}

// ============================================================================
// INT_FAM 08: Weapon mod recalculate wrappers (2x 110B)
// ============================================================================

struct GlobalVars_SCT
{
    u8 pad_00[0x3c];
    s32 m_nGameMode; // +0x3c
};

extern "C" GlobalVars_SCT* g_pGlobals_Cl_SCT;
extern "C" GlobalVars_SCT* g_pGlobals_Sv_SCT;
extern "C" void PreRecalcMods_Cl_SCT(WeaponMods_Cl_SCT* self);
extern "C" void PreRecalcMods_Sv_SCT(WeaponMods_Sv_SCT* self);
extern "C" bool BuildModCache_Cl_SCT(u32 mask, WeaponModList_Cl_SCT* data, void* cache, bool isMode3, bool isMode2, s32 zero);
extern "C" bool BuildModCache_Sv_SCT(u32 mask, WeaponModList_Sv_SCT* data, void* cache, bool isMode3, bool isMode2, s32 zero);
extern "C" void PostRecalcMods_Cl_SCT(WeaponMods_Cl_SCT* self);
extern "C" void PostRecalcMods_Sv_SCT(WeaponMods_Sv_SCT* self);

// ============================================================================
// INT_FAM 09, 11, 28: SmartAmmo helpers (2x 109B + 2x 101B + 2x 37B)
// ============================================================================

struct CWeaponX_Burst_Cl_SCT
{
    u8 pad_00[0x23f0];
    s32 m_nBurst;    // +0x23f0
    s32 m_nMaxBurst; // +0x23f4
};

struct CWeaponX_Burst_Sv_SCT
{
    u8 pad_00[0x2360];
    s32 m_nBurst;    // +0x2360
    s32 m_nMaxBurst; // +0x2364
};

struct IEntAsWeapon_Cl_SCT
{
    VTABLE_PAD_16_SCT(a0_) VTABLE_PAD_16_SCT(a1_) VTABLE_PAD_16_SCT(a2_) VTABLE_PAD_16_SCT(a3_)
    VTABLE_PAD_16_SCT(a4_) VTABLE_PAD_16_SCT(a5_) VTABLE_PAD_16_SCT(a6_) VTABLE_PAD_16_SCT(a7_)
    VTABLE_PAD_16_SCT(a8_) VTABLE_PAD_16_SCT(a9_) VTABLE_PAD_16_SCT(aa_) VTABLE_PAD_16_SCT(ab_)
    virtual void ac_0() = 0;
    virtual CWeaponX_Burst_Cl_SCT* AsWeapon() = 0; // +0x608 (slot 193)
};

struct IEntAsWeapon_Sv_SCT
{
    VTABLE_PAD_16_SCT(b0_) VTABLE_PAD_16_SCT(b1_) VTABLE_PAD_16_SCT(b2_) VTABLE_PAD_16_SCT(b3_)
    virtual void b4_0() = 0; virtual void b4_1() = 0; virtual void b4_2() = 0; virtual void b4_3() = 0;
    virtual void b4_4() = 0; virtual void b4_5() = 0; virtual void b4_6() = 0; virtual void b4_7() = 0;
    virtual void b4_8() = 0; virtual void b4_9() = 0;
    virtual CWeaponX_Burst_Sv_SCT* AsWeapon() = 0; // +0x250 (slot 74)
};

extern "C" void ScriptWarn_SCT(const char* msg);
extern "C" bool SmartAmmo_IsTrackingEntity_Inner_Cl_SCT(CWeaponX_Burst_Cl_SCT* w, void* target);
extern "C" bool SmartAmmo_IsTrackingEntity_Inner_Sv_SCT(CWeaponX_Burst_Sv_SCT* w, void* target);
extern "C" s32 SmartAmmo_GetNumTrackers_Inner_Cl_SCT(void* a, void* ent);
extern "C" s32 SmartAmmo_GetNumTrackers_Inner_Sv_SCT(void* a, void* ent);

// @decomp va=0x1409f2f10 symbol=SmartAmmo_IsTrackingEntity_Cl_1409f2f10 status=cleaned name=sub_1409f2f10 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool SmartAmmo_IsTrackingEntity_Cl_1409f2f10(IEntAsWeapon_Cl_SCT* ent, void* target)
{
    if (!ent)
    {
        ScriptWarn_SCT("SmartAmmo_IsTrackingEntity(): No weapon entity given.\n");
        return false;
    }
    CWeaponX_Burst_Cl_SCT* w = ent->AsWeapon();
    if (!w)
    {
        ScriptWarn_SCT("SmartAmmo_IsTrackingEntity(): Weapon entity given is not a WeaponX.\n");
        return false;
    }
    if (!target)
    {
        ScriptWarn_SCT("SmartAmmo_IsTrackingEntity(): No entity given.\n");
        return false;
    }
    return SmartAmmo_IsTrackingEntity_Inner_Cl_SCT(w, target);
}

// @decomp va=0x140fb58f0 symbol=SmartAmmo_IsTrackingEntity_Sv_140fb58f0 status=cleaned name=sub_140fb58f0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool SmartAmmo_IsTrackingEntity_Sv_140fb58f0(IEntAsWeapon_Sv_SCT* ent, void* target)
{
    if (!ent)
    {
        ScriptWarn_SCT("SmartAmmo_IsTrackingEntity(): No weapon entity given.\n");
        return false;
    }
    CWeaponX_Burst_Sv_SCT* w = ent->AsWeapon();
    if (!w)
    {
        ScriptWarn_SCT("SmartAmmo_IsTrackingEntity(): Weapon entity given is not a WeaponX.\n");
        return false;
    }
    if (!target)
    {
        ScriptWarn_SCT("SmartAmmo_IsTrackingEntity(): No entity given.\n");
        return false;
    }
    return SmartAmmo_IsTrackingEntity_Inner_Sv_SCT(w, target);
}

// @decomp va=0x1409f3030 symbol=SmartAmmo_GetMaxTargetedBurst_Cl_1409f3030 status=cleaned name=sub_1409f3030 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SmartAmmo_GetMaxTargetedBurst_Cl_1409f3030(IEntAsWeapon_Cl_SCT* ent)
{
    if (!ent)
    {
        ScriptWarn_SCT("SmartAmmo_GetMaxTargetedBurst: Weapon given is not an entity\n");
        return 1;
    }
    CWeaponX_Burst_Cl_SCT* w = ent->AsWeapon();
    if (!w)
    {
        ScriptWarn_SCT("SmartAmmo_GetMaxTargetedBurst: Weapon given is not a WeaponX\n");
        return 1;
    }
    s32 burst = w->m_nMaxBurst;
    if (burst <= 0)
        burst = w->m_nBurst;
    return burst < 1 ? 1 : burst;
}

// @decomp va=0x140fb5a20 symbol=SmartAmmo_GetMaxTargetedBurst_Sv_140fb5a20 status=cleaned name=sub_140fb5a20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SmartAmmo_GetMaxTargetedBurst_Sv_140fb5a20(IEntAsWeapon_Sv_SCT* ent)
{
    if (!ent)
    {
        ScriptWarn_SCT("SmartAmmo_GetMaxTargetedBurst: Weapon given is not an entity\n");
        return 1;
    }
    CWeaponX_Burst_Sv_SCT* w = ent->AsWeapon();
    if (!w)
    {
        ScriptWarn_SCT("SmartAmmo_GetMaxTargetedBurst: Weapon given is not a WeaponX\n");
        return 1;
    }
    s32 burst = w->m_nMaxBurst;
    if (burst <= 0)
        burst = w->m_nBurst;
    return burst < 1 ? 1 : burst;
}

// @decomp va=0x140a55950 symbol=SmartAmmo_GetNumTrackersOnEntity_Cl_140a55950 status=cleaned name=sub_140a55950 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SmartAmmo_GetNumTrackersOnEntity_Cl_140a55950(void* a, void* ent)
{
    if (!ent)
    {
        ScriptWarn_SCT("SmartAmmo_GetNumTrackersOnEntity(): no entity given.\n");
        return 0;
    }
    return SmartAmmo_GetNumTrackers_Inner_Cl_SCT(a, ent);
}

// @decomp va=0x141018790 symbol=SmartAmmo_GetNumTrackersOnEntity_Sv_141018790 status=cleaned name=sub_141018790 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SmartAmmo_GetNumTrackersOnEntity_Sv_141018790(void* a, void* ent)
{
    if (!ent)
    {
        ScriptWarn_SCT("SmartAmmo_GetNumTrackersOnEntity(): no entity given.\n");
        return 0;
    }
    return SmartAmmo_GetNumTrackers_Inner_Sv_SCT(a, ent);
}

// ============================================================================
// INT_FAM 10: Weapon active state check (2x 102B)
// ============================================================================

struct WeaponActive_Cl_SCT
{
    u8 pad_00[0x133c];
    s32 m_nFlag133c; // +0x133c
    u8 pad_1340[0x14a0];
    s32 m_nState27e0; // +0x27e0
    u8 pad_27e4[0x1dc];
    s32 m_nSlot29c0; // +0x29c0
};

struct WeaponActive_Sv_SCT
{
    u8 pad_00[0x122c];
    s32 m_nFlag122c; // +0x122c
    u8 pad_1230[0x1520];
    s32 m_nState2750; // +0x2750
    u8 pad_2754[0x1dc];
    s32 m_nSlot2930; // +0x2930
};

extern "C" bool InventoryContains_Cl_SCT(void* inv, void* w);
extern "C" bool InventoryContains_Sv_SCT(void* inv, void* w);
extern "C" void* GetSlotWeapon_Cl_SCT(void* player, s32 slot);
extern "C" void* GetSlotWeapon_Sv_SCT(void* player, s32 slot);

// ============================================================================
// INT_FAM 12: Weapon_GetImpactEffectTableForName (2x 101B)
// ============================================================================

struct IImpactTables_SCT
{
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0;
    virtual s32 FindTable(const char* name) = 0; // +0x48
};

extern "C" IImpactTables_SCT* g_pImpactTables_Cl_SCT;
extern "C" IImpactTables_SCT* g_pImpactTables_Sv_SCT;
extern "C" void EngineError_SCT(const char* fmt, ...);

// @decomp va=0x140a58480 symbol=Weapon_GetImpactEffectTableForName_Cl_140a58480 status=cleaned name=sub_140a58480 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 Weapon_GetImpactEffectTableForName_Cl_140a58480(const char* weaponName, const char* tableName)
{
    if (!*tableName)
        return 0;
    s32 idx = g_pImpactTables_Cl_SCT->FindTable(tableName);
    if (idx < 0)
        EngineError_SCT("%s - requested impact table '%s' for weapon '%s' has not been precached.\n", "Weapon_GetImpactEffectTableForName_Client", tableName, weaponName);
    return idx;
}

// @decomp va=0x14101b260 symbol=Weapon_GetImpactEffectTableForName_Sv_14101b260 status=cleaned name=sub_14101b260 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 Weapon_GetImpactEffectTableForName_Sv_14101b260(const char* weaponName, const char* tableName)
{
    if (!*tableName)
        return 0;
    s32 idx = g_pImpactTables_Sv_SCT->FindTable(tableName);
    if (idx < 0)
        EngineError_SCT("%s - requested impact table '%s' for weapon '%s' has not been precached.\n", "Weapon_GetImpactEffectTableForName", tableName, weaponName);
    return idx;
}

// ============================================================================
// INT_FAM 13: Model index -> StudioHdr lookup (2x 88B)
// ============================================================================

struct IModelInfo_SCT
{
    virtual void v0() = 0;
    virtual void* GetModel(s32 modelIdx) = 0; // +0x08
    virtual void v2() = 0; virtual void v3() = 0; virtual void v4() = 0; virtual void v5() = 0;
    virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0; virtual void v9() = 0;
    virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0; virtual void v13() = 0;
    virtual void v14() = 0; virtual void v15() = 0;
    VTABLE_PAD_16_SCT(m1_)
    virtual void m2_0() = 0; virtual void m2_1() = 0; virtual void m2_2() = 0; virtual void m2_3() = 0;
    virtual u16 GetCacheHandle(void* mdl) = 0; // +0x120 (slot 36)
};

struct IMDLCache_SCT
{
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void* GetStudioHdr(u16 handle, s32 zero) = 0; // +0x68 (slot 13)
};

extern "C" IModelInfo_SCT* g_pModelInfo_Cl_SCT;
extern "C" IModelInfo_SCT* g_pModelInfo_Sv_SCT;
extern "C" IMDLCache_SCT* g_pMDLCache_SCT;

// ============================================================================
// INT_FAM 14: Weapon::HasMod (2x 88B)
// ============================================================================

extern "C" bool FindModIndex_Cl_SCT(const char* name, WeaponModList_Cl_SCT* data, u32* outIdx);
extern "C" bool FindModIndex_Sv_SCT(const char* name, WeaponModList_Sv_SCT* data, u32* outIdx);

// @decomp va=0x140a587f0 symbol=Weapon_HasMod_Cl_140a587f0 status=cleaned name=sub_140a587f0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Weapon_HasMod_Cl_140a587f0(WeaponMods_Cl_SCT* self, const char* modName)
{
    if (!modName || !*modName)
    {
        ScriptWarn_SCT("Null string for modname");
        return false;
    }
    u32 idx;
    if (!FindModIndex_Cl_SCT(modName, self->m_pData, &idx))
        return false;
    return (self->m_nModBits & (1u << idx)) != 0;
}

// @decomp va=0x14101b720 symbol=Weapon_HasMod_Sv_14101b720 status=cleaned name=sub_14101b720 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Weapon_HasMod_Sv_14101b720(WeaponMods_Sv_SCT* self, const char* modName)
{
    if (!modName || !*modName)
    {
        ScriptWarn_SCT("Null string for modname");
        return false;
    }
    u32 idx;
    if (!FindModIndex_Sv_SCT(modName, self->m_pData, &idx))
        return false;
    return (self->m_nModBits & (1u << idx)) != 0;
}

// ============================================================================
// INT_FAM 15: NetworkVar dword setters (3x 51B)
// ============================================================================

struct INetProxy_SCT
{
    virtual void NetworkStateChanged(void* pVar) = 0;
};

struct NetEnt_SCT
{
    u8 pad_00[0x1258];
    INetProxy_SCT* m_pNetProxy_unused; // offset 0x1258 holds vtable of embedded INetProxy
};

struct NetVarOwner_SCT
{
    u8 pad_00[0x1258];
    void** m_pNetProxyVtbl; // +0x1258
    u8 pad_1260[0xa0];
    s32 m_nVar1300;         // +0x1300
    s32 m_nVar1304;         // +0x1304
    u8 pad_1308[0x28];
    s32 m_nVar1330;         // +0x1330
};

// @decomp va=0x141002520 symbol=NetVar_Set1330_141002520 status=cleaned name=sub_141002520 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void NetVar_Set1330_141002520(NetVarOwner_SCT* self, s32 val)
{
    s32* pVar = &self->m_nVar1330;
    if (*pVar != val)
    {
        INetProxy_SCT* pProxy = (INetProxy_SCT*)((u8*)pVar - 0xd8);
        pProxy->NetworkStateChanged(pVar);
        *pVar = val;
    }
}

// @decomp va=0x141020690 symbol=NetVar_Set1300_141020690 status=cleaned name=sub_141020690 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void NetVar_Set1300_141020690(NetVarOwner_SCT* self, s32 val)
{
    s32* pVar = &self->m_nVar1300;
    if (*pVar != val)
    {
        INetProxy_SCT* pProxy = (INetProxy_SCT*)((u8*)pVar - 0xa8);
        pProxy->NetworkStateChanged(pVar);
        *pVar = val;
    }
}

// @decomp va=0x1410206d0 symbol=NetVar_Set1304_1410206d0 status=cleaned name=sub_1410206d0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void NetVar_Set1304_1410206d0(NetVarOwner_SCT* self, s32 val)
{
    s32* pVar = &self->m_nVar1304;
    if (*pVar != val)
    {
        INetProxy_SCT* pProxy = (INetProxy_SCT*)((u8*)pVar - 0xac);
        pProxy->NetworkStateChanged(pVar);
        *pVar = val;
    }
}

// ============================================================================
// INT_FAM 16: IsPlayer / IsNPC flag check (2x 76B)
// ============================================================================

struct ICombatEnt_Cl_SCT
{
    VTABLE_PAD_16_SCT(c0_) VTABLE_PAD_16_SCT(c1_) VTABLE_PAD_16_SCT(c2_) VTABLE_PAD_16_SCT(c3_)
    VTABLE_PAD_16_SCT(c4_) VTABLE_PAD_16_SCT(c5_) VTABLE_PAD_16_SCT(c6_) VTABLE_PAD_16_SCT(c7_)
    VTABLE_PAD_16_SCT(c8_)
    virtual void c9_0() = 0; virtual void c9_1() = 0; virtual void c9_2() = 0; virtual void c9_3() = 0;
    virtual void c9_4() = 0; virtual void c9_5() = 0; virtual void c9_6() = 0; virtual void c9_7() = 0;
    virtual void c9_8() = 0; virtual void c9_9() = 0; virtual void c9_a() = 0; virtual void c9_b() = 0;
    virtual bool IsPlayer() = 0; // +0x4e0 (slot 156)
    virtual void c9_d() = 0;
    virtual bool IsNPC() = 0;    // +0x4f0 (slot 158)

    u8 pad_08[0xb48];
    u32 m_nNPCFlags; // +0xb50
    u8 pad_b54[0x210];
    bool m_bPlayerFlag; // +0xd64
};

struct ICombatEnt_Sv_SCT
{
    VTABLE_PAD_16_SCT(s0_) VTABLE_PAD_16_SCT(s1_) VTABLE_PAD_16_SCT(s2_) VTABLE_PAD_16_SCT(s3_)
    VTABLE_PAD_16_SCT(s4_) VTABLE_PAD_16_SCT(s5_)
    virtual void s6_0() = 0; virtual void s6_1() = 0;
    virtual bool IsPlayer() = 0; // +0x310 (slot 98)
    virtual void s6_3() = 0;
    virtual bool IsNPC() = 0;    // +0x320 (slot 100)

    u8 pad_08[0xb08];
    u32 m_nNPCFlags; // +0xb10
    u8 pad_b14[0x368];
    bool m_bPlayerFlag; // +0xe7c
};

// @decomp va=0x140a13f20 symbol=Ent_IsFlaggedCombatant_Cl_140a13f20 status=cleaned name=sub_140a13f20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Ent_IsFlaggedCombatant_Cl_140a13f20(ICombatEnt_Cl_SCT* self)
{
    if (self->IsPlayer())
        return self->m_bPlayerFlag;
    if (self->IsNPC())
        return (self->m_nNPCFlags >> 11) & 1;
    return false;
}

// @decomp va=0x140fd88c0 symbol=Ent_IsFlaggedCombatant_Sv_140fd88c0 status=cleaned name=sub_140fd88c0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Ent_IsFlaggedCombatant_Sv_140fd88c0(ICombatEnt_Sv_SCT* self)
{
    if (self->IsPlayer())
        return self->m_bPlayerFlag;
    if (self->IsNPC())
        return (self->m_nNPCFlags >> 11) & 1;
    return false;
}

// ============================================================================
// INT_FAM 19: GameMode string prefix check (2x 60B)
// ============================================================================

extern "C" s32 Q_stricmp_SCT(const char* a, const char* b);

// ============================================================================
// INT_FAM 20: Weapon skin/slot fallback setter (2x 59B)
// ============================================================================

extern "C" s32 GetCurVal_Cl_SCT(void* self);
extern "C" s32 GetCurVal_Sv_SCT(void* self);
extern "C" bool TrySetVal_Cl_SCT(void* self, s32 v);
extern "C" bool TrySetVal_Sv_SCT(void* self, s32 v);

// ============================================================================
// INT_FAM 21: CTraceFilterGrenadeArc::ShouldHitEntity (2x 58B)
// ============================================================================

struct TraceEntCheck_SCT
{
    u8 pad_00[0x60];
    void* m_pOwner; // +0x60
};

struct TraceFilterGrenade_SCT
{
    u8 pad_00[0xe8];
    u8 m_FilterSub[8]; // +0xe8
};

extern "C" void* g_pWorldEnt_Cl_SCT;
extern "C" void* g_pWorldEnt_Sv_SCT;
extern "C" u8 CheckFilterSub_Cl_SCT(void* ent, void* sub);
extern "C" u8 CheckFilterSub_Sv_SCT(void* ent, void* sub);

// @decomp va=0x1409e9040 symbol=CTraceFilterGrenadeArc_Cl_ShouldHit_1409e9040 status=cleaned name=CTraceFilterGrenadeArc_Client::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CTraceFilterGrenadeArc_Cl_ShouldHit_1409e9040(TraceFilterGrenade_SCT* self, TraceEntCheck_SCT* ent)
{
    void* owner = ent->m_pOwner;
    if (owner && owner != g_pWorldEnt_Cl_SCT && CheckFilterSub_Cl_SCT(ent, self->m_FilterSub))
        return true;
    return false;
}

// @decomp va=0x140faf090 symbol=CTraceFilterGrenadeArc_Sv_ShouldHit_140faf090 status=cleaned name=CTraceFilterGrenadeArc::vfunc_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CTraceFilterGrenadeArc_Sv_ShouldHit_140faf090(TraceFilterGrenade_SCT* self, TraceEntCheck_SCT* ent)
{
    void* owner = ent->m_pOwner;
    if (owner && owner != g_pWorldEnt_Sv_SCT && CheckFilterSub_Sv_SCT(ent, self->m_FilterSub))
        return true;
    return false;
}

// ============================================================================
// INT_FAM 23: Weapon armor type getter (2x 51B)
// ============================================================================

struct WeaponArmor_Cl_SCT
{
    u8 pad_00[0x1aa8];
    s32 m_nBaseArmor; // +0x1aa8
    s32 m_nAltArmor;  // +0x1aac
};

struct WeaponArmor_Sv_SCT
{
    u8 pad_00[0x1a18];
    s32 m_nBaseArmor; // +0x1a18
    s32 m_nAltArmor;  // +0x1a1c
};

// @decomp va=0x140a5b020 symbol=Weapon_GetArmorDamage_Cl_140a5b020 status=cleaned name=sub_140a5b020 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 Weapon_GetArmorDamage_Cl_140a5b020(WeaponArmor_Cl_SCT* self, u32 armorType)
{
    if (armorType <= 1u)
    {
        if (armorType == 1u && self->m_nAltArmor >= 0)
            return self->m_nAltArmor;
        return self->m_nBaseArmor;
    }
    ScriptWarn_SCT("Invalid armortype value.");
    return 0;
}

// @decomp va=0x14101e8e0 symbol=Weapon_GetArmorDamage_Sv_14101e8e0 status=cleaned name=sub_14101e8e0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 Weapon_GetArmorDamage_Sv_14101e8e0(WeaponArmor_Sv_SCT* self, u32 armorType)
{
    if (armorType <= 1u)
    {
        if (armorType == 1u && self->m_nAltArmor >= 0)
            return self->m_nAltArmor;
        return self->m_nBaseArmor;
    }
    ScriptWarn_SCT("Invalid armortype value.");
    return 0;
}

// ============================================================================
// INT_FAM 25, 26, 27, 29: Small repeated wrappers (3x 28B + 3x 27B + 2x 39B + 2x 26B)
// ============================================================================

extern "C" void* GetPanelMgr_SCT();
extern "C" void* RegisterPanel_SCT(void* mgr, const char* name);
extern "C" void BaseCall_cf7b80_SCT(void* self);
extern "C" void PostCall_f9e990_SCT(void* self);
extern "C" void BaseCall_fb0d90_SCT(void* self);
extern "C" void PostCall_fc3ff0_SCT(void* self);
extern "C" void BaseCall_e97bd0_SCT(void* self);
extern "C" void PostCall_eb6500_SCT(void* self);
extern "C" bool BaseShouldCollide_Cl_SCT(void* self, s32 a2, s32 group);
extern "C" bool BaseShouldCollide_Sv_SCT(void* self, s32 a2, s32 group);
extern "C" void PlaySoundA_Cl_SCT(void* self, const char* name);
extern "C" void PlaySoundB_Cl_SCT(void* self, const char* name);

// @decomp va=0x140a23cc0 symbol=ScriptMenu_vfunc35_140a23cc0 status=cleaned name=ScriptMenu::vfunc_35 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* ScriptMenu_vfunc35_140a23cc0()
{
    return RegisterPanel_SCT(GetPanelMgr_SCT(), "ScriptMenu");
}

// @decomp va=0x140a6bc00 symbol=CBaseViewport_vfunc35_140a6bc00 status=cleaned name=CBaseViewport::vfunc_35 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CBaseViewport_vfunc35_140a6bc00()
{
    return RegisterPanel_SCT(GetPanelMgr_SCT(), "CBaseViewport");
}

// @decomp va=0x140a6ddc0 symbol=CIconPanel_vfunc35_140a6ddc0 status=cleaned name=CIconPanel::vfunc_35 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CIconPanel_vfunc35_140a6ddc0()
{
    return RegisterPanel_SCT(GetPanelMgr_SCT(), "CIconPanel");
}

// @decomp va=0x140f9e970 symbol=CGrappleHook_vfunc134_140f9e970 status=cleaned name=CGrappleHook::vfunc_134 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CGrappleHook_vfunc134_140f9e970(void* self)
{
    BaseCall_cf7b80_SCT(self);
    PostCall_f9e990_SCT(self);
}

// @decomp va=0x140fc4160 symbol=CCrossbowBolt_vfunc309_140fc4160 status=cleaned name=CCrossbowBolt::vfunc_309 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CCrossbowBolt_vfunc309_140fc4160(void* self)
{
    BaseCall_fb0d90_SCT(self);
    PostCall_fc3ff0_SCT(self);
}

// @decomp va=0x14103a4b0 symbol=CNPC_SentryTurret_vfunc24_14103a4b0 status=cleaned name=CNPC_SentryTurret::vfunc_24 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CNPC_SentryTurret_vfunc24_14103a4b0(void* self)
{
    BaseCall_e97bd0_SCT(self);
    PostCall_eb6500_SCT(self);
}

// @decomp va=0x140a4d750 symbol=Weapon_PlaySoundA_Cl_140a4d750 status=cleaned name=sub_140a4d750 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_PlaySoundA_Cl_140a4d750(void* self, const char* name)
{
    if (!name || !*name)
    {
        ScriptWarn_SCT("Null string for sound");
        return;
    }
    PlaySoundA_Cl_SCT(self, name);
}

// @decomp va=0x140a4de90 symbol=Weapon_PlaySoundB_Cl_140a4de90 status=cleaned name=sub_140a4de90 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_PlaySoundB_Cl_140a4de90(void* self, const char* name)
{
    if (!name || !*name)
    {
        ScriptWarn_SCT("Null string for sound");
        return;
    }
    PlaySoundB_Cl_SCT(self, name);
}


// ============================================================================
// Batch 1A: Shared Weapon, Entity & VGUI Integer Operations
// ============================================================================

struct EntInfo_Cl_B1
{
    u8* m_pEntity;      // +0x00
    u32 m_SerialNumber; // +0x08
    u8 pad_0c[0x14];    // stride 0x20
};

struct EntInfo_Sv_B1
{
    u8* m_pEntity;      // +0x00
    u32 m_SerialNumber; // +0x08
    u8 pad_0c[0x24];    // stride 0x30
};

extern "C" EntInfo_Cl_B1 g_ClEntList_B1[0x10000];
extern "C" EntInfo_Sv_B1 g_SvEntList_B1[0x10000];

static DECOMP_FORCEINLINE u8* ResolveClEHandle_B1(const u32& rh)
{
    u32 h = rh;
    if (h != 0xFFFFFFFFu)
    {
        if (g_ClEntList_B1[(u16)h].m_SerialNumber == (h >> 16))
            return g_ClEntList_B1[(u16)h].m_pEntity;
    }
    return nullptr;
}

static DECOMP_FORCEINLINE u8* ResolveSvEHandle_B1(const u32& rh)
{
    u32 h = rh;
    if (h != 0xFFFFFFFFu)
    {
        if (g_SvEntList_B1[(u16)h].m_SerialNumber == (h >> 16))
            return g_SvEntList_B1[(u16)h].m_pEntity;
    }
    return nullptr;
}

// --- 0x140ff8f00 (224B) & 0x140a35c70 (206B): LockStudioHdr + activity sequence lookup ---
struct IModelInfo_B1
{
    virtual void v0() = 0;
    virtual void* GetModel(s32 idx) = 0; // +0x08
    virtual s32 GetModelIndex(const char* name) = 0; // +0x10
};

struct IRenderable_B1
{
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void va() = 0;
    virtual void* GetModel() = 0; // +0x58
};

struct StudioHdrWrap_B1
{
    u64 pad_00;
    void* m_pStudioHdr; // +0x08
};

extern "C" IModelInfo_B1* g_pModelInfo_Sv_B1;
extern "C" IModelInfo_B1* g_pModelInfo_Cl_B1;
extern "C" void CBaseAnimating_LockStudioHdr_Sv_B1(u8* self);
extern "C" void CBaseAnimating_LockStudioHdr_Cl_B1(u8* self);
extern "C" s32 GatherActMods_Sv_B1(u8* self, s32* mods);
extern "C" bool SelectWeightedSeq_Sv_B1(u8* self, s32 act, s32* mods, s32 count);
extern "C" s32 GatherActMods_Cl_B1(u8* self, s32* mods);
extern "C" bool SelectWeightedSeq_Cl_B1(u8* self, s32 act, s32* mods, s32 count);

// --- 0x1409e6c00 (212B): Copy 3 state bytes + 2-arg script callback + base tail-call ---
extern "C" void* g_pCopyStateCallback_B1;
extern "C" void BaseCopyState_621930_B1(u8* self, bool flag, u8* other);

// --- VGUI Panel Cluster: 0x140a6e170 (211B), 0x140a6bca0 (206B), 0x140a6c1e0 (128B), 0x140a6e250 (121B), 0x140a6bd70 (90B) ---
struct IVPanel_B1
{
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
    virtual void GetPos(u64 vpanel, s32& x, s32& y) = 0; // +0x18
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void va() = 0; virtual void vb() = 0;
    virtual void GetSize(u64 vpanel, s32& w, s32& h) = 0; // +0x60
    VTABLE_PAD_16_SCT(p1_) VTABLE_PAD_16_SCT(p2_) VTABLE_PAD_16_SCT(p3_) VTABLE_PAD_16_SCT(p4_)
    virtual void p5_0() = 0; virtual void p5_1() = 0; virtual void p5_2() = 0; virtual void p5_3() = 0;
    virtual void p5_4() = 0; virtual void p5_5() = 0; virtual void p5_6() = 0;
    virtual void MoveToBack(u64 vpanel) = 0; // +0x2a0 (slot 84)
};

struct IPanelBase_B1
{
    virtual u64 GetVPanel() = 0; // +0x00
    VTABLE_PAD_16_SCT(b1_) VTABLE_PAD_16_SCT(b2_) VTABLE_PAD_16_SCT(b3_)
    virtual void b4_0() = 0; virtual void b4_1() = 0;
    virtual void SetBgColor(u32 col) = 0; // +0x210 (slot 66)
    virtual void SetFgColor(u32 col) = 0; // +0x218 (slot 67)
    virtual void b4_4() = 0; virtual void b4_5() = 0; virtual void b4_6() = 0; virtual void b4_7() = 0;
    virtual void b4_8() = 0; virtual void b4_9() = 0; virtual void b4_a() = 0; virtual void b4_b() = 0;
    virtual void b4_c() = 0; virtual void b4_d() = 0; virtual void b4_e() = 0; virtual void b4_f() = 0;
    virtual void b5_0() = 0; virtual void b5_1() = 0; virtual void b5_2() = 0; virtual void b5_3() = 0;
    virtual void b5_4() = 0; virtual void b5_5() = 0;
    virtual void SetScheme(u32 scheme) = 0; // +0x2d0 (slot 90)
};

struct ISchemeManager_B1
{
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0; virtual void v4() = 0;
    virtual u32 GetScheme(const char* tag) = 0; // +0x28
};

struct IScheme_B1
{
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0; virtual void v4() = 0;
    virtual u32* GetColor(u32* out, const char* name, u32 defaultCol) = 0; // +0x28
};

struct IViewportPanel_B1
{
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void Update() = 0; // +0x20
    virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0;
    virtual void v9() = 0; virtual void va() = 0; virtual void vb() = 0;
    virtual bool NeedsUpdate() = 0; // +0x60
};

extern "C" IVPanel_B1* g_pVGuiPanel_B1;
extern "C" ISchemeManager_B1* g_pSchemeMgr_B1;
extern "C" u8 g_HudIcons_B1;
extern "C" void DrawHudIcon_6f1580_B1(u8* icon, s32 x, s32 y, s32 w, s32 h, u8* color);
extern "C" void* GetHudIcon_6f1b50_B1(u8* mgr, const char* name);
extern "C" void Panel_ApplySchemeSettings_4c98c0_B1(u8* self, IScheme_B1* scheme);
extern "C" void Frame_ApplySchemeSettings_4a6860_B1(u8* self, IScheme_B1* scheme);
extern "C" void Frame_Ctor_4a3b70_B1(u8* self, void* parent, const char* name, bool showTaskbar, bool popup);
extern "C" void Frame_Init_4a4d60_B1(u8* self);
extern "C" void Panel_SetPaintBg_4cdfd0_B1(u8* self, bool enabled);
extern "C" void* g_vftable_BackGroundPanel_B1;

// --- RandomStream save/restore wrappers: 0x140a4e420 (190B), 0x140a4d550 (133B), 0x1410115d0 (133B), 0x140a4de10 (120B), 0x140a4ea30 (113B) ---
struct IPredictionRandom_B1
{
    virtual void SetState(s32 state) = 0; // +0x00
    virtual s32 GetState() = 0;           // +0x08
    virtual void v2() = 0;
    virtual void EndScope(s32 a, s32 b) = 0; // +0x18
};

struct ConVarInt_B1
{
    u8 pad_00[0x6c];
    s32 m_nValue; // +0x6c
};

extern "C" IPredictionRandom_B1* g_pPredRandom_Cl_B1;
extern "C" IPredictionRandom_B1* g_pPredRandom_SvObj_B1; // actually object, not ptr!
struct PredRandomObj_B1
{
    void** vtable;
};
extern "C" PredRandomObj_B1 g_PredRandom_Sv_B1;
extern "C" ConVarInt_B1* g_pConVarSoundSuppress_B1;
extern "C" u8 g_bInPrediction_B1;
extern "C" u8 g_bFirstTimePredicted_B1;
extern "C" void PlayAttachmentFX_Cl_a00a20_B1(u8* self, void* a2, void* a3, const char* attach, u8 a5, u8 a6, s32 neg1, s32 zero);
extern "C" void PlaySoundA_9a7570_B1(u8* self, const char* sound);
extern "C" void PlaySoundB_9a7690_B1(u8* self, const char* sound);
extern "C" void PlayEffect_a01070_B1(u8* self, void* a2, void* a3);
extern "C" bool IsSuppressed_ffd790_B1(u8* self);
extern "C" void PlayEffect_Sv_fc59c0_B1(u8* self, void* a2, void* a3);

// --- Server NetVar wrappers: 0x141013d00 (185B), 0x141000bf0 (174B), 0x141000b80 (100B), 0x1410202b0 (86B), 0x14101e990 (78B) ---
struct IModelStringTable_B1
{
    virtual void v0() = 0; virtual void v1() = 0;
    virtual s32 GetSequenceIndex(void* unused) = 0; // +0x10
};

extern "C" s32 Weapon_GetAmmoPool_Sv_14101da20(u8* self);
extern "C" s32 Weapon_GetAmmoCount_Sv_14101dd30(u8* self, s32 pool);
extern "C" s32 Weapon_ClampAmmo_Sv_14101cca0(u8* self, s32 count);
extern "C" void Weapon_SetAmmo_Sv_14101dc30(u8* self, s32 pool, s32 count);
extern "C" s32 Weapon_LookupAct_Sv_cc7e60_B1(u8* self, void* arg);
extern "C" void Weapon_OnStateChangedA_1410078b0(u8* self);
extern "C" void Weapon_OnStateChangedB_141007ad0(u8* self, s32 zero);
extern "C" void ScriptWarnFmt1_B1(const char* fmt, s32 a1, s32 a2);

// @decomp va=0x1410202b0 symbol=Weapon_ForceReload_Sv_1410202b0 status=cleaned name=sub_1410202b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_ForceReload_Sv_1410202b0(u8* self)
{
    if (*(u8*)(self + 0x129c) != 1)
    {
        ((INetProxy_SCT*)(self + 0x1258))->NetworkStateChanged(self + 0x129c);
        *(u8*)(self + 0x129c) = 1;
    }
    if (*(s32*)(self + 0x1234) == 1)
    {
        Weapon_OnStateChangedA_1410078b0(self);
        Weapon_OnStateChangedB_141007ad0(self, 0);
    }
}

// --- Constructors: 0x1409ee090 (173B), 0x140a0e370 (87B) ---
extern "C" void BaseEnt_Ctor_6161b0_B1(u8* self);
extern "C" void CollideProp_MarkDirty_7f12f0_B1(u8* prop);
extern "C" void* g_vt_9ee090_0_B1;
extern "C" void* g_vt_9ee090_10_B1;
extern "C" void* g_vt_9ee090_18_B1;
extern "C" void* g_vt_9ee090_20_B1;
extern "C" void* g_vt_9ee090_28_B1;
extern "C" void* g_vt_a0e370_0_B1;
extern "C" void* g_vt_a0e370_10_B1;
extern "C" void* g_vt_a0e370_18_B1;
extern "C" void* g_vt_a0e370_20_B1;
extern "C" void* g_vt_a0e370_28_B1;

// --- 0x140a39db0 (159B): SetDroppedModel ---
extern "C" const char* Ent_GetClassName_620990_B1(u8* self);
extern "C" void DevWarning_8ddc70_B1(const char* fmt, s32 idx, const char* target, const char* cls, const char* model);
extern "C" void Ent_SetModelByIndex_7dbe00_B1(u8* self, s32 idx);

// --- 0x14101de20 (155B) & 0x140a5a9f0 (152B): GetWeaponPrimaryAmmoCountMax ---
extern "C" bool CheckWeaponAmmoArg_Sv_14101dd90(u8* self, s32 pool, const char* fnName);
extern "C" bool CheckWeaponAmmoArg_Cl_140a5a950(u8* self, s32 pool, const char* fnName);

// --- 0x1410360d0 (143B) & 0x141036360 (143B): NPC Script event forwarders ---
extern "C" void* NPC_GetEventKey_7bee60_B1(u8* self);
extern "C" s32 NPC_FindEventSlot_c18a70_B1(void* arg, void* key, s32 a3, s32 a4, void* a5);
extern "C" void NPC_DispatchEventInt_c191c0_B1(u8* owner, void* arg, s32 slot, s32 val);
extern "C" void NPC_DispatchEventPtr_c19690_B1(u8* owner, void* arg, s32 slot, void* val);

// --- 0x140fcb9d0 (142B) & 0x140fcb970 (89B): CMissile Save/Restore ---
struct ISaveRestore_B1
{
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual s32 RestoreFields(void* data, void* datamap) = 0; // +0x10
    virtual void v3() = 0;
    virtual s32 SaveFields(void* data, void* datamap) = 0; // +0x20
};

extern "C" s32 BaseEnt_Restore_cf99b0_B1(u8* self, ISaveRestore_B1* restore);
extern "C" s32 BaseEnt_Save_cf9890_B1(u8* self, ISaveRestore_B1* save);
extern "C" u8 g_MissileDataMapA_B1;
extern "C" u8 g_MissileDataMapB_B1;

// @decomp va=0x140fcb9d0 symbol=CMissile_Restore_140fcb9d0 status=cleaned name=CMissile::vfunc_37 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 CMissile_Restore_140fcb9d0(u8* self, ISaveRestore_B1* restore)
{
    s32 ok = BaseEnt_Restore_cf99b0_B1(self, restore);
    if (g_pModelInfo_Sv_B1->GetModel(*(s16*)(self + 0xde)))
        CBaseAnimating_LockStudioHdr_Sv_B1(self);
    if (!ok)
        return 0;

    if (*(u8*)(self + 0x24f2))
        return restore->RestoreFields(self + 0x24f4, &g_MissileDataMapA_B1);
    return restore->RestoreFields(self + 0x24f4, &g_MissileDataMapB_B1);
}

// @decomp va=0x140fcb970 symbol=CMissile_Save_140fcb970 status=cleaned name=CMissile::vfunc_36 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 CMissile_Save_140fcb970(u8* self, ISaveRestore_B1* save)
{
    s32 ok = BaseEnt_Save_cf9890_B1(self, save);
    if (!ok)
        return 0;

    if (*(u8*)(self + 0x24f2))
        return save->SaveFields(self + 0x24f4, &g_MissileDataMapA_B1);
    return save->SaveFields(self + 0x24f4, &g_MissileDataMapB_B1);
}

// --- 0x140a0ea00 (139B): C_Zipline::vfunc_24 ---
struct GlobalVarsTick_B1
{
    u8 pad_00[0x10];
    s32 m_nTickCount; // +0x10
    u8 pad_14[0x14];
    u32 m_nCurTimeBits; // +0x28
    u8 pad_2c[0x10];
    s32 m_nGameMode; // +0x3c
    s32 m_nSimTick;  // +0x40
};

extern "C" GlobalVarsTick_B1* g_pGlobalsTick_Cl_B1;
extern "C" GlobalVarsTick_B1* g_pGlobalsTick_Sv_B1;
extern "C" u8* g_pClassFlagsTable_Cl_B1;

// --- 0x140f93720 (131B): CPredictedFirstPersonProxy::vfunc_22 ---
struct ISvPlayerCheck_B1
{
    VTABLE_PAD_16_SCT(s0_) VTABLE_PAD_16_SCT(s1_) VTABLE_PAD_16_SCT(s2_) VTABLE_PAD_16_SCT(s3_)
    VTABLE_PAD_16_SCT(s4_)
    virtual void s5_0() = 0; virtual void s5_1() = 0; virtual void s5_2() = 0; virtual void s5_3() = 0;
    virtual void s5_4() = 0; virtual void s5_5() = 0; virtual void s5_6() = 0; virtual void s5_7() = 0;
    virtual void s5_8() = 0; virtual void s5_9() = 0; virtual void s5_a() = 0; virtual void s5_b() = 0;
    virtual void s5_c() = 0;
    virtual bool IsPlayer() = 0; // +0x2e8 (slot 93)
};

// @decomp va=0x140f93720 symbol=CPredictedFirstPersonProxy_GetTransmitMask_140f93720 status=cleaned name=CPredictedFirstPersonProxy::vfunc_22 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CPredictedFirstPersonProxy_GetTransmitMask_140f93720(u8* self, u64* outMask)
{
    outMask[0] = 0;
    outMask[1] = 0;
    u8* owner = ResolveSvEHandle_B1(*(const u32*)(self + 0x11f0));
    if (owner && ((ISvPlayerCheck_B1*)owner)->IsPlayer())
    {
        u32 bit = (u32)(*(s16*)(owner + 0x58) - 1);
        outMask[bit >> 6] |= (1ull << (bit & 0x3fu));
    }
}

// --- 0x1409f5ee0 (127B): SmartAmmo max burst query ---
struct IWeaponBurst_Cl_B1
{
    VTABLE_PAD_16_SCT(w0_) VTABLE_PAD_16_SCT(w1_) VTABLE_PAD_16_SCT(w2_) VTABLE_PAD_16_SCT(w3_)
    VTABLE_PAD_16_SCT(w4_) VTABLE_PAD_16_SCT(w5_) VTABLE_PAD_16_SCT(w6_) VTABLE_PAD_16_SCT(w7_)
    VTABLE_PAD_16_SCT(w8_)
    virtual void w9_0() = 0; virtual void w9_1() = 0; virtual void w9_2() = 0; virtual void w9_3() = 0;
    virtual void w9_4() = 0; virtual void w9_5() = 0; virtual void w9_6() = 0; virtual void w9_7() = 0;
    virtual bool IsPlayer() = 0; // +0x4c0 (slot 152)
    virtual void w9_9() = 0; virtual void w9_a() = 0; virtual void w9_b() = 0; virtual void w9_c() = 0;
    virtual void w9_d() = 0; virtual void w9_e() = 0; virtual void w9_f() = 0;
    VTABLE_PAD_16_SCT(wa_)
    virtual void wb_0() = 0; virtual void wb_1() = 0; virtual void wb_2() = 0;
    virtual bool IsNPC() = 0; // +0x598 (slot 179)
};

extern "C" u8* g_pNPCSettingsArray_Cl_B1;

// --- 0x140a5c260 (121B): Cl weapon event handler 0x78 ---
extern "C" bool Weapon_HandleEventInner_a515e0_B1(u8* self, s32 eventId, void* arg);
extern "C" void BaseEnt_HandleEvent_5f3d50_B1(u8* self, void* a3, void* a4, s32 eventId, void* arg, void* z1, void* z2);

// --- 0x141003830 (117B) & 0x140a3e560 (112B): CheckPlayerAndForward ---
struct IClPlayerCheck_B1
{
    VTABLE_PAD_16_SCT(c0_) VTABLE_PAD_16_SCT(c1_) VTABLE_PAD_16_SCT(c2_) VTABLE_PAD_16_SCT(c3_)
    VTABLE_PAD_16_SCT(c4_) VTABLE_PAD_16_SCT(c5_) VTABLE_PAD_16_SCT(c6_) VTABLE_PAD_16_SCT(c7_)
    VTABLE_PAD_16_SCT(c8_)
    virtual void c9_0() = 0; virtual void c9_1() = 0; virtual void c9_2() = 0; virtual void c9_3() = 0;
    virtual void c9_4() = 0; virtual void c9_5() = 0; virtual void c9_6() = 0;
    virtual bool IsPlayer() = 0; // +0x4b8 (slot 151)
    virtual void c9_8() = 0; virtual void c9_9() = 0; virtual void c9_a() = 0; virtual void c9_b() = 0;
    virtual void c9_c() = 0; virtual void c9_d() = 0; virtual void c9_e() = 0; virtual void c9_f() = 0;
    virtual void ca_0() = 0; virtual void ca_1() = 0; virtual void ca_2() = 0; virtual void ca_3() = 0;
    virtual void ca_4() = 0; virtual void ca_5() = 0; virtual void ca_6() = 0; virtual void ca_7() = 0;
    virtual void ca_8() = 0; virtual void ca_9() = 0;
    virtual u8* AsPlayer() = 0; // +0x550 (slot 170)
};

extern "C" bool Weapon_CanUseByPlayer_Sv_141004770(u8* self, u8* player);
extern "C" bool Weapon_CanUseByPlayer_Cl_140a3f890(u8* self, u8* player);
extern "C" const char* Ent_GetDebugName_Sv_b61e30_B1(u8* ent);
extern "C" const char* Ent_GetDebugName_Cl_7dc230_B1(u8* ent);
extern "C" void ScriptWarnFmtS_B1(const char* fmt, const char* str);

// @decomp va=0x141003830 symbol=Weapon_CanUseByEnt_Sv_141003830 status=cleaned name=sub_141003830 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Weapon_CanUseByEnt_Sv_141003830(u8* self, u8* ent)
{
    if (!ent || !((ISvPlayerCheck_B1*)ent)->IsPlayer())
    {
        const char* name = ent ? Ent_GetDebugName_Sv_b61e30_B1(ent) : "<NULL>";
        ScriptWarnFmtS_B1("entity %s is not a player", name);
        return false;
    }
    u8* player = ((ISvPlayerCheck_B1*)ent)->IsPlayer() ? ent : nullptr;
    return Weapon_CanUseByPlayer_Sv_141004770(self, player);
}

// @decomp va=0x140a3e560 symbol=Weapon_CanUseByEnt_Cl_140a3e560 status=cleaned name=sub_140a3e560 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Weapon_CanUseByEnt_Cl_140a3e560(u8* self, u8* ent)
{
    if (!ent || !((IClPlayerCheck_B1*)ent)->IsPlayer())
    {
        const char* name = ent ? Ent_GetDebugName_Cl_7dc230_B1(ent) : "<NULL>";
        ScriptWarnFmtS_B1("entity %s is not a player", name);
        return false;
    }
    u8* player = ((IClPlayerCheck_B1*)ent)->AsPlayer();
    return Weapon_CanUseByPlayer_Cl_140a3f890(self, player);
}

// --- 0x140faaf90 (113B): Weapon_HasModByName_Sv ---
struct WeaponAssetEntry_B1
{
    u64 pad_00;
    u64 pad_08;
    void* m_pModTable; // +0x10
};

extern "C" WeaponAssetEntry_B1* g_pWeaponAssetTable_Sv_B1;
extern "C" bool LookupModBit_c77910_B1(const char* name, void* table, u32* outBit);

// --- 0x140fac390 (111B): SetWeaponClassname ---
struct IWeaponClassLookup_B1
{
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0;
    virtual s32 FindClassIndex(const char* name) = 0; // +0x48
};

extern "C" IWeaponClassLookup_B1* g_pWeaponClassLookup_B1;
extern "C" void Weapon_InitFromClassIdx_faae10_B1(u8* self, s32 idx, s32 mods);

// @decomp va=0x140fac390 symbol=Weapon_SetClassname_Sv_140fac390 status=cleaned name=sub_140fac390 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Weapon_SetClassname_Sv_140fac390(u8* self, const char* clsName)
{
    s32 idx = g_pWeaponClassLookup_B1->FindClassIndex(clsName);
    if (idx == 0xFFFF || !clsName || !*clsName)
    {
        ScriptWarnFmtS_B1("Invalid weapon classname: '%s'", clsName ? clsName : "null");
        return false;
    }
    Weapon_InitFromClassIdx_faae10_B1(self, idx, 0);
    return true;
}

// --- 0x140a3a960 (107B): C_WeaponX::vfunc_12 ---
extern "C" bool Weapon_ShouldSkipDraw_a3b240_B1(u8* self);
extern "C" s32 BaseEnt_DrawModel_5f1050_B1(u8* self, void* a2, s32 flags, void* a4);

// --- 0x14102d380 (105B): CNPC_Spectre::vfunc_23 ---
extern "C" void Ent_SetModel_b61ab0_B1(u8* self, const char* model);
extern "C" void CAI_Combatant_Spawn_ef3030_B1(u8* self);

// --- 0x140a5bfa0 (100B): C_WeaponX::vfunc_131 ---
extern "C" void BaseEnt_OnDataChanged_623050_B1(u8* self);
extern "C" bool Weapon_RebuildModCache_8e6440_B1(u32 mask, void* info, void* cache, bool isMode3, bool isMode2, s32 zero);
extern "C" void Weapon_OnModsChanged_a584f0_B1(u8* self);

// --- Owner player queries: 0x1410193e0 (98B), 0x14101ab30 (97B), 0x140ffafb0 (94B), 0x140a56400 (86B), 0x140a57d60 (86B) ---
extern "C" u8 Player_CheckState_Sv_bf6880_B1(u8* player);
extern "C" u8 Player_CheckState_Cl_86b040_B1(u8* player);

// @decomp va=0x140a57d60 symbol=Weapon_CheckOwnerPlayer_Cl_140a57d60 status=cleaned name=sub_140a57d60 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Weapon_CheckOwnerPlayer_Cl_140a57d60(u8* self)
{
    u8* owner = ResolveClEHandle_B1(*(const u32*)(self + 0x1300));
    if (!owner)
        return false;
    u8* player = ((IClPlayerCheck_B1*)owner)->AsPlayer();
    if (!player)
        return false;
    return Player_CheckState_Cl_86b040_B1(player) != 0;
}


// ============================================================================
// Batch 2A: High-Multiplier Paired Integer Families (HI_FAM 01,02,05,06,08,09,12,14,16,21,23)
// ============================================================================

// --- HI_FAM 05 & 06: CUtlRBTree<T, u16>::RotateRight & RotateLeft (4 funcs, 1,282B) ---
struct RBNode16_C8_H2
{
    u16 m_Left;   // +0x00
    u16 m_Right;  // +0x02
    u16 m_Parent; // +0x04
    u8 pad_06[0xc2]; // stride 0xc8
};

struct RBNode16_70_H2
{
    u16 m_Left;   // +0x00
    u16 m_Right;  // +0x02
    u16 m_Parent; // +0x04
    u8 pad_06[0x6a]; // stride 0x70
};

template <typename NodeT>
struct CUtlRBTree16_H2
{
    u64 pad_00;
    NodeT* m_pElements; // +0x08
    u8 pad_10[0x10];
    u16 m_Root;         // +0x20
};

extern "C" RBNode16_C8_H2* RBTree16_C8_Links_H2(CUtlRBTree16_H2<RBNode16_C8_H2>* tree, u16 idx);
extern "C" RBNode16_70_H2* RBTree16_70_Links_H2(CUtlRBTree16_H2<RBNode16_70_H2>* tree, u16 idx);

template <typename NodeT, NodeT* (*LinksFn)(CUtlRBTree16_H2<NodeT>*, u16)>
static DECOMP_FORCEINLINE void RBTree16_RotateRight_H2(CUtlRBTree16_H2<NodeT>* self, u16 elem)
{
    u16 left = LinksFn(self, elem)->m_Left;
    self->m_pElements[elem].m_Left = LinksFn(self, left)->m_Right;

    if (LinksFn(self, left)->m_Right != 0xFFFF)
        self->m_pElements[LinksFn(self, left)->m_Right].m_Parent = elem;

    if (left != 0xFFFF)
        self->m_pElements[left].m_Parent = LinksFn(self, elem)->m_Parent;

    if (elem != self->m_Root)
    {
        if (LinksFn(self, LinksFn(self, elem)->m_Parent)->m_Right == elem)
            self->m_pElements[LinksFn(self, elem)->m_Parent].m_Right = left;
        else
            self->m_pElements[LinksFn(self, elem)->m_Parent].m_Left = left;
    }
    else
    {
        self->m_Root = left;
    }

    self->m_pElements[left].m_Right = elem;
    if (elem != 0xFFFF)
        self->m_pElements[elem].m_Parent = left;
}

template <typename NodeT, NodeT* (*LinksFn)(CUtlRBTree16_H2<NodeT>*, u16)>
static DECOMP_FORCEINLINE void RBTree16_RotateLeft_H2(CUtlRBTree16_H2<NodeT>* self, u16 elem)
{
    u16 right = LinksFn(self, elem)->m_Right;
    self->m_pElements[elem].m_Right = LinksFn(self, right)->m_Left;

    if (LinksFn(self, right)->m_Left != 0xFFFF)
        self->m_pElements[LinksFn(self, right)->m_Left].m_Parent = elem;

    if (right != 0xFFFF)
        self->m_pElements[right].m_Parent = LinksFn(self, elem)->m_Parent;

    if (elem != self->m_Root)
    {
        if (LinksFn(self, LinksFn(self, elem)->m_Parent)->m_Left == elem)
            self->m_pElements[LinksFn(self, elem)->m_Parent].m_Left = right;
        else
            self->m_pElements[LinksFn(self, elem)->m_Parent].m_Right = right;
    }
    else
    {
        self->m_Root = right;
    }

    self->m_pElements[right].m_Left = elem;
    if (elem != 0xFFFF)
        self->m_pElements[elem].m_Parent = right;
}

// --- HI_FAM 01: std::_Sort_unchecked<void**, Pred> (3x 359B = 1,077B) ---
struct PtrPair_H2
{
    void** first;
    void** second;
};

extern "C" PtrPair_H2 SortPartA_H2(void** first, void** last, void* pred);
extern "C" void SortInsA_H2(void** first, void** last, void* pred);
extern "C" void SortMakeHeapA_H2(void** first, void** last, void* pred);
extern "C" void SortPopHeapA_H2(void** first, s64 hole, s64 bottom, void** val, void* pred);

extern "C" PtrPair_H2 SortPartB_H2(void** first, void** last, void* pred);
extern "C" void SortInsB_H2(void** first, void** last, void* pred);
extern "C" void SortMakeHeapB_H2(void** first, void** last, void* pred);
extern "C" void SortPopHeapB_H2(void** first, s64 hole, s64 bottom, void** val, void* pred);

extern "C" PtrPair_H2 SortPartC_H2(void** first, void** last, void* pred);
extern "C" void SortInsC_H2(void** first, void** last, void* pred);
extern "C" void SortMakeHeapC_H2(void** first, void** last, void* pred);
extern "C" void SortPopHeapC_H2(void** first, s64 hole, s64 bottom, void** val, void* pred);

extern "C" DECOMP_NOINLINE void SortUnchecked_PtrA_140a1dbb0(void** first, void** last, s64 ideal, void* pred);
extern "C" DECOMP_NOINLINE void SortUnchecked_PtrB_140a1dd20(void** first, void** last, s64 ideal, void* pred);
extern "C" DECOMP_NOINLINE void SortUnchecked_PtrC_140fe3fb0(void** first, void** last, s64 ideal, void* pred);

template <
    PtrPair_H2 (*PartFn)(void**, void**, void*),
    void (*SelfFn)(void**, void**, s64, void*),
    void (*InsFn)(void**, void**, void*),
    void (*MakeHeapFn)(void**, void**, void*),
    void (*PopHeapFn)(void**, s64, s64, void**, void*)>
static DECOMP_FORCEINLINE void SortUnchecked_PtrImpl_H2(void** first, void** last, s64 ideal, void* pred)
{
    s64 count;
    while ((count = last - first) > 32 && ideal > 0)
    {
        PtrPair_H2 mid = PartFn(first, last, pred);
        ideal = (ideal >> 1) + (ideal >> 2);
        if (mid.first - first < last - mid.second)
        {
            SelfFn(first, mid.first, ideal, pred);
            first = mid.second;
        }
        else
        {
            SelfFn(mid.second, last, ideal, pred);
            last = mid.first;
        }
    }

    if (count > 32)
    {
        MakeHeapFn(first, last, pred);
        if (last - first >= 2)
        {
            for (; 2 <= last - first; --last)
            {
                void* val = *(last - 1);
                *(last - 1) = *first;
                PopHeapFn(first, 0, (last - 1) - first, &val, pred);
            }
        }
    }
    else if (count >= 2)
    {
        InsFn(first, last, pred);
    }
}

// --- HI_FAM 02: std::_Sort_unchecked<Elem48*, Pred> (2x 535B = 1,070B) ---
struct Elem48_H2
{
    u64 v[6];
};

struct Pair48_H2
{
    Elem48_H2* first;
    Elem48_H2* second;
};

extern "C" Pair48_H2 Sort48PartA_H2(Elem48_H2* first, Elem48_H2* last, void* pred);
extern "C" void Sort48InsA_H2(Elem48_H2* first, Elem48_H2* last, void* pred);
extern "C" void Sort48MakeHeapA_H2(Elem48_H2* first, Elem48_H2* last, void* pred);
extern "C" void Sort48PopHeapA_H2(Elem48_H2* first, s64 hole, s64 bottom, Elem48_H2* val, void* pred);

extern "C" Pair48_H2 Sort48PartB_H2(Elem48_H2* first, Elem48_H2* last, void* pred);
extern "C" void Sort48InsB_H2(Elem48_H2* first, Elem48_H2* last, void* pred);
extern "C" void Sort48MakeHeapB_H2(Elem48_H2* first, Elem48_H2* last, void* pred);
extern "C" void Sort48PopHeapB_H2(Elem48_H2* first, s64 hole, s64 bottom, Elem48_H2* val, void* pred);

extern "C" DECOMP_NOINLINE void SortUnchecked_Elem48A_140a1de90(Elem48_H2* first, Elem48_H2* last, s64 ideal, void* pred);
extern "C" DECOMP_NOINLINE void SortUnchecked_Elem48B_140fe42c0(Elem48_H2* first, Elem48_H2* last, s64 ideal, void* pred);

template <
    Pair48_H2 (*PartFn)(Elem48_H2*, Elem48_H2*, void*),
    void (*SelfFn)(Elem48_H2*, Elem48_H2*, s64, void*),
    void (*InsFn)(Elem48_H2*, Elem48_H2*, void*),
    void (*MakeHeapFn)(Elem48_H2*, Elem48_H2*, void*),
    void (*PopHeapFn)(Elem48_H2*, s64, s64, Elem48_H2*, void*)>
static DECOMP_FORCEINLINE void SortUnchecked_Elem48Impl_H2(Elem48_H2* first, Elem48_H2* last, s64 ideal, void* pred)
{
    s64 count;
    while ((count = last - first) > 32 && ideal > 0)
    {
        Pair48_H2 mid = PartFn(first, last, pred);
        ideal = (ideal >> 1) + (ideal >> 2);
        if (mid.first - first < last - mid.second)
        {
            SelfFn(first, mid.first, ideal, pred);
            first = mid.second;
        }
        else
        {
            SelfFn(mid.second, last, ideal, pred);
            last = mid.first;
        }
    }

    if (count > 32)
    {
        MakeHeapFn(first, last, pred);
        if (last - first >= 2)
        {
            for (; 2 <= last - first; --last)
            {
                Elem48_H2 val = *(last - 1);
                *(last - 1) = *first;
                PopHeapFn(first, 0, (last - 1) - first, &val, pred);
            }
        }
    }
    else if (count >= 2)
    {
        InsFn(first, last, pred);
    }
}

// --- HI_FAM 08: 2-arg script callback returning bool (2x 291B = 582B) ---
struct ScriptVariant_H2
{
    union
    {
        void* m_pObj;
        u8 m_bVal;
    };
    u32 pad_08;
    u16 m_Flags; // +0x0c
    s16 m_Type;  // +0x0e
};

extern "C" void* g_pCanCollideCb_Cl_H2;
extern "C" void* g_pCanCollideCb_Sv_H2;
extern "C" void* g_pScriptVM_Cl_H2;
extern "C" void* g_pScriptVM_Sv_H2;
extern "C" void* GetScriptInstance_Cl_H2(void* ent);
extern "C" void* GetScriptInstance_Sv_H2(void* ent);
extern "C" void CallScriptFuncRet_H2(void* vm, void* fn, ScriptArgEnt_SCT* args, s32 nargs, ScriptVariant_H2* ret, void* a6);
extern "C" void ReleaseScriptObj_b34440_H2(u8* pool, void* obj);
extern "C" void FreeScriptVar_117fcf0_H2(void* obj, u64 size);

template <void* (*GetInstFn)(void*)>
static DECOMP_FORCEINLINE bool InvokeBoolScriptCb_H2(void* cb, void*& vm, void* entA, void* entB)
{
    if (!cb)
        return true;

    ScriptVariant_H2 ret;
    ret.m_bVal = 0;
    *(u32*)&ret.m_Flags = 0x60000u;

    void* instB = GetInstFn(entB);
    void* instA = GetInstFn(entA);
    ScriptArgEnt_SCT args[2];
    args[0].m_pEnt = instA;
    args[0].m_nType = 0x230000;
    args[1].m_pEnt = instB;
    args[1].m_nType = 0x230000;
    CallScriptFuncRet_H2(vm, cb, args, 2, &ret, nullptr);

    s16 type = ret.m_Type;
    u8 res = 0;
    if (type == 6)
    {
        res = ret.m_bVal;
    }
    else if (type == 0x23)
    {
        if ((*(u32*)ret.m_pObj) & 0x8000000u)
        {
            u8* sq = *(u8**)((u8*)vm + 8);
            u8* shared = *(u8**)(sq + 0x60);
            ReleaseScriptObj_b34440_H2(shared + 0x4050, ret.m_pObj);
        }
    }

    if (ret.m_Flags & 1)
    {
        if (type == 0x22 || type == 0x29)
            FreeScriptVar_117fcf0_H2(ret.m_pObj, 1);
        else if (type == 0x23)
            FreeScriptVar_117fcf0_H2(ret.m_pObj, 8);
    }
    return res != 0;
}

// --- HI_FAM 12: 3x ResolveSvEHandle linked-list walk (2x 234B = 468B) ---
struct IVfunc270_H2
{
    VTABLE_PAD_16_SCT(v0_) VTABLE_PAD_16_SCT(v1_) VTABLE_PAD_16_SCT(v2_) VTABLE_PAD_16_SCT(v3_)
    virtual void v4_0() = 0; virtual void v4_1() = 0; virtual void v4_2() = 0; virtual void v4_3() = 0;
    virtual void v4_4() = 0; virtual void v4_5() = 0; virtual void v4_6() = 0; virtual void v4_7() = 0;
    virtual void v4_8() = 0; virtual void v4_9() = 0; virtual void v4_a() = 0; virtual void v4_b() = 0;
    virtual void v4_c() = 0; virtual void v4_d() = 0;
    virtual void* Query270() = 0; // +0x270 (slot 78)
};

struct ZiplineMgr_H2
{
    u8 pad_00[0xb80];
    u32 m_Pages[64];
};

extern "C" ZiplineMgr_H2* g_pZiplineMgr_Sv_H2;

template <u32 StartOff>
static DECOMP_FORCEINLINE void* WalkZiplineChain_Sv_H2(u8* self)
{
    u32 idx = *(u32*)(self + StartOff);
    while (idx != 0x3fffu)
    {
        u32 slot = idx & 0xffu;
        u64 pageIdx = (u64)idx >> 8;
        u8* page = ResolveSvEHandle_B1(g_pZiplineMgr_Sv_H2->m_Pages[pageIdx]);
        if (page)
        {
            u8* ent = ResolveSvEHandle_B1(*(const u32*)(page + (u64)slot * 4 + 0xf14));
            if (ent)
            {
                void* res = ((IVfunc270_H2*)ent)->Query270();
                if (res)
                    return res;
            }
        }
        u8* page2 = ResolveSvEHandle_B1(g_pZiplineMgr_Sv_H2->m_Pages[pageIdx]);
        if (!page2)
            break;
        idx = *(u32*)(page2 + (u64)slot * 4 + 0xb14);
    }
    return nullptr;
}

// @decomp va=0x140fea010 symbol=Zipline_WalkChainA_Sv_140fea010 status=cleaned name=sub_140fea010 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* Zipline_WalkChainA_Sv_140fea010(u8* self)
{
    return WalkZiplineChain_Sv_H2<0xac0>(self);
}

// @decomp va=0x140fea100 symbol=Zipline_WalkChainB_Sv_140fea100 status=cleaned name=sub_140fea100 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* Zipline_WalkChainB_Sv_140fea100(u8* self)
{
    return WalkZiplineChain_Sv_H2<0xac4>(self);
}

// --- HI_FAM 14: Weapon activity selector (2x 204B = 408B) ---
extern "C" s32 Weapon_TranslateActA_Cl_a57dc0_H2(u8* self, s32 act);
extern "C" s32 Weapon_TranslateActB_Cl_a582a0_H2(u8* self, s32 act);
extern "C" bool Weapon_HasAct_Cl_a35c70_H2(u8* self, s32 act);

extern "C" s32 Weapon_TranslateActA_Sv_101aba0_H2(u8* self, s32 act);
extern "C" s32 Weapon_TranslateActB_Sv_101b080_H2(u8* self, s32 act);
extern "C" bool Weapon_HasAct_Sv_ff8f00_H2(u8* self, s32 act);

template <
    u32 ModeOff, u32 FlagsBaseOff,
    s32 (*TransA)(u8*, s32),
    s32 (*TransB)(u8*, s32),
    bool (*HasAct)(u8*, s32)>
static DECOMP_FORCEINLINE void Weapon_PreloadReloadActs_H2(u8* self, bool bAlt, bool bSpecial, s32 variant)
{
    s64 mode = *(s32*)(self + ModeOff);
    s32 baseAct = 0x1d4;
    if ((u32)(mode - 1) <= 2u && *(u8*)(self + mode + FlagsBaseOff))
        baseAct = (s32)mode + 0x1d4;

    s32 act1 = TransA(self, baseAct);
    if (act1 == 0x1d4 || !HasAct(self, act1))
        HasAct(self, 0x1d4);

    s32 base2;
    if (bSpecial)
        base2 = bAlt ? 0x205 : 0x1ff;
    else
        base2 = bAlt ? 0x1f9 : 0x1f3;

    s32 targetAct = base2 + variant;
    s32 act2 = TransB(self, targetAct);
    if (act2 == targetAct || !HasAct(self, act2))
        HasAct(self, targetAct);
}

// --- HI_FAM 16: ProjectileGetWeaponInfoFileKeyFieldAsset (2x 177B = 354B) ---
struct KeyValues_H2
{
    u8 pad_00[0x28];
    s8 m_iDataType; // +0x28
};

struct AssetOut_H2
{
    const char* m_pName;
};

extern "C" KeyValues_H2* KeyValues_FindKey_4744e0_H2(void* kv, const char* key, bool create);
extern "C" void KeyValues_GetFloat_474a20_H2(KeyValues_H2* kv, const char* key, f32 def);
extern "C" void KeyValues_GetInt_4748f0_H2(KeyValues_H2* kv, const char* key, s32 def);
extern "C" const char* KeyValues_GetString_474ae0_H2(KeyValues_H2* kv, const char* key, const char* def);

template <u32 InfoOff, u32 KvOff>
static DECOMP_FORCEINLINE AssetOut_H2* Projectile_GetWeaponKeyAsset_H2(u8* self, AssetOut_H2* out, const char* key)
{
    u8* info = *(u8**)(self + InfoOff);
    KeyValues_H2* kv = KeyValues_FindKey_4744e0_H2(*(void**)(info + KvOff), key, false);
    if (kv)
    {
        switch (kv->m_iDataType)
        {
        case 1:
        {
            const char* s = KeyValues_GetString_474ae0_H2(kv, nullptr, "");
            out->m_pName = s ? s : "";
            return out;
        }
        case 3:
            KeyValues_GetFloat_474a20_H2(kv, nullptr, 0.0f);
            goto non_string;
        case 2:
            KeyValues_GetInt_4748f0_H2(kv, nullptr, 0);
        non_string:
            ScriptWarn_SCT("ProjectileGetWeaponInfoFileKeyFieldAsset called with \"%s\" which is not a string.\n");
            break;
        default:
            break;
        }
    }
    out->m_pName = "";
    return out;
}

// @decomp va=0x1409e4060 symbol=Projectile_GetWeaponKeyAsset_Cl_1409e4060 status=cleaned name=sub_1409e4060 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE AssetOut_H2* Projectile_GetWeaponKeyAsset_Cl_1409e4060(u8* self, AssetOut_H2* out, const char* key)
{
    return Projectile_GetWeaponKeyAsset_H2<0x1330, 0x4560>(self, out, key);
}

// @decomp va=0x140faa760 symbol=Projectile_GetWeaponKeyAsset_Sv_140faa760 status=cleaned name=sub_140faa760 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE AssetOut_H2* Projectile_GetWeaponKeyAsset_Sv_140faa760(u8* self, AssetOut_H2* out, const char* key)
{
    return Projectile_GetWeaponKeyAsset_H2<0x1228, 0x4578>(self, out, key);
}

// --- HI_FAM 21: SQ_GetModSetting (2x 138B = 276B) ---
extern "C" s32 sq_aux_invalidtype_10615d0_H2(u8* sqvm, u32 type);
extern "C" s64 Weapon_PushSettingVal_c73c00_H2(u8* sqvm, u8* cache, u32 type, s32 key);

template <u32 CacheOff>
static DECOMP_FORCEINLINE s64 Weapon_SQGetSetting_H2(u8* self, u8* sqvm)
{
    u8* stack = *(u8**)(sqvm + 0x58);
    u32 type = *(u32*)(stack + 0x20);
    s32 key;
    switch (type)
    {
    case 0x08000010u:
    case 0x08000400u:
        key = *(s32*)(*(u8**)(stack + 0x28) + 0x30);
        break;
    case 0x08000040u:
        key = *(s32*)(*(u8**)(stack + 0x28) + 0x50);
        break;
    case 0x28000020u:
        key = *(s32*)(*(u8**)(stack + 0x28) + 0x54);
        break;
    case 0x28000080u:
        key = *(s32*)(*(u8**)(stack + 0x28) + 0x48);
        break;
    default:
        key = sq_aux_invalidtype_10615d0_H2(sqvm, type);
        break;
    }
    return Weapon_PushSettingVal_c73c00_H2(sqvm, self + CacheOff, type, key);
}

// --- HI_FAM 23: TraceFilter hitbox check (2x 115B = 230B) ---
struct IAsAnimating_Cl_H2
{
    VTABLE_PAD_16_SCT(a0_) VTABLE_PAD_16_SCT(a1_)
    virtual void a2_0() = 0; virtual void a2_1() = 0;
    virtual u8* AsAnimating() = 0; // +0x110 (slot 34)
};

struct IAsAnimating_Sv_H2
{
    VTABLE_PAD_16_SCT(b0_) VTABLE_PAD_16_SCT(b1_) VTABLE_PAD_16_SCT(b2_)
    virtual void b3_0() = 0;
    virtual u8* AsAnimating() = 0; // +0x188 (slot 49)
};

extern "C" u8* GetModelPtr_Cl_5a7500_H2(u8* anim);
extern "C" u8* GetModelPtr_Sv_b38a40_H2(u8* anim);

template <typename AnimIface, u32 FlagsOff, u8* (*GetModelFn)(u8*)>
static DECOMP_FORCEINLINE void TraceFilter_CheckHitbox_H2(u8* self, u8* ent, s32 contents)
{
    if (*(u8*)(self + 0xed) || _bittest((const long*)&contents, 0x1e))
        return;

    if (*(u32*)(ent + FlagsOff) & 0x40000000u)
    {
        *(u8*)(self + 0xed) = 1;
        return;
    }

    u8* anim = ((AnimIface*)ent)->AsAnimating();
    if (!anim)
        return;
    u8* mdl = GetModelFn(anim);
    if (!mdl)
        return;
    u8* hdr = *(u8**)(mdl + 8);
    u8* hitboxes = hdr + *(s32*)(hdr + 0xb4);
    if (hitboxes && *(s32*)(hitboxes + 4) > 0)
        *(u8*)(self + 0xed) = 1;
}

// ============================================================================
// Batch 4A: Clean Paired Client/Server & Utility Templates
// ============================================================================

// --- FAM[16]: std::_Med3 median-of-3 comparator (4 x 138B = 552B) ---
extern "C" bool SortPred_A_M4(void* pred, void** a, void** b);

struct PredWrap_M4 { void* p; };

template <bool (*PredFn)(void*, void**, void**)>
static DECOMP_FORCEINLINE void Sort_Med3_M4(void** first, void** mid, void** last, PredWrap_M4 pred)
{
    if (PredFn(&pred, mid, first))
    {
        void* tmp = *mid;
        *mid = *first;
        *first = tmp;
    }
    if (PredFn(&pred, last, mid))
    {
        void* tmp = *last;
        *last = *mid;
        *mid = tmp;
        if (PredFn(&pred, mid, first))
        {
            void* tmp2 = *mid;
            *mid = *first;
            *first = tmp2;
        }
    }
}

// --- FAM[21]: Client Zipline chain walker (2 x 239B = 478B) ---
struct EntInfoCl_M4
{
    u8* m_pEntity; // +0x00
    u32 m_nSerial; // +0x08
    u32 pad_0c;
    u64 pad_10;
    u64 pad_18;
};

struct IZiplineCheckCl_M4
{
    VTABLE_PAD_16_SCT(z0_) VTABLE_PAD_16_SCT(z1_) VTABLE_PAD_16_SCT(z2_) VTABLE_PAD_16_SCT(z3_)
    VTABLE_PAD_16_SCT(z4_) VTABLE_PAD_16_SCT(z5_) VTABLE_PAD_16_SCT(z6_) VTABLE_PAD_16_SCT(z7_)
    VTABLE_PAD_16_SCT(z8_) VTABLE_PAD_16_SCT(z9_)
    virtual void za_0() = 0; virtual void za_1() = 0; virtual void za_2() = 0; virtual void za_3() = 0;
    virtual void za_4() = 0; virtual void za_5() = 0; virtual void za_6() = 0; virtual void za_7() = 0;
    virtual void za_8() = 0; virtual void za_9() = 0; virtual void za_a() = 0; virtual void za_b() = 0;
    virtual void za_c() = 0; virtual void za_d() = 0;
    virtual void* GetZiplineTarget() = 0; // +0x570 (slot 174)
};

struct ZiplineMgrCl_M4
{
    u8 pad_00[0xa94];
    u32 m_Pages[64];    // +0xa94
    u32 m_nPageCount;   // +0xb94
};

extern "C" ZiplineMgrCl_M4* g_pZiplineMgrCl_M4;
extern "C" EntInfoCl_M4 g_EntListCl_M4[];

static DECOMP_FORCEINLINE u8* ResolveClEnt_M4(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    EntInfoCl_M4* e = &g_EntListCl_M4[h & 0xffffu];
    if (e->m_nSerial != (h >> 16))
        return nullptr;
    return e->m_pEntity;
}

template <u32 StartOff>
static DECOMP_FORCEINLINE void* Zipline_WalkChainCl_M4(u8* self)
{
    u32 idx = *(u32*)(self + StartOff);
    while (idx != 0x3fffu)
    {
        u32 slot = idx & 0xffu;
        u32 pageIdx = idx >> 8;
        if (pageIdx < g_pZiplineMgrCl_M4->m_nPageCount)
        {
            u8* page = ResolveClEnt_M4(g_pZiplineMgrCl_M4->m_Pages[pageIdx]);
            if (page)
            {
                u8* ent = ResolveClEnt_M4(*(const u32*)(page + (u64)slot * 4 + 0xe04));
                if (ent)
                {
                    void* res = ((IZiplineCheckCl_M4*)ent)->GetZiplineTarget();
                    if (res)
                        return res;
                }
            }
        }
        u8* page2 = ResolveClEnt_M4(g_pZiplineMgrCl_M4->m_Pages[(u64)idx >> 8]);
        if (!page2)
            break;
        idx = *(u32*)(page2 + (u64)slot * 4 + 0xa04);
    }
    return nullptr;
}

// --- FAM[22] & FAM[27]: Projectile & Weapon Mods Squirrel array builders (4 funcs, 844B) ---
extern "C" void sq_newarray_M4(void* vm, s32 size);
extern "C" void sq_pushstring_M4(void* vm, const char* str, s32 len);
extern "C" void sq_arrayappend_M4(void* vm, s32 idx);
extern "C" const char** g_pModNames_Cl_M4;
extern "C" const char** g_pModNames_Sv_M4;
extern "C" u32 Weapon_GetModBitfield_Cl_M4(u8* self);
extern "C" u32 Weapon_GetModBitfield_Sv_M4(u8* self);

struct ModEntry_M4
{
    s16 m_nNameIdx;
    u8 pad_02[6];
};

template <u32 DataPtrOff, u32 MaskOff, u32 ModArrOff, u32 ModCntOff, const char**& NamesRef>
static DECOMP_FORCEINLINE s32 Proj_GetModsArray_M4(u8* self, void* vm)
{
    sq_newarray_M4(vm, 0);
    u8* data = *(u8**)(self + DataPtrOff);
    if (data)
    {
        for (u64 i = 0; i < *(u32*)(data + ModCntOff); ++i)
        {
            if (*(u32*)(self + MaskOff) & (1u << i))
            {
                s16 nameIdx = ((ModEntry_M4*)(data + ModArrOff))[i].m_nNameIdx;
                sq_pushstring_M4(vm, NamesRef[nameIdx], -1);
                sq_arrayappend_M4(vm, -2);
                data = *(u8**)(self + DataPtrOff);
            }
        }
    }
    return 1;
}

template <u32 DataPtrOff, u32 ModArrOff, u32 ModCntOff, u32 (*GetMaskFn)(u8*), const char**& NamesRef>
static DECOMP_FORCEINLINE s32 Weapon_GetModsArray_M4(u8* self, void* vm)
{
    sq_newarray_M4(vm, 0);
    u8* data = *(u8**)(self + DataPtrOff);
    u32 mask = GetMaskFn(self);
    for (u64 i = 0; i < *(u32*)(data + ModCntOff); ++i)
    {
        if (mask & (1u << i))
        {
            s16 nameIdx = ((ModEntry_M4*)(data + ModArrOff))[i].m_nNameIdx;
            sq_pushstring_M4(vm, NamesRef[nameIdx], -1);
            sq_arrayappend_M4(vm, -2);
        }
    }
    return 1;
}

// --- FAM[24]: Grapple_CanAttachToEntity Cl/Sv (2 x 223B = 445B) ---
struct ConVar_M4
{
    u8 pad_00[0x6c];
    s32 m_nVal;
};

struct IGrappleEnt_Cl_M4
{
    VTABLE_PAD_16_SCT(g0_) VTABLE_PAD_16_SCT(g1_) VTABLE_PAD_16_SCT(g2_) VTABLE_PAD_16_SCT(g3_)
    VTABLE_PAD_16_SCT(g4_) VTABLE_PAD_16_SCT(g5_) VTABLE_PAD_16_SCT(g6_) VTABLE_PAD_16_SCT(g7_)
    VTABLE_PAD_16_SCT(g8_)
    virtual void g9_0() = 0; virtual void g9_1() = 0; virtual void g9_2() = 0; virtual void g9_3() = 0;
    virtual void g9_4() = 0; virtual void g9_5() = 0; virtual void g9_6() = 0;
    virtual bool IsPlayer() = 0;        // +0x4b8 (slot 151)
    virtual bool IsTitan() = 0;         // +0x4c0 (slot 152)
    virtual void g9_9() = 0; virtual void g9_a() = 0; virtual void g9_b() = 0; virtual void g9_c() = 0;
    virtual void g9_d() = 0; virtual void g9_e() = 0; virtual void g9_f() = 0;
    virtual void ga_0() = 0; virtual void ga_1() = 0; virtual void ga_2() = 0; virtual void ga_3() = 0;
    virtual void ga_4() = 0; virtual void ga_5() = 0; virtual void ga_6() = 0; virtual void ga_7() = 0;
    virtual void ga_8() = 0; virtual void ga_9() = 0;
    virtual void* AsPlayer() = 0;       // +0x550 (slot 170)
    virtual void ga_b() = 0; virtual void ga_c() = 0; virtual void ga_d() = 0; virtual void ga_e() = 0;
    virtual void ga_f() = 0;
    virtual void gb_0() = 0; virtual void gb_1() = 0; virtual void gb_2() = 0;
    virtual bool IsNPC() = 0;           // +0x598 (slot 179)
    virtual void gb_4() = 0; virtual void gb_5() = 0; virtual void gb_6() = 0; virtual void gb_7() = 0;
    virtual void gb_8() = 0; virtual void gb_9() = 0; virtual void gb_a() = 0; virtual void gb_b() = 0;
    virtual void gb_c() = 0; virtual void gb_d() = 0; virtual void gb_e() = 0; virtual void gb_f() = 0;
    virtual void gc_0() = 0; virtual void gc_1() = 0; virtual void gc_2() = 0; virtual void gc_3() = 0;
    virtual void gc_4() = 0; virtual void gc_5() = 0; virtual void gc_6() = 0;
    virtual void GetWorldSpaceCenter(void* out) = 0; // +0x638 (slot 199)
};

struct IGrappleEnt_Sv_M4
{
    VTABLE_PAD_16_SCT(s0_) VTABLE_PAD_16_SCT(s1_) VTABLE_PAD_16_SCT(s2_) VTABLE_PAD_16_SCT(s3_)
    virtual void s4_0() = 0; virtual void s4_1() = 0; virtual void s4_2() = 0; virtual void s4_3() = 0;
    virtual void s4_4() = 0; virtual void s4_5() = 0;
    virtual bool IsNPC() = 0;           // +0x230 (slot 70)
    virtual void s4_7() = 0; virtual void s4_8() = 0; virtual void s4_9() = 0; virtual void s4_a() = 0;
    virtual void s4_b() = 0; virtual void s4_c() = 0; virtual void s4_d() = 0; virtual void s4_e() = 0;
    virtual void s4_f() = 0;
    virtual void s5_0() = 0; virtual void s5_1() = 0; virtual void s5_2() = 0; virtual void s5_3() = 0;
    virtual void s5_4() = 0; virtual void s5_5() = 0; virtual void s5_6() = 0; virtual void s5_7() = 0;
    virtual void s5_8() = 0; virtual void s5_9() = 0; virtual void s5_a() = 0; virtual void s5_b() = 0;
    virtual void s5_c() = 0;
    virtual bool IsPlayer() = 0;        // +0x2e8 (slot 93)
    virtual bool IsTitan() = 0;         // +0x2f0 (slot 94)
    virtual void s5_f() = 0;
    VTABLE_PAD_16_SCT(s6_) VTABLE_PAD_16_SCT(s7_) VTABLE_PAD_16_SCT(s8_)
    virtual void s9_0() = 0; virtual void s9_1() = 0; virtual void s9_2() = 0; virtual void s9_3() = 0;
    virtual void s9_4() = 0;
    virtual void GetWorldSpaceCenter(void* out) = 0; // +0x4a8 (slot 149)
};

extern "C" ConVar_M4* g_pCVarGrappleEnt_M4;
extern "C" u8* g_pNPCSettings_Cl_M4;
extern "C" u8* g_pNPCSettings_Sv_M4;
extern "C" bool Grapple_CheckPlayer_Cl_M4(void* player, void* target);
extern "C" bool Grapple_CheckPlayer_Sv_M4(void* player, void* target);

// --- FAM[25]: Sized operator delete scalar deleting destructors (8 x 52B = 416B) ---
extern "C" void ObjDtor_M4(void* self);
extern "C" void OpDeleteSized_M4(void* self, u64 size);

template <u32 ObjSize>
static DECOMP_FORCEINLINE void* Plain_ScalarDtor_M4(void* self, u32 flags)
{
    ObjDtor_M4(self);
    if (flags & 1)
        OpDeleteSized_M4(self, ObjSize);
    return self;
}

// --- FAM[50]: TraceFilter scalar deleting dtors with vtbl reset (2 x 62B = 124B) ---
extern "C" void* g_vtbl_TraceFilter_M4[];

// --- FAM[26]: Grapple_GetTargetPos Cl/Sv (2 x 201B = 401B) ---
struct Vec3_M4 { f32 x, y, z; };

struct IGrappleHook_Cl_M4
{
    VTABLE_PAD_16_SCT(h0_) VTABLE_PAD_16_SCT(h1_) VTABLE_PAD_16_SCT(h2_) VTABLE_PAD_16_SCT(h3_)
    VTABLE_PAD_16_SCT(h4_) VTABLE_PAD_16_SCT(h5_) VTABLE_PAD_16_SCT(h6_) VTABLE_PAD_16_SCT(h7_)
    VTABLE_PAD_16_SCT(h8_) VTABLE_PAD_16_SCT(h9_) VTABLE_PAD_16_SCT(ha_) VTABLE_PAD_16_SCT(hb_)
    VTABLE_PAD_16_SCT(hc_) VTABLE_PAD_16_SCT(hd_) VTABLE_PAD_16_SCT(he_) VTABLE_PAD_16_SCT(hf_)
    VTABLE_PAD_16_SCT(h10_)
    virtual u8* GetGrappleData() = 0; // +0x880 (slot 272)
};

struct IGrappleHook_Sv_M4
{
    VTABLE_PAD_16_SCT(j0_) VTABLE_PAD_16_SCT(j1_) VTABLE_PAD_16_SCT(j2_) VTABLE_PAD_16_SCT(j3_)
    VTABLE_PAD_16_SCT(j4_) VTABLE_PAD_16_SCT(j5_) VTABLE_PAD_16_SCT(j6_) VTABLE_PAD_16_SCT(j7_)
    VTABLE_PAD_16_SCT(j8_) VTABLE_PAD_16_SCT(j9_) VTABLE_PAD_16_SCT(ja_) VTABLE_PAD_16_SCT(jb_)
    VTABLE_PAD_16_SCT(jc_) VTABLE_PAD_16_SCT(jd_) VTABLE_PAD_16_SCT(je_) VTABLE_PAD_16_SCT(jf_)
    VTABLE_PAD_16_SCT(j10_) VTABLE_PAD_16_SCT(j11_) VTABLE_PAD_16_SCT(j12_) VTABLE_PAD_16_SCT(j13_)
    VTABLE_PAD_16_SCT(j14_) VTABLE_PAD_16_SCT(j15_)
    virtual void j16_0() = 0; virtual void j16_1() = 0; virtual void j16_2() = 0; virtual void j16_3() = 0;
    virtual void j16_4() = 0; virtual void j16_5() = 0; virtual void j16_6() = 0; virtual void j16_7() = 0;
    virtual void j16_8() = 0; virtual void j16_9() = 0; virtual void j16_a() = 0; virtual void j16_b() = 0;
    virtual void j16_c() = 0; virtual void j16_d() = 0;
    virtual u8* GetGrappleData() = 0; // +0xaf0 (slot 350)
};

extern "C" void Player_GetCenter_Cl_M4(void* player, Vec3_M4* out, s32 zero);
extern "C" void Player_GetCenter_Sv_M4(void* player, Vec3_M4* out, s32 zero);

// --- FAM[29]: WeaponSettingsVec::PurgeAndDelete (2 x 175B = 350B) ---
struct IPoolFree_M4
{
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p); // +0x10
};

struct SettingsVec_M4
{
    u8* m_pMemory;  // +0x00
    u8 pad_08[0x10];
    s32 m_Size;     // +0x18
};

extern "C" void SettingsSub_Dtor_M4(void* p);
extern "C" IPoolFree_M4 g_PoolAlloc_M4;

template <u32 Stride, u32 PtrOff>
static DECOMP_FORCEINLINE void SettingsVec_Purge_M4(SettingsVec_M4* self)
{
    for (s64 i = self->m_Size - 1; i >= 0; --i)
    {
        u8* elem = self->m_pMemory + i * Stride;
        void* p = *(void**)(elem + PtrOff);
        if (p)
        {
            SettingsSub_Dtor_M4(p);
            g_PoolAlloc_M4.Free(p);
            *(void**)(elem + PtrOff) = nullptr;
        }
    }
    self->m_Size = 0;
}

// --- FAM[37]: Weapon_CallScriptCallback (2 x 148B = 296B) ---
struct ISeedStream_M4 { virtual void SetSeed(s32 s) = 0; };
struct ScriptArg_M4
{
    void* m_pObj;   // +0x00
    u32   m_nPad;   // +0x08
    u32   m_nFlags; // +0x0c
};
extern "C" s32 g_nSeedKey_M4;
extern "C" s32 g_nSeedLine_M4;
extern "C" ISeedStream_M4* g_pSeedStream_M4;
extern "C" s32 SharedSeedFileLineHash_M4(s32 key, s32 line, s32 zero);
extern "C" void* C_BaseEntity_GetScriptInstance_M4(u8* ent);
extern "C" void* g_pScriptVM_M4;
extern "C" void ScriptVM_CallFunc_M4(void* vm, void* fn, ScriptArg_M4* args, s32 nArgs, void* ret, void* ctx);

template <u32 FnOff>
static DECOMP_FORCEINLINE void Weapon_InvokeScriptCB_M4(u8* self)
{
    if (!*(void**)(self + FnOff))
        return;
    if (g_nSeedKey_M4 != -1)
    {
        s32 s = SharedSeedFileLineHash_M4(g_nSeedKey_M4, g_nSeedLine_M4, 0);
        g_pSeedStream_M4->SetSeed(s);
    }
    void* inst = C_BaseEntity_GetScriptInstance_M4(self);
    ScriptArg_M4 arg;
    arg.m_pObj = inst;
    arg.m_nFlags = 0x230000u;
    ScriptVM_CallFunc_M4(g_pScriptVM_M4, *(void**)(self + FnOff), &arg, 1, nullptr, nullptr);
}

// --- FAM[43]: Weapon_ReloadSettings (2 x 110B = 220B) ---
struct GameGlobalsMode_M4
{
    u8 pad_00[0x3c];
    s32 m_nMode; // +0x3c
};
extern "C" GameGlobalsMode_M4* g_pGlobalsMode_Cl_M4;
extern "C" GameGlobalsMode_M4* g_pGlobalsMode_Sv_M4;
extern "C" void Weapon_PreReload_Cl_M4(u8* self);
extern "C" void Weapon_PreReload_Sv_M4(u8* self);
extern "C" bool Weapon_ApplySettings_Cl_M4(s32 mods, void* data, void* cache, bool isSP, bool isMP, s32 zero);
extern "C" bool Weapon_ApplySettings_Sv_M4(s32 mods, void* data, void* cache, bool isSP, bool isMP, s32 zero);
extern "C" void Weapon_PostReload_Cl_M4(u8* self);
extern "C" void Weapon_PostReload_Sv_M4(u8* self);

template <u32 DataOff, u32 ModsOff, u32 CacheOff, GameGlobalsMode_M4*& GlobRef, void (*PreFn)(u8*), bool (*ApplyFn)(s32, void*, void*, bool, bool, s32), void (*PostFn)(u8*)>
static DECOMP_FORCEINLINE bool Weapon_ReloadSettings_M4(u8* self)
{
    PreFn(self);
    s32 mode = GlobRef->m_nMode;
    bool changed = ApplyFn(*(s32*)(self + ModsOff), *(void**)(self + DataOff), self + CacheOff, mode == 3, mode == 2, 0);
    if (changed)
        PostFn(self);
    return changed;
}

// --- FAM[44]: Weapon_IsActiveForPlayer (2 x 102B = 204B) ---
extern "C" bool Player_HasInvWeapon_Cl_M4(void* inv, u8* wpn);
extern "C" bool Player_HasInvWeapon_Sv_M4(void* inv, u8* wpn);
extern "C" u8* Player_GetSlotWeapon_Cl_M4(u8* player, s32 slot);
extern "C" u8* Player_GetSlotWeapon_Sv_M4(u8* player, s32 slot);

template <u32 InvOff, u32 FlagOff, u32 TypeOff, u32 SlotOff, bool (*HasFn)(void*, u8*), u8* (*GetSlotFn)(u8*, s32)>
static DECOMP_FORCEINLINE bool Weapon_IsActiveForPlayer_M4(u8* self, u8* player)
{
    if (HasFn(player + InvOff, self) && *(s32*)(self + FlagOff) != 0 && (u32)(*(s32*)(self + TypeOff) - 1) <= 4u && GetSlotFn(player, *(s32*)(self + SlotOff)) == self)
        return true;
    return false;
}

// --- FAM[48]: Weapon_GetStudioHdrByModelIndex (2 x 88B = 176B) ---
struct IModelInfo_M4
{
    virtual void v0() = 0;
    virtual void* GetModel(s32 modelIdx) = 0; // +0x08
    virtual void v2() = 0; virtual void v3() = 0; virtual void v4() = 0; virtual void v5() = 0;
    virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0; virtual void v9() = 0;
    virtual void va() = 0; virtual void vb() = 0; virtual void vc() = 0; virtual void vd() = 0;
    virtual void ve() = 0; virtual void vf() = 0;
    VTABLE_PAD_16_SCT(m1_)
    virtual void m2_0() = 0; virtual void m2_1() = 0; virtual void m2_2() = 0; virtual void m2_3() = 0;
    virtual u16 GetCacheHandle(void* mdl) = 0; // +0x120 (slot 36)
};
struct IMdlCache_M4
{
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void va() = 0; virtual void vb() = 0;
    virtual void vc() = 0;
    virtual void* GetStudioHdr(u16 handle, s32 zero) = 0; // +0x68 (slot 13)
};
extern "C" IModelInfo_M4* g_pModelInfoCl_M4;
extern "C" IModelInfo_M4* g_pModelInfoSv_M4;
extern "C" IMdlCache_M4* g_pMdlCache_M4;

// --- FAM[51]: IsCurrentGameModePrefix (2 x 60B = 120B) ---
template <GameGlobalsMode_M4*& GlobRef>
static DECOMP_FORCEINLINE bool IsCurrentGameModePrefix_M4(const char* name)
{
    const char* s = (*name == '$') ? (name + 1) : name;
    const char* target = (GlobRef->m_nMode == 3) ? "sp" : "mp";
    return Q_stricmp_SCT(s, target) == 0;
}

// --- FAM[52]: Weapon_ApplyFallbackIndex (2 x 59B = 118B) ---
template <s32 (*GetFn)(void*), bool (*TryFn)(void*, s32)>
static DECOMP_FORCEINLINE void Weapon_ApplyFallbackIdx_M4(void* self, s32 fallback)
{
    s32 cur = GetFn(self);
    if (cur == fallback || !TryFn(self, cur))
        TryFn(self, fallback);
}

// @decomp va=0x140a58440 symbol=Weapon_ApplyFallbackIdx_Cl_140a58440 status=cleaned name=sub_140a58440 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_ApplyFallbackIdx_Cl_140a58440(void* s, s32 f) { Weapon_ApplyFallbackIdx_M4<GetCurVal_Cl_SCT, TrySetVal_Cl_SCT>(s, f); }
// @decomp va=0x14101b220 symbol=Weapon_ApplyFallbackIdx_Sv_14101b220 status=cleaned name=sub_14101b220 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_ApplyFallbackIdx_Sv_14101b220(void* s, s32 f) { Weapon_ApplyFallbackIdx_M4<GetCurVal_Sv_SCT, TrySetVal_Sv_SCT>(s, f); }

// --- FAM[55] & FAM[56]: Weapon_IsChargingOrGrace & ResetChargeIfActive (4 funcs, 202B) ---
extern "C" bool Weapon_IsInGrace_Cl_M4(u8* self);
extern "C" bool Weapon_IsInGrace_Sv_M4(u8* self);
extern "C" void Weapon_ClearCharge_Cl_M4(u8* self, s32 a, s32 b);
extern "C" void Weapon_ClearCharge_Sv_M4(u8* self, s32 a, s32 b);

template <u32 StateOff, u32 FlagOff, bool (*GraceFn)(u8*)>
static DECOMP_FORCEINLINE bool Weapon_IsChargingOrGrace_M4(u8* self)
{
    u32 s = (u32)(*(s32*)(self + StateOff) - 5);
    if (s <= 1u)
        return true;
    if (GraceFn(self))
        return true;
    return *(u8*)(self + FlagOff) != 0;
}

template <u32 StateOff, u32 FlagOff, bool (*GraceFn)(u8*), void (*ClearFn)(u8*, s32, s32)>
static DECOMP_FORCEINLINE void Weapon_ResetChargeIfActive_M4(u8* self)
{
    u32 s = (u32)(*(s32*)(self + StateOff) - 5);
    if (s <= 1u || GraceFn(self) || *(u8*)(self + FlagOff) != 0)
        ClearFn(self, 0, 0);
}

// --- FAM[57]: Projectile_ShouldCollideGroup (2 x 39B = 78B) ---
extern "C" bool BaseEnt_ShouldCollide_Cl_M4(void* self, s32 cg, s32 contents);
extern "C" bool BaseEnt_ShouldCollide_Sv_M4(void* self, s32 cg, s32 contents);

template <bool (*BaseFn)(void*, s32, s32)>
static DECOMP_FORCEINLINE bool Proj_ShouldCollideGroup_M4(void* self, s32 cg, s32 contents)
{
    if (contents == 6 || contents == 8 || contents == 9 || contents == 18 || contents == 11 || contents == 12)
        return false;
    return BaseFn(self, cg, contents);
}

// ============================================================================
// Batch M3: Allocator, Entity Factory, Scalar Deleting Dtor & Settings Templates
// ============================================================================

struct IMemAllocVT_M3
{
    void* pad0;
    void* (*Alloc)(void* self, u64 sz);             // +0x08
    void* pad2;
    void* (*Realloc)(void* self, void* p, u64 sz);  // +0x18
    void* pad4;
    void  (*Free)(void* self, void* p);             // +0x28
};

struct IMemAlloc_M3
{
    IMemAllocVT_M3* vt;
};

struct CUtlMemStatic_M3
{
    void* m_pMemory;        // +0x00
    s64   m_nAllocCount;    // +0x08
    s64   m_nGrowSize;      // +0x10
};

struct IClEntityInitVT_M3
{
    void* pad[32];
    void (*Init)(void* self, s32 entnum, s32 serialNum, bool bFlag); // +0x100 (slot 32)
};

struct IClEntityInit_M3
{
    IClEntityInitVT_M3* vt;
};

struct ISvEntFactoryObjVT_M3
{
    void* pad0;
    void (*Destroy)(void* self, u32 flags);         // +0x08 (slot 1)
    void* pad2[23];
    bool (*PostConstructor)(void* self, const char* className); // +0xc8 (slot 25)
};

struct ISvEntFactoryObj_M3
{
    ISvEntFactoryObjVT_M3* vt;
};

extern "C" {
extern IMemAlloc_M3* g_pMemAlloc_M3;
extern CUtlMemStatic_M3 g_UtlMemStatic_M3;
extern void* g_vtbl0_M3[];
extern void* g_vtbl1_M3[];
extern void* g_vtbl2_M3[];
IMemAlloc_M3* CreateGlobalMemAlloc_M3();
void* MemZero_M3(void* dst, s32 val, u64 size);
void* EntCtor_M3(void* mem);
void EntDtor_M3(void* self);
void SharedFree_M3(void* self, u64 size);
void ScriptWarn_M3(const char* msg);
bool PushSettingVal_M3(u8* vm, u8* unused, s32 idx, u8* table, u8 valType);
bool sq_getentity_M3(u8* vm, u8** outEnt);
void SQ_ReportError_M3(void* errCtx, u8* vm);
}

// --- 1. UTLMEM_DTOR_94: Global CUtlMemory atexit destructors (12 x 94B = 1,128B) ---
static DECOMP_FORCEINLINE void UtlMem_StaticDtor_M3()
{
    if (g_UtlMemStatic_M3.m_nGrowSize >= 0)
    {
        if (g_UtlMemStatic_M3.m_pMemory)
        {
            IMemAlloc_M3* pAlloc = g_pMemAlloc_M3;
            if (!pAlloc)
            {
                pAlloc = CreateGlobalMemAlloc_M3();
                g_pMemAlloc_M3 = pAlloc;
            }
            pAlloc->vt->Free(pAlloc, g_UtlMemStatic_M3.m_pMemory);
            g_UtlMemStatic_M3.m_pMemory = nullptr;
        }
        g_UtlMemStatic_M3.m_nAllocCount = 0;
    }
}

// --- 2. CL_ALLOC_90: Client entity alloc + zero + construct (9 x 90B = 810B) ---
template <u32 AllocSize>
static DECOMP_FORCEINLINE void* ClEnt_AllocAndConstruct_M3()
{
    IMemAlloc_M3* pAlloc = g_pMemAlloc_M3;
    if (!pAlloc)
    {
        pAlloc = CreateGlobalMemAlloc_M3();
        g_pMemAlloc_M3 = pAlloc;
    }
    void* pMem = pAlloc->vt->Alloc(pAlloc, AllocSize);
    MemZero_M3(pMem, 0, AllocSize);
    if (pMem)
        return EntCtor_M3(pMem);
    return nullptr;
}

// --- 3. CL_CREATE_157: Client entity create + construct + Init (7 x 157B = 1,099B) ---
template <u32 AllocSize>
static DECOMP_FORCEINLINE void* ClEnt_CreateAndInit_M3(s32 entnum, s32 serialNum)
{
    IMemAlloc_M3* pAlloc = g_pMemAlloc_M3;
    if (!pAlloc)
    {
        pAlloc = CreateGlobalMemAlloc_M3();
        g_pMemAlloc_M3 = pAlloc;
    }
    void* pMem = pAlloc->vt->Alloc(pAlloc, AllocSize);
    MemZero_M3(pMem, 0, AllocSize);
    if (pMem)
    {
        void* pEnt = EntCtor_M3(pMem);
        if (pEnt)
        {
            ((IClEntityInit_M3*)pEnt)->vt->Init(pEnt, entnum, serialNum, true);
            return (u8*)pEnt + 0x18;
        }
    }
    return nullptr;
}

// --- 4. SDTOR_110: Entity scalar deleting destructors (8 x 110B = 880B) ---
template <u32 ObjSize>
static DECOMP_FORCEINLINE void* Ent_ScalarDeletingDtor_M3(void* self, u32 flags)
{
    EntDtor_M3(self);
    if (flags & 1)
    {
        if (!(flags & 4))
        {
            IMemAlloc_M3* pAlloc = g_pMemAlloc_M3;
            if (!pAlloc)
            {
                pAlloc = CreateGlobalMemAlloc_M3();
                g_pMemAlloc_M3 = pAlloc;
            }
            pAlloc->vt->Free(pAlloc, self);
            return self;
        }
        SharedFree_M3(self, ObjSize);
    }
    return self;
}

// --- 5. PART_SDTOR_115: Aligned particle operator scalar deleting dtors (6 x 115B = 690B) ---
template <u32 ObjSize>
static DECOMP_FORCEINLINE void* PartOp_ScalarDeletingDtor_M3(void* self, u32 flags)
{
    *(void**)self = g_vtbl0_M3;
    if (flags & 1)
    {
        if (!(flags & 4))
        {
            void* pRaw = ((void**)((u64)self & ~7ull))[-1];
            IMemAlloc_M3* pAlloc = g_pMemAlloc_M3;
            if (!pAlloc)
            {
                pAlloc = CreateGlobalMemAlloc_M3();
                g_pMemAlloc_M3 = pAlloc;
            }
            pAlloc->vt->Free(pAlloc, pRaw);
            return self;
        }
        SharedFree_M3(self, ObjSize);
    }
    return self;
}

// --- 6. EFACT_148: Server CEntityFactory::Create simple (4 x 148B = 592B) ---
template <u32 AllocSize>
static DECOMP_FORCEINLINE void* SvEntFactory_CreateSimple_M3(void* /*self*/, const char* className)
{
    IMemAlloc_M3* pAlloc = g_pMemAlloc_M3;
    if (!pAlloc)
    {
        pAlloc = CreateGlobalMemAlloc_M3();
        g_pMemAlloc_M3 = pAlloc;
    }
    void* pMem = pAlloc->vt->Alloc(pAlloc, AllocSize);
    MemZero_M3(pMem, 0, AllocSize);
    ISvEntFactoryObj_M3* pEnt = (ISvEntFactoryObj_M3*)(pMem ? EntCtor_M3(pMem) : nullptr);
    if (!pEnt->vt->PostConstructor(pEnt, className))
    {
        pEnt->vt->Destroy(pEnt, 1);
        return nullptr;
    }
    return (u8*)pEnt + 0x40;
}

// --- 7. EFACT_187: Server CEntityFactory::Create + vtbl + -1 field (3 x 187B = 561B) ---
template <u32 AllocSize>
static DECOMP_FORCEINLINE void* SvEntFactory_CreateV1_M3(void* /*self*/, const char* className)
{
    IMemAlloc_M3* pAlloc = g_pMemAlloc_M3;
    if (!pAlloc)
    {
        pAlloc = CreateGlobalMemAlloc_M3();
        g_pMemAlloc_M3 = pAlloc;
    }
    void* pMem = pAlloc->vt->Alloc(pAlloc, AllocSize);
    MemZero_M3(pMem, 0, AllocSize);
    ISvEntFactoryObj_M3* pEnt;
    if (pMem)
    {
        EntCtor_M3(pMem);
        *(void**)pMem = g_vtbl0_M3;
        *(s32*)((u8*)pMem + 0x11f0) = -1;
        pEnt = (ISvEntFactoryObj_M3*)pMem;
    }
    else
    {
        pEnt = nullptr;
    }
    if (!pEnt->vt->PostConstructor(pEnt, className))
    {
        pEnt->vt->Destroy(pEnt, 1);
        return nullptr;
    }
    return (u8*)pEnt + 0x40;
}

// --- 8. EFACT_205: Server CEntityFactory::Create + 3 vtbls (3 x 205B = 615B) ---
template <u32 AllocSize>
static DECOMP_FORCEINLINE void* SvEntFactory_CreateV3_M3(void* /*self*/, const char* className)
{
    IMemAlloc_M3* pAlloc = g_pMemAlloc_M3;
    if (!pAlloc)
    {
        pAlloc = CreateGlobalMemAlloc_M3();
        g_pMemAlloc_M3 = pAlloc;
    }
    void* pMem = pAlloc->vt->Alloc(pAlloc, AllocSize);
    MemZero_M3(pMem, 0, AllocSize);
    ISvEntFactoryObj_M3* pEnt;
    if (pMem)
    {
        EntCtor_M3(pMem);
        *(void**)pMem = g_vtbl0_M3;
        *(void**)((u8*)pMem + 0x5960) = g_vtbl1_M3;
        *(void**)((u8*)pMem + 0x5968) = g_vtbl2_M3;
        pEnt = (ISvEntFactoryObj_M3*)pMem;
    }
    else
    {
        pEnt = nullptr;
    }
    if (!pEnt->vt->PostConstructor(pEnt, className))
    {
        pEnt->vt->Destroy(pEnt, 1);
        return nullptr;
    }
    return (u8*)pEnt + 0x40;
}

// --- 9. SQ_BT_108: Projectile settings getter (12 x 108B = 1,296B) ---
template <u32 FlagOff, u32 TableOff, u8 ValType>
static DECOMP_FORCEINLINE s32 Proj_GetSettingField_M3(u8* self, u8* vm)
{
    if (*(u8*)(self + FlagOff) == 0)
    {
        ScriptWarn_M3("Projectile has no weapon settings");
        return 0;
    }
    u8* st = *(u8**)(vm + 0x58);
    s32 idx = -1;
    s32 t = *(s32*)(st + 0x10);
    if (_bittest((const long*)&t, 0x1a))
    {
        idx = (t == 0x5000004) ? (s32)*(f32*)(st + 0x18) : *(s32*)(st + 0x18);
    }
    return PushSettingVal_M3(vm, vm, idx, self + TableOff, ValType) != 0;
}

// --- 10. SQ_BT_172: Server WeaponX settings script bindings (6 x 172B = 1,032B) ---
template <u8 ValType>
static DECOMP_FORCEINLINE s32 SQ_WeaponX_GetSettingField_M3(u8* vm)
{
    u8* ent;
    if (!sq_getentity_M3(vm, &ent))
        return -1;
    u8* st = *(u8**)(vm + 0x58);
    s32 ret = -1;
    s32 idx = -1;
    s32 t = *(s32*)(st + 0x10);
    if (_bittest((const long*)&t, 0x1a))
    {
        idx = (t == 0x5000004) ? (s32)*(f32*)(st + 0x18) : *(s32*)(st + 0x18);
    }
    s32 ok = PushSettingVal_M3(vm, vm, idx, ent + 0x17e0, ValType) != 0;
    u8* shared = *(u8**)(vm + 0x60);
    if (*(s32*)(shared + 0x4438) == 0)
        return ok;
    SQ_ReportError_M3(*(void**)(shared + 0x4428), vm);
    return ret;
}



// ============================================================================
// Batch 5A: Pure leaf weapon/entity/settings/hash functions
// ============================================================================

struct EntSlotCl_B5 { u8* ent; u32 serial; u32 pad[5]; }; // 0x20
struct EntSlotSv_B5 { u8* ent; u32 serial; u32 pad[9]; }; // 0x30
extern "C" EntSlotCl_B5 g_EntListCl_B5[];
extern "C" EntSlotSv_B5 g_EntListSv_B5[];

static DECOMP_FORCEINLINE u8* LookupEntCl_B5(u32 h)
{
    if (h == 0xffffffffu) return nullptr;
    EntSlotCl_B5& s = g_EntListCl_B5[h & 0xffffu];
    return (s.serial == (h >> 16)) ? s.ent : nullptr;
}

static DECOMP_FORCEINLINE u8* LookupEntSv_B5(u32 h)
{
    if (h == 0xffffffffu) return nullptr;
    EntSlotSv_B5& s = g_EntListSv_B5[h & 0xffffu];
    return (s.serial == (h >> 16)) ? s.ent : nullptr;
}

// --- 0x1409ef160 (380B) & 0x140fb39c0 (380B): Settings patch applier ---
struct PatchGlobals_B5 { u8 pad[0x3c]; s32 mode; };
extern "C" PatchGlobals_B5* g_pPatchGlobalsCl_B5;
extern "C" PatchGlobals_B5* g_pPatchGlobalsSv_B5;

struct PatchEntry_B5
{
    u16 kind;
    u16 op;
    u32 offset;
    union { s32 i32; u32 u32v; f32 f32v; u8 u8v; };
}; // 12 bytes

struct PatchSet_B5
{
    u8 pad00[0x18];
    u64 strBase;        // +0x18
    u8 pad20[0x10];
    PatchEntry_B5* entries; // +0x30
    u8 pad38[0x04];
    u32 enabled;        // +0x3c
    u32 pad40;
    u32 count;          // +0x44
};

template <PatchGlobals_B5*& Globals>
static DECOMP_FORCEINLINE void ApplySettingsPatches_B5(PatchSet_B5* ps, u32 baseOff, u32 bufSize, u8* buf)
{
    if (!ps->enabled) return;
    PatchGlobals_B5* g = Globals;
    if (!g || g->mode != 3) return;
    for (u32 i = 0; i < ps->count; ++i)
    {
        PatchEntry_B5* e = &ps->entries[i];
        if (e->kind != 0) break;
        if (e->offset < baseOff) continue;
        u32 rel = e->offset - baseOff;
        switch (e->op)
        {
        case 0:
            if ((u64)rel + 4 <= (u64)bufSize)
                *(s32*)(buf + rel) += e->i32;
            break;
        case 1:
            if ((u64)rel + 4 <= (u64)bufSize)
                *(s32*)(buf + rel) *= e->i32;
            break;
        case 2:
            if ((u64)rel + 4 <= (u64)bufSize)
                *(f32*)(buf + rel) += e->f32v;
            break;
        case 3:
            if ((u64)rel + 4 <= (u64)bufSize)
                *(f32*)(buf + rel) *= e->f32v;
            break;
        case 4:
            if ((u32)(rel + 1) <= bufSize)
                *(u8*)(buf + rel) = e->u8v;
            break;
        case 5:
            if ((u32)(rel + 4) <= bufSize)
                *(u32*)(buf + rel) = e->u32v;
            break;
        case 6:
            if ((u64)rel + 8 <= (u64)bufSize)
                *(u64*)(buf + rel) = (u64)((s64)e->i32 + (s64)ps->strBase);
            break;
        }
    }
}

// @decomp va=0x1409ef160 symbol=Settings_ApplyPatches_Cl_1409ef160 status=cleaned name=sub_1409ef160 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Settings_ApplyPatches_Cl_1409ef160(PatchSet_B5* ps, u32 baseOff, u32 bufSize, u8* buf)
{
    ApplySettingsPatches_B5<g_pPatchGlobalsCl_B5>(ps, baseOff, bufSize, buf);
}

// @decomp va=0x140fb39c0 symbol=Settings_ApplyPatches_Sv_140fb39c0 status=cleaned name=sub_140fb39c0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Settings_ApplyPatches_Sv_140fb39c0(PatchSet_B5* ps, u32 baseOff, u32 bufSize, u8* buf)
{
    ApplySettingsPatches_B5<g_pPatchGlobalsSv_B5>(ps, baseOff, bufSize, buf);
}

// --- 0x140fa5d20 (194B) & 0x1409dd880 (181B): Player_GetWeaponSlotFlags ---
extern "C" u32 g_OffhandSlotMaskSv_B5[6];
extern "C" u32 g_OffhandSlotMaskCl_B5[6];

// --- 0x140a3a9d0 (171B): C_WeaponX::vfunc_4 ---
extern "C" u32 g_ViewPlayerHandle_B5;
extern "C" bool WeaponX_ShouldDrawBase_a3af50_B5(u8* self);

// --- 0x1409c8fe0 (161B): C_FirstPersonProxy::Dtor ---
extern "C" void* g_FppVtbl0_B5;
extern "C" void* g_FppVtbl1_B5;
extern "C" void* g_FppVtbl2_B5;
extern "C" void* g_FppVtbl3_B5;
extern "C" void* g_FppVtbl4_B5;
struct FppVec_B5 { u8** data; s32 alloc; s32 grow; s32 count; };
extern "C" FppVec_B5 g_FppList_B5;
extern "C" void BaseAnimating_Dtor_5eb920_B5(u8* self);

// Real virtual interfaces so MSVC emits `jmp qword ptr [rax + off]`
#define VT_PAD8_B5(p) virtual void p##0()=0; virtual void p##1()=0; virtual void p##2()=0; virtual void p##3()=0; virtual void p##4()=0; virtual void p##5()=0; virtual void p##6()=0; virtual void p##7()=0;
#define VT_PAD16_B5(p) VT_PAD8_B5(p##a_) VT_PAD8_B5(p##b_)

struct IEngineCmd_B5
{
    VT_PAD16_B5(e0_)
    virtual void e10()=0; virtual void e11()=0; virtual void e12()=0; virtual void e13()=0;
    virtual void e14()=0; virtual void e15()=0; virtual void e16()=0;
    virtual void ExecCmd(const char* cmd) = 0; // +0xb8 (slot 23)
};
extern "C" IEngineCmd_B5* g_pEngineClient_B5;

#define VT_PAD8_NP_B5(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7();
#define VT_PAD16_NP_B5(p) VT_PAD8_NP_B5(p##a_) VT_PAD8_NP_B5(p##b_)

struct IUISystem_B5
{
    VT_PAD16_NP_B5(u0_) VT_PAD16_NP_B5(u1_) VT_PAD16_NP_B5(u2_) VT_PAD16_NP_B5(u3_)
    VT_PAD8_NP_B5(u4_)
    virtual void SetFlag(s32 v); // +0x240 (slot 72)
};
extern "C" IUISystem_B5 g_UISystemObj_B5;

struct IModelInfo_B5
{
    virtual void m0()=0; virtual void m1()=0;
    virtual void* FindModel(const char* path) = 0; // +0x10 (slot 2)
    virtual void m3()=0;
    virtual void* GetModel(s32 idx) = 0; // +0x20 (slot 4)
};
extern "C" IModelInfo_B5* g_pModelInfo_B5;

struct IZiplineTarget_B5
{
    VT_PAD16_B5(z0_) VT_PAD16_B5(z1_) VT_PAD16_B5(z2_) VT_PAD16_B5(z3_)
    VT_PAD16_B5(z4_) VT_PAD16_B5(z5_) VT_PAD16_B5(z6_) VT_PAD16_B5(z7_)
    VT_PAD16_B5(z8_) VT_PAD16_B5(z9_)
    VT_PAD8_B5(za_)
    virtual void za8()=0; virtual void za9()=0;
    virtual s64 Query() = 0; // +0x550 (slot 170)
};

struct IHideTargetSv_B5
{
    VT_PAD16_B5(s0_) VT_PAD16_B5(s1_) VT_PAD16_B5(s2_) VT_PAD16_B5(s3_)
    VT_PAD16_B5(s4_) VT_PAD16_B5(s5_) VT_PAD16_B5(s6_) VT_PAD16_B5(s7_)
    VT_PAD16_B5(s8_) VT_PAD16_B5(s9_) VT_PAD16_B5(sa_) VT_PAD16_B5(sb_)
    VT_PAD16_B5(sc_) VT_PAD8_B5(sd_)
    virtual void sd8()=0; virtual void sd9()=0;
    virtual bool CheckHide(bool flag) = 0; // +0x6d0 (slot 218)
};

struct IHideTargetCl_B5
{
    VT_PAD16_B5(c0_) VT_PAD16_B5(c1_) VT_PAD16_B5(c2_) VT_PAD16_B5(c3_)
    VT_PAD16_B5(c4_) VT_PAD16_B5(c5_) VT_PAD16_B5(c6_) VT_PAD16_B5(c7_)
    VT_PAD16_B5(c8_) VT_PAD16_B5(c9_) VT_PAD16_B5(ca_) VT_PAD16_B5(cb_)
    VT_PAD16_B5(cc_)
    virtual void cd0()=0; virtual void cd1()=0; virtual void cd2()=0; virtual void cd3()=0;
    virtual bool CheckHide() = 0; // +0x6a0 (slot 212)
};

// --- 0x140a5a790 (156B): Weapon_ConsumeAmmo_Cl ---
// --- 0x140f9ccd0 (144B) & 0x1409d55c0 (129B): Player_IsGrapplingSameEnt ---
// --- 0x140a3d840 (133B) & 0x141002860 (132B): Weapon_GetModBitfield ---
// --- 0x1409dd800 (128B) & 0x140fa5cb0 (100B): Player_GetWeaponByBitmask ---
// --- 0x141006530 (128B) & 0x140a426b0 (125B): Player_IsWeaponInOffhandBitmask ---
// --- 0x140a3ce20 (119B): ModRingBuf_Remove ---
// --- 0x140a5a8d0 (117B): Weapon_GetAmmoClipCount_Cl ---
// --- 0x140f9c7d0 (101B) & 0x1409d5230 (92B): Ent_GetMoveParentOrOwner ---
// --- 0x140a4eb30 (97B): Weapon_SetPredictedIntField_Cl ---
extern "C" u8* g_pPredGlobals_B5;
extern "C" u8 g_bInPrediction_B5;
extern "C" void ScriptWarn_8ddb70_B5(const char* msg);
extern "C" void NetFieldChanged_61a4d0_B5(u8* self, s32 val);

// @decomp va=0x140a4eb30 symbol=Weapon_SetPredictedIntField_Cl_140a4eb30 status=cleaned name=sub_140a4eb30 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_SetPredictedIntField_Cl_140a4eb30(u8* self, s32 val)
{
    u8* g = g_pPredGlobals_B5;
    *(s32*)(self + 0x1644) = val;
    *(u8*)(self + 0x1648) = 1;
    if (*(s32*)(g + 0x34) > 0)
    {
        if (*(u8*)(self + 0x7fc) != 0)
        {
            if (g_bInPrediction_B5 == 0)
            {
                ScriptWarn_8ddb70_B5("This field may be set on the client only in prediction.");
                return;
            }
        }
        else if (*(u8*)(self + 0x520) == 0)
        {
            ScriptWarn_8ddb70_B5("This is a non-predicted server entity. This field may be set on the client only on predicted entities, in prediction.");
            return;
        }
    }
    if (*(s32*)(self + 0xe48) != val)
    {
        *(s32*)(self + 0xe48) = val;
        NetFieldChanged_61a4d0_B5(self, val);
    }
}

// --- 0x140f93930 (95B) & 0x1409caae0 (81B): PredictedFirstPersonProxy_CheckHide ---
extern "C" bool BaseEnt_CheckHide_b5a030_B5(u8* self, bool flag);
extern "C" bool BaseEnt_CheckHide_7d4d00_B5(u8* self);
struct HideFlags_B5 { u32 pad : 11; u32 hidden : 1; u32 rest : 20; };

// --- 0x1409e5930 (94B): Weapon_SelectSlotTable_Cl ---
extern "C" u8 g_EmptySlotStr_B5[];

// @decomp va=0x1409e5930 symbol=Weapon_SelectSlotTable_Cl_1409e5930 status=cleaned name=sub_1409e5930 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* Weapon_SelectSlotTable_Cl_1409e5930(u8* self, u8* settings, s32 slot, bool useSlot)
{
    if (*(u8*)(self + 0x1320) != 0)
        return g_EmptySlotStr_B5;
    if (!useSlot)
        return *(void**)(settings + 0xf38);
    switch (slot)
    {
    case 1: return *(void**)(settings + 0xfe0);
    case 2: return *(void**)(settings + 0xfe8);
    case 3: return *(void**)(settings + 0xff0);
    case 4: return *(void**)(settings + 0xff8);
    default: return *(void**)(settings + 0xfd8);
    }
}

// --- 0x140ff8ba0 (94B): CWeaponX::vfunc_139 ---
// --- 0x141020bf0 (88B) & 0x140a5e580 (85B): Player_FindActiveOffhandWeapon ---
// --- 0x140a3ac40 (81B): Weapon_GetActivityFallback_Cl ---
// --- 0x14101dd30 (81B): Weapon_GetAmmoCount_Sv ---
// --- 0x14102f9f0 (76B): Player_GetActiveZipline_Sv ---
// --- 0x140fd40c0 (73B): AllZiplineEntitiesEnumerator::vfunc_1 ---
// --- 0x140a5a880 (72B): Weapon_GetMaxClip_Cl ---
// --- 0x140a24150 (71B): ScriptMenu::vfunc_101 ---
extern "C" void DrawTreeFrame_OnCommand_4a70d0_B5(u8* self, const char* cmd);

// @decomp va=0x140a24150 symbol=ScriptMenu_OnCommand_140a24150 status=cleaned name=ScriptMenu::vfunc_101 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ScriptMenu_OnCommand_140a24150(u8* self, const char* cmd)
{
    const char* p = "concmd";
    const char* s = cmd;
    s64 rem = 6;
    do
    {
        u8 c = (u8)*s;
        --rem;
        if (c != (u8)*p)
        {
            DrawTreeFrame_OnCommand_4a70d0_B5(self, cmd);
            return;
        }
        if (c == 0)
            break;
        ++p;
        ++s;
    } while (rem > 0);
    g_pEngineClient_B5->ExecCmd(cmd + 6);
}

// --- 0x140a58a70 (67B): Weapon_SetPredictedMods_Cl ---
extern "C" void Weapon_OnModsChanged_a58780_B5(u8* self);

// --- Tiny 20..23B pure leaves ---
extern "C" void SmartAmmo_SetTargetInnerCl_9f87e0_B5(u8* self, u8* target);
extern "C" void SmartAmmo_SetTargetInnerSv_fb9370_B5(u8* self, u8* target);
extern "C" s64 BaseEnt_vfunc28_5eecd0_B5(u8* self);
extern "C" s64 BaseEnt_vfunc83_5eed60_B5(u8* self);
extern "C" s64 BaseEnt_vfunc84_5eede0_B5(u8* self);

// @decomp va=0x140a242f0 symbol=ScriptMenu_vfunc107_140a242f0 status=cleaned name=ScriptMenu::vfunc_107 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ScriptMenu_vfunc107_140a242f0(u8* self)
{
    (void)self;
    (&g_UISystemObj_B5)->SetFlag(0);
}

// @decomp va=0x140a55800 symbol=SmartAmmo_CheckTargetCl_140a55800 status=cleaned name=sub_140a55800 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SmartAmmo_CheckTargetCl_140a55800(u8* self, u8* target)
{
    if (!target)
    {
        ScriptWarn_8ddb70_B5("SmartAmmo_TrackEntity(): no entity given.\n");
        return;
    }
    SmartAmmo_SetTargetInnerCl_9f87e0_B5(self, target);
}

// @decomp va=0x141018190 symbol=SmartAmmo_CheckTargetSv_141018190 status=cleaned name=sub_141018190 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SmartAmmo_CheckTargetSv_141018190(u8* self, u8* target)
{
    if (!target)
    {
        ScriptWarn_8ddb70_B5("SmartAmmo_Script_SetTarget: invalid target");
        return;
    }
    SmartAmmo_SetTargetInnerSv_fb9370_B5(self, target);
}

// @decomp va=0x1409d7230 symbol=C_GrappleHook_GetModel_1409d7230 status=cleaned name=C_GrappleHook::vfunc_26 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_GrappleHook_GetModel_1409d7230(u8* self)
{
    (void)self;
    return g_pModelInfo_B5->FindModel("mdl/weapons/projectiles/projectile_grapple_hook_anchor_bolt.rmdl");
}

// @decomp va=0x140a3b3a0 symbol=C_WeaponX_vfunc28_140a3b3a0 status=cleaned name=C_WeaponX::vfunc_28 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s64 C_WeaponX_vfunc28_140a3b3a0(u8* self)
{
    u8* proxy = *(u8**)(self + 0x2a70);
    return BaseEnt_vfunc28_5eecd0_B5(proxy ? (proxy + 0x10) : self);
}

// @decomp va=0x140a3b330 symbol=C_WeaponX_vfunc83_140a3b330 status=cleaned name=C_WeaponX::vfunc_83 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s64 C_WeaponX_vfunc83_140a3b330(u8* self)
{
    u8* proxy = *(u8**)(self + 0x2a80);
    if (proxy)
        return BaseEnt_vfunc83_5eed60_B5(proxy);
    return BaseEnt_vfunc83_5eed60_B5(self);
}

// @decomp va=0x140a3b3c0 symbol=C_WeaponX_vfunc84_140a3b3c0 status=cleaned name=C_WeaponX::vfunc_84 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s64 C_WeaponX_vfunc84_140a3b3c0(u8* self)
{
    u8* proxy = *(u8**)(self + 0x2a80);
    if (proxy)
        return BaseEnt_vfunc84_5eede0_B5(proxy);
    return BaseEnt_vfunc84_5eede0_B5(self);
}

// @decomp va=0x140a3d4e0 symbol=Weapon_GetModelByIdx_140a3d4e0 status=cleaned name=sub_140a3d4e0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* Weapon_GetModelByIdx_140a3d4e0(u8* self)
{
    return g_pModelInfo_B5->GetModel(*(s32*)(self + 0x1438));
}

// --- 0x14103e210 (221B), 0x14103fc40 (216B), 0x14103e2f0 (213B): FNV-1a Hash Table Lookup ---
struct FnvEntry_B5
{
    u64 hash;
    u32 next;
    u32 pad;
    f32 val;
    u32 pad2;
}; // 24 bytes

struct FnvTable_B5
{
    u8 pad[0x410];
    FnvEntry_B5 entries[100000];
    u32 buckets[0x2000]; // at +0x24a310
};
extern "C" FnvTable_B5 g_FnvTable_B5;
extern "C" s64 FnvLookup_Tail_103da70_B5(u64 hash, void* ctx, f32 val);

static DECOMP_FORCEINLINE u64 HashKeyLowerDot_B5(const char* s)
{
    u64 h = 0xcbf29ce484222325ull;
    for (u8 c = (u8)*s; c != 0; c = (u8)*++s)
    {
        if ((u8)(c - 'A') <= 25u)
            c += 32u;
        else if (c == '.')
            c = '_';
        h = (h * 0x100000001b3ull) ^ (u64)c;
    }
    return h;
}

static DECOMP_FORCEINLINE FnvEntry_B5* FindFnvEntry_B5(u64 h)
{
    u32 idx = g_FnvTable_B5.buckets[h & 0x1fffu];
    FnvEntry_B5* e = &g_FnvTable_B5.entries[idx];
    while (e->hash != h)
    {
        u32 next = e->next;
        if (next == 0)
            return nullptr;
        e = &g_FnvTable_B5.entries[next];
    }
    return e;
}

// @decomp va=0x14103e210 symbol=FnvTable_LookupOpt_14103e210 status=cleaned name=sub_14103e210 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void FnvTable_LookupOpt_14103e210(const char* name, u64* outHash, f32* outVal)
{
    u64 h = HashKeyLowerDot_B5(name);
    FnvEntry_B5* e = FindFnvEntry_B5(h);
    if (outVal)
        *outVal = e ? e->val : -1.0f;
    if (outHash)
        *outHash = h;
}

// @decomp va=0x14103e2f0 symbol=FnvTable_LookupReq_14103e2f0 status=cleaned name=sub_14103e2f0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void FnvTable_LookupReq_14103e2f0(const char* name, u64* outHash, f32* outVal)
{
    u64 h = HashKeyLowerDot_B5(name);
    FnvEntry_B5* e = FindFnvEntry_B5(h);
    if (e)
    {
        *outVal = e->val;
        *outHash = h;
        return;
    }
    *outVal = -1.0f;
    *outHash = h;
}


// ============================================================================
// Batch 6E: Straight-line integer combat/entity/NPC/menu/zipline wrappers (j<=2)
// ============================================================================

// --- 0x1409e6c00 (212B): C_Projectile::Copy + ScriptCallback ---
struct ScriptArg_B6 { u64 val; u32 pad; u32 type; };
extern "C" void* g_pProjCopyFn_B6;
extern "C" void* g_pClientVM_B6;
extern "C" u64 Ent_GetScriptInst_7d9330_B6(u8* ent);
extern "C" void SQ_Invoke_1055bf0_B6(void* vm, void* fn, ScriptArg_B6* args, s32 argc, void* r5, void* r6);
extern "C" void BaseEnt_Copy_621930_B6(u8* dst, bool flag, u8* src);

// --- 0x141001db0 (146B) & 0x141001e50 (146B): Script_RealtimeMod_Add / Remove ---
extern "C" bool LookupMod_c77910_B6(const char* mod, void* settings, u32* outIdx);
extern "C" u32 Weapon_GetMods_1002860_B6(u8* self);
extern "C" void Weapon_AddMod_10019b0_B6(u8* self, u32 idx);
extern "C" void Weapon_RemoveMod_1001bb0_B6(u8* self, u32 idx);
extern "C" void ScriptWarn3_8ddb70_B6(const char* fmt, const char* fn, const char* mod, const char* wpn);
extern "C" void ScriptWarn2_8ddb70_B6(const char* fmt, const char* fn, const char* mod);

// --- 0x140a5c260 (121B) ---
extern "C" bool Weapon_CheckEvent_a515e0_B6(u8* self, s32 id, void* arg);
extern "C" void BaseEnt_HandleEvent_5f3d50_B6(u8* self, void* a2, void* a3, s32 id, void* arg, void* z1, void* z2);

// --- 0x140a6e250 (121B): CIconPanel::vfunc_94 & 0x140a6bd70 (90B): CBackGroundPanel::vfunc_94 ---
struct IScheme_B6
{
    virtual void v0()=0; virtual void v1()=0; virtual void v2()=0; virtual void v3()=0; virtual void v4()=0;
    virtual u32* GetColor(u32* out, const char* name, u32 defCol) = 0; // +0x28 (slot 5)
};
struct IPanelColors_B6
{
    VT_PAD16_B5(p0_) VT_PAD16_B5(p1_) VT_PAD16_B5(p2_) VT_PAD16_B5(p3_)
    virtual void p40()=0; virtual void p41()=0;
    virtual void SetBgColor(u32 col) = 0; // +0x210 (slot 66)
    virtual void SetFgColor(u32 col) = 0; // +0x218 (slot 67)
};
extern "C" void Panel_ApplyScheme_4c98c0_B6(u8* self, IScheme_B6* scheme);
extern "C" void Frame_ApplyScheme_4a6860_B6(u8* self, IScheme_B6* scheme);
extern "C" void* g_HudIcons_B6;
extern "C" void* Hud_GetIcon_6f1b50_B6(void* mgr, const char* name);

// --- 0x140a4ea30 (113B): Seeded random wrapper ---
struct IRandStream_B6
{
    virtual void SetSeed(s32 seed) = 0;    // +0x00
    virtual s32 GetSeed() = 0;             // +0x08
    virtual void v2() = 0;                 // +0x10
    virtual void Finish(s32 a, s32 b) = 0; // +0x18
};
extern "C" IRandStream_B6* g_pRandStream_B6;
extern "C" void Weapon_FireInner_a01070_B6(void* a, void* b, void* c);

// --- 0x14102b720 (110B): NetVecPair_Set_Sv ---
struct INetState_B6 { virtual void NetworkStateChanged(void* field) = 0; };
struct Vec3Pair_B6 { u64 a; u32 b; };

// --- 0x140a50080 (109B): Weapon_GetPlayerEyePos_Cl ---
struct IGetPlayer_B6
{
    VT_PAD16_B5(g0_) VT_PAD16_B5(g1_) VT_PAD16_B5(g2_) VT_PAD16_B5(g3_)
    VT_PAD16_B5(g4_) VT_PAD16_B5(g5_) VT_PAD16_B5(g6_) VT_PAD16_B5(g7_)
    VT_PAD16_B5(g8_) VT_PAD16_B5(g9_)
    VT_PAD8_B5(ga_)
    virtual void ga8()=0; virtual void ga9()=0;
    virtual u8* GetPlayer() = 0; // +0x550 (slot 170)
};
extern "C" void Player_UpdatePos_61f810_B6(u8* pl);
extern "C" Vec3Pair_B6 g_VecZeroPair_B6;

// --- 0x14102d380 (105B): CNPC_Spectre::vfunc_23 ---
struct ISpectre_B6
{
    VT_PAD16_B5(s0_) VT_PAD8_B5(s1_)
    virtual void Precache() = 0; // +0xc0 (slot 24)
};
extern "C" void Ent_SetModel_b61ab0_B6(u8* self, const char* name);
extern "C" void CAI_Combatant_Spawn_ef3030_B6(u8* self);
struct SvGlobals10_B6 { u8 pad[0x10]; u32 curtime; };
extern "C" SvGlobals10_B6* g_pSvGlobals10_B6;

// --- 0x141000b80 (100B): Weapon_ClearModSlots_Sv ---
// --- 0x140a5bfa0 (100B): C_WeaponX::vfunc_131 ---
extern "C" void BaseEnt_PostData_623050_B6(u8* self);
extern "C" bool Weapon_RebuildMods_8e6440_B6(u32 bits, void* settings, u8* outBuf, bool isMode3, bool isMode2, s32 zero);
extern "C" void Weapon_OnModsRebuilt_a584f0_B6(u8* self);

// --- 0x1409dfd80 (97B): Trace_CheckPoint_Cl ---
extern "C" void TraceInit_258cd0_B6(u8* buf, const void* p1, const void* p2, u32 mask);
extern "C" void TraceWrap_2dc940_B6(u8* wrap, u8* buf, s32 zero);
extern "C" void TraceRun_220070_B6(u8* wrap, void* target);

// --- 0x140faa670 (91B): CBaseProjectile_UpdatePos_Sv ---
extern "C" void Ent_UpdateAbs_d00790_B6(u8* self);
extern "C" void BaseEnt_Think_bce560_B6(u8* self);

// --- 0x140a0e370 (87B): C_Zipline::Ctor ---
extern "C" void BaseEnt_Ctor_6161b0_B6(u8* self);
extern "C" void* g_ZipVtbl0_B6;
extern "C" void* g_ZipVtbl1_B6;
extern "C" void* g_ZipVtbl2_B6;
extern "C" void* g_ZipVtbl3_B6;
extern "C" void* g_ZipVtbl4_B6;

// --- 0x140a0f590 (87B): C_Zipline::vfunc_12 ---
struct IZiplineMgr_B6 { virtual void v0(); virtual void v1(); virtual bool Register(u8* ent); };
extern "C" IZiplineMgr_B6 g_ZiplineMgr_B6;

// --- 0x14101e990 (78B): Weapon_SetProScreenIndex_Sv ---
extern "C" void ScriptWarnFmt1_8ddb70_B6(const char* fmt, s32 idx, s32 maxVal);

// --- 0x140a25f00 (76B): Weapon_ForwardOwner_Cl ---
struct IOwnerV848_B6
{
    VT_PAD16_B5(o0_) VT_PAD16_B5(o1_) VT_PAD16_B5(o2_) VT_PAD16_B5(o3_)
    VT_PAD16_B5(o4_) VT_PAD16_B5(o5_) VT_PAD16_B5(o6_) VT_PAD16_B5(o7_)
    VT_PAD16_B5(o8_) VT_PAD16_B5(o9_) VT_PAD16_B5(oa_) VT_PAD16_B5(ob_)
    VT_PAD16_B5(oc_) VT_PAD16_B5(od_) VT_PAD16_B5(oe_) VT_PAD16_B5(of_)
    VT_PAD8_B5(o10_)
    virtual void o10_8()=0;
    virtual void* GetSub() = 0; // +0x848 (slot 265)
};
extern "C" void Ent_DispatchSub_7d06c0_B6(void* sub, u8* self);

// --- 0x140a24870 (75B): ScriptMenu::vfunc_236 ---
extern "C" void UtlVec_Grow_29f440_B6(u8* vec);

// --- 0x140a3b350 (71B): C_WeaponX::vfunc_27 ---
extern "C" s64 BaseEnt_SetupBones_5eebc0_B6(u8* ent, u8* boneCache, s32 a3, void* a4, void* a5);

// @decomp va=0x140a3b350 symbol=C_WeaponX_vfunc27_140a3b350 status=cleaned name=C_WeaponX::vfunc_27 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s64 C_WeaponX_vfunc27_140a3b350(u8* renderable, s32 a2, void* a3, void* a4)
{
    u8* proxy = *(u8**)(renderable + 0x2a70);
    if (proxy)
        return BaseEnt_SetupBones_5eebc0_B6(proxy, proxy + 0x1098, a2, a3, a4);
    return BaseEnt_SetupBones_5eebc0_B6(renderable - 0x10, renderable + 0x1088, a2, a3, a4);
}

// --- 0x140fd2fc0 (71B): CZipline::vfunc_24 ---
struct IServerRes_B6
{
    VT_PAD8_B5(r0_)
    virtual void FreeRes(bool a, void* ptr, s32 neg1, void* zero) = 0; // +0x40 (slot 8)
    virtual void r9() = 0;
    virtual void* GetRes(s32 idx) = 0; // +0x50 (slot 10)
};
extern "C" IServerRes_B6* g_pServerRes_B6;

// --- 0x1409e3fa0 (54B) ---
struct IHasOrigin_B6 { VT_PAD8_B5(o0_) virtual u32* GetOrigin() = 0; };
extern "C" void BaseEnt_Spawn_84e930_B6(u8* self);

// @decomp va=0x1409e3fa0 symbol=C_Projectile_SaveOriginSpawn_1409e3fa0 status=cleaned name=shared_vfunc_9e3fa0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_Projectile_SaveOriginSpawn_1409e3fa0(IHasOrigin_B6* self)
{
    u8* s = (u8*)self;
    u32* org = self->GetOrigin();
    *(u32*)(s + 0x24f8) = org[0];
    *(u32*)(s + 0x24fc) = org[1];
    *(u32*)(s + 0x2500) = org[2];
    BaseEnt_Spawn_84e930_B6(s);
}

// --- 0x1409ca9d0 (46B) ---
extern "C" void Fpp_ClearSub_898f30_B6(u8* sub);
struct IFppPost_B6
{
    VT_PAD16_B5(q0_) VT_PAD16_B5(q1_) VT_PAD16_B5(q2_) VT_PAD16_B5(q3_)
    VT_PAD16_B5(q4_) VT_PAD16_B5(q5_)
    virtual void q60()=0; virtual void q61()=0; virtual void q62()=0; virtual void q63()=0; virtual void q64()=0;
    virtual void PostClear() = 0; // +0x328 (slot 101)
};

// --- 0x1409f9c10 (45B): C_Turret::vfunc_26 ---
extern "C" const char* Turret_GetModelName_7dbd40_B6(u8* self);

// --- 0x140a4f6a0 (45B) ---
extern "C" void Weapon_FireModeEx_a4f230_B6(void* a1, void* a2, void* a3, void* a4, void* a5, bool b6, bool b7, bool b8, bool b9, bool b10, bool b11, bool b12);

// --- 0x140f81320 (41B): CInfoPlacementHelper::vfunc_23 ---
extern "C" void BaseEnt_Spawn_cfa810_B6(u8* self);
extern "C" void Collide_SetSolid_b72690_B6(u8* col, s32 solid);
extern "C" void PlacementHelper_Reg_f81100_B6(u8* a1, u8* self);

// --- 0x140fc4b80 (40B): CCrossbowBolt::vfunc_173 ---
extern "C" void BaseEnt_SetMoveType_b5d850_B6(u8* self, s32 mt, s32 mc, s32 zero, void* pNull, bool flag);

// --- 0x1410113c0 (40B) ---
extern "C" void Weapon_FireProj_fc5100_B6(u8* self, s32 zero, void* a3, s32 neg1, s32 a5, s32 unused6, bool b7, bool b8);

// --- 0x141000170 (35B): CWeaponX::vfunc_40 ---
extern "C" void BaseEnt_UpdateOnRemove_cc5200_B6(u8* self);
extern "C" void Weapon_UnregDrop_1020da0_B6(u8* a1, u8** pSelf);


// ============================================================================
// Batch 7B: Paired Client/Server Combat Templates
// ============================================================================

#define V16_B7T(p) \
    virtual void p##0() = 0; virtual void p##1() = 0; virtual void p##2() = 0; virtual void p##3() = 0; \
    virtual void p##4() = 0; virtual void p##5() = 0; virtual void p##6() = 0; virtual void p##7() = 0; \
    virtual void p##8() = 0; virtual void p##9() = 0; virtual void p##a() = 0; virtual void p##b() = 0; \
    virtual void p##c() = 0; virtual void p##d() = 0; virtual void p##e() = 0; virtual void p##f() = 0;

struct IEntTarget570_B7T
{
    V16_B7T(t0_) V16_B7T(t1_) V16_B7T(t2_) V16_B7T(t3_) V16_B7T(t4_) V16_B7T(t5_) V16_B7T(t6_) V16_B7T(t7_)
    V16_B7T(t8_) V16_B7T(t9_) V16_B7T(ta_)
    virtual void tb_0() = 0; virtual void tb_1() = 0; virtual void tb_2() = 0; virtual void tb_3() = 0;
    virtual void tb_4() = 0; virtual void tb_5() = 0; virtual void tb_6() = 0; virtual void tb_7() = 0;
    virtual void tb_8() = 0; virtual void tb_9() = 0; virtual void tb_a() = 0; virtual void tb_b() = 0;
    virtual void tb_c() = 0; virtual void tb_d() = 0;
    virtual void* CheckTarget() = 0; // +0x570 (slot 174)
};

struct IEntCheck2e8_B7T
{
    V16_B7T(s0_) V16_B7T(s1_) V16_B7T(s2_) V16_B7T(s3_) V16_B7T(s4_)
    virtual void s5_0() = 0; virtual void s5_1() = 0; virtual void s5_2() = 0; virtual void s5_3() = 0;
    virtual void s5_4() = 0; virtual void s5_5() = 0; virtual void s5_6() = 0; virtual void s5_7() = 0;
    virtual void s5_8() = 0; virtual void s5_9() = 0; virtual void s5_a() = 0; virtual void s5_b() = 0;
    virtual void s5_c() = 0;
    virtual bool IsFlag2e8() = 0; // +0x2e8 (slot 93)
};

struct IEntCheck4b8_B7T
{
    V16_B7T(c0_) V16_B7T(c1_) V16_B7T(c2_) V16_B7T(c3_) V16_B7T(c4_) V16_B7T(c5_) V16_B7T(c6_) V16_B7T(c7_)
    V16_B7T(c8_)
    virtual void c9_0() = 0; virtual void c9_1() = 0; virtual void c9_2() = 0; virtual void c9_3() = 0;
    virtual void c9_4() = 0; virtual void c9_5() = 0; virtual void c9_6() = 0;
    virtual bool IsFlag4b8() = 0; // +0x4b8 (slot 151)
};

struct IHitboxProviderCl_B7T
{
    V16_B7T(h0_) V16_B7T(h1_)
    virtual void h2_0() = 0; virtual void h2_1() = 0;
    virtual void* GetModelData() = 0; // +0x110 (slot 34)
};

struct IHitboxProviderSv_B7T
{
    V16_B7T(h0_) V16_B7T(h1_) V16_B7T(h2_)
    virtual void h3_0() = 0;
    virtual void* GetModelData() = 0; // +0x188 (slot 49)
};

struct IAllocFree10_B7T
{
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p); // +0x10
};

struct IRndStream0_B7T
{
    virtual void SetSeed(s32 seed) = 0; // +0x00
};

struct IModelInfoB7T
{
    virtual void v0() = 0;
    virtual void* GetModel(s32 idx) = 0; // +0x08
    virtual void v2() = 0; virtual void v3() = 0; virtual void v4() = 0; virtual void v5() = 0;
    virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0; virtual void v9() = 0;
    virtual void va() = 0; virtual void vb() = 0; virtual void vc() = 0; virtual void vd() = 0;
    virtual void ve() = 0; virtual void vf() = 0;
    V16_B7T(m1_)
    virtual void m2_0() = 0; virtual void m2_1() = 0; virtual void m2_2() = 0; virtual void m2_3() = 0;
    virtual u16 GetModelHandle(void* mdl) = 0; // +0x120 (slot 36)
};

struct IMDLCacheB7T
{
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void va() = 0; virtual void vb() = 0;
    virtual void vc() = 0;
    virtual void* GetStudioHdr(u16 h, s32 flag) = 0; // +0x68 (slot 13)
};

struct ClEntSlot_B7T { u8* ent; u32 serial; u32 pad; u64 q1; u64 q2; };
struct SvEntSlot_B7T { u8* ent; u32 serial; u32 pad; u64 q1; u64 q2; u64 q3; u64 q4; };

struct GlobalVarsB7T
{
    u8  pad_00[0x28];
    f32 m_flCurTime; // +0x28
    u8  pad_2c[0x10];
    s32 m_nGameMode; // +0x3c
};

struct ScriptArgObj_B7T
{
    u64 m_qVal;
    u32 m_nPad;
    u32 m_nType;
};

extern "C" bool Med3Cmp_B7T(void* pred, void** a, void** b);
extern "C" s32 g_nSettingsCount_B7T;
extern "C" u8* g_pSettingsArray_B7T;
extern "C" u8* g_pLinkedListMgr_B7T;
extern "C" ClEntSlot_B7T g_ClEntList_B7T[];
extern "C" SvEntSlot_B7T g_SvEntList_B7T[];
extern "C" const char** g_pModNameTable_B7T;
extern "C" void sq_newarray_B7T(void* vm, s32 sz);
extern "C" void sq_pushstring_B7T(void* vm, const char* s, s32 len);
extern "C" void sq_arrayappend_B7T(void* vm, s32 idx);
extern "C" s32 Weapon_TranslateAct1_B7T(void* wpn, s32 act);
extern "C" s32 Weapon_TranslateAct2_B7T(void* wpn, s32 act);
extern "C" bool Weapon_SendAct_B7T(void* wpn, s32 act);
extern "C" u32 Weapon_GetModBitmask_B7T(void* wpn);
extern "C" void SettingsEntry_Dtor_B7T(void* p);
extern "C" IAllocFree10_B7T g_AllocObj_B7T;
extern "C" double Atof_B7T(const char* s);
extern "C" void ScriptWarn_B7T(const char* fmt, ...);
extern "C" bool BaseEnt_KeyValue_B7T(void* ent, const char* k, const char* v);
extern "C" bool Owner_CheckSlot_B7T(void* owner, s32 slot);
extern "C" bool Weapon_CanCancel_B7T(void* wpn);
extern "C" void Weapon_Cancel_B7T(void* wpn, s32 flag);
extern "C" GlobalVarsB7T* g_pGlobals_B7T;
extern "C" s32 g_nPredSeed_B7T;
extern "C" s32 g_nPredLine_B7T;
extern "C" IRndStream0_B7T* g_pRndStream_B7T;
extern "C" s32 SharedSeedHash_B7T(s32 seed, s32 line, s32 zero);
extern "C" u64 Ent_GetScriptInst_B7T(void* ent);
extern "C" void* g_pScriptVM_B7T;
extern "C" void Script_CallFunc_B7T(void* vm, void* fn, ScriptArgObj_B7T* args, s32 nArgs, void* ret, void* unk);
extern "C" void* Ent_GetEventTarget_B7T(void* ent);
extern "C" s32 Event_Find_B7T(void* ctx, void* tgt, s32 a3, s32 a4, void* a5);
extern "C" void Event_EmitInt_B7T(void* ent, void* ctx, s32 idx, s32 val);
extern "C" void Event_EmitPtr_B7T(void* ent, void* ctx, s32 idx, void* val);
extern "C" s32 sq_aux_invalidtype_B7T(void* vm, u32 t);
extern "C" s32 Weapon_LookupSetting_B7T(void* vm, void* settings, u32 typeTag, s32 key);
extern "C" void* Model_GetStudioData_B7T(void* mdl);
extern "C" void Weapon_PreRebuild_B7T(void* wpn);
extern "C" bool Weapon_BuildSettings_B7T(u32 mask, void* file, void* dst, bool isSP, bool isMP, s32 zero);
extern "C" void Weapon_PostRebuild_B7T(void* wpn);
extern "C" bool Owner_ContainsWpn_B7T(void* list, void* wpn);
extern "C" void* Owner_GetSlotWpn_B7T(void* owner, s32 slot);
extern "C" IModelInfoB7T* g_ClientModelInfo_14D413E20;
extern "C" IModelInfoB7T* g_ServerModelInfo_14D4EC360;
extern "C" IMDLCacheB7T* g_pMDLCache_B7T;
extern "C" bool Proj_BaseSurfaceCheck_B7T(void* self, void* a2, s32 surf);

struct PredWrap_B7T { void* p; };

// --- REP[12]: 4x 138B = 552B std::_Med3_unchecked ---
static __forceinline void Med3Ptr_Impl_B7T(void** a, void** b, void** c, PredWrap_B7T pred)
{
    if (Med3Cmp_B7T(&pred, b, a))
    {
        void* t = *b;
        *b = *a;
        *a = t;
    }
    if (Med3Cmp_B7T(&pred, c, b))
    {
        void* t = *c;
        *c = *b;
        *b = t;
        if (Med3Cmp_B7T(&pred, b, a))
        {
            void* t2 = *b;
            *b = *a;
            *a = t2;
        }
    }
}

// --- REP[10]: 2x 288B = 576B V_stricmp Settings Table Search ---
static __forceinline s32 InlineStrICmp_B7T(const char* s1, const char* s2)
{
    for (;;)
    {
        s32 c1 = (u8)*s1;
        s32 c2 = (u8)*s2;
        if (c1 != c2)
        {
            if (c2 == 0)
                return c1 - c2;
            s32 l1 = ((u32)(c1 - 'A') <= 25u) ? (c1 + 32) : c1;
            s32 l2 = ((u32)(c2 - 'A') <= 25u) ? (c2 + 32) : c2;
            if (l1 != l2)
                return l1 - l2;
        }
        else if (c1 == 0)
        {
            return 0;
        }
        c1 = (u8)s1[1];
        s1 += 2;
        c2 = (u8)s2[1];
        s2 += 2;
        if (c1 != c2)
        {
            if (c2 == 0)
                return c1 - c2;
            s32 l1 = ((u32)(c1 - 'A') <= 25u) ? (c1 + 32) : c1;
            s32 l2 = ((u32)(c2 - 'A') <= 25u) ? (c2 + 32) : c2;
            if (l1 != l2)
                return l1 - l2;
        }
        else if (c1 == 0)
        {
            return 0;
        }
    }
}

template <s32 Stride>
static __forceinline s32 Settings_FindByName_Impl_B7T(const char* name)
{
    s32 n = g_nSettingsCount_B7T;
    for (s32 i = 0; i < n; ++i)
    {
        if (InlineStrICmp_B7T(name, (const char*)(g_pSettingsArray_B7T + (s64)i * Stride)) == 0)
            return i;
    }
    return -1;
}

// --- REP[15]: 2x 239B = 478B Entity Linked List Lookup ---
static __forceinline u8* ResolveClEnt_B7T(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    ClEntSlot_B7T* s = &g_ClEntList_B7T[h & 0xffffu];
    return (s->serial == (h >> 16)) ? s->ent : nullptr;
}

template <u32 HeadOff>
static __forceinline void* EntList_FindTarget_Impl_B7T(const u8* self)
{
    u32 node = *(const u32*)(self + HeadOff);
    while (node != 0x3fffu)
    {
        u32 bucket = node >> 8;
        u32 slot = node & 0xffu;
        u8* mgr = g_pLinkedListMgr_B7T;
        if (bucket < *(u32*)(mgr + 0xb94))
        {
            u8* listObj = ResolveClEnt_B7T(*(u32*)(mgr + (u64)bucket * 4 + 0xa94));
            if (listObj)
            {
                u8* ent = ResolveClEnt_B7T(*(u32*)(listObj + (u64)slot * 4 + 0xe04));
                if (ent)
                {
                    void* res = ((IEntTarget570_B7T*)ent)->CheckTarget();
                    if (res)
                        return res;
                    mgr = g_pLinkedListMgr_B7T;
                }
            }
        }
        u8* nextList = ResolveClEnt_B7T(*(u32*)(mgr + (u64)(node >> 8) * 4 + 0xa94));
        if (!nextList)
            break;
        node = *(u32*)(nextList + (u64)slot * 4 + 0xa04);
    }
    return nullptr;
}

// --- REP[17]: 2x 235B = 470B Proj_GetModsArray ---
template <u32 FileOff, u32 MaskOff, u32 CntOff, u32 ArrOff>
static __forceinline s32 Proj_GetModsArray_Impl_B7T(u8* self, void* vm)
{
    sq_newarray_B7T(vm, 0);
    u8* file = *(u8**)(self + FileOff);
    if (file)
    {
        for (u64 i = 0; i < *(u32*)(file + CntOff); ++i)
        {
            if (*(u32*)(self + MaskOff) & (1u << (u8)i))
            {
                s16 nameIdx = *(s16*)(file + ArrOff + i * 8);
                sq_pushstring_B7T(vm, g_pModNameTable_B7T[nameIdx], -1);
                sq_arrayappend_B7T(vm, -2);
                file = *(u8**)(self + FileOff);
            }
        }
    }
    return 1;
}

// --- REP[19]: 2x 204B = 408B Weapon_SendActivity ---
template <u32 ModeOff, u32 FlagBaseOff>
static __forceinline void Weapon_SendActivity_Impl_B7T(u8* wpn, bool bFlag1, bool bFlag2, s32 subIdx)
{
    s64 mode = *(s32*)(wpn + ModeOff);
    s32 act1 = ((u32)(mode - 1) <= 2u && wpn[mode + FlagBaseOff] != 0) ? ((s32)mode + 0x1d4) : 0x1d4;
    s32 tr1 = Weapon_TranslateAct1_B7T(wpn, act1);
    if (tr1 == 0x1d4 || !Weapon_SendAct_B7T(wpn, tr1))
        Weapon_SendAct_B7T(wpn, 0x1d4);
    s32 base = bFlag2 ? (bFlag1 ? 0x1ff + 6 : 0x1ff) : (bFlag1 ? 0x1f9 : 0x1f3);
    s32 act2 = base + subIdx;
    s32 tr2 = Weapon_TranslateAct2_B7T(wpn, act2);
    if (tr2 == act2 || !Weapon_SendAct_B7T(wpn, tr2))
        Weapon_SendAct_B7T(wpn, act2);
}

// --- REP[20]: 2x 187B = 374B Weapon_GetModsArray ---
template <u32 FileOff, u32 CntOff, u32 ArrOff>
static __forceinline s32 Weapon_GetModsArray_Impl_B7T(u8* wpn, void* vm)
{
    sq_newarray_B7T(vm, 0);
    u8* file = *(u8**)(wpn + FileOff);
    u32 mask = Weapon_GetModBitmask_B7T(wpn);
    for (u64 i = 0; i < *(u32*)(file + CntOff); ++i)
    {
        if (mask & (1u << (u8)i))
        {
            s16 nameIdx = *(s16*)(file + ArrOff + i * 8);
            sq_pushstring_B7T(vm, g_pModNameTable_B7T[nameIdx], -1);
            sq_arrayappend_B7T(vm, -2);
        }
    }
    return 1;
}

// --- REP[22]: 2x 175B = 350B WeaponSettings_ClearTable ---
template <s32 Stride, s32 PtrOff>
static __forceinline void Settings_ClearTable_Impl_B7T(u8* vec)
{
    for (s64 i = *(s32*)(vec + 0x18) - 1; i >= 0; --i)
    {
        u8* base = *(u8**)vec;
        void* p = *(void**)(base + i * Stride + PtrOff);
        if (p)
        {
            SettingsEntry_Dtor_B7T(p);
            g_AllocObj_B7T.Free(p);
            *(void**)(base + i * Stride + PtrOff) = nullptr;
        }
    }
    *(s32*)(vec + 0x18) = 0;
}

// --- REP[25]: 2x 159B = 318B C_VortexSphere::KeyValue ---
static __forceinline bool Vortex_KeyValue_Impl_B7T(void* self, const char* key, const char* val)
{
    const char* ref = "radius";
    for (u64 i = 0; i < 7; ++i)
    {
        if (key[i] != ref[i])
            return BaseEnt_KeyValue_B7T(self, key, val);
    }
    f32 r = (f32)Atof_B7T(val);
    if (r < 0.0f)
    {
        ScriptWarn_B7T("Negative radius %f", (double)r);
        return false;
    }
    return BaseEnt_KeyValue_B7T(self, key, val);
}

// moved REP[27] to weapon_entity_props.cpp (/fp:precise)

// --- REP[29]: 2x 148B = 296B Weapon_RunScriptCallback ---
template <u32 FnOff>
static __forceinline void Weapon_RunScriptCallback_Impl_B7T(u8* wpn)
{
    if (*(void**)(wpn + FnOff) == nullptr)
        return;
    if (g_nPredSeed_B7T != -1)
    {
        s32 h = SharedSeedHash_B7T(g_nPredSeed_B7T, g_nPredLine_B7T, 0);
        g_pRndStream_B7T->SetSeed(h);
    }
    ScriptArgObj_B7T arg;
    arg.m_qVal = Ent_GetScriptInst_B7T(wpn);
    arg.m_nType = 0x230000u;
    Script_CallFunc_B7T(g_pScriptVM_B7T, *(void**)(wpn + FnOff), &arg, 1, nullptr, nullptr);
}

// --- REP[30]: 2x 143B = 286B Entity_EmitEvent ---
static __forceinline u8* ResolveSvEnt_B7T(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    SvEntSlot_B7T* s = &g_SvEntList_B7T[h & 0xffffu];
    return (s->serial == (h >> 16)) ? s->ent : nullptr;
}

// --- REP[33]: 2x 138B = 276B Weapon_GetScriptSetting ---
template <u32 SettingsOff>
static __forceinline s32 Weapon_GetScriptSetting_Impl_B7T(u8* wpn, u8* vm)
{
    u8* base = *(u8**)(vm + 0x58);
    u32 tag = *(u32*)(base + 0x20);
    s32 key;
    switch (tag)
    {
    case 0x8000010u:
    case 0x8000400u:
        key = *(s32*)(*(u8**)(base + 0x28) + 0x30);
        break;
    case 0x8000040u:
        key = *(s32*)(*(u8**)(base + 0x28) + 0x50);
        break;
    case 0xa000020u:
        key = *(s32*)(*(u8**)(base + 0x28) + 0x54);
        break;
    case 0xa000080u:
        key = *(s32*)(*(u8**)(base + 0x28) + 0x48);
        break;
    default:
        key = sq_aux_invalidtype_B7T(vm, tag);
        break;
    }
    return Weapon_LookupSetting_B7T(vm, wpn + SettingsOff, 0, key);
}

// --- REP[37]: 2x 115B = 230B CheckHitboxFlag ---
template <typename IProv, u32 FlagsOff>
static __forceinline void CheckHitboxFlag_Impl_B7T(u8* self, u8* ent, u32 mask)
{
    if (self[0xed] != 0)
        return;
    if ((mask & 0x40000000u) != 0)
        return;
    if ((*(u32*)(ent + FlagsOff) & 0x40000000u) != 0)
    {
        self[0xed] = 1;
        return;
    }
    void* mdl = ((IProv*)ent)->GetModelData();
    if (!mdl)
        return;
    u8* data = (u8*)Model_GetStudioData_B7T(mdl);
    if (!data)
        return;
    data = *(u8**)(data + 8);
    u8* set = data + *(s32*)(data + 0xb4);
    if (set && *(s32*)(set + 4) > 0)
        self[0xed] = 1;
}

// --- REP[38]: 2x 110B = 220B Weapon_RebuildSettings ---
template <u32 FileOff, u32 MaskOff, u32 SettingsOff>
static __forceinline bool Weapon_RebuildSettings_Impl_B7T(u8* wpn)
{
    Weapon_PreRebuild_B7T(wpn);
    void* file = *(void**)(wpn + FileOff);
    s32 mode = g_pGlobals_B7T->m_nGameMode;
    bool changed = Weapon_BuildSettings_B7T(*(u32*)(wpn + MaskOff), file, wpn + SettingsOff, mode == 3, mode == 2, 0);
    if (changed)
        Weapon_PostRebuild_B7T(wpn);
    return changed;
}

// --- REP[39] & REP[40]: 2x 108B + 2x 102B = 420B Weapon_CheckOwnerFlag ---
template <u32 FloatOff>
static __forceinline bool Weapon_CheckOwnerFlag_Sv_Impl_B7T(u8* wpn)
{
    if (*(f32*)(wpn + FloatOff) <= 0.0f)
        return false;
    u32 h = *(u32*)(wpn + 0x11f0);
    if (h == 0xffffffffu)
        return false;
    SvEntSlot_B7T* s = &g_SvEntList_B7T[h & 0xffffu];
    if (s->serial != (h >> 16) || !s->ent)
        return false;
    u8* owner = (s->serial == (h >> 16)) ? s->ent : nullptr;
    return ((IEntCheck2e8_B7T*)owner)->IsFlag2e8();
}

template <u32 FloatOff>
static __forceinline bool Weapon_CheckOwnerFlag_Cl_Impl_B7T(u8* wpn)
{
    if (*(f32*)(wpn + FloatOff) <= 0.0f)
        return false;
    u32 h = *(u32*)(wpn + 0x1300);
    if (h == 0xffffffffu)
        return false;
    ClEntSlot_B7T* s = &g_ClEntList_B7T[h & 0xffffu];
    if (s->serial != (h >> 16) || !s->ent)
        return false;
    u8* owner = (s->serial == (h >> 16)) ? s->ent : nullptr;
    return ((IEntCheck4b8_B7T*)owner)->IsFlag4b8();
}

// --- REP[41]: 2x 102B = 204B Weapon_IsActiveOwner ---
template <u32 ListOff, u32 FlagOff, u32 TypeOff, u32 SlotOff>
static __forceinline bool Weapon_IsActiveOwner_Impl_B7T(u8* wpn, u8* owner)
{
    if (Owner_ContainsWpn_B7T(owner + ListOff, wpn) && *(s32*)(wpn + FlagOff) != 0 && (u32)(*(s32*)(wpn + TypeOff) - 1) <= 4u && Owner_GetSlotWpn_B7T(owner, *(s32*)(wpn + SlotOff)) == wpn)
        return true;
    return false;
}

// --- REP[43]: 2x 98B = 196B Entity_GetBoundsHeight ---
template <typename ICheck, u32 MinZOff, u32 MaxZOff, u32 AltMinZOff, u32 AltMaxZOff>
static __forceinline f32 Ent_GetBoundsHeight_Impl_B7T(u8* ent)
{
    bool isSpec = ((ICheck*)ent)->IsFlag4b8();
    u8* spec = isSpec ? ent : nullptr;
    f32 zMin = *(f32*)(ent + MinZOff);
    f32 zMax = *(f32*)(ent + MaxZOff);
    if (spec)
    {
        zMin = *(f32*)(spec + AltMinZOff);
        zMax = *(f32*)(spec + AltMaxZOff);
    }
    return zMax - zMin;
}

struct IEntCheck2e8Alias_B7T
{
    V16_B7T(s0_) V16_B7T(s1_) V16_B7T(s2_) V16_B7T(s3_) V16_B7T(s4_)
    virtual void s5_0() = 0; virtual void s5_1() = 0; virtual void s5_2() = 0; virtual void s5_3() = 0;
    virtual void s5_4() = 0; virtual void s5_5() = 0; virtual void s5_6() = 0; virtual void s5_7() = 0;
    virtual void s5_8() = 0; virtual void s5_9() = 0; virtual void s5_a() = 0; virtual void s5_b() = 0;
    virtual void s5_c() = 0;
    virtual bool IsFlag4b8() = 0; // +0x2e8 (slot 93)
};

// --- REP[45]: 2x 88B = 176B Model_LookupStudioHdr ---
static __forceinline void* Model_LookupStudioHdr_Impl_B7T(s32 idx, IModelInfoB7T*& info)
{
    if (idx <= 0)
        return nullptr;
    void* mdl = info->GetModel(idx);
    if (!mdl)
        return nullptr;
    u16 h = info->GetModelHandle(mdl);
    if (h == 0xffffu)
        return nullptr;
    return g_pMDLCache_B7T->GetStudioHdr(h, 0);
}

// @decomp va=0x140a39f00 symbol=Model_LookupStudioHdr_Cl_140a39f00 status=cleaned name=sub_140a39f00 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* Model_LookupStudioHdr_Cl_140a39f00(s32 idx) { return Model_LookupStudioHdr_Impl_B7T(idx, g_ClientModelInfo_14D413E20); }
// @decomp va=0x140ffd970 symbol=Model_LookupStudioHdr_Sv_140ffd970 status=cleaned name=sub_140ffd970 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* Model_LookupStudioHdr_Sv_140ffd970(s32 idx) { return Model_LookupStudioHdr_Impl_B7T(idx, g_ServerModelInfo_14D4EC360); }

// --- REP[51]: 2x 39B = 78B Projectile_ShouldIgnoreSurface ---
static __forceinline bool Proj_ShouldIgnoreSurface_Impl_B7T(void* self, void* a2, s32 surf)
{
    if (surf == 6 || surf == 8 || surf == 9 || surf == 18 || surf == 11 || surf == 12)
        return false;
    return Proj_BaseSurfaceCheck_B7T(self, a2, surf);
}


// ============================================================================
// Batch 8: Zero-Callee-Save & Low-Push Combat Functions
// ============================================================================

#define V16_B8T(p) \
    virtual void p##0() = 0; virtual void p##1() = 0; virtual void p##2() = 0; virtual void p##3() = 0; \
    virtual void p##4() = 0; virtual void p##5() = 0; virtual void p##6() = 0; virtual void p##7() = 0; \
    virtual void p##8() = 0; virtual void p##9() = 0; virtual void p##a() = 0; virtual void p##b() = 0; \
    virtual void p##c() = 0; virtual void p##d() = 0; virtual void p##e() = 0; virtual void p##f() = 0;

struct IEntV438_B8T
{
    V16_B8T(a0_) V16_B8T(a1_) V16_B8T(a2_) V16_B8T(a3_)
    V16_B8T(a4_) V16_B8T(a5_) V16_B8T(a6_) V16_B8T(a7_)
    virtual void a8_0() = 0; virtual void a8_1() = 0; virtual void a8_2() = 0; virtual void a8_3() = 0;
    virtual void a8_4() = 0; virtual void a8_5() = 0; virtual void a8_6() = 0;
    virtual bool IsActiveOwner() = 0; // +0x438 (slot 135)
};

struct IEntV550_B8T
{
    V16_B8T(b0_) V16_B8T(b1_) V16_B8T(b2_) V16_B8T(b3_)
    V16_B8T(b4_) V16_B8T(b5_) V16_B8T(b6_) V16_B8T(b7_)
    V16_B8T(b8_) V16_B8T(b9_)
    virtual void ba_0() = 0; virtual void ba_1() = 0; virtual void ba_2() = 0; virtual void ba_3() = 0;
    virtual void ba_4() = 0; virtual void ba_5() = 0; virtual void ba_6() = 0; virtual void ba_7() = 0;
    virtual void ba_8() = 0; virtual void ba_9() = 0;
    virtual u8* GetTargetEnt() = 0; // +0x550 (slot 170)
};

struct IEntV2e8_B8T
{
    V16_B8T(c0_) V16_B8T(c1_) V16_B8T(c2_) V16_B8T(c3_) V16_B8T(c4_)
    virtual void c5_0() = 0; virtual void c5_1() = 0; virtual void c5_2() = 0; virtual void c5_3() = 0;
    virtual void c5_4() = 0; virtual void c5_5() = 0; virtual void c5_6() = 0; virtual void c5_7() = 0;
    virtual void c5_8() = 0; virtual void c5_9() = 0; virtual void c5_a() = 0; virtual void c5_b() = 0;
    virtual void c5_c() = 0;
    virtual bool IsTarget2e8() = 0; // +0x2e8 (slot 93)
};

struct IRndFloat10_B8T
{
    virtual void v0() = 0; virtual void v1() = 0;
    virtual f32 RandomFloat(f32 lo, f32 hi) = 0; // +0x10
};

struct GlobalSimTime_B8T
{
    u8  pad_00[0x10];
    f32 m_flTime10;
};

struct ConVar6c_B8T
{
    u8  pad_00[0x6c];
    s32 m_nVal;
};

struct UtlElem48_B8T { u64 q[6]; };
struct ThinkFn24_B8T { void* fn; u64 pad8; u32 pad10; u32 pad14; };

extern "C" void* g_SmartAmmoVtbl_B8T;
extern "C" s32 g_nTurretSettingsCount_B8T;
extern "C" u8 g_TurretSettingsCl_B8T[];
extern "C" u8 g_TurretSettingsSv_B8T[];
extern "C" void EngineError_B8T(const char* fmt, ...);
extern "C" void Turret_ParseFile_Cl_B8T(u8* dst, const char* file);
extern "C" void Turret_ParseFile_Sv_B8T(u8* dst, const char* file);
extern "C" u8* g_pScriptState_B8T;
extern "C" const char g_szErrNull_B8T[];
extern "C" const char g_szErrPred_B8T[];
extern "C" const char g_szErrNotReg_B8T[];
extern "C" const char g_szErrAlreadyReg_B8T[];
extern "C" const char* Ent_GetDebugName_B8T(void* ent);
extern "C" s64 g_nGlowCount_B8T;
extern "C" void* g_GlowList_B8T[];
extern "C" u32 g_hLocalPlayer_B8T;
extern "C" void* Owner_GetSlotA_Sv_B8T(void* list, void* wpn);
extern "C" void* Owner_GetSlotB_Sv_B8T(void* list, void* wpn);
extern "C" void* Owner_GetSlotA_Cl_B8T(void* list, void* wpn);
extern "C" void* Owner_GetSlotB_Cl_B8T(void* list, void* wpn);
extern "C" ConVar6c_B8T* g_pCrosshairCVar_B8T;
extern "C" bool Weapon_IsInCharge_Cl_B8T(void* wpn);
extern "C" void BaseEnt_Ctor_B8T(void* self);
extern "C" void* g_VortexVtbl0_B8T;
extern "C" void* g_VortexVtbl10_B8T;
extern "C" void* g_VortexVtbl18_B8T;
extern "C" void* g_VortexVtbl20_B8T;
extern "C" void* g_VortexVtbl28_B8T;
extern "C" void Vortex_ThinkFn_B8T();
extern "C" u8* g_pVortexListHead_B8T;
extern "C" void Missile_VelThinkFn_B8T();
extern "C" s32 Ent_FindThink_Cl_B8T(void* ent, const char* ctx);
extern "C" s32 Ent_RegThink_Cl_B8T(void* ent, const char* ctx);
extern "C" void Ent_SetNextThink_Cl_B8T(void* ent, f32 t, const char* ctx);
extern "C" GlobalSimTime_B8T* g_pSimTime_B8T;
extern "C" IRndFloat10_B8T* g_pRndFloat_B8T;

// @decomp va=0x1409fa6a0 symbol=Turret_LoadSettings_Cl_1409fa6a0 status=cleaned name=sub_1409fa6a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Turret_LoadSettings_Cl_1409fa6a0(const char* name, void* a2)
{
    s32 cnt = g_nTurretSettingsCount_B8T;
    if (cnt >= 20)
    {
        EngineError_B8T("Can't load turret setting file '%s' - already using %d of %d slots.", a2, cnt, 20);
        cnt = g_nTurretSettingsCount_B8T;
    }
    g_nTurretSettingsCount_B8T = cnt + 1;
    u8* s = g_TurretSettingsCl_B8T + (s64)cnt * 0x138;
    *(u32*)(s + 0xf0) = 0;
    *(u32*)(s + 0xf4) = 0x3f800000u;
    *(u32*)(s + 0xf8) = 0x3f800000u;
    *(u32*)(s + 0xfc) = 0x3f800000u;
    *(u64*)(s + 0x100) = 0x3f800000ull;
    *(u32*)(s + 0x108) = 0x3f000000u;
    *(u32*)(s + 0x10c) = 0x40000000u;
    *(u64*)(s + 0x110) = 0x3dcccccdull;
    s[0] = 0; s[0x50] = 0; s[0xa0] = 0;
    *(u64*)(s + 0x118) = 0; *(u64*)(s + 0x120) = 0; *(u64*)(s + 0x128) = 0; *(u32*)(s + 0x130) = 0;
    Turret_ParseFile_Cl_B8T(s, name);
}

// @decomp va=0x1409d9060 symbol=Ent_RegisterGlow_1409d9060 status=cleaned name=sub_1409d9060 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Ent_RegisterGlow_1409d9060(u8* ent)
{
    if (!ent)
    {
        ScriptWarn_B7T(g_szErrNull_B8T);
        return;
    }
    u8* st = g_pScriptState_B8T;
    if (st && *(s32*)(st + 0x34) > 0 && ent[0x520] == 0)
    {
        ScriptWarn_B7T(g_szErrPred_B8T);
        return;
    }
    u32 flags = *(u32*)(ent + 0x58);
    if (flags & 0x20000u)
    {
        ScriptWarn_B7T(g_szErrAlreadyReg_B8T, Ent_GetDebugName_B8T(ent));
        return;
    }
    *(u32*)(ent + 0x58) = flags | 0x20000u;
    s64 n = g_nGlowCount_B8T;
    g_nGlowCount_B8T = n + 1;
    g_GlowList_B8T[n] = ent;
}

// @decomp va=0x140a07450 symbol=CMissile_SetVelocityThinkEx_Cl_140a07450 status=cleaned name=sub_140a07450 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CMissile_SetVelocityThinkEx_Cl_140a07450(u8* self, const u32* v1, const u32* v2, f32 f1, f32 f2, f32 f3, f32 f4, const u32* v3, u8 flag)
{
    self[0x288d] = 1;
    *(u32*)(self + 0x28b4) = v1[0];
    *(u32*)(self + 0x28b8) = v1[1];
    *(u32*)(self + 0x28bc) = v1[2];
    *(u32*)(self + 0x28c0) = v2[0];
    *(u32*)(self + 0x28c4) = v2[1];
    *(u32*)(self + 0x28c8) = v2[2];
    *(f32*)(self + 0x28cc) = f1;
    *(f32*)(self + 0x28d0) = f2;
    *(f32*)(self + 0x28d4) = f3;
    *(f32*)(self + 0x28d8) = f4;
    *(u32*)(self + 0x28dc) = v3[0];
    *(u32*)(self + 0x28e0) = v3[1];
    *(u32*)(self + 0x28e4) = v3[2];
    self[0x28e8] = flag;
    ThinkFn24_B8T fn;
    fn.fn = (void*)&Missile_VelThinkFn_B8T;
    fn.pad8 = 0;
    fn.pad10 = 0;
    s32 idx = Ent_FindThink_Cl_B8T(self, "MissileVelocityThink");
    if (idx == -1)
        idx = Ent_RegThink_Cl_B8T(self, "MissileVelocityThink");
    *(ThinkFn24_B8T*)(*(u8**)(self + 0x788) + (s64)idx * 48) = fn;
    Ent_SetNextThink_Cl_B8T(self, g_pSimTime_B8T->m_flTime10, "MissileVelocityThink");
}

// @decomp va=0x140a068f0 symbol=CMissile_SetVelocityThink_Cl_140a068f0 status=cleaned name=sub_140a068f0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CMissile_SetVelocityThink_Cl_140a068f0(u8* self, const u32* v1, const u32* v2)
{
    self[0x288c] = 1;
    *(f32*)(self + 0x2890) = g_pRndFloat_B8T->RandomFloat(0.0f, 1.0f);
    *(u32*)(self + 0x2494) = v1[0];
    *(u32*)(self + 0x2498) = v1[1];
    *(u32*)(self + 0x249c) = v1[2];
    *(u32*)(self + 0x2858) = v2[0];
    *(u32*)(self + 0x285c) = v2[1];
    *(u32*)(self + 0x2860) = v2[2];
    ThinkFn24_B8T fn;
    fn.fn = (void*)&Missile_VelThinkFn_B8T;
    fn.pad8 = 0;
    fn.pad10 = 0;
    s32 idx = Ent_FindThink_Cl_B8T(self, "MissileVelocityThink");
    if (idx == -1)
        idx = Ent_RegThink_Cl_B8T(self, "MissileVelocityThink");
    *(ThinkFn24_B8T*)(*(u8**)(self + 0x788) + (s64)idx * 48) = fn;
    Ent_SetNextThink_Cl_B8T(self, g_pSimTime_B8T->m_flTime10, "MissileVelocityThink");
}


// ============================================================================
// Batch 9: Paired Combat / Weapon / NetVar / Script Helpers (/fp:fast)
// ============================================================================

struct GlobalVars_B9T
{
    u8  pad_00[0x10];
    f32 m_flCurTime;  // +0x10
    u8  pad_14[0x2c];
    s32 m_nTickCount; // +0x40
    f32 m_flInterval; // +0x44
};

struct ScriptArg16_B9T
{
    union
    {
        void* m_pObj;
        s32   m_nInt;
    };
    u32 pad_08;
    u32 m_nFlags; // +0x0c
};

struct ISeedStreamFull_B9T
{
    virtual void SetSeed(s32 s);
    virtual s32  GetSeed();           // +0x08
    virtual void v2();
    virtual void ResetSeed(s32 a, s32 b); // +0x18
};

struct ActArr9_B9T { u64 q[9]; };

struct KeyValues_B9T
{
    u8 pad_00[0x28];
    s8 m_iDataType;
};

struct AssetRet_B9T { const char* m_pName; };
struct Vec3_B9T { f32 x, y, z; };

struct NetVarDesc_B9T
{
    u8  pad_00[0x0c];
    s32 m_nType;   // +0x0c
    s32 m_nOffset; // +0x10
    u8  pad_14[0x0c]; // stride 0x20
};

struct INetVarEnt_B9T
{
    VTABLE_PAD_16_SCT(n0_) VTABLE_PAD_16_SCT(n1_) VTABLE_PAD_16_SCT(n2_) VTABLE_PAD_16_SCT(n3_)
    VTABLE_PAD_16_SCT(n4_) VTABLE_PAD_16_SCT(n5_) VTABLE_PAD_16_SCT(n6_) VTABLE_PAD_16_SCT(n7_)
    VTABLE_PAD_16_SCT(n8_) VTABLE_PAD_16_SCT(n9_) VTABLE_PAD_16_SCT(na_) VTABLE_PAD_16_SCT(nb_)
    VTABLE_PAD_16_SCT(nc_) VTABLE_PAD_16_SCT(nd_) VTABLE_PAD_16_SCT(ne_) VTABLE_PAD_16_SCT(nf_)
    VTABLE_PAD_16_SCT(n10_)
    virtual void n11_0(); virtual void n11_1(); virtual void n11_2(); virtual void n11_3();
    virtual void n11_4(); virtual void n11_5(); virtual void n11_6(); virtual void n11_7();
    virtual void n11_8(); virtual void n11_9(); virtual void n11_a(); virtual void n11_b();
    virtual void n11_c(); virtual void n11_d();
    virtual void SetNetVarBool(s32 off, bool val); // +0x8f0 (slot 286)
    virtual void n11_f();
    virtual void n12_0();
    virtual void SetNetVarTime(s32 off, f32 val);  // +0x908 (slot 289)
};

struct IModelInfoFull_B9T
{
    virtual void  v0();
    virtual void* GetModel(s32 idx);            // +0x08
    virtual s32   GetModelIndex(const char* s); // +0x10
};

struct IRenderable58_B9T
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void va();
    virtual void* GetModel(); // +0x58
};

struct IEngineDemo_B9T
{
    VTABLE_PAD_16_SCT(d0_) VTABLE_PAD_16_SCT(d1_) VTABLE_PAD_16_SCT(d2_) VTABLE_PAD_16_SCT(d3_)
    VTABLE_PAD_16_SCT(d4_) VTABLE_PAD_16_SCT(d5_) VTABLE_PAD_16_SCT(d6_) VTABLE_PAD_16_SCT(d7_)
    VTABLE_PAD_16_SCT(d8_) VTABLE_PAD_16_SCT(d9_) VTABLE_PAD_16_SCT(da_) VTABLE_PAD_16_SCT(db_)
    VTABLE_PAD_16_SCT(dc_) VTABLE_PAD_16_SCT(dd_) VTABLE_PAD_16_SCT(de_)
    virtual void df_0(); virtual void df_1(); virtual void df_2(); virtual void df_3();
    virtual void df_4(); virtual void df_5(); virtual void df_6(); virtual void df_7();
    virtual void df_8(); virtual void df_9(); virtual void df_a(); virtual void df_b();
    virtual void df_c();
    virtual bool IsPlayingDemo(); // +0x7e8 (slot 253)
};

struct IGameServerPickup_B9T
{
    VTABLE_PAD_16_SCT(p0_) VTABLE_PAD_16_SCT(p1_)
    virtual void p2_0(); virtual void p2_1(); virtual void p2_2(); virtual void p2_3();
    virtual void p2_4(); virtual void p2_5(); virtual void p2_6();
    virtual void SendPickup(u16 entIdx, s32 type, s32 a4, void* a5, s32 a6, s32 a7, s32 a8); // +0x138 (slot 39)
};

struct ITargetEntCl_B9T
{
    VTABLE_PAD_16_SCT(t0_) VTABLE_PAD_16_SCT(t1_) VTABLE_PAD_16_SCT(t2_)
    virtual void t3_0(); virtual void t3_1(); virtual void t3_2(); virtual void t3_3();
    virtual void t3_4(); virtual void t3_5(); virtual void t3_6(); virtual void t3_7();
    virtual void t3_8(); virtual void t3_9(); virtual void t3_a(); virtual void t3_b();
    virtual void t3_c(); virtual void t3_d();
    virtual u8* GetTargetParent(); // +0x1f0? No, wait: +0x3b0 is slot 118!
};

struct ISmartEntCl_B9T
{
    VTABLE_PAD_16_SCT(s0_) VTABLE_PAD_16_SCT(s1_) VTABLE_PAD_16_SCT(s2_) VTABLE_PAD_16_SCT(s3_)
    VTABLE_PAD_16_SCT(s4_) VTABLE_PAD_16_SCT(s5_) VTABLE_PAD_16_SCT(s6_)
    virtual void s7_0(); virtual void s7_1(); virtual void s7_2(); virtual void s7_3();
    virtual void s7_4(); virtual void s7_5();
    virtual u8* GetTargetParent(); // +0x3b0 (slot 118)
    virtual void s7_7(); virtual void s7_8(); virtual void s7_9(); virtual void s7_a();
    virtual void s7_b(); virtual void s7_c(); virtual void s7_d(); virtual void s7_e();
    virtual void s7_f();
    VTABLE_PAD_16_SCT(s8_)
    virtual void s9_0(); virtual void s9_1(); virtual void s9_2(); virtual void s9_3();
    virtual void s9_4(); virtual void s9_5(); virtual void s9_6(); virtual void s9_7();
    virtual bool IsTitan(); // +0x4c0 (slot 152)
    virtual void s9_9(); virtual void s9_a(); virtual void s9_b(); virtual void s9_c();
    virtual void s9_d(); virtual void s9_e(); virtual void s9_f();
    VTABLE_PAD_16_SCT(sa_)
    virtual void sb_0(); virtual void sb_1(); virtual void sb_2();
    virtual bool IsNPC(); // +0x598 (slot 179)
};

struct ISmartEntSv_B9T
{
    VTABLE_PAD_16_SCT(q0_) VTABLE_PAD_16_SCT(q1_) VTABLE_PAD_16_SCT(q2_) VTABLE_PAD_16_SCT(q3_)
    VTABLE_PAD_16_SCT(q4_) VTABLE_PAD_16_SCT(q5_) VTABLE_PAD_16_SCT(q6_) VTABLE_PAD_16_SCT(q7_)
    VTABLE_PAD_16_SCT(q8_)
    virtual u8* GetTargetParent(); // +0x480 (slot 144)
};

struct IEntOwnerSv_B9T
{
    VTABLE_PAD_16_SCT(o0_) VTABLE_PAD_16_SCT(o1_) VTABLE_PAD_16_SCT(o2_) VTABLE_PAD_16_SCT(o3_)
    VTABLE_PAD_16_SCT(o4_)
    virtual void o5_0(); virtual void o5_1(); virtual void o5_2(); virtual void o5_3();
    virtual void o5_4(); virtual void o5_5(); virtual void o5_6(); virtual void o5_7();
    virtual void o5_8(); virtual void o5_9(); virtual void o5_a(); virtual void o5_b();
    virtual void o5_c();
    virtual bool IsPlayer(); // +0x2e8 (slot 93)
    virtual void o5_e(); virtual void o5_f();
    VTABLE_PAD_16_SCT(o6_) VTABLE_PAD_16_SCT(o7_) VTABLE_PAD_16_SCT(o8_) VTABLE_PAD_16_SCT(o9_)
    VTABLE_PAD_16_SCT(oa_) VTABLE_PAD_16_SCT(ob_) VTABLE_PAD_16_SCT(oc_) VTABLE_PAD_16_SCT(od_)
    VTABLE_PAD_16_SCT(oe_) VTABLE_PAD_16_SCT(of_) VTABLE_PAD_16_SCT(o10_) VTABLE_PAD_16_SCT(o11_)
    VTABLE_PAD_16_SCT(o12_) VTABLE_PAD_16_SCT(o13_)
    virtual void o14_0(); virtual void o14_1(); virtual void o14_2(); virtual void o14_3();
    virtual void o14_4(); virtual void o14_5(); virtual void o14_6(); virtual void o14_7();
    virtual void o14_8(); virtual void o14_9(); virtual void o14_a();
    virtual void* GetWeaponList(); // +0xa58 (slot 331)
};

struct IZiplineEntCl_B9T
{
    VTABLE_PAD_16_SCT(z0_) VTABLE_PAD_16_SCT(z1_) VTABLE_PAD_16_SCT(z2_) VTABLE_PAD_16_SCT(z3_)
    VTABLE_PAD_16_SCT(z4_)
    virtual void z5_0(); virtual void z5_1(); virtual void z5_2(); virtual void z5_3();
    virtual void z5_4(); virtual void z5_5(); virtual void z5_6(); virtual void z5_7();
    virtual void z5_8(); virtual void z5_9(); virtual void z5_a(); virtual void z5_b();
    virtual void OnSpawnDone(); // +0x2e0 (slot 92)
    virtual void z5_d(); virtual void z5_e(); virtual void z5_f();
    virtual void z6_0(); virtual void z6_1(); virtual void z6_2(); virtual void z6_3();
    virtual void z6_4();
    virtual void UpdateTransmit(); // +0x328 (slot 101)
};

extern "C" GlobalVars_B9T* g_pGlobalsCl_B9T;
extern "C" void Proj_LifetimeThinkFn_B9T();
extern "C" s32 g_nSeedKeyCl_B9T;
extern "C" s32 g_nSeedLineCl_B9T;
extern "C" s32 g_nSeedKeySv_B9T;
extern "C" s32 g_nSeedLineSv_B9T;
extern "C" ISeedStreamFull_B9T* g_pSeedStreamCl_B9T;
extern "C" ISeedStreamFull_B9T  g_SeedStreamSv_B9T;
extern "C" s32 SharedSeedHash_B9T(s32 key, s32 line, s32 zero);
extern "C" void* Ent_GetScriptInst_Cl_B9T(void* ent);
extern "C" void* Ent_GetScriptInst_Sv_B9T(void* ent);
extern "C" void* g_pScriptVMCl_B9T;
extern "C" void* g_pScriptVMSv_B9T;
extern "C" void ScriptVM_Call2_B9T(void* vm, void* fn, ScriptArg16_B9T* args, s32 n, void* ret, void* ctx);
extern "C" u8* Settings_FindField_B9T(u8* schema, void* key);
extern "C" void Ent_LockStudioHdr_Cl_B9T(u8* ent);
extern "C" void Ent_LockStudioHdr_Sv_B9T(u8* ent);
extern "C" s32 Weapon_CollectActs_Cl_B9T(u8* ent, ActArr9_B9T* arr);
extern "C" s32 Weapon_CollectActs_Sv_B9T(u8* ent, ActArr9_B9T* arr);
extern "C" bool Weapon_FindActInList_Cl_B9T(u8* ent, s32 act, ActArr9_B9T* arr, s32 cnt);
extern "C" bool Weapon_FindActInList_Sv_B9T(u8* ent, s32 act, ActArr9_B9T* arr, s32 cnt);
extern "C" IModelInfoFull_B9T* g_pModelInfoCl_B9T;
extern "C" IModelInfoFull_B9T* g_pModelInfoSv_B9T;
extern "C" KeyValues_B9T* KV_FindKey_B9T(void* kv, const char* k, bool create);
extern "C" void KV_GetFloat_B9T(KeyValues_B9T* kv, const char* k, f32 def);
extern "C" void KV_GetInt_B9T(KeyValues_B9T* kv, const char* k, s32 def);
extern "C" const char* KV_GetString_B9T(KeyValues_B9T* kv, const char* k, const char* def);
extern "C" void* Ent_GetNetVarCtx_B9T(u8* self);
extern "C" s32 NetVar_Find_B9T(const char* name, void* ctx, s32 a3, s32 a4, void* a5);
extern "C" void NetVar_SetInt_B9T(u8* ent, const char* name, s32 idx, s32 val);
extern "C" void NetVar_SetFloat_B9T(u8* ent, const char* name, s32 idx, f32 val);
extern "C" void NetVar_SetFloat2_B9T(u8* ent, const char* name, s32 idx, f32 v1, f32 v2);
extern "C" void NetVar_SetPtr_B9T(u8* ent, const char* name, s32 idx, void* val);
extern "C" NetVarDesc_B9T g_NetVarTable_B9T[];
extern "C" void Player_GetEyeAngles_Cl_B9T(u8* plr, Vec3_B9T* out);
extern "C" void Player_GetEyeAngles_Sv_B9T(u8* plr, Vec3_B9T* out);
extern "C" void Player_GetEyePos_Cl_B9T(u8* plr, Vec3_B9T* out);
extern "C" void AngleVectors_Fwd_B9T(const Vec3_B9T* ang, Vec3_B9T* fwd);
extern "C" Vec3_B9T g_VecZero_B9T;
extern "C" bool Weapon_CheckAmmoPool_Cl_B9T(u8* wpn, s32 pool, const char* fnName);
extern "C" bool Weapon_CheckAmmoPool_Sv_B9T(u8* wpn, s32 pool, const char* fnName);
extern "C" bool Weapon_IsPredicted_Cl_B9T(u8* wpn);
extern "C" void* g_pPredSystem_Cl_B9T;
extern "C" void Weapon_SetAmmoInner_Cl_B9T(u8* wpn, s32 pool, s32 amt);
extern "C" IEngineDemo_B9T* g_pEngineClient_B9T;
extern "C" const char* Weapon_GetClassName_Cl_B9T(u8* wpn);
extern "C" s32 ActivityTable_Find_B9T(void* tbl, const char* name);
extern "C" u8 g_ActTableCl_B9T[];
extern "C" u8 g_ActTableSv_B9T[];
extern "C" s32* g_pActIdArrayCl_B9T;
extern "C" s32* g_pActIdArraySv_B9T;
extern "C" u8 g_bInPred_B9T;
extern "C" u8 g_bFirstPred_B9T;
extern "C" bool Weapon_StartCustomActInner_Cl_B9T(u8* wpn, s32 actId, u8 flags);
extern "C" bool Weapon_StartCustomActInner_Sv_B9T(u8* wpn, s32 actId, u8 flags);
extern "C" f32 Anim_GetSeqDur_Sv_B9T(u8* ent, void* hdr, s32 seq);
extern "C" s32 Studio_LookupAttach_Cl_B9T(void* hdr, const char* name);
extern "C" u8* g_pWeaponInfoTableSv_B9T;
extern "C" bool ModList_Lookup_B9T(const char* mod, void* info, u32* outIdx);
extern "C" f32 Sound_EmitOnlyToPlayer_Sv_B9T(void* ent, void* plr, const char* snd);
extern "C" void Sound_EmitOther_Sv_B9T(void* ent, void* plr, const char* snd);
extern "C" void Sound_EmitGlobal_Sv_B9T(void* ent, const char* snd);
extern "C" void Sound_StopEntity_Sv_B9T(void* ent, const char* snd);
extern "C" void Sound_StopOther_Sv_B9T(void* ent, void* plr, const char* snd);
extern "C" u8 g_PickupValid_B9T[32];
extern "C" IGameServerPickup_B9T* g_pGameServerPickup_B9T;
extern "C" void Weapon_EmitSoundA_Cl_B9T(u8* wpn, const char* snd);
extern "C" void Weapon_EmitSoundB_Cl_B9T(u8* wpn, const char* snd);
extern "C" ConVar6c_B8T* g_pCVarSoundMute_B9T;
extern "C" const char* Ent_GetModelName_Cl_B9T(u8* ent);
extern "C" void Ent_WarnFmt_B9T(const char* fmt, s32 entIdx, const char* name, const char* mdl, const char* badMdl);
extern "C" void Ent_SetModelIdx_Cl_B9T(u8* ent, s32 idx);
extern "C" u8* g_pCollisionGroupFlags_B9T;
extern "C" bool Weapon_IsHiddenDraw_Cl_B9T(u8* ent);
extern "C" s32 BaseEnt_DrawModel_Cl_B9T(u8* rend, void* a2, s32 a3, void* a4);
extern "C" s32 g_CSOM_EventType_B9T;
extern "C" s32 g_CSOM_EntIdx_B9T;
extern "C" void CSOM_AddEventToQueue_B9T(const char* name);
extern "C" u64 CSOM_GetNextHandle_B9T(s32 flag);
extern "C" bool WeaponList_Contains_Sv_B9T(void* list, u8* wpn);
extern "C" void Weapon_OnOwnerRemoved_Sv_B9T(u8* wpn, s32 zero);
extern "C" bool Player_HasFlagB_Sv_B9T(u8* plr);
extern "C" u8 g_GlobalGlowQueue_B9T[];
extern "C" void GlowQueue_Add_B9T(void* q, u32* pHandle, s32 a3, s32 a4);
extern "C" void Ent_CalcAbsOrigin_Sv_B9T(u8* ent);
extern "C" u8* g_pNPCSettingsTbl_Cl_B9T;

// @decomp va=0x1409e4d50 symbol=CProjectile_SetLifetime_Cl_1409e4d50 status=cleaned name=sub_1409e4d50 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CProjectile_SetLifetime_Cl_1409e4d50(u8* self, f32 lt)
{
    if (lt > 0.0f)
    {
        GlobalVars_B9T* g = g_pGlobalsCl_B9T;
        *(s32*)(self + 0x24cc) = (s32)((lt + g->m_flCurTime) / g->m_flInterval + 0.5f);
        ThinkFn24_B8T fn;
        fn.fn = (void*)&Proj_LifetimeThinkFn_B9T;
        fn.pad8 = 0;
        fn.pad10 = 0;
        s32 idx = Ent_FindThink_Cl_B8T(self, "LT");
        if (idx == -1)
        {
            idx = Ent_RegThink_Cl_B8T(self, "LT");
            g = g_pGlobalsCl_B9T;
        }
        *(ThinkFn24_B8T*)(*(u8**)(self + 0x788) + (s64)idx * 48) = fn;
        Ent_SetNextThink_Cl_B8T(self, g->m_flCurTime, "LT");
    }
    else
    {
        *(s32*)(self + 0x24cc) = 0;
    }
}

struct AssetRetCtor_B9T
{
    const char* m_pName;
    DECOMP_FORCEINLINE AssetRetCtor_B9T(const char* s) : m_pName(s) {}
};

// @decomp va=0x140a5ab20 symbol=Weapon_SetPrimaryAmmoCount_Cl_140a5ab20 status=cleaned name=sub_140a5ab20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_SetPrimaryAmmoCount_Cl_140a5ab20(u8* self, s32 pool, s32 amt)
{
    if (Weapon_IsPredicted_Cl_B9T(self) && g_pPredSystem_Cl_B9T)
    {
        if (Weapon_CheckAmmoPool_Cl_B9T(self, pool, "SetWeaponPrimaryAmmoCount"))
            Weapon_SetAmmoInner_Cl_B9T(self, pool, amt);
        return;
    }
    if (!g_pEngineClient_B9T->IsPlayingDemo())
        ScriptWarn_B7T("Cannot be called from non-predicted client script");
}

// @decomp va=0x140a57ce0 symbol=Weapon_ForceRelease_Cl_140a57ce0 status=cleaned name=sub_140a57ce0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_ForceRelease_Cl_140a57ce0(u8* self)
{
    if (Weapon_IsPredicted_Cl_B9T(self) && g_pPredSystem_Cl_B9T)
    {
        if ((u32)(*(s32*)(self + 0x27e0) - 1) > 4u)
            ScriptWarn_B7T("Calling ForceRelease() only makes sense for offhand weapons right now.");
        else
            self[0x1350] = 1;
        return;
    }
    if (!g_pEngineClient_B9T->IsPlayingDemo())
        ScriptWarn_B7T("Cannot be called from non-predicted client script");
}

// @decomp va=0x140a4eab0 symbol=Weapon_SetBurstCount_Cl_140a4eab0 status=cleaned name=sub_140a4eab0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_SetBurstCount_Cl_140a4eab0(u8* self, s32 cnt)
{
    if (cnt < 0)
    {
        ScriptWarn_B7T("Burst count must be >= 0");
        return;
    }
    if (self[0x7fc] == 0)
    {
        if (!g_pEngineClient_B9T->IsPlayingDemo())
            ScriptWarn_B7T("Can't set burst fire count on nonpredicted weapon (%s)\n", Weapon_GetClassName_Cl_B9T(self));
        return;
    }
    if (*(s32*)(self + 0x1670) == 0)
        *(s32*)(self + 0x166c) = cnt;
}

// @decomp va=0x140a3c220 symbol=Weapon_StartCustomActivity_Cl_140a3c220 status=cleaned name=sub_140a3c220 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Weapon_StartCustomActivity_Cl_140a3c220(u8* self, const char* actName, u32 flags)
{
    if (g_bInPred_B9T == 0)
        return false;
    s32 idx = ActivityTable_Find_B9T(g_ActTableCl_B9T, actName);
    if (idx >= 0)
    {
        s32* entry = (s32*)((u8*)g_pActIdArrayCl_B9T + (s64)idx * 8);
        if (entry && *entry != -1)
        {
            if ((flags & 0x3fu) != flags)
            {
                ScriptWarn_B7T("Invalid weapon custom activity flags %d. Only accepts WCAF_% values.", flags);
                return false;
            }
            return Weapon_StartCustomActInner_Cl_B9T(self, *entry, (u8)flags);
        }
    }
    ScriptWarn_B7T("Invalid activity: %s\n", actName);
    return false;
}

// @decomp va=0x141000b10 symbol=Weapon_GetCustomActivityDur_Sv_141000b10 status=cleaned name=sub_141000b10 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 Weapon_GetCustomActivityDur_Sv_141000b10(u8* self)
{
    s32 seq = *(s32*)(self + 0x1248);
    if (!*(void**)(self + 0xfd8))
    {
        s16 modelIndex = *(s16*)(self + 0xde);
        _ReadBarrier();
        if (g_pModelInfoSv_B9T->GetModel(modelIndex))
            Ent_LockStudioHdr_Sv_B9T(self);
    }
    u8* hdr = *(u8**)(self + 0xfd8);
    if (!hdr || !*(void**)(hdr + 8))
        hdr = nullptr;
    return Anim_GetSeqDur_Sv_B9T(self, hdr, seq);
}

// @decomp va=0x14103fd20 symbol=ScriptEmitSoundOnEntityOnlyToPlayer_14103fd20 status=cleaned name=sub_14103fd20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 ScriptEmitSoundOnEntityOnlyToPlayer_14103fd20(u8* ent, u8* plr, const char* snd)
{
    u8* p = (plr && ((IEntOwnerSv_B9T*)plr)->IsPlayer()) ? plr : nullptr;
    if (!ent)
    {
        ScriptWarn_B7T("ScriptEmitSoundOnEntityOnlyToPlayer - null entity");
        return 0.0f;
    }
    if (!p)
    {
        ScriptWarn_B7T("ScriptEmitSoundOnEntityOnlyToPlayer - null player");
        return 0.0f;
    }
    return Sound_EmitOnlyToPlayer_Sv_B9T(ent, p, snd);
}

struct ColGroupTbl_B9T { u8 pad[0x40]; u32 flags[64]; };
extern "C" ColGroupTbl_B9T* g_pColGroupTbl_B9T;

extern "C" void GlowQueue_Add5_B9T(void* q, u32* pHandle, s32 a3, s32 a4, u64 a5);

