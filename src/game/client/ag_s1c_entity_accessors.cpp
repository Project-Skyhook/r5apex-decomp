// Client entity accessors, lifecycle helpers, mover queries, and handle checks.
#include "tier0/platform.h"
#include <stdarg.h>

namespace ClientEntityAccessors
{
struct IMemAllocVtbl
{
    u8 m_pad00[0x08];
    void* (*Alloc)(void* self, size_t size);
};

struct IMemAlloc
{
    IMemAllocVtbl* vtbl;
};

struct ScriptMover
{
    u8 m_pad00[0x1444];
    s32 m_nMoveType;  // +0x1444
    u8 m_pad1448[0x68];
    float m_flParamA; // +0x14B0
    float m_flParamB; // +0x14B4
};

struct CMessageCharsVtbl
{
    u8 m_pad00[0x20];
    void (*VPrintf)(void* self, float time, ...);
};

struct CMessageChars
{
    CMessageCharsVtbl* vtbl;
};

struct EntityOwner
{
    u8 m_pad00[0x4428];
    void* m_pList; // +0x4428
    u8 m_pad4430[0x08];
    s32 m_nCount;  // +0x4438
};

struct EntityNode
{
    u8 m_pad00[0x60];
    EntityOwner* m_pOwner; // +0x60
};

struct ScriptMoverBaseVtbl
{
    u8 m_pad00[0x3A0];
    void (*SetFloat)(void* self, float val);
};

struct ScriptMoverBase
{
    ScriptMoverBaseVtbl* vtbl;
};

struct SpriteRegistryVtbl
{
    u8 m_pad00[0x10];
    void (*Unregister)(void* self, void* entry);
};

struct SpriteRegistry
{
    SpriteRegistryVtbl* vtbl;
};

struct PointerListEntry
{
    u8 m_pad00[0x20];
    void* m_pItem; // +0x20
};

struct PointerList
{
    u8 m_pad00[0x10];
    PointerListEntry* m_pData; // +0x10
    u8 m_pad18[0x10];
    s32 m_nCount;              // +0x28
};

struct PhysPropVtbl
{
    u8 m_pad00[0x820];
    void (*OnBreak)(void* self);
};

struct PhysProp
{
    PhysPropVtbl* vtbl;
    u8 m_pad08[0x3D8];
    s32 m_iHealth;    // +0x3E0
    u8 m_pad3E4[0x370];
    u8 m_bBreakable;  // +0x754
    u8 m_pad755[0x03];
    u32 m_nLockCount; // +0x758
};

struct EntInfoSlot
{
    void* m_pEntity; // +0x00
    u32 m_nSerial;   // +0x08
    u8 m_pad0C[0x14];
};

struct HandleHolder
{
    u8 m_pad00[0x2898];
    u32 m_hEntity; // +0x2898
};

struct TraceEntityVtbl
{
    u8 m_pad00[0x620];
    bool (*IsProjectile)(void* self);
};

struct TraceEntity
{
    TraceEntityVtbl* vtbl;
};

struct IHandleEntityVtbl
{
    u8 m_pad00[0x30];
    TraceEntity* (*GetBaseEntity)(void* self);
};

struct IHandleEntity
{
    IHandleEntityVtbl* vtbl;
};

struct OwnerChildVtbl
{
    u8 m_pad00[0x138];
    bool (*QueryFlag)(void* self);
};

struct OwnerChild
{
    OwnerChildVtbl* vtbl;
};

struct OwnerContainer
{
    u8 m_pad00[0x3E8];
    OwnerChild* m_pChild; // +0x3E8
};

struct GrappleTarget
{
    u8 m_pad00[0x08];
    s32 m_nTargetId; // +0x08
};

struct GrappleComponent
{
    u8 m_pad00[0x27D8];
    s32 m_nTargetId; // +0x27D8
    u8 m_pad27DC[0x24];
    u8 m_bActive;    // +0x2800
};

struct EntityDefEntry
{
    u8 m_pad00[0x16FE];
    u8 m_bEnabled; // +0x16FE
    u8 m_pad16FF[0x3C9];
};

struct EntityDefObj
{
    u8 m_pad00[0x1A0C];
    u32 m_fFlags;    // +0x1A0C
    u8 m_pad1A10[0x24];
    s32 m_nDefIndex; // +0x1A34
};

struct CommunityListVtbl
{
    u8 m_pad00[0x28];
    void (*Refresh)(void* self);
    u8 m_pad30[0x8E0];
    void (*SetDirty)(void* self, bool bDirty);
};

struct CommunityList
{
    CommunityListVtbl* vtbl;
};

struct InnerFloatObj
{
    u8 m_pad00[0x204];
    float m_flValue; // +0x204
};

struct OuterFloatObj
{
    u8 m_pad00[0xAB0];
    InnerFloatObj* m_pInner; // +0xAB0
};

struct HudTrain
{
    u8 m_pad00[0x2CC];
    s32 m_nActive; // +0x2CC
};

struct TeamEntry
{
    s32 m_nTeamId;
    s32 m_nPad;
};

struct TeamData
{
    u8 m_pad00[0x9F8];
    TeamEntry m_entries[1]; // +0x9F8
};

struct TeamSysVtbl
{
    u8 m_pad00[0x30];
    TeamData* (*GetData)(void* self);
};

struct TeamSys
{
    TeamSysVtbl* vtbl;
};

struct ModeCheckVtbl
{
    u8 m_pad00[0x7F8];
    s8 (*IsEnabled)(void* self);
};

struct ModeCheck
{
    ModeCheckVtbl* vtbl;
};

struct TeamPlayer
{
    u8 m_pad00[0x38];
    s32 m_nIndex;    // +0x38
    u8 m_pad3C[0x2F90];
    s32 m_nTeam;     // +0x2FCC
    u8 m_pad2FD0[0xAC3];
    u8 m_bUseSystem; // +0x3A93
};

struct LazyModelVtbl
{
    u8 m_pad00[0x58];
    void* (*GetModel)(void* self);
};

struct LazyModelSub
{
    LazyModelVtbl* vtbl;
};

struct LazyModelEnt
{
    u8 m_pad00[0x10E0];
    void* m_pCache; // +0x10E0
};

struct ModelCacheCheck
{
    u8 m_pad00[0x10];
    LazyModelSub m_sub; // +0x10
    u8 m_pad18[0x3D4];
    u32 m_fFlags;       // +0x3EC
    u8 m_pad3F0[0xCF0];
    void* m_pCache;     // +0x10E0
};

struct ModelSubVtbl
{
    u8 m_pad00[0xB0];
    void (*Flush)(void* self);
};

struct ModelSub
{
    ModelSubVtbl* vtbl;
};

struct ModelEnt
{
    u8 m_pad00[0x10];
    ModelSub m_sub;  // +0x10
    u8 m_pad18[0x30];
    void* m_pHandle; // +0x48
    u8 m_pad50[0x76C];
    s32 m_nId;       // +0x7BC
};

struct RegistryVtbl
{
    u8 m_pad00[0x60];
    s32 (*GetState)(void* self, void* handle);
};

struct RegistryObj
{
    RegistryVtbl* vtbl;
};

struct CallbackMgrVtbl
{
    u8 m_pad00[0x30];
    void (*Notify)(void* self, s32 id);
};

struct CallbackMgr
{
    CallbackMgrVtbl* vtbl;
};

struct PredMgr
{
    u8 m_pad00[0x34];
    s32 m_nPredDepth; // +0x34
};

struct PredEnt
{
    u8 m_pad00[0x520];
    u8 m_bPredicted;  // +0x520
    u8 m_pad521[0x2DB];
    u8 m_bClientOnly; // +0x7FC
    u8 m_pad7FD[0x64B];
    s32 m_nValue;     // +0xE48
};

struct ListNode
{
    void* m_pItem;     // +0x00
    u8 m_pad08[0x04];
    u32 m_fFlags;      // +0x0C
    ListNode* m_pNext; // +0x10
    ListNode* m_pPrev; // +0x18
};

struct ListOwnerVtbl
{
    u8 m_pad00[0x478];
    void (*OnUnlink)(void* self, void* item);
};

struct ListOwner
{
    ListOwnerVtbl* vtbl;
};

struct ProxyNodeVtbl
{
    u8 m_pad00[0x30];
    void* (*GetData)(void* self);
};

struct ProxyNode
{
    ProxyNodeVtbl* vtbl;
};

struct ProxyArgVtbl
{
    u8 m_pad00[0x08];
    ProxyNode* (*GetNode)(void* self);
};

struct ProxyArg
{
    ProxyArgVtbl* vtbl;
};

extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* MemAlloc_Bootstrap_140462930();
extern "C" void* memset_14119FFD0(void* dst, s32 val, size_t size);
extern "C" void* EntityObj_Init_1405EA930(void* obj, bool bFlag);
extern "C" float Mover_GetTrainParamA_140891F60(ScriptMover* self);
extern "C" float Mover_GetTrainParamB_140890AE0(ScriptMover* self);
extern "C" const char* Mover_GetDebugName_1407DC230(ScriptMover* self);
extern "C" s32 Entity_Update_1408B7B30(EntityNode* self, s32 code, s32 flags);
extern "C" void EntityList_Remove_141055B50(void* list, EntityNode* node);
extern "C" void Entity_OnPostData_14061DF10(void* subObj);
extern "C" bool Ambient_PreData_1405E2AA0(void* self);
extern "C" void Entity_OnDataChanged_14061DF10(void* subObj, s32 updateType);
extern "C" void* Sprite_GetEntry_1407DBD40(void* self);
extern "C" SpriteRegistry* g_pSpriteRegistry_14D413E20;
extern "C" const char* StringPool_Alloc_1407A1BF0(void* pool, const char* str);
extern "C" u8 g_StringPool_1647148A8[];
extern "C" EntInfoSlot g_EntInfo_141F33F58[];
extern "C" OwnerContainer* Entity_GetContainer_1407861B0(void* self);
extern "C" EntityDefEntry* g_pEntityDefs_16570C5C0;
extern "C" void CommunityList_Reset_1404B19A0(CommunityList* self, s32 flags);
extern "C" bool HudElement_ShouldDraw_1406F0D40(HudTrain* self);
extern "C" TeamSys* g_pTeamSys_141F34F78;
extern "C" ModeCheck* g_pModeCheck_14D415040;
extern "C" void LazyModel_Build_1407CA870(LazyModelEnt* self);
extern "C" s32 LazyModel_Lookup_1401D7070(void* cache, const char* name);
extern "C" bool Cache_IsValid_14033D9C0(void* cache);
extern "C" ModelEnt* Entity_GetActive_140622750(void* self);
extern "C" RegistryObj* g_pRegistry_14D413E20;
extern "C" CallbackMgr g_CallbackMgr_1417406D0;
extern "C" PredMgr* g_pPredMgr_14D4D9700;
extern "C" u8 g_bInPrediction_1423312E8;
extern "C" void EntityFlagsEnt_SyncMode_14061A4D0(void* self);
extern "C" void ListNode_Free_14084C570(ListNode* node);
extern "C" bool Image_Precache_1405BDC20(void* self, const char* name);
extern "C" void* Proxy_Lookup_14073CC10(void* data);
extern "C" float Proxy_Eval_140A612E0(void* item);
extern "C" void Proxy_SetFloat_1406E7A50(void* self, float value);
} // namespace ClientEntityAccessors

using namespace ClientEntityAccessors;

// @decomp va=0x140890c50 symbol=ScriptMover_GetParamA_140890C50 status=cleaned name=ScriptMover_GetParamA_140890C50 subsys=client_entities
extern "C" DECOMP_NOINLINE float ScriptMover_GetParamA_140890C50(ScriptMover* self)
{
    if (self->m_nMoveType == 4)
        return Mover_GetTrainParamA_140891F60(self);
    if (self->m_nMoveType != 0)
    {
        Warning_1408DDB70("Mover %s is not stopped or moving to a train node\n", Mover_GetDebugName_1407DC230(self));
        return 0.0f;
    }
    return self->m_flParamA;
}

// @decomp va=0x140890ca0 symbol=ScriptMover_GetParamB_140890CA0 status=cleaned name=ScriptMover_GetParamB_140890CA0 subsys=client_entities
extern "C" DECOMP_NOINLINE float ScriptMover_GetParamB_140890CA0(ScriptMover* self)
{
    if (self->m_nMoveType == 4)
        return Mover_GetTrainParamB_140890AE0(self);
    if (self->m_nMoveType != 0)
    {
        Warning_1408DDB70("Mover %s is not stopped or moving to a train node\n", Mover_GetDebugName_1407DC230(self));
        return 0.0f;
    }
    return self->m_flParamB;
}

// @decomp va=0x14074ec10 symbol=CMessageChars_Printf_14074EC10 status=cleaned name=CMessageChars::vfunc_2 subsys=client_entities
extern "C" DECOMP_NOINLINE void CMessageChars_Printf_14074EC10(CMessageChars* self, s32 x, s32 y, s32 r, s32 g, const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    self->vtbl->VPrintf(self, 0.0f, x, y, r, g, fmt, args);
    va_end(args);
}

// @decomp va=0x1408eda90 symbol=EntityNode_UpdateAndRemove_1408EDA90 status=cleaned name=sub_1408eda90 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 EntityNode_UpdateAndRemove_1408EDA90(EntityNode* self)
{
    s32 res = Entity_Update_1408B7B30(self, 0x15, 0);
    EntityOwner* owner = self->m_pOwner;
    if (owner->m_nCount)
    {
        EntityList_Remove_141055B50(owner->m_pList, self);
        return -1;
    }
    return res;
}

// @decomp va=0x14088e880 symbol=C_ScriptMover_OnPostData_14088E880 status=cleaned name=C_ScriptMover::vfunc_7 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_ScriptMover_OnPostData_14088E880(u8* subObj)
{
    Entity_OnPostData_14061DF10(subObj);
    if (subObj[0x1428])
    {
        ScriptMoverBase* base = reinterpret_cast<ScriptMoverBase*>(subObj - 0x18);
        base->vtbl->SetFloat(base, -1293.0f);
    }
}

// @decomp va=0x14089b2d0 symbol=C_SpriteOriented_Unregister_14089B2D0 status=cleaned name=C_SpriteOriented::vfunc_26 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_SpriteOriented_Unregister_14089B2D0(void* self)
{
    if (Sprite_GetEntry_1407DBD40(self))
    {
        void* entry = Sprite_GetEntry_1407DBD40(self);
        g_pSpriteRegistry_14D413E20->vtbl->Unregister(g_pSpriteRegistry_14D413E20, entry);
    }
}

// @decomp va=0x1409072d0 symbol=PointerList_Contains_1409072D0 status=cleaned name=sub_1409072d0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool PointerList_Contains_1409072D0(const PointerList* self, const void* item)
{
    if (!item)
        return false;
    for (s32 i = 0; i < self->m_nCount; ++i)
    {
        if (item == self->m_pData[i].m_pItem)
            return true;
    }
    return false;
}

// @decomp va=0x1405e2b90 symbol=C_AmbientGeneric_OnDataChanged_1405E2B90 status=cleaned name=C_AmbientGeneric::vfunc_7 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_AmbientGeneric_OnDataChanged_1405E2B90(u8* subObj, s32 updateType)
{
    if (updateType != 1 || Ambient_PreData_1405E2AA0(subObj - 0x18))
        Entity_OnDataChanged_14061DF10(subObj, updateType);
}

// @decomp va=0x140739250 symbol=C_PhysPropClientside_TakeDamage_140739250 status=cleaned name=C_PhysPropClientside::vfunc_259 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_PhysPropClientside_TakeDamage_140739250(PhysProp* self, s32 damage)
{
    if (self->m_nLockCount > 0 || !self->m_bBreakable)
        return;
    self->m_iHealth -= damage;
    if (self->m_iHealth <= 0)
    {
        self->m_iHealth = 0;
        self->vtbl->OnBreak(self);
    }
}

// @decomp va=0x14071c350 symbol=StringPool_Copy_14071C350 status=cleaned name=sub_14071c350 subsys=client_entities
extern "C" DECOMP_NOINLINE const char* StringPool_Copy_14071C350(const char* str)
{
    if (str[0] == '\0')
        return "";
    const char* res = StringPool_Alloc_1407A1BF0(g_StringPool_1647148A8, str);
    if (!res)
        return "!!! OUT OF STRING MEM !!!";
    return res;
}

// @decomp va=0x14086a090 symbol=Entity_IsHandleValid_14086A090 status=cleaned name=sub_14086a090 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Entity_IsHandleValid_14086A090(HandleHolder* self)
{
    u32 h = self->m_hEntity;
    if (h == 0xFFFFFFFFu)
        return false;
    EntInfoSlot* slot = &g_EntInfo_141F33F58[static_cast<u16>(h)];
    return slot->m_nSerial == (h >> 16) && slot->m_pEntity != nullptr;
}

// @decomp va=0x1408ae0c0 symbol=C_TraceFilterNotProjectile_ShouldHitEntity_1408AE0C0 status=cleaned name=C_TraceFilterNotProjectile::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE bool C_TraceFilterNotProjectile_ShouldHitEntity_1408AE0C0(void* self, IHandleEntity* handleEnt)
{
    TraceEntity* ent = handleEnt->vtbl->GetBaseEntity(handleEnt);
    return ent && !ent->vtbl->IsProjectile(ent);
}

// @decomp va=0x140788ee0 symbol=Entity_QueryChildFlag_140788EE0 status=cleaned name=sub_140788ee0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Entity_QueryChildFlag_140788EE0(void* self)
{
    OwnerContainer* container = Entity_GetContainer_1407861B0(self);
    if (!container)
        return false;
    OwnerChild* child = container->m_pChild;
    if (!child)
        return false;
    return child->vtbl->QueryFlag(child);
}

// @decomp va=0x14086d0a0 symbol=Grapple_SetTarget_14086D0A0 status=cleaned name=sub_14086d0a0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Grapple_SetTarget_14086D0A0(GrappleComponent* self, const GrappleTarget* target)
{
    if (!self->m_bActive)
    {
        Warning_1408DDB70("Grapple is not active");
        return;
    }
    if (target)
        self->m_nTargetId = target->m_nTargetId;
    else
        self->m_nTargetId = -1;
}

// @decomp va=0x1407be8e0 symbol=EntityDef_IsEligible_1407BE8E0 status=cleaned name=sub_1407be8e0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool EntityDef_IsEligible_1407BE8E0(const EntityDefObj* self)
{
    return g_pEntityDefs_16570C5C0[self->m_nDefIndex].m_bEnabled && !(self->m_fFlags & 1);
}

// @decomp va=0x140937b00 symbol=CCommunityList_ResetAndRefresh_140937B00 status=cleaned name=CCommunityList::vfunc_103 subsys=client_entities
extern "C" DECOMP_NOINLINE void CCommunityList_ResetAndRefresh_140937B00(CommunityList* self)
{
    self->vtbl->SetDirty(self, false);
    CommunityList_Reset_1404B19A0(self, 0);
    self->vtbl->Refresh(self);
}

// @decomp va=0x1406e45c0 symbol=OuterFloatObj_SetByte_1406E45C0 status=cleaned name=sub_1406e45c0 subsys=client_entities
extern "C" DECOMP_NOINLINE void OuterFloatObj_SetByte_1406E45C0(OuterFloatObj* self, s32 value)
{
    if (value >= 0 && value <= 255)
        self->m_pInner->m_flValue = static_cast<float>(value);
    else
        Warning_1408DDB70("Value must be in the [0,255] range.\n");
}

// @decomp va=0x140747ff0 symbol=CHudTrain_ShouldDraw_140747FF0 status=cleaned name=CHudTrain::vfunc_8 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CHudTrain_ShouldDraw_140747FF0(HudTrain* self)
{
    return HudElement_ShouldDraw_1406F0D40(self) && self->m_nActive != 0;
}

// @decomp va=0x1405e75a0 symbol=EntityObj_Create_1405E75A0 status=cleaned name=sub_1405e75a0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* EntityObj_Create_1405E75A0()
{
    IMemAlloc* alloc = g_pMemAlloc_14D40B538;
    if (!alloc)
    {
        alloc = MemAlloc_Bootstrap_140462930();
        g_pMemAlloc_14D40B538 = alloc;
    }
    void* mem = alloc->vtbl->Alloc(alloc, 0x13C0);
    memset_14119FFD0(mem, 0, 0x13C0);
    if (mem)
        return EntityObj_Init_1405EA930(mem, true);
    return nullptr;
}

// @decomp va=0x14066d190 symbol=TeamPlayer_GetTeam_14066D190 status=cleaned name=sub_14066d190 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 TeamPlayer_GetTeam_14066D190(TeamPlayer* self)
{
    if (self->m_bUseSystem && g_pTeamSys_141F34F78)
    {
        TeamData* data = g_pTeamSys_141F34F78->vtbl->GetData(g_pTeamSys_141F34F78);
        if (data)
        {
            s32 team = data->m_entries[self->m_nIndex].m_nTeamId;
            if (g_pModeCheck_14D415040->vtbl->IsEnabled(g_pModeCheck_14D415040) == 1)
                return team;
        }
    }
    return self->m_nTeam;
}

// @decomp va=0x1405f8440 symbol=LazyModelEnt_Lookup_1405F8440 status=cleaned name=shared_vfunc_5f8440 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 LazyModelEnt_Lookup_1405F8440(LazyModelSub* subObj, const char* name)
{
    LazyModelEnt* ent = reinterpret_cast<LazyModelEnt*>(reinterpret_cast<u8*>(subObj) - 0x10);
    if (!ent->m_pCache && subObj->vtbl->GetModel(subObj))
        LazyModel_Build_1407CA870(ent);
    if (!ent->m_pCache)
        return 0;
    return LazyModel_Lookup_1401D7070(ent->m_pCache, name) + 1;
}

// @decomp va=0x140622b70 symbol=ModelEnt_FlushIfReady_140622B70 status=cleaned name=sub_140622b70 subsys=client_entities
extern "C" DECOMP_NOINLINE void ModelEnt_FlushIfReady_140622B70(void* self)
{
    ModelEnt* ent = Entity_GetActive_140622750(self);
    if (ent && g_pRegistry_14D413E20->vtbl->GetState(g_pRegistry_14D413E20, ent->m_pHandle) == 3)
    {
        ent->m_sub.vtbl->Flush(&ent->m_sub);
        g_CallbackMgr_1417406D0.vtbl->Notify(&g_CallbackMgr_1417406D0, ent->m_nId);
    }
}

// @decomp va=0x1405ec270 symbol=ModelCacheCheck_IsReady_1405EC270 status=cleaned name=shared_vfunc_5ec270 subsys=client_entities
extern "C" DECOMP_NOINLINE bool ModelCacheCheck_IsReady_1405EC270(ModelCacheCheck* self)
{
    if (!self->m_pCache && self->m_sub.vtbl->GetModel(&self->m_sub))
        LazyModel_Build_1407CA870(reinterpret_cast<LazyModelEnt*>(self));
    if (self->m_pCache && Cache_IsValid_14033D9C0(self->m_pCache))
        return (self->m_fFlags & 0x30) == 0;
    return false;
}

// @decomp va=0x1405f9de0 symbol=PredEnt_SetValue_1405F9DE0 status=cleaned name=sub_1405f9de0 subsys=client_entities
extern "C" DECOMP_NOINLINE void PredEnt_SetValue_1405F9DE0(PredEnt* self, s32 value)
{
    if (g_pPredMgr_14D4D9700->m_nPredDepth > 0)
    {
        if (self->m_bClientOnly)
        {
            if (!g_bInPrediction_1423312E8)
            {
                Warning_1408DDB70("This field may be set on the client only in prediction.");
                return;
            }
        }
        else if (!self->m_bPredicted)
        {
            Warning_1408DDB70("This is a non-predicted server entity. This field may be set on the client only on predicted entities, in prediction.");
            return;
        }
    }
    if (self->m_nValue != value)
    {
        self->m_nValue = value;
        EntityFlagsEnt_SyncMode_14061A4D0(self);
    }
}

// @decomp va=0x14084c690 symbol=ListOwner_UnlinkAndFree_14084C690 status=cleaned name=sub_14084c690 subsys=client_entities
extern "C" DECOMP_NOINLINE void ListOwner_UnlinkAndFree_14084C690(ListOwner* self, ListNode* node)
{
    if ((node->m_fFlags & 1) && node->m_pItem && self)
        self->vtbl->OnUnlink(self, node->m_pItem);
    node->m_pNext->m_pPrev = node->m_pPrev;
    node->m_pPrev->m_pNext = node->m_pNext;
    ListNode_Free_14084C570(node);
}

// @decomp va=0x1408b2750 symbol=Image_PrecacheSafe_1408B2750 status=cleaned name=sub_1408b2750 subsys=client_entities
extern "C" DECOMP_NOINLINE void Image_PrecacheSafe_1408B2750(const char* name)
{
    if (!name || !name[0])
    {
        Warning_1408DDB70("Empty image name.\n");
        return;
    }
    if (!Image_Precache_1405BDC20(const_cast<char*>(name), name))
        Warning_1408DDB70("Couldn't precache '%s'.\n", name);
}

// @decomp va=0x14073d600 symbol=Proxy_BindFromArg_14073D600 status=cleaned name=sub_14073d600 subsys=client_entities
extern "C" DECOMP_NOINLINE void Proxy_BindFromArg_14073D600(void* self, ProxyArg* arg)
{
    if (!arg)
        return;
    ProxyNode* node = arg->vtbl->GetNode(arg);
    void* item = Proxy_Lookup_14073CC10(node->vtbl->GetData(node));
    if (item)
        Proxy_SetFloat_1406E7A50(self, Proxy_Eval_140A612E0(item));
}

// @decomp va=0x140720e50 symbol=StringPool_InternInPlace_140720E50 status=cleaned name=sub_140720e50 subsys=client_entities
extern "C" DECOMP_NOINLINE void StringPool_InternInPlace_140720E50(const char** pStr)
{
    const char* s = *pStr;
    if (s[0] == '\0')
    {
        *pStr = "";
        return;
    }
    const char* res = StringPool_Alloc_1407A1BF0(g_StringPool_1647148A8, s);
    *pStr = res ? res : "!!! OUT OF STRING MEM !!!";
}
