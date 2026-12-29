// Client entity helpers for lazy caches, entity handle lookups, input, and HUD panels.
#include "tier0/platform.h"

namespace ClientEntityHelpersD
{
struct EntInfo
{
    void* m_pEntity; // +0x00
    u32 m_nSerial;   // +0x08
    u8 m_pad0C[0x14];
};

struct Outer410Vtbl
{
    u8 m_pad00[0x410];
    void (*FindNonWorld)(void* self);
    u8 m_pad418[0x38];
    void (*Action450)(void* self);
};

struct Outer410
{
    Outer410Vtbl* vtbl;
};

struct EntityObjVtbl
{
    u8 m_pad00[0x30];
    void* (*GetResult)(void* self);
};

struct EntityObj
{
    EntityObjVtbl* vtbl;
};

struct EntInfoAlt
{
    u8 m_pad00[0x08];
    EntityObj* m_pEntity; // +0x08
    u8 m_pad10[0x10];
};

struct ConVar
{
    u8 m_pad00[0x6C];
    s32 m_nValue; // +0x6C
};

struct Vec3
{
    float x, y, z;
};

struct ChildEntVtbl
{
    u8 m_pad00[0x110];
    u8* (*GetParent)(void* self);
    u8 m_pad118[0x28];
    bool (*IsBlocked)(void* self);
};

struct ChildEnt
{
    ChildEntVtbl* vtbl;
    u8 m_pad08[0xA2];
    u8 m_bFlag;   // +0xAA
    u8 m_padAB[0x35];
    u8* m_pOwner; // +0xE0
    u8 m_padE8[0x20];
    u8 m_sub108;  // +0x108
};

struct CacheHeader
{
    u8 m_pad00[0xF0];
    s32 m_nTableOffB; // +0xF0
};

struct CacheObj
{
    u8 m_pad00[0x08];
    CacheHeader* m_pHdr; // +0x08
};

struct LazyCacheVtbl
{
    u8 m_pad00[0x58];
    void* (*GetData)(void* self);
};

struct LazyCacheSub
{
    LazyCacheVtbl* vtbl;
};

struct LazyCacheEnt
{
    u8 m_pad00[0x10];
    LazyCacheSub m_sub;  // +0x10
    u8 m_pad18[0x10C8];
    CacheObj* m_pCache;  // +0x10E0
    u8 m_pad10E8[0xA20];
    s32 m_nGroup;        // +0x1B08
    s32 m_nGroupIndex;   // +0x1B0C
    u8 m_pad1B10[0x3A8];
    float m_flWeight;    // +0x1EB8
    u8 m_pad1EBC[0x974];
    s32 m_nSlot;         // +0x2830
};

struct EngineVtbl
{
    u8 m_pad00[0x130];
    s32 (*GetLocalPlayer)(void* self, s32 slot);
    u8 m_pad138[0x558];
    const char* (*GetMapName)(void* self);
};

struct EngineClient
{
    EngineVtbl* vtbl;
};

struct SamplerVtbl
{
    u8 m_pad00[0x10];
    float (*Sample)(void* self, float a, float b);
};

struct Sampler
{
    SamplerVtbl* vtbl;
};

struct CacheNodeVtbl
{
    u8 m_pad00[0x48];
    void (*Flush)(void* self);
};

struct CacheNodeObj
{
    CacheNodeVtbl* vtbl;
};

struct CacheNode
{
    u8 m_pad00[0xA0];
    CacheNodeObj* m_pObj; // +0xA0
};

struct CachePoolEntry
{
    CacheNode* m_pNode; // +0x00
    u16 m_pad08;        // +0x08
    u16 m_nNext;        // +0x0A
    u8 m_pad0C[0x04];
};

struct CachePool
{
    u8 m_pad00[0x70];
    CachePoolEntry* m_pPool; // +0x70
    u8 m_pad78[0x10];
    u16 m_nHead;             // +0x88
};

struct WeaponCmdMgrVtbl
{
    u8 m_pad00[0x18];
    void (*Reset)(void* self, s32 val);
    u8 m_pad20[0x168];
    void (*SetMode)(void* self, s32 val);
};

struct WeaponCmdMgr
{
    WeaponCmdMgrVtbl* vtbl;
};

struct PlayerVtbl
{
    u8 m_pad00[0x3B0];
    struct PlayerState* (*GetAltState)(void* self);
    u8 m_pad3B8[0x100];
    bool (*IsLocal)(void* self);
};

struct PlayerState
{
    u8 m_pad00[0x170];
    s32 m_nNum; // +0x170
    s32 m_nDen; // +0x174
};

struct PlayerEnt
{
    PlayerVtbl* vtbl;
    u8 m_pad08[0x168];
    s32 m_nNum;     // +0x170
    s32 m_nDen;     // +0x174
    u8 m_pad178[0x20C8];
    u8* m_pNetData; // +0x2240
    u8 m_pad2248[0x828];
    u8 m_bBlocked;  // +0x2A70
    u8 m_pad2A71[0x1021];
    u8 m_bActive;   // +0x3A92
};

struct CmdArgs
{
    u8 m_pad00[0x04];
    s32 m_nArgc;        // +0x04
    u8 m_pad08[0x410];
    const char* m_pArg; // +0x418
};

struct PanelCheckVtbl
{
    u8 m_pad00[0x230];
    bool (*IsReady)(void* self);
};

struct PanelCheck
{
    PanelCheckVtbl* vtbl;
};

struct PanelSub
{
    u8 m_pad00[0x288];
    PanelCheck* m_pCheck; // +0x288
};

struct PanelNodeVtbl
{
    u8 m_pad00[0x140];
    bool (*IsMatch)(void* self);
};

struct PanelNode
{
    PanelNodeVtbl* vtbl;
    u8 m_pad08[0x2E8];
    s32 m_nActive;      // +0x2F0
    u8 m_pad2F4[0x2C];
    PanelSub* m_pSub;   // +0x320
    u8 m_pad328[0x08];
    PanelNode* m_pNext; // +0x330
};

struct LazyInner
{
    u8 m_pad00[0x30];
    s32 m_nMinCount; // +0x30
    u8 m_pad34[0x04];
    void* m_pData;   // +0x38
};

struct LazyObjVtbl
{
    u8 m_pad00[0x70];
    LazyInner* (*GetInner)(void* self);
};

struct LazySubVtbl
{
    u8 m_pad00[0x18];
    void (*Init)(void* self);
};

struct LazySub
{
    LazySubVtbl* vtbl;
};

struct LazyObj
{
    LazyObjVtbl* vtbl;
    u8 m_pad08[0x10];
    LazySub m_sub; // +0x18
};

struct ModelFxMgr
{
    u8 m_pad00[0x40];
    void* m_pGroup; // +0x40
};

struct ProxyData
{
    u8 m_pad00[0x00];
};

struct ProxyNodeVtbl
{
    u8 m_pad00[0x30];
    ProxyData* (*GetData)(void* self);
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

struct KeyValNode
{
    u8 m_pad00[0x30];
    KeyValNode* m_pNext;  // +0x30
    KeyValNode* m_pChild; // +0x38
    void* m_pCached;      // +0x40
};

struct TableHolder
{
    u8 m_pad00[0xA18];
    s32* m_pIndices; // +0xA18
};

struct KeyValVtbl
{
    u8 m_pad00[0x170];
    const char* (*GetName)(void* self);
};

struct KeyValObj
{
    KeyValVtbl* vtbl;
};

struct KeyValRootVtbl
{
    u8 m_pad00[0x58];
    KeyValObj* (*GetRoot)(void* self);
};

struct KeyValRoot
{
    KeyValRootVtbl* vtbl;
};

struct KButton
{
    u8 m_pad00[0x08];
    s32 m_nState; // +0x08
};

struct CloseCaption
{
    u8 m_pad00[0x2E0];
    u8 m_sub2E0[0x98];
    u8 m_bIsTimeshift; // +0x378
    u8 m_bInitialized; // +0x379
};

struct SoundEnt
{
    u8 m_pad00[0x9F8];
    u8 m_bReady; // +0x9F8
    u8 m_bDone;  // +0x9F9
    u8 m_pad9FA[6];
    u64 m_nKey;  // +0xA00
};
} // namespace ClientEntityHelpersD

using namespace ClientEntityHelpersD;

extern "C" EntInfoAlt g_EntInfo_141F33F50[];
extern "C" EngineClient* g_pEngineClient_14CE15040;
extern "C" u8 g_StringPool_1647148A8[];
extern "C" Sampler* g_pSampler_14CE15020;
extern "C" WeaponCmdMgr g_WeaponCmdMgr_1422D0710;
extern "C" ConVar* g_pPlayerModeConVar_1422D04F8;
extern "C" u32 g_PlayerStateOff_1423880E0;
extern "C" PanelNode* g_pPanelHead_14CE15190;
extern "C" void* g_pModelFxGroup_14CE15130;
extern "C" ModelFxMgr* g_pModelFxMgr_14CE15058;
extern "C" KeyValRoot* g_pKeyValRoot_167F508D8;
extern "C" u32 g_hLocalPlayer_14172E9CC;

extern "C" void ChildEnt_Update_14061F1A0(ChildEnt* self, void* a2, void* a3);
extern "C" void LazyCache_Init_1407CA870(LazyCacheEnt* self);
extern "C" void LazyCache_Dispatch_140B405D0(s32 a1, void* cb, void* cache, s32 idx, u8 f1, void* f2, s32 f3, s32 f4);
extern "C" void LazyCache_Noop_1405A9A30();
extern "C" void LazyCache_ApplyWeight_1405FA340(LazyCacheEnt* self, void* cache, s32 slot, float weight);
extern "C" const char* StringPool_Alloc_1407A1BF0(void* pool, const char* s);
extern "C" void StringPool_Free_1407A1D70(void* pool, const char* s);
extern "C" CachePool* CachePool_Get_14072C760();
extern "C" void Action_Base_140623780(PlayerEnt* self);
extern "C" s32 Str_ToInt_1411ADD80(const char* s);
extern "C" void LazyInner_Init_140908F50(LazyInner* inner);
extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" void Proxy_SetValue_1406E7A50(void* self, float val);
extern "C" void* Proxy_Lookup_14073CC10(ProxyData* data);
extern "C" float Proxy_EvalHeat_140A60C70(void* item);
extern "C" void* KeyValues_FindKey_1404744E0(KeyValNode* node, const char* name, bool create);
extern "C" void KeyVal_Set_140487680(KeyValObj* obj, const char* key, const char* val);
extern "C" void* Ent_GetRoot_1407DBCC0(void* ent);
extern "C" void CloseCaption_CreateFonts_1406F8310(CloseCaption* self);
extern "C" void CloseCaption_InitSub_14070AD40(void* sub);
extern "C" const char* Str_StrStr_14047C870(const char* haystack, const char* needle);
extern "C" bool Ent_QueryInt_14088B460(void* ent, s32 a2, s32* outVal);
extern "C" void SoundEnt_Start_14095B860(u64 key);
extern "C" void SoundEnt_Base_14061B960(SoundEnt* self, s32 mode, float a3, float a4);

static inline void* ResolveEHandle(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    EntInfo* slot = reinterpret_cast<EntInfo*>(reinterpret_cast<u8*>(g_EntInfo_141F33F50) + 8) + (h & 0xFFFF);
    if (slot->m_nSerial == (h >> 16))
        return slot->m_pEntity;
    return nullptr;
}

// @decomp va=0x14061cf90 symbol=ChildEnt_TryUpdate_14061CF90 status=cleaned name=sub_14061cf90 subsys=client_entities
extern "C" DECOMP_NOINLINE void ChildEnt_TryUpdate_14061CF90(ChildEnt* self, bool force)
{
    if (!force && self->m_bFlag && self->vtbl->GetParent(self) && self->vtbl->GetParent(self)[0x100C])
        return;
    if (!self->vtbl->IsBlocked(self))
        ChildEnt_Update_14061F1A0(self, &self->m_sub108, self->m_pOwner + 0x10);
}

// @decomp va=0x140672090 symbol=Ent_GetLocalResult_140672090 status=cleaned name=sub_140672090 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Ent_GetLocalResult_140672090()
{
    s32 idx = g_pEngineClient_14CE15040->vtbl->GetLocalPlayer(g_pEngineClient_14CE15040, 0);
    if (idx == 0)
        return nullptr;
    EntityObj* ent;
    if (idx <= -2)
        ent = g_EntInfo_141F33F50[0x3FFE - idx].m_pEntity;
    else if (idx >= 0)
        ent = g_EntInfo_141F33F50[idx].m_pEntity;
    else
        return nullptr;
    if (ent)
        return ent->vtbl->GetResult(ent);
    return nullptr;
}

// @decomp va=0x1405fa240 symbol=LazyCache_Dispatch_1405FA240 status=cleaned name=sub_1405fa240 subsys=client_entities
extern "C" DECOMP_NOINLINE void LazyCache_Dispatch_1405FA240(LazyCacheEnt* self, s32 idx)
{
    if (!self->m_pCache && self->m_sub.vtbl->GetData(&self->m_sub))
        LazyCache_Init_1407CA870(self);
    LazyCache_Dispatch_140B405D0(0, reinterpret_cast<void*>(LazyCache_Noop_1405A9A30), self->m_pCache, idx, 0, nullptr, 0, -1);
}

// @decomp va=0x140670690 symbol=C_Player_vfunc109_140670690 status=cleaned name=C_Player::vfunc_109 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_Player_vfunc109_140670690(LazyCacheEnt* self)
{
    s32 slot = self->m_nSlot;
    if (slot < 0)
        return;
    float weight = self->m_flWeight;
    if (!self->m_pCache && self->m_sub.vtbl->GetData(&self->m_sub))
        LazyCache_Init_1407CA870(self);
    LazyCache_ApplyWeight_1405FA340(self, self->m_pCache, slot, weight);
}

// @decomp va=0x14071c3c0 symbol=StringPool_Replace_14071C3C0 status=cleaned name=sub_14071c3c0 subsys=client_entities
extern "C" DECOMP_NOINLINE void StringPool_Replace_14071C3C0(const char** dst, const char* src)
{
    const char* newStr;
    if (src[0] == '\0')
        newStr = "";
    else
    {
        const char* res = StringPool_Alloc_1407A1BF0(g_StringPool_1647148A8, src);
        newStr = res ? res : "!!! OUT OF STRING MEM !!!";
    }
    const char* oldStr = *dst;
    if (static_cast<size_t>(oldStr - "!!! OUT OF STRING MEM !!!") >= 0x1A)
        StringPool_Free_1407A1D70(g_StringPool_1647148A8, oldStr);
    *dst = newStr;
}

// @decomp va=0x1406bd9b0 symbol=Sampler_SampleVec3_1406BD9B0 status=cleaned name=sub_1406bd9b0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Sampler_SampleVec3_1406BD9B0(Vec3* out, float a, float b)
{
    float x = g_pSampler_14CE15020->vtbl->Sample(g_pSampler_14CE15020, a, b);
    Sampler* s = g_pSampler_14CE15020;
    out->x = x;
    float y = s->vtbl->Sample(s, a, b);
    s = g_pSampler_14CE15020;
    out->y = y;
    out->z = s->vtbl->Sample(s, a, b);
}

// @decomp va=0x140732930 symbol=CachePool_FlushAll_140732930 status=cleaned name=sub_140732930 subsys=client_entities
extern "C" DECOMP_NOINLINE void CachePool_FlushAll_140732930()
{
    CachePool* pool = CachePool_Get_14072C760();
    for (u16 idx = pool->m_nHead; idx != 0xFFFF; idx = pool->m_pPool[idx].m_nNext)
    {
        CacheNodeObj* obj = pool->m_pPool[idx].m_pNode->m_pObj;
        obj->vtbl->Flush(obj);
    }
}

// @decomp va=0x140670700 symbol=C_Player_vfunc61_140670700 status=cleaned name=C_Player::vfunc_61 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_Player_vfunc61_140670700(PlayerEnt* self)
{
    Action_Base_140623780(self);
    if (self && self->vtbl->IsLocal(self) && self->m_bActive)
    {
        g_WeaponCmdMgr_1422D0710.vtbl->SetMode(&g_WeaponCmdMgr_1422D0710, 1);
        g_WeaponCmdMgr_1422D0710.vtbl->Reset(&g_WeaponCmdMgr_1422D0710, 0);
    }
}

// @decomp va=0x140624530 symbol=FlagObj_DispatchEnt_140624530 status=cleaned name=sub_140624530 subsys=client_entities
extern "C" DECOMP_NOINLINE void FlagObj_DispatchEnt_140624530(CmdArgs* self)
{
    if (self->m_nArgc < 2)
        return;
    s32 idx = Str_ToInt_1411ADD80(self->m_pArg);
    EntityObj* ent;
    if (idx <= -2)
        ent = g_EntInfo_141F33F50[0x3FFE - idx].m_pEntity;
    else if (idx >= 0)
        ent = g_EntInfo_141F33F50[idx].m_pEntity;
    else
        return;
    if (!ent)
        return;
    Outer410* outer = reinterpret_cast<Outer410*>(ent->vtbl->GetResult(ent));
    if (outer)
        outer->vtbl->Action450(outer);
}

// @decomp va=0x140703a00 symbol=Player_CheckMode_140703A00 status=cleaned name=sub_140703a00 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Player_CheckMode_140703A00(PlayerEnt* self)
{
    if (self->m_bBlocked)
        return false;
    switch (g_pPlayerModeConVar_1422D04F8->m_nValue)
    {
    case 1:
        return true;
    case 2:
    {
        s32 state = *reinterpret_cast<s32*>(self->m_pNetData + g_PlayerStateOff_1423880E0);
        return (state != 1 && state != 3);
    }
    case 3:
    {
        s32 state = *reinterpret_cast<s32*>(self->m_pNetData + g_PlayerStateOff_1423880E0);
        return (state == 1 || state == 3);
    }
    default:
        return false;
    }
}

// @decomp va=0x1406f4ce0 symbol=Panel_HasReady_1406F4CE0 status=cleaned name=sub_1406f4ce0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Panel_HasReady_1406F4CE0()
{
    for (PanelNode* node = g_pPanelHead_14CE15190; node; node = node->m_pNext)
    {
        if (node->vtbl->IsMatch(node))
            return node->m_nActive && node->m_pSub->m_pCheck->vtbl->IsReady(node->m_pSub->m_pCheck);
    }
    return false;
}

// @decomp va=0x140716fb0 symbol=CPrediction_FindNonWorldTimeEntitiesForEntity_140716FB0 status=cleaned name=CPrediction::FindNonWorldTimeEntitiesForEntity subsys=client_entities
extern "C" DECOMP_NOINLINE void CPrediction_FindNonWorldTimeEntitiesForEntity_140716FB0(void* self, s32 idx)
{
    EntityObj* ent;
    if (idx <= -2)
        ent = g_EntInfo_141F33F50[0x3FFE - idx].m_pEntity;
    else if (idx >= 0)
        ent = g_EntInfo_141F33F50[idx].m_pEntity;
    else
        return;
    if (!ent)
        return;
    Outer410* outer = reinterpret_cast<Outer410*>(ent->vtbl->GetResult(ent));
    if (outer)
        outer->vtbl->FindNonWorld(outer);
}

// @decomp va=0x1406226d0 symbol=LazyObj_GetMinCount_1406226D0 status=cleaned name=sub_1406226d0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 LazyObj_GetMinCount_1406226D0(LazyObj* self)
{
    LazyInner* inner = self->vtbl->GetInner(self);
    if (inner && !inner->m_pData)
    {
        self->m_sub.vtbl->Init(&self->m_sub);
        if (!inner->m_pData)
            LazyInner_Init_140908F50(inner);
    }
    s32 count = self->vtbl->GetInner(self)->m_nMinCount;
    return (count > 4) ? count : 4;
}

// @decomp va=0x1406eba20 symbol=ModelFxGroup_Bind_1406EBA20 status=cleaned name=sub_1406eba20 subsys=client_entities
extern "C" DECOMP_NOINLINE void ModelFxGroup_Bind_1406EBA20()
{
    void* group = g_pModelFxGroup_14CE15130;
    if (!group)
    {
        Warning_1408DDB70("Model fx group not set");
        return;
    }
    ModelFxMgr* mgr = g_pModelFxMgr_14CE15058;
    if (mgr->m_pGroup && mgr->m_pGroup != group)
    {
        Warning_1408DDB70("ModelFX_AddTagBreakFX: only one group should have body group fx.");
        group = g_pModelFxGroup_14CE15130;
        mgr = g_pModelFxMgr_14CE15058;
    }
    mgr->m_pGroup = group;
}

// @decomp va=0x14073d6a0 symbol=LSTARHeatFractionProxy_vfunc1_14073D6A0 status=cleaned name=LSTARHeatFractionProxy::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void LSTARHeatFractionProxy_vfunc1_14073D6A0(void* self, ProxyArg* arg)
{
    if (!arg)
    {
        Proxy_SetValue_1406E7A50(self, 0.0f);
        return;
    }
    ProxyNode* node = arg->vtbl->GetNode(arg);
    void* item = Proxy_Lookup_14073CC10(node->vtbl->GetData(node));
    if (!item)
    {
        Proxy_SetValue_1406E7A50(self, 0.0f);
        return;
    }
    Proxy_SetValue_1406E7A50(self, Proxy_EvalHeat_140A60C70(item));
}

// @decomp va=0x14072c260 symbol=KeyVal_CacheRecursive_14072C260 status=cleaned name=sub_14072c260 subsys=client_entities
extern "C" DECOMP_NOINLINE void KeyVal_CacheRecursive_14072C260(KeyValNode* node, const char* name)
{
    void* found = KeyValues_FindKey_1404744E0(node, name, false);
    if (found)
        node->m_pCached = found;
    if (!node)
        return;
    for (KeyValNode* child = node->m_pChild; child; child = child->m_pNext)
    {
        if (child->m_pChild)
            KeyVal_CacheRecursive_14072C260(child, name);
    }
}

// @decomp va=0x1406ce190 symbol=TableHolder_GetEntOuter_1406CE190 status=cleaned name=sub_1406ce190 subsys=client_entities
extern "C" DECOMP_NOINLINE void* TableHolder_GetEntOuter_1406CE190(TableHolder* self, s32 slot)
{
    s32 idx = self->m_pIndices[slot];
    EntityObj* ent;
    if (idx <= -2)
        ent = g_EntInfo_141F33F50[0x3FFE - idx].m_pEntity;
    else if (idx >= 0)
        ent = g_EntInfo_141F33F50[idx].m_pEntity;
    else
        return nullptr;
    if (ent)
        return ent->vtbl->GetResult(ent);
    return nullptr;
}

// @decomp va=0x1406f18a0 symbol=KeyVal_SetFromCmd_1406F18A0 status=cleaned name=sub_1406f18a0 subsys=client_entities
extern "C" DECOMP_NOINLINE void KeyVal_SetFromCmd_1406F18A0(CmdArgs* args)
{
    if (args->m_nArgc != 2)
        return;
    const char* val = args->m_pArg;
    KeyValObj* obj = g_pKeyValRoot_167F508D8->vtbl->GetRoot(g_pKeyValRoot_167F508D8);
    KeyVal_Set_140487680(obj, obj->vtbl->GetName(obj), val);
}

// @decomp va=0x140702020 symbol=CInput_KeyState_140702020 status=cleaned name=CInput::KeyState subsys=client_entities
extern "C" DECOMP_NOINLINE float CInput_KeyState_140702020(void* self, KButton* key)
{
    s32 state = key->m_nState;
    s32 impulseDown = (state >> 2) & 1;
    s32 down = state & 1;
    key->m_nState = down;
    if (state & 2)
        return static_cast<float>(impulseDown) * 0.25f + static_cast<float>(down) * 0.5f;
    if (!impulseDown && down)
        return 1.0f;
    return 0.0f;
}

// @decomp va=0x14071c030 symbol=Ent_IsLocalRoot_14071C030 status=cleaned name=sub_14071c030 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Ent_IsLocalRoot_14071C030(void* ent)
{
    void* local = ResolveEHandle(g_hLocalPlayer_14172E9CC);
    return ent && Ent_GetRoot_1407DBCC0(ent) == local;
}

// @decomp va=0x1406f6610 symbol=CHudCloseCaption_vfunc4_1406F6610 status=cleaned name=CHudCloseCaption::vfunc_4 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHudCloseCaption_vfunc4_1406F6610(CloseCaption* self)
{
    CloseCaption_CreateFonts_1406F8310(self);
    CloseCaption_InitSub_14070AD40(self->m_sub2E0);
    EngineClient* engine = g_pEngineClient_14CE15040;
    self->m_bInitialized = 1;
    const char* mapName = engine->vtbl->GetMapName(engine);
    self->m_bIsTimeshift = (Str_StrStr_14047C870(mapName, "sp_timeshift") != nullptr);
}

// @decomp va=0x14071bc60 symbol=LocalEnt_QueryIntOrZero_14071BC60 status=cleaned name=sub_14071bc60 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 LocalEnt_QueryIntOrZero_14071BC60(void* unused, s32 key)
{
    void* local = ResolveEHandle(g_hLocalPlayer_14172E9CC);
    s32 outVal;
    if (Ent_QueryInt_14088B460(local, key, &outVal))
        return outVal;
    return 0;
}

// @decomp va=0x140905900 symbol=Player_GetIntRatio_140905900 status=cleaned name=sub_140905900 subsys=client_entities
extern "C" DECOMP_NOINLINE float Player_GetIntRatio_140905900(PlayerEnt* self)
{
    PlayerState* state = self->vtbl->GetAltState(self);
    float num = static_cast<float>(!state ? self->m_nNum : state->m_nNum);
    PlayerState* state2 = self->vtbl->GetAltState(self);
    float den = static_cast<float>(!state2 ? self->m_nDen : state2->m_nDen);
    if (den > 0.001f)
        return num / den;
    return 0.0f;
}

// @decomp va=0x14062b350 symbol=LazyEnt_SetGroupIndex_14062B350 status=cleaned name=sub_14062b350 subsys=client_entities
extern "C" DECOMP_NOINLINE void LazyEnt_SetGroupIndex_14062B350(LazyCacheEnt* self, s32 idx)
{
    s32 grp = self->m_nGroup;
    if (grp < 0)
        return;
    if (!self->m_pCache && self->m_sub.vtbl->GetData(&self->m_sub))
        LazyCache_Init_1407CA870(self);
    if (idx < 0)
        return;
    u8* hdr = reinterpret_cast<u8*>(self->m_pCache->m_pHdr);
    u8* tbl = hdr + self->m_pCache->m_pHdr->m_nTableOffB;
    if (idx < *reinterpret_cast<s32*>(tbl + static_cast<s64>(grp) * 16 + 4))
        self->m_nGroupIndex = idx;
}

// @decomp va=0x1406cab10 symbol=C_ImportantOnEntSound_vfunc9_1406CAB10 status=cleaned name=C_ImportantOnEntSound::vfunc_9 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_ImportantOnEntSound_vfunc9_1406CAB10(SoundEnt* self, s32 mode, float a3, float a4)
{
    if (mode == 2 && self->m_bReady && !self->m_bDone && self->m_nKey != 0x11CB22CB33CB4402ULL)
    {
        SoundEnt_Start_14095B860(self->m_nKey);
        self->m_bDone = 1;
    }
    SoundEnt_Base_14061B960(self, mode, a3, a4);
}
