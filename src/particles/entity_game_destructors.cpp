// Game system, entity, and handle-list deleting destructors and script damage helpers.

#include "tier0/platform.h"
#include "vscript/script_diagnostics.h"
#include "decomp_types.h"
#include <intrin.h>
#include <stdlib.h>
#include <string.h>

extern "C" void* CreateGlobalMemAlloc();

// --- part2_entity_leaves ---
namespace detail_part2_entity_leaves
{
// intrusive handle-list node destructor


namespace ParticleEntityLeaves_W13
{
struct LinkOwner
{
    u8 pad00[0x4288];
    struct IntrusiveNode* head;
};

struct RefObj
{
    u8 pad00[0x28];
    u32 flags;      // +0x28
    u32 field2c;    // +0x2c
    u64 field30;    // +0x30
};

struct IntrusiveNode
{
    void* vtable;           // +0x00
    s32 index;              // +0x08
    u32 pad0c;
    RefObj* ref;            // +0x10
    u8 pad18[0x10];
    IntrusiveNode* next;    // +0x28
    IntrusiveNode* prev;    // +0x30
    LinkOwner* owner;       // +0x38
};

extern "C" void* g_VtblNode_1414D61B8[];
extern "C" void* g_VtblBase_1414D5BC0[];

static FORCEINLINE void UnlinkChainNode(IntrusiveNode** root, IntrusiveNode* self)
{
    if (self->prev)
        self->prev->next = self->next;
    else
        *root = self->next;

    if (self->next)
        self->next->prev = self->prev;

    self->next = nullptr;
    self->prev = nullptr;
}

} // namespace ParticleEntityLeaves_W13

using namespace ParticleEntityLeaves_W13;

// @decomp va=0x140b35ef0 symbol=UnlinkNodeDtor_140B35EF0 status=cleaned name=sub_140b35ef0 subsys=particles
extern "C" DECOMP_NOINLINE void UnlinkNodeDtor_140B35EF0(IntrusiveNode* self)
{
    self->vtable = g_VtblNode_1414D61B8;
    if (self->index >= 0)
        UnlinkChainNode(&self->owner->head, self);

    self->vtable = g_VtblBase_1414D5BC0;
    if (self->ref)
    {
        self->ref->flags = 0x1000001u;
        self->ref->field2c = 0;
        self->ref->field30 = 0;
    }
}
} // namespace detail_part2_entity_leaves

// --- part2_dirty_flags ---
namespace detail_part2_dirty_flags
{
// CScriptDamageInfo script type registration


namespace ScriptDamageInfoType_W14
{
struct SqTypeDesc
{
    const char* name;    // +0x00
    const char* clsName; // +0x08
    const char* doc;     // +0x10
    u64 field18;         // +0x18
    u8 pad20[0x50];
    u64 field70;         // +0x70
};

extern "C" u8 g_SqTypeInited_16A30B7E8;
extern "C" SqTypeDesc g_ScriptDamageInfoDesc_142348D70;

extern "C" void RegisterSqType_1410987F0(u64 hash, SqTypeDesc* desc);

} // namespace ScriptDamageInfoType_W14

using namespace ScriptDamageInfoType_W14;

// @decomp va=0x140bb2b50 symbol=RegisterScriptDamageInfoType_140BB2B50 status=cleaned name=sub_140bb2b50 subsys=particles
extern "C" DECOMP_NOINLINE void RegisterScriptDamageInfoType_140BB2B50()
{
    if (g_SqTypeInited_16A30B7E8)
        return;

    g_SqTypeInited_16A30B7E8 = 1;
    const char* cls = "CScriptDamageInfo";
    g_ScriptDamageInfoDesc_142348D70.doc = "Damage info";
    g_ScriptDamageInfoDesc_142348D70.name = cls;
    g_ScriptDamageInfoDesc_142348D70.clsName = cls;
    g_ScriptDamageInfoDesc_142348D70.field18 = 0;
    g_ScriptDamageInfoDesc_142348D70.field70 = 0;

    u64 h = 0;
    for (const char* p = cls; *p != '\0'; ++p)
    {
        h = (h + static_cast<s64>(*p)) * 0x401;
        h ^= h >> 6;
    }
    RegisterSqType_1410987F0(h, &g_ScriptDamageInfoDesc_142348D70);
}
} // namespace detail_part2_dirty_flags

// --- part2_script_damage_info ---
namespace detail_part2_script_damage_info
{
// C_ScriptDamageInfo death package flag accessor


namespace ScriptDamageInfo_W14
{
struct DamageInfo
{
    f32 magnitude;     // +0x00
    f32 dirX;          // +0x04
    f32 dirY;          // +0x08
    f32 dirZ;          // +0x0C
    u8 pad10[0x24];
    u16 deathPackage;  // +0x34
};

struct ScriptDamageInfoHandle
{
    DamageInfo* mutableInfo;     // +0x00
    const DamageInfo* constInfo; // +0x08
};

struct DeathPkgEntry
{
    u8 pad00[0x10];
    const char* data;            // +0x10
};
static_assert(sizeof(DeathPkgEntry) == 0x18, "DeathPkgEntry size");

extern "C" u8 g_ScriptDamageInfoType_142348D70;
extern "C" DeathPkgEntry* g_DeathPkgTable_142391238;

extern "C" ScriptDamageInfoHandle* SqGetUserData_141056980(void* vm, void* obj, void* typeTag);
extern "C" void SqThrowError_1408DDB70(const char* fmt, ...);
extern "C" u16 GetInvalidDeathPkg_140C73030();

static FORCEINLINE ScriptDamageInfoHandle* GetHandle(void* obj)
{
    if (!obj)
        return nullptr;
    return SqGetUserData_141056980(obj, obj, &g_ScriptDamageInfoType_142348D70);
}

static const char s_NotDamageInfo[] = "first parameter is not a ScriptDamageInfo object";

} // namespace ScriptDamageInfo_W14

using namespace ScriptDamageInfo_W14;

// @decomp va=0x140bb32d0 symbol=ScriptDamageInfo_GetDeathPkgFlag_140BB32D0 status=cleaned name=sub_140bb32d0 subsys=particles
extern "C" DECOMP_NOINLINE u8 ScriptDamageInfo_GetDeathPkgFlag_140BB32D0(void* obj)
{
    ScriptDamageInfoHandle* h = GetHandle(obj);
    if (!h)
    {
        SqThrowError_1408DDB70(s_NotDamageInfo);
        return 0;
    }
    const DamageInfo* info = h->constInfo;
    if (info)
    {
        u16 id = info->deathPackage;
        if (id != GetInvalidDeathPkg_140C73030())
        {
            const char* p = g_DeathPkgTable_142391238[id].data;
            if (p)
                return static_cast<u8>(p[0x26D]);
        }
    }
    return 0;
}
} // namespace detail_part2_script_damage_info

// --- particle_dtors ---
namespace detail_particle_dtors
{
// Particle-subsystem game rules and entity scalar deleting destructors.


struct IMemAllocPD
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAllocPD* g_pMemAlloc;
static FORCEINLINE IMemAllocPD* CreateGlobalMemAlloc()
{
    return reinterpret_cast<IMemAllocPD*>(::CreateGlobalMemAlloc());
}
extern "C" void EntityDelete_1401b3280(void* ptr, size_t sz);

FORCEINLINE void FreeEntityPD(void* self, u32 flags, size_t sz)
{
    if (flags & 1)
    {
        if ((flags & 4) == 0)
        {
            if (!g_pMemAlloc)
                g_pMemAlloc = CreateGlobalMemAlloc();
            g_pMemAlloc->Free(self);
        }
        else
        {
            EntityDelete_1401b3280(self, sz);
        }
    }
}

struct CEntityVecPD
{
    void** m_pMemory;       // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10
    s32 m_Size;             // +0x18

    FORCEINLINE void FindAndFastRemove(void* elem)
    {
        for (s32 i = 0; i < m_Size; ++i)
        {
            if (m_pMemory[i] == elem)
            {
                if (i != -1 && m_Size > 0)
                {
                    if (i != m_Size - 1)
                        m_pMemory[i] = m_pMemory[m_Size - 1];
                    m_Size--;
                }
                return;
            }
        }
    }
};

// --- CGameRules::vfunc_10 (138B) ---
extern "C" void* g_pVTable_CGameRules_Sub;
extern "C" void* g_pVTable_CGameRules_Base;
extern "C" void CAutoGameSystem_Dtor(void* self);

// Scalar deleting destructor for CGameRules; restores vtables, unregisters, and frees memory (sized delete 0x80A8 if flag 4 set).
// @decomp va=0x140bb3f60 symbol=CGameRules_ScalarDtor status=cleaned name=CGameRules::ScalarDeletingDtor subsys=particles
extern "C" DECOMP_NOINLINE void* CGameRules_ScalarDtor(void* self, u32 flags)
{
    *(void**)self = &g_pVTable_CGameRules_Sub;
    CAutoGameSystem_Dtor(self);
    *(void**)self = &g_pVTable_CGameRules_Base;
    CAutoGameSystem_Dtor(self);
    FreeEntityPD(self, flags, 0x80a8);
    return self;
}

// --- CNPC_Bullseye::vfunc_1 (266B) ---
extern "C" void* g_pVTable_CNPC_Bullseye;
extern "C" void* g_pVTable_CNPC_Bullseye_Sub1;
extern "C" void* g_pVTable_CNPC_Bullseye_Sub2;
extern "C" CEntityVecPD g_BullseyeList;
extern "C" void UtlVector_Purge_PD(void* vec);
extern "C" void CAI_BaseNPC_Dtor_PD(void* self);
} // namespace detail_particle_dtors

// --- particle_dtors3 ---
namespace detail_particle_dtors3
{
// Particle-side deleting destructors and motion controller cleanup.


struct IMemAlloc_PD3
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAlloc_PD3* g_pMemAlloc;
static FORCEINLINE IMemAlloc_PD3* CreateGlobalMemAlloc()
{
    return reinterpret_cast<IMemAlloc_PD3*>(::CreateGlobalMemAlloc());
}
extern "C" void operator_delete_14117fcf0(void* p, size_t sz);
extern "C" void GameSystem_Unregister_140bbf470(void* self);
extern "C" void* g_vt_IGameSystemPerFrame_1414D92F8;
extern "C" void* g_vt_GameSystemDerived_1414da7e0;
extern "C" void* g_vt_MotionCtrl_14159c5f0;
extern "C" void* g_vt_MotionCtrlBase_1414be250;
extern "C" void* g_vt_SQArray_1414d5b78;
extern "C" void* g_vt_SQRefCounted_1414d5ba8;
extern "C" u64 g_SQAllocByTag_14d4f38e0[];
extern "C" u64 g_SQAllocTotal_14d4f38d8;

static FORCEINLINE IMemAlloc_PD3* GetMemAlloc_PD3()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

// Scalar deleting destructor for CGameTimescale (size 0x38); unregisters derived and base game-system vtables.
// @decomp va=0x140bbed30 symbol=CGameTimescale_ScalarDtor status=cleaned name=CGameTimescale::ScalarDeletingDtor subsys=particles
extern "C" DECOMP_NOINLINE void* CGameTimescale_ScalarDtor(void** self, u32 flags)
{
    *self = &g_vt_GameSystemDerived_1414da7e0;
    GameSystem_Unregister_140bbf470(self);
    *self = &g_vt_IGameSystemPerFrame_1414D92F8;
    GameSystem_Unregister_140bbf470(self);
    if (flags & 1)
        operator_delete_14117fcf0(self, 0x38);
    return self;
}

// Scalar deleting destructor for CAutoGameSystemPerFrame (size 0x18); unregisters derived and base vtables.
// @decomp va=0x140bbf110 symbol=CAutoGameSystemPerFrame_ScalarDtor status=cleaned name=CAutoGameSystemPerFrame::ScalarDeletingDtor subsys=particles
extern "C" DECOMP_NOINLINE void* CAutoGameSystemPerFrame_ScalarDtor(void** self, u32 flags)
{
    *self = &g_vt_GameSystemDerived_1414da7e0;
    GameSystem_Unregister_140bbf470(self);
    *self = &g_vt_IGameSystemPerFrame_1414D92F8;
    GameSystem_Unregister_140bbf470(self);
    if (flags & 1)
        operator_delete_14117fcf0(self, 0x18);
    return self;
}

// Scalar deleting destructor for IGameSystemPerFrame (size 0x08); unregisters derived and base vtables.
// @decomp va=0x140bbf160 symbol=IGameSystemPerFrame_ScalarDtor status=cleaned name=IGameSystemPerFrame::ScalarDeletingDtor subsys=particles
extern "C" DECOMP_NOINLINE void* IGameSystemPerFrame_ScalarDtor(void** self, u32 flags)
{
    *self = &g_vt_GameSystemDerived_1414da7e0;
    GameSystem_Unregister_140bbf470(self);
    *self = &g_vt_IGameSystemPerFrame_1414D92F8;
    GameSystem_Unregister_140bbf470(self);
    if (flags & 1)
        operator_delete_14117fcf0(self, 0x08);
    return self;
}

struct PhysObj_PD3
{
    u8 pad00[0x70];
    void** m_pCtrlList;   // +0x70
    u8 pad78[0x10];
    s32 m_nCtrlCount;     // +0x88
};

struct MotionCtrl_PD3
{
    void* m_pVtable;      // +0x00
    u64 pad08;
    PhysObj_PD3** m_pMem; // +0x10
    s64 m_nAlloc;         // +0x18
    s64 m_nGrow;          // +0x20
    s32 m_nCount;         // +0x28
    u32 pad2c;

    FORCEINLINE void PurgeMem()
    {
        if (m_nGrow >= 0)
        {
            if (m_pMem)
            {
                GetMemAlloc_PD3()->Free(m_pMem);
                m_pMem = nullptr;
            }
            m_nAlloc = 0;
        }
    }
};

struct SQRef_PD3
{
    void** vtbl;
    s32 refCount;
};

struct SQVal_PD3
{
    u32 tag;
    u32 pad;
    SQRef_PD3* obj;
};

struct SQWeak_PD3
{
    u8 pad00[0x28];
    u32 tag;
    u32 pad;
    u64 val;
};

struct SQChain_PD3
{
    u8 pad00[0x28];
    SQChain_PD3* prev; // +0x28
    SQChain_PD3* next; // +0x30
};

struct SQShared_PD3
{
    u8 pad00[0x4288];
    SQChain_PD3* head; // +0x4288
};

struct SQArray_PD3
{
    void* vtbl;          // +0x00
    s32 refCount;        // +0x08
    u32 pad0c;
    SQWeak_PD3* weak;    // +0x10
    u8 pad18[0x10];
    SQChain_PD3* prev;   // +0x28
    SQChain_PD3* next;   // +0x30
    SQShared_PD3* shared;// +0x38
    s32 tag;             // +0x40
    u32 pad44;
    SQVal_PD3* values;   // +0x48
    u32 size;            // +0x50
    u32 alloc;           // +0x54
};
} // namespace detail_particle_dtors3

// --- particles ---
namespace detail_particles
{
// Particle-subsystem singleton entity destructors.


struct IMemAllocP
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAllocP* g_pMemAlloc;
static FORCEINLINE IMemAllocP* CreateGlobalMemAlloc()
{
    return reinterpret_cast<IMemAllocP*>(::CreateGlobalMemAlloc());
}
extern "C" void EntityBase_Dtor(void* self);
extern "C" void EntityDelete_1401b3280(void* ptr, size_t sz);

extern "C" void* g_pVTable_CGameRulesProxy;
extern "C" void* g_pGameRulesProxySingleton;

// Scalar deleting destructor for CGameRulesProxy; clears singleton pointer if matching and frees memory (sized delete 0xB10 if flag 4 set).
// @decomp va=0x140bb2ab0 symbol=CGameRulesProxy_ScalarDtor status=cleaned name=CGameRulesProxy::ScalarDeletingDtor subsys=particles
extern "C" DECOMP_NOINLINE void* CGameRulesProxy_ScalarDtor(void* self, u32 flags)
{
    *(void**)self = &g_pVTable_CGameRulesProxy;
    if (g_pGameRulesProxySingleton == self)
        g_pGameRulesProxySingleton = NULL;
    EntityBase_Dtor(self);
    if (flags & 1)
    {
        if ((flags & 4) == 0)
        {
            if (!g_pMemAlloc)
                g_pMemAlloc = CreateGlobalMemAlloc();
            g_pMemAlloc->Free(self);
        }
        else
        {
            EntityDelete_1401b3280(self, 0xb10);
        }
    }
    return self;
}
} // namespace detail_particles

// --- particles_gold_noxmm4 ---
namespace detail_particles_gold_noxmm4
{
// ---------------------------------------------------------------------------
// Shared structs & externs
// ---------------------------------------------------------------------------
struct CEntInfoGN4
{
    void* m_pEntity;
    u32 m_nSerial;
    u32 m_pad0C;
    void* m_pPrev;
    void* m_pNext;
    u8 m_pad20[0x10];
};

struct CBaseHandleGN4
{
    u32 m_nValue;
    inline void* Get() const
    {
        extern CEntInfoGN4 g_EntListGN4[];
        if (m_nValue == 0xFFFFFFFFu)
            return nullptr;
        CEntInfoGN4* pInfo = &g_EntListGN4[m_nValue & 0xFFFFu];
        if (pInfo->m_nSerial != (m_nValue >> 16))
            return nullptr;
        return pInfo->m_pEntity;
    }
};

struct CEntTableEntryGN4
{
    u8 m_pad00[0x10];
    u32 m_hEnt;
    u8 m_pad14[0x04];
};

struct CStringPoolEntryGN4
{
    u16 m_nId;
};

struct CSlotOwnerGN4
{
    u8 m_pad00[0x08];
    void* m_pData;
    u8 m_pad10[0xC0];
    void** m_ppItems;
    s32 m_nCount;
};

struct CSlotWrapGN4
{
    CSlotOwnerGN4* m_pOwner;
};

struct SQObjGN4
{
    u32 m_nType;
    u32 m_pad04;
    void* m_pObj;
};

struct SQStringObjGN4
{
    u8 m_pad00[0x08];
    s32 m_nRefCount;
    u8 m_pad0C[0x34];
    char m_szText[1];
};

struct SQSharedGN4
{
    u8 m_pad00[0x4388];
    void (*m_pfnPrint)(void* pVM, const char* pszFmt, const char* pszArg);
};

struct SQVMGN4
{
    u8 m_pad00[0x58];
    SQObjGN4* m_pStackBase;
    SQSharedGN4* m_pShared;
    u8 m_pad68[0x10];
    s32 m_nTop;
    u8 m_pad7C[0x0C];
    SQObjGN4* m_pStack;
};

struct CBitEntGN4
{
    u8 m_pad00[0xAE8];
    u64 m_uMask;
};

struct CSubEntGN4
{
    u8 m_pad00[0x6EF8];
    CBaseHandleGN4 m_hTarget;
    u8 m_bFlag;
};

struct CFourSlotEntGN4
{
    u8 m_pad00[0x6F70];
    u32 m_hSlots[4];
};

struct CEntHandleListGN4
{
    void* m_pHead;
    u8 m_pad08[0x04];
    s32 m_nCount;
};

struct CPlayerEntGN4
{
    u8 m_pad00[0x6300];
    s32 m_nState;
    u8 m_pad6304[0x11A0];
    u16 m_nTag;
    u8 m_bHasTag;
};

struct CServerGlobalsGN4
{
    u8 m_pad00[0x34];
    s32 m_nMaxClients;
    u8 m_pad38[0x04];
    s32 m_nGameMode;
    u8 m_pad40[0x38];
    u8* m_pClientArray;
};

struct CConCmdArgsGN4
{
    u8 m_pad00[0x04];
    s32 m_nArgc;
    u8 m_pad08[0x410];
    const char* m_pszArg1;
};

struct CTeamEntGN4
{
    u8 m_pad00[0x310];
    u32 m_hParent;
    u8 m_pad314[0x90];
    s32 m_nFilterMode;
    u32 m_nFilterMask;
    u8 m_pad3AC[0xED];
    u8 m_bNoCollide;
    u8 m_pad49A[0xFA];
    s32 m_nTeam;
    u8 m_pad598[0x550];
    u64 m_uBitMask;
    u8 m_padAF0[0x1F8];
    void* m_pParentLink;
    u8 m_padCF0[0x4E50];
    s32 m_nTypeIdx;
};

struct CTypeInfoGN4
{
    u8 m_pad00[0x10DC];
    s32 m_nKind;
};

struct CTypeInfoSmallGN4
{
    u8 m_pad00[0x51];
    u8 m_bIgnore;
};

struct CModelWrapGN4
{
    u8 m_pad00[0x08];
    u8* m_pSub;
};

struct CConVarPtrGN4
{
    u8 m_pad00[0x6C];
    s32 m_nValue;
};

struct CUtlVecSlotGN4
{
    void** m_pMemory;
    s64 m_nAllocCount;
    s64 m_nGrowSize;
    s32 m_nSize;
};

struct IMemAllocGN4
{
    u8 m_pad00[0x08];
    void* (*m_pfnAlloc)(IMemAllocGN4*, size_t);
    u8 m_pad10[0x08];
    void* (*m_pfnRealloc)(IMemAllocGN4*, void*, size_t);
};

struct CNetMsgEntryGN4
{
    void* m_pObj;
    u8 m_pad08[0x28];
};

extern "C" {
    extern void SlotOwner_UpdateGN4(CSlotOwnerGN4* pOwner);
    extern s32 SlotOwner_CheckGN4(void* pTls, s32 a2, void* pCb, void** ppItems, u64 nCount, s32 a6, s32 nTlsVal);
    extern void SlotItem_TouchGN4(void* pItem);
    extern void* g_pGlobalsGN4;
    extern u8 g_SlotTlsTableGN4[];
    extern void SlotCbGN4();
    extern u8 g_bNetInitGN4;
    extern const char* g_pszNetErrArgGN4;
    extern const char g_szNetErrFmtGN4[];
    extern void CNetName_InitGN4(void* pOut, const char* pszName, void* pOut2);
    extern const char g_szLookupKeyGN4[];
    extern u16 CNetTable_FindGN4(void* pCtx, CStringPoolEntryGN4* pKey);
    extern CEntTableEntryGN4* g_pEntTableGN4;
    extern void SQ_CheckStackGN4(SQVMGN4* pVM, s32 nIdx);
    extern void SQ_ToStringGN4(SQVMGN4* pVM, SQObjGN4* pSrc, SQObjGN4* pDst);
    extern void SQ_ErrorGN4(SQVMGN4* pVM, const char* pszFmt, const char* pszArg, const char* pszStr);
    extern void SQ_PushBoolGN4(SQVMGN4* pVM, s32 bVal);
    extern const char g_szSQFmtGN4[];
    extern const char g_szSQCtxGN4[];
    extern const char g_szPrintFmtGN4[];
    extern void* SQ_UnwrapEntityGN4(void* pCtx, SQObjGN4* pObj, void* pTypeInfo);
    extern u8 g_EntTypeInfoGN4[];
    extern bool SubEnt_CheckAGN4(CSubEntGN4* pEnt);
    extern bool SubEnt_CheckBGN4(CSubEntGN4* pEnt);
    extern const char g_szSubErrAGN4[];
    extern const char g_szSubErrBGN4[];
    extern CServerGlobalsGN4* g_pServerGlobalsGN4;
    extern s32 g_nCurPlayerSlotGN4;
    extern void* g_pScriptCtxGN4;
    extern void* Ent_GetScriptObjGN4(void* pEnt);
    extern void Script_CallEventGN4(void* pCtx, void* pGlobal, void* pScriptEnt, s32 a4, s32 a5, s32 a6, s32 a7);
    extern void* g_pScriptVMGN4;
    extern void Script_InitListGN4(void* pVM, CEntHandleListGN4* pList, u8 bFlag);
    extern void Script_PushListGN4(void* pVM, void* pHead, SQObjGN4* pItem);
    extern void* g_pGlobalEventGN4;
    extern void* Script_AllocStringGN4(void* pVM, u8* pKey, void* pOut, u32 nFlags);
    extern void Script_InvokeEventGN4(void* pVM, void* pEvt, SQObjGN4* pArgs, s32 nArgs, s32 a5, s32 a6);
    extern void Script_FreeStringGN4(void* pVM, void* pStr);
    extern u8 g_EventKeyGN4[];
    extern void Player_ResetItemGN4(CPlayerEntGN4* pPlayer);
    extern void Player_EquipItemGN4(CPlayerEntGN4* pPlayer, void* pItem);
    extern void Player_FinishEquipGN4(CPlayerEntGN4* pPlayer);
    extern CNetMsgEntryGN4 g_NetMsgTableGN4[];
    extern const char g_szEmptyGN4[];
    extern const char g_szTypeAGN4[];
    extern const char g_szTypeBGN4[];
    extern const char g_szTypeCGN4[];
    extern const char g_szTypeDGN4[];
    extern const char g_szTypeWarnGN4[];
    extern CConVarPtrGN4* g_pCvarAGN4;
    extern CConVarPtrGN4* g_pCvarBGN4;
    extern CConVarPtrGN4* g_pCvarCGN4;
    extern CConVarPtrGN4* g_pCvarDGN4;
    extern u8* g_pTypeInfoTableGN4;
    extern CModelWrapGN4* Ent_GetModelWrapGN4(CTeamEntGN4* pEnt);
    extern bool Ent_CheckModelGN4(CTeamEntGN4* pEnt, CModelWrapGN4* pWrap);
    extern bool Team_AreAlliesGN4(s32 nTeamA, s32 nTeamB);
    extern CUtlVecSlotGN4* g_pVecPoolGN4;
    extern IMemAllocGN4* g_pMemAllocGN4;
    extern IMemAllocGN4* CreateMemAllocGN4();
    extern volatile long g_nPoolLockGN4;
    extern u32 g_nPoolOwnerGN4;
    extern u8 g_StringPoolGN4[];
    extern __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
    extern void PoolLock_SlowGN4(volatile long* pLock);
    extern void StringPool_AddGN4(u8* pPool, u16* pOut, const char* pszStr);
    extern void StringPool_SetDefaultGN4(u16* pOut, const char* pszStr);
}

// ---------------------------------------------------------------------------
// 0x140f61c40 (165B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140b598f0 (176B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140b1e400 (187B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140b623c0 (101B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140bf3b40 (126B)
// ---------------------------------------------------------------------------
// @decomp va=0x140bf3b40 symbol=SubEnt_GetTargetGN4 status=cleaned name=SubEnt_GetTargetGN4 subsys=particles
extern "C" void* SubEnt_GetTargetGN4(CSubEntGN4* pEnt)
{
    if (!SubEnt_CheckAGN4(pEnt) && !SubEnt_CheckBGN4(pEnt))
    {
        DevWarning_8ddb70(g_szSubErrAGN4);
        return nullptr;
    }
    if (pEnt->m_bFlag)
    {
        DevWarning_8ddb70(g_szSubErrBGN4);
        return nullptr;
    }
    return pEnt->m_hTarget.Get();
}

// ---------------------------------------------------------------------------
// 0x140b712b0 (181B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140bf6640 (182B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140bb4bc0 (193B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140bacc50 (203B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140bb5590 (205B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140b48a90 (226B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140b3d6e0 (241B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140b1a9f0 (320B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140bf7580 (320B)
// ---------------------------------------------------------------------------
} // namespace detail_particles_gold_noxmm4

