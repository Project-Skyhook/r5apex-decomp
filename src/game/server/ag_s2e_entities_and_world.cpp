// World entities, triggers, props, lights, path tracks, animation, and spatial helpers.
#include "tier0/platform.h"
#include <intrin.h>
#include <math.h>
#include <string.h>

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
