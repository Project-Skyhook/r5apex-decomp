// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include "vscript/native_calls.h"
#include <stdarg.h>
#include <intrin.h>
#include "vscript/script_numeric.h"
#include <emmintrin.h>
#include <string.h>
#include <xmmintrin.h>
#include <stdio.h>

// --- Merged from c_client_ops_28.cpp ---
namespace ag_u0 {
// Returns sequence activity ID from an entity's studio header.

namespace Shared5FA690Impl
{
struct StudioHdrInner
{
    u8 m_pad00[0xC0];
    s32 m_nSeqCount; // +0xC0
};

struct StudioHdrExt
{
    u8 m_pad00[0x20];
    s32 m_nSeqCount; // +0x20
};

struct CStudioHdr
{
    u8 m_pad00[0x08];
    StudioHdrInner* m_pInner; // +0x08
    StudioHdrExt* m_pExt;     // +0x10
};

struct IClientModelVtbl
{
    u8 m_pad00[0x58];
    void* (*GetModel)(void* self);
};

struct IClientModel
{
    IClientModelVtbl* vtbl;
};

struct C_BaseEntity
{
    u8 m_pad00[0x10];
    IClientModel* m_pModel; // +0x10
    u8 m_pad18[0x10C8];
    CStudioHdr* m_pHdr;     // +0x10E0
};

extern "C" void Entity_LoadStudioHdr_1407CA870(C_BaseEntity* self);
extern "C" s32 StudioHdr_GetSeqActivity_140B41C30(CStudioHdr* hdr, s32 seq, s32 flags);
} // namespace Shared5FA690Impl

using namespace Shared5FA690Impl;

// @decomp va=0x1405fa690 symbol=Entity_GetSequenceActivity_1405FA690 status=cleaned name=sub_1405fa690 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Entity_GetSequenceActivity_1405FA690(C_BaseEntity* self, s32 seq)
{
    if (seq == -1)
        return -1;

    if (!self->m_pHdr)
    {
        IClientModel* mdl = reinterpret_cast<IClientModel*>(&self->m_pModel);
        if (mdl->vtbl->GetModel(mdl))
            Entity_LoadStudioHdr_1407CA870(self);
    }

    CStudioHdr* hdr = self->m_pHdr;
    if (!hdr || seq < 0)
        return -1;

    s32 count;
    if (!hdr->m_pExt)
        count = hdr->m_pInner->m_nSeqCount;
    else
        count = hdr->m_pExt->m_nSeqCount;
    if (seq >= count)
        return -1;

    return StudioHdr_GetSeqActivity_140B41C30(hdr, seq, 0);
}
} // namespace ag_u0

// --- Merged from c_client_ops_29.cpp ---
namespace ag_u1 {
// C_CTraceFilterUse::ShouldHitEntity implementation.

namespace TraceFilterUseImpl
{
struct C_BaseEntityVtbl
{
    u8 m_pad00[0x3C8];
    bool (*ShouldIgnoreUse)(void* self);
};

struct C_BaseEntity
{
    C_BaseEntityVtbl* vtbl;
};

struct IHandleEntityVtbl
{
    u8 m_pad00[0x30];
    C_BaseEntity* (*GetBaseEntity)(void* self);
};

struct IHandleEntity
{
    IHandleEntityVtbl* vtbl;
};

struct C_CTraceFilterUse
{
    u8 m_pad00[0x10];
    void* m_pInnerFilter;  // +0x10
    void* m_pPassEntity;   // +0x18
    s32 m_nCollisionGroup; // +0x20
};

extern "C" bool BaseTraceFilter_ShouldHit_1408ADFF0(
    IHandleEntity* ent, void* inner, void* passEnt, s32 mask, s32 colGroup);
} // namespace TraceFilterUseImpl

using namespace TraceFilterUseImpl;

// @decomp va=0x1408ae0f0 symbol=TraceFilterUse_ShouldHitEntity_1408AE0F0 status=cleaned name=C_CTraceFilterUse::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE bool TraceFilterUse_ShouldHitEntity_1408AE0F0(
    C_CTraceFilterUse* self, IHandleEntity* handleEnt, s32 contentsMask)
{
    C_BaseEntity* ent = handleEnt->vtbl->GetBaseEntity(handleEnt);
    if (!ent || ent->vtbl->ShouldIgnoreUse(ent))
        return false;

    return BaseTraceFilter_ShouldHit_1408ADFF0(
        handleEnt, self->m_pInnerFilter, self->m_pPassEntity, contentsMask, self->m_nCollisionGroup);
}
} // namespace ag_u1

// --- Merged from c_client_ops_3.cpp ---
namespace ag_u2 {
// CCycleMaterialProxy::Init material proxy initialization.

namespace CycleMaterialProxy
{
struct KeyValues;

struct IMaterialVtbl
{
    u8 m_pad00[0x148];
    void (*SetMaterialVarFlag)(void* self, s32 flag, bool on);
    u8 m_pad150[0x1d0];
    s16 (*FindVar)(void* self, const char* name, void* outFound, s32 defaultType, s32 flag, void* outResult);
};

struct IMaterial
{
    IMaterialVtbl* vtbl;
};

struct CCycleMaterialProxy
{
    void* vtbl;                  // +0x00
    IMaterial* m_pMaterial;      // +0x08
    s32 m_nResultIndex;          // +0x10
    u16 m_nResultVar;            // +0x14
    bool m_bEaseIn;              // +0x16
    bool m_bEaseOut;             // +0x17
    float m_flStart;             // +0x18
    float m_flEnd;               // +0x1c
};

struct VarInfo
{
    s32 a, b, c, d, e;
};

extern "C" const char* KV_GetString_140474AE0(KeyValues* kv, const char* key, const char* defaultValue);
extern "C" s32 V_stricmp_140466D30(const char* a, const char* b);
extern "C" s32 V_atoi_14047C560(const char* str);
extern "C" float V_atof_14047C650(const char* str);
extern "C" VarInfo g_DefaultVarInfo_1415BCDF0;
} // namespace CycleMaterialProxy

using namespace CycleMaterialProxy;

// @decomp va=0x1405da0a0 symbol=CycleMaterialProxy_Init_1405DA0A0 status=cleaned name=CCycleMaterialProxy::Init subsys=client_entities
extern "C" DECOMP_NOINLINE bool CycleMaterialProxy_Init_1405DA0A0(CCycleMaterialProxy* self, IMaterial* material, KeyValues* kv)
{
    self->m_pMaterial = material;
    const char* varName = KV_GetString_140474AE0(kv, "resultVar", nullptr);
    if (!varName)
        return false;

    VarInfo info;
    info.a = 0;
    info.b = 1;
    info.c = 2;
    info.d = 3;
    info.e = 4;
    s16 varIndex = material->vtbl->FindVar(material, varName, &info, 5, 1, &self->m_nResultIndex);
    self->m_nResultVar = static_cast<u16>(varIndex);
    if (varIndex == -1)
        return false;

    if (V_stricmp_140466D30(varName, "$alpha") == 0)
        material->vtbl->SetMaterialVarFlag(material, 8, true);

    const char* easeIn = KV_GetString_140474AE0(kv, "easein", nullptr);
    if (easeIn && V_atoi_14047C560(easeIn))
        self->m_bEaseIn = true;

    const char* easeOut = KV_GetString_140474AE0(kv, "easeout", nullptr);
    if (easeOut && V_atoi_14047C560(easeOut))
        self->m_bEaseOut = true;

    const char* start = KV_GetString_140474AE0(kv, "start", nullptr);
    if (start)
        self->m_flStart = V_atof_14047C650(start);

    const char* end = KV_GetString_140474AE0(kv, "end", nullptr);
    if (end)
        self->m_flEnd = V_atof_14047C650(end);

    return true;
}
} // namespace ag_u2

// --- Merged from c_client_ops_30.cpp ---
namespace ag_u3 {
// vgui::URLButton::RequestInfo handling for GetState and GetCommand.

namespace URLButtonReqInfo
{
struct KeyValues
{
    u8 m_pad00[0x03];
    u8 m_nSymbolLow;   // +0x03
    u8 m_pad04[0x14];
    s32 m_iValue;      // +0x18
    u8 m_pad1C[0x0C];
    u8 m_nDataType;    // +0x28
    u8 m_pad29;
    u16 m_nSymbolHigh; // +0x2A
};

struct IKeyValuesSystemVtbl
{
    u8 m_pad00[0x20];
    const char* (*GetStringForSymbol)(void* self, s32 symbol);
};

struct IKeyValuesSystem
{
    IKeyValuesSystemVtbl* vtbl;
};

struct URLButtonVtbl
{
    u8 m_pad00[0x8F8];
    u8 (*GetState)(void* self);
};

struct URLButton
{
    URLButtonVtbl* vtbl;
    u8 m_pad08[0x320];
    KeyValues* m_pCommand; // +0x328
};

extern "C" IKeyValuesSystem g_KeyValuesSystem_141F105C0;
extern "C" char g_EmptyString_141324120;

extern "C" s32 V_stricmp_140466D30(const char* a, const char* b);
extern "C" KeyValues* KV_FindKey_1404744E0(KeyValues* kv, const char* name, bool create);
extern "C" const char* KV_GetString_140474AE0(KeyValues* kv, const char* key, const char* defVal);
extern "C" void KV_SetStringValue_140474FD0(KeyValues* kv, const char* val);
extern "C" bool ButtonBase_RequestInfo_1404AC490(URLButton* self, KeyValues* out);

static DECOMP_FORCEINLINE const char* GetKVName(KeyValues* kv)
{
    if (kv)
    {
        s32 sym = (static_cast<s32>(kv->m_nSymbolHigh) << 8) | kv->m_nSymbolLow;
        return g_KeyValuesSystem_141F105C0.vtbl->GetStringForSymbol(&g_KeyValuesSystem_141F105C0, sym);
    }
    return &g_EmptyString_141324120;
}
} // namespace URLButtonReqInfo

using namespace URLButtonReqInfo;

// @decomp va=0x140925e20 symbol=URLButton_RequestInfo_140925E20 status=cleaned name=vgui::URLButton::vfunc_14 subsys=client_entities
extern "C" DECOMP_NOINLINE bool URLButton_RequestInfo_140925E20(URLButton* self, KeyValues* outData)
{
    if (V_stricmp_140466D30(GetKVName(outData), "GetState") == 0)
    {
        s32 state = self->vtbl->GetState(self);
        KeyValues* key = KV_FindKey_1404744E0(outData, "state", true);
        if (key)
        {
            key->m_iValue = state;
            key->m_nDataType = 2;
        }
        return true;
    }

    if (V_stricmp_140466D30(GetKVName(outData), "GetCommand") == 0)
    {
        if (self->m_pCommand)
        {
            const char* cmd = KV_GetString_140474AE0(self->m_pCommand, "command", &g_EmptyString_141324120);
            KeyValues* key = KV_FindKey_1404744E0(outData, "command", true);
            if (key)
                KV_SetStringValue_140474FD0(key, cmd);
        }
        else
        {
            KeyValues* key = KV_FindKey_1404744E0(outData, "command", true);
            if (key)
                KV_SetStringValue_140474FD0(key, &g_EmptyString_141324120);
        }
        return true;
    }

    return ButtonBase_RequestInfo_1404AC490(self, outData);
}
} // namespace ag_u3

// --- Merged from c_client_ops_31.cpp ---
namespace ag_u4 {
// VControlsListPanel::OnMousePressed forwarding.

namespace VControls110Impl
{
struct ChildVtbl
{
    u8 m_pad00[0x370];
    void (*OnMousePressed)(void* self, s32 code);
};

struct Child
{
    ChildVtbl* vtbl;
};

struct VControlsListPanelVtbl
{
    u8 m_pad00[0x170];
    Child* (*GetChild)(void* self);
    u8 m_pad178[0x6E8];
    void (*StartCapture)(void* self);
    u8 m_pad868[0xB0];
    bool (*IsCapturing)(void* self);
};

struct VControlsListPanel
{
    VControlsListPanelVtbl* vtbl;
    u8 m_pad08[0x36B];
    u8 m_bAllowCapture; // +0x373
};
} // namespace VControls110Impl

using namespace VControls110Impl;

// @decomp va=0x140926830 symbol=VControlsListPanel_OnMousePressed_140926830 status=cleaned name=VControlsListPanel::vfunc_110 subsys=client_entities
extern "C" DECOMP_NOINLINE void VControlsListPanel_OnMousePressed_140926830(VControlsListPanel* self, s32 code)
{
    if (self->vtbl->IsCapturing(self))
    {
        if (self->vtbl->GetChild(self))
        {
            Child* child = self->vtbl->GetChild(self);
            child->vtbl->OnMousePressed(child, code);
        }
    }
    else if (self->m_bAllowCapture)
    {
        self->vtbl->StartCapture(self);
    }
}
} // namespace ag_u4

// --- Merged from c_client_ops_32.cpp ---
namespace ag_u5 {
// C_BaseViewModel::vfunc_6 updates model state and toggles render flag for activity 0x1C4.

namespace ViewModel6Impl
{
struct ModelSlot
{
    u32 m_nFlags; // +0x00
    u32 m_pad04;
    u64 m_pad08;
};

struct IRenderMgrVtbl
{
    u8 m_pad00[0xF8];
    void (*SetFlag)(void* self, bool enabled);
};

struct IRenderMgr
{
    IRenderMgrVtbl* vtbl;
};

struct ViewModel
{
    u8 m_pad00[0x72A];
    u16 m_nSlotIdx;   // +0x72A
    u8 m_pad72C[0x3C];
    u8 m_bDirty;      // +0x768
    u8 m_pad769[0x7AB];
    s32 m_nSequence;  // +0xF14
};

extern "C" ModelSlot g_ModelSlots_1643F2B60[];
extern "C" IRenderMgr* g_pRenderMgr_14D4138F0;
extern "C" void Entity_PreSetSequence_140629B70(void* base, s32 seq);
extern "C" s32 Entity_GetSequenceActivity_1405FA690(void* base, s32 seq);
extern "C" void BaseEntity_Vfunc6_1405F81D0(ViewModel* self, s32 seq);
} // namespace ViewModel6Impl

using namespace ViewModel6Impl;

// @decomp va=0x140628de0 symbol=ViewModel_Vfunc6_140628DE0 status=cleaned name=C_BaseViewModel::vfunc_6 subsys=client_entities
extern "C" DECOMP_NOINLINE void ViewModel_Vfunc6_140628DE0(ViewModel* self, s32 seq)
{
    void* base = reinterpret_cast<u8*>(self) - 0x18;
    Entity_PreSetSequence_140629B70(base, seq);
    s32 curSeq = self->m_nSequence;
    if (seq == 1)
        g_ModelSlots_1643F2B60[self->m_nSlotIdx].m_nFlags |= 0x200u;

    self->m_bDirty = 1;
    s32 act = Entity_GetSequenceActivity_1405FA690(base, curSeq);
    if (act == 0x1C4)
        g_pRenderMgr_14D4138F0->vtbl->SetFlag(g_pRenderMgr_14D4138F0, false);
    else
        g_pRenderMgr_14D4138F0->vtbl->SetFlag(g_pRenderMgr_14D4138F0, true);
    BaseEntity_Vfunc6_1405F81D0(self, seq);
}
} // namespace ag_u5

// --- Merged from c_client_ops_33.cpp ---
namespace ag_u6 {
// Client entity accessors, lifecycle helpers, mover queries, and handle checks.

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
} // namespace ag_u6

// --- Merged from c_client_ops_34.cpp ---
namespace ag_u7 {
// Client entity helpers for lazy caches, entity handle lookups, input, and HUD panels.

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
extern "C" EngineClient* g_pEngineClient_14D415040;
extern "C" u8 g_StringPool_1647148A8[];
extern "C" Sampler* g_pSampler_14D415020;
extern "C" WeaponCmdMgr g_WeaponCmdMgr_1422D0710;
extern "C" ConVar* g_pPlayerModeConVar_1422D04F8;
extern "C" u32 g_PlayerStateOff_1423880E0;
extern "C" PanelNode* g_pPanelHead_14D415190;
extern "C" void* g_pModelFxGroup_14D415130;
extern "C" ModelFxMgr* g_pModelFxMgr_14D415058;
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
    s32 idx = g_pEngineClient_14D415040->vtbl->GetLocalPlayer(g_pEngineClient_14D415040, 0);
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
    float x = g_pSampler_14D415020->vtbl->Sample(g_pSampler_14D415020, a, b);
    Sampler* s = g_pSampler_14D415020;
    out->x = x;
    float y = s->vtbl->Sample(s, a, b);
    s = g_pSampler_14D415020;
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
    for (PanelNode* node = g_pPanelHead_14D415190; node; node = node->m_pNext)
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
    void* group = g_pModelFxGroup_14D415130;
    if (!group)
    {
        Warning_1408DDB70("Model fx group not set");
        return;
    }
    ModelFxMgr* mgr = g_pModelFxMgr_14D415058;
    if (mgr->m_pGroup && mgr->m_pGroup != group)
    {
        Warning_1408DDB70("ModelFX_AddTagBreakFX: only one group should have body group fx.");
        group = g_pModelFxGroup_14D415130;
        mgr = g_pModelFxMgr_14D415058;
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
    EngineClient* engine = g_pEngineClient_14D415040;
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
} // namespace ag_u7

// --- Merged from c_client_ops_35.cpp ---
namespace ag_u8 {
// Small client entity helpers, virtual thunks, and property accessors.

namespace ClientEntitySmallD
{
struct EntInfo
{
    void* m_pEntity; // +0x00
    u32 m_nSerial;   // +0x08
    u8 m_pad0C[0x14];
};

struct GlobalVarsBase
{
    u8 m_pad00[0x10];
    float curtime;    // +0x10
    u8 m_pad14[0x20];
    s32 maxClients;   // +0x34
    u8 m_pad38[0x04];
    s32 m_nGameState; // +0x3C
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

struct Vec4
{
    float x, y, z, w;
};

struct ScrubReader
{
    u8 m_pad00[0x04];
    s32 m_nState;       // +0x04
    u8 m_pad08[0x410];
    const char* m_pArg; // +0x418
};

struct SpotlightVtbl
{
    u8 m_pad00[0x3A0];
    void (*SetIntensity)(void* self, float value);
};

struct SpotlightOwner
{
    SpotlightVtbl* vtbl;
    u8 m_pad08[0x10];
};

struct EntryIndexHolder
{
    u8 m_pad00[0x38];
    s32 m_nIndex; // +0x38
};

struct PhysTargetVtbl
{
    u8 m_pad00[0x10];
    bool (*IsEnabled)(void* self);
    u8 m_pad18[0xB8];
    float (*GetValue)(void* self);
};

struct PhysTarget
{
    PhysTargetVtbl* vtbl;
};

struct PhysPropOuter
{
    PhysTarget* m_pTarget; // +0x00
    u8 m_pad08[0xB88];
};

struct MaskBlock
{
    u8 m_pad00[0x30];
    u32 m_nMask; // +0x30
};

struct MaskHolder
{
    u8 m_pad00[0x2CC0];
    MaskBlock m_defaultBlock; // +0x2CC0
    u8 m_pad2CF4[0x25C];
    MaskBlock* m_pOverride;   // +0x2F50
};

struct ViewmodelAttach
{
    u8 m_pad00[0x3EC];
    u32 m_fFlags; // +0x3EC
};

struct ProxyData
{
    u8 m_pad00[0x3CC];
    float m_flScale; // +0x3CC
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

struct EntityBaseVtbl
{
    u8 m_pad00[0x30];
    void* (*GetOuter)(void* self);
    u8 m_pad38[0x518];
    void* (*GetSub)(void* self);
};

struct EntityBase
{
    EntityBaseVtbl* vtbl;
};

struct PlayerVtbl
{
    u8 m_pad00[0x598];
    bool (*CheckActive)(void* self);
};

struct PlayerEnt
{
    PlayerVtbl* vtbl;
    u8 m_pad08[0x1A2C];
    s32 m_nSlot; // +0x1A34
};

struct SlotInfo
{
    u8 m_pad00[0xF8C];
    s32 m_nMode;     // +0xF8C
    u8 m_padF90[0xB38];
};

struct StatueProp
{
    u8 m_pad00[0x12F8];
    u8 m_bStateA;   // +0x12F8
    u8 m_pad12F9[0x0B];
    u8 m_bStateB;   // +0x1304
};

struct CachedOriginEnt
{
    u8 m_pad00[0x40C0];
    u8 m_bValid;     // +0x40C0
    u8 m_pad40C1[0x03];
    s32 m_origin[3]; // +0x40C4
};

struct SpecInfo
{
    void* m_pad00;   // +0x00
    void* m_pTarget; // +0x08
    u8 m_pad10[0x168];
    s32 m_nState;    // +0x178
    u8 m_pad17C[0x83];
    u8 m_bActive;    // +0x1FF
};

struct EngineVtbl
{
    u8 m_pad00[0x80];
    bool (*IsModelResident)(void* self, u16 handle);
    u8 m_pad88[0x40];
    void (*RemoveEntry)(void*, s32 index, s32 flags);
    u8 m_padD0[0xC88];
    SpecInfo* (*GetSpecInfo)(void* self);
};

struct EngineClient
{
    EngineVtbl* vtbl;
};

struct SpecOwner
{
    u8 m_pad00[0x2220];
    void* m_pTarget; // +0x2220
};

struct BoundsBox
{
    Vec3 m_vecMins; // +0x00
    Vec3 m_vecMaxs; // +0x0C
    u8 m_pad18[0x58];
    u32 m_nFlags;   // +0x70
};

struct FlagTreeNode
{
    u8 m_pad00[0xE4];
    u32 m_fFlags;                // +0xE4
    u8 m_padE8[0x80];
    FlagTreeNode* m_pNext;       // +0x168
    u8 m_pad170[0x30];
    FlagTreeNode* m_pFirstChild; // +0x1A0
};
} // namespace ClientEntitySmallD

using namespace ClientEntitySmallD;

extern "C" EntInfo g_EntInfo_141F33F58[];
extern "C" GlobalVarsBase* g_pGlobals_14171F448;
extern "C" EngineClient* g_pEngineClient_14D415040;
extern "C" EngineClient* g_ModelCache_14D40B328;
extern "C" SlotInfo* g_pSlotTable_16570C5C0;
extern "C" ConVar* g_pStatueConVar_141F334B8;
extern "C" void* g_pEntryTable_14D414740;
extern "C" s32 g_nBoundsMode_14232F64C;
extern "C" void (*g_pPreResetFn_14C1DF330)();

extern "C" void Scrub_OpenFile_140645470(const char* name);
extern "C" const char* EntryTable_GetName_14068DB80(void* table, s32 index);
extern "C" u8 Proxy_CheckKey_1406E7860(void* self, void* a2, void* a3, s32 mode);
extern "C" void ResetSub_1403BA670();
extern "C" void ResetMain_1405C7F10();
extern "C" void Ent_RefreshA_1407203A0(u8 flag);
extern "C" void Ent_RefreshB_140720100(u8 flag);
extern "C" s32 ViewmodelAttach_Eval_1405F0A60(ViewmodelAttach* self);
extern "C" float Proxy_GetRand_1406E76A0(void* ctx);
extern "C" void Proxy_SetValue_1406E7A50(void* self, float val);
extern "C" void StatueProp_GetBase_1405F1470(StatueProp* self);
extern "C" const s32* Ent_GetOrigin_14085F010(CachedOriginEnt* self);
extern "C" void Dropship_Base_1406085D0(void* self);
extern "C" void Ent_SetState_14089E300(void* self, bool a2, s32 a3);
extern "C" void Bounds_Draw_1406E8070(const Vec3* mins, const Vec3* maxs, u32 flags);
extern "C" u16 Model_FindByName_140771020(const char* funcName, const char* name);

// @decomp va=0x140912250 symbol=Vec4_CopyFromVec3_140912250 status=cleaned name=sub_140912250 subsys=client_entities
extern "C" DECOMP_NOINLINE Vec4* Vec4_CopyFromVec3_140912250(Vec4* dst, const Vec3* src)
{
    float x = src->x;
    float z = src->z;
    float y = src->y;
    dst->x = x;
    dst->y = y;
    dst->z = z;
    dst->w = 0.0f;
    return dst;
}

// @decomp va=0x140645c40 symbol=ScrubReader_Open_140645C40 status=cleaned name=sub_140645c40 subsys=client_entities
extern "C" DECOMP_NOINLINE void ScrubReader_Open_140645C40(ScrubReader* self)
{
    if (self->m_nState <= 1)
        Scrub_OpenFile_140645470("");
    else
        Scrub_OpenFile_140645470(self->m_pArg);
}

// @decomp va=0x1406cadc0 symbol=C_SpotlightEnd_vfunc7_1406CADC0 status=cleaned name=C_SpotlightEnd::vfunc_7 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_SpotlightEnd_vfunc7_1406CADC0(void* self, s32 mode)
{
    if (mode == 1)
    {
        SpotlightOwner* owner = reinterpret_cast<SpotlightOwner*>(reinterpret_cast<u8*>(self) - 0x18);
        owner->vtbl->SetIntensity(owner, -1293.0f);
    }
}

// @decomp va=0x14083b680 symbol=StateObj_IsActive_14083B680 status=cleaned name=sub_14083b680 subsys=client_entities
extern "C" DECOMP_NOINLINE bool StateObj_IsActive_14083B680()
{
    GlobalVarsBase* globals = g_pGlobals_14171F448;
    if (globals && (globals->m_nGameState == 1 || globals->m_nGameState == 2))
        return true;
    return false;
}

// @decomp va=0x14066d600 symbol=EntryIndex_GetName_14066D600 status=cleaned name=sub_14066d600 subsys=client_entities
extern "C" DECOMP_NOINLINE const char* EntryIndex_GetName_14066D600(EntryIndexHolder* self)
{
    if (g_pEntryTable_14D414740)
        return EntryTable_GetName_14068DB80(self, self->m_nIndex);
    return "";
}

struct EntryIndexRef { EntryIndexHolder* value; };

// @decomp va=0x14067b820 symbol=EntryIndex_Remove_14067B820 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void EntryIndex_Remove_14067B820(EntryIndexRef entry)
{
    EntryIndexHolder* self = entry.value;
    g_pEngineClient_14D415040->vtbl->RemoveEntry(g_pEngineClient_14D415040, self->m_nIndex, 0);
}

// @decomp va=0x140739290 symbol=C_PhysPropClientside_vfunc1_140739290 status=cleaned name=C_PhysPropClientside::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE float C_PhysPropClientside_vfunc1_140739290(u8* self)
{
    PhysTarget* target = reinterpret_cast<PhysPropOuter*>(self - 0xB90)->m_pTarget;
    if (target)
        return target->vtbl->GetValue(target);
    return 0.0f;
}

// @decomp va=0x14086e7d0 symbol=MaskHolder_HasBit_14086E7D0 status=cleaned name=sub_14086e7d0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool MaskHolder_HasBit_14086E7D0(MaskHolder* self, u32 mask)
{
    MaskBlock* blk = self->m_pOverride ? self->m_pOverride : &self->m_defaultBlock;
    return (blk->m_nMask & mask) != 0;
}

// @decomp va=0x14073b7c0 symbol=CEntityIDLightColorProxy_vfunc0_14073B7C0 status=cleaned name=CEntityIDLightColorProxy::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CEntityIDLightColorProxy_vfunc0_14073B7C0(void* self, void* a2, void* a3)
{
    return Proxy_CheckKey_1406E7860(self, a2, a3, 3) != 0;
}

// @decomp va=0x140690d00 symbol=Client_ResetChain_140690D00 status=cleaned name=sub_140690d00 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_ResetChain_140690D00()
{
    g_pPreResetFn_14C1DF330();
    ResetSub_1403BA670();
    ResetMain_1405C7F10();
}

// @decomp va=0x140720530 symbol=Ent_RefreshAllTrue_140720530 status=cleaned name=sub_140720530 subsys=client_entities
extern "C" DECOMP_NOINLINE void Ent_RefreshAllTrue_140720530()
{
    Ent_RefreshA_1407203A0(1);
    Ent_RefreshB_140720100(1);
}

// @decomp va=0x140720550 symbol=Ent_RefreshAllFalse_140720550 status=cleaned name=sub_140720550 subsys=client_entities
extern "C" DECOMP_NOINLINE void Ent_RefreshAllFalse_140720550()
{
    Ent_RefreshA_1407203A0(0);
    Ent_RefreshB_140720100(0);
}

// @decomp va=0x1407392b0 symbol=C_PhysPropClientside_vfunc2_1407392B0 status=cleaned name=C_PhysPropClientside::vfunc_2 subsys=client_entities
extern "C" DECOMP_NOINLINE bool C_PhysPropClientside_vfunc2_1407392B0(u8* self)
{
    PhysTarget* target = reinterpret_cast<PhysPropOuter*>(self - 0xB90)->m_pTarget;
    if (target)
        return target->vtbl->IsEnabled(target);
    return true;
}

// @decomp va=0x140626b90 symbol=C_ViewmodelAttachmentModel_vfunc249_140626B90 status=cleaned name=C_ViewmodelAttachmentModel::vfunc_249 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 C_ViewmodelAttachmentModel_vfunc249_140626B90(ViewmodelAttach* self)
{
    if (self->m_fFlags & 1)
        return ViewmodelAttach_Eval_1405F0A60(self);
    return 0;
}

// @decomp va=0x14073d2c0 symbol=CEntityRandomProxy_vfunc1_14073D2C0 status=cleaned name=CEntityRandomProxy::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void CEntityRandomProxy_vfunc1_14073D2C0(u8* self, ProxyArg* arg)
{
    if (!arg)
        return;
    ProxyNode* node = arg->vtbl->GetNode(arg);
    ProxyData* data = node->vtbl->GetData(node);
    float scale = data->m_flScale;
    float r = Proxy_GetRand_1406E76A0(self + 0x20);
    Proxy_SetValue_1406E7A50(self, r * scale);
}

// @decomp va=0x1408af320 symbol=Ent_GetSubByIndex_1408AF320 status=cleaned name=sub_1408af320 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Ent_GetSubByIndex_1408AF320(s32 index)
{
    if (index < 1 || index > g_pGlobals_14171F448->maxClients)
        return nullptr;
    EntityBase* ent = reinterpret_cast<EntityBase*>(g_EntInfo_141F33F58[index].m_pEntity);
    if (!ent)
        return nullptr;
    void* outer = ent->vtbl->GetOuter(ent);
    if (outer)
        return static_cast<EntityBase*>(outer)->vtbl->GetSub(outer);
    return nullptr;
}

// @decomp va=0x1408d4d90 symbol=Player_CheckSlotMode_1408D4D90 status=cleaned name=sub_1408d4d90 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Player_CheckSlotMode_1408D4D90(PlayerEnt* self)
{
    if (self && self->vtbl->CheckActive(self))
    {
        s32 mode = g_pSlotTable_16570C5C0[self->m_nSlot].m_nMode;
        if (static_cast<u32>(mode - 9) <= 1)
            return true;
    }
    return false;
}

// @decomp va=0x1406485c0 symbol=C_StatueProp_vfunc43_1406485C0 status=cleaned name=C_StatueProp::vfunc_43 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_StatueProp_vfunc43_1406485C0(StatueProp* self)
{
    if (!reinterpret_cast<void*(*)(StatueProp*)>(StatueProp_GetBase_1405F1470)(self))
        return nullptr;
    if (self->m_bStateB != self->m_bStateA && g_pStatueConVar_141F334B8->m_nValue != 0)
        return nullptr;
    u8* ent = reinterpret_cast<u8*>(self) - 0x10;
    return ent ? (reinterpret_cast<u8*>(self) + 0x18) : nullptr;
}

// @decomp va=0x140871030 symbol=CachedOrigin_SetValid_140871030 status=cleaned name=sub_140871030 subsys=client_entities
extern "C" DECOMP_NOINLINE void CachedOrigin_SetValid_140871030(CachedOriginEnt* self, bool valid)
{
    if (self->m_bValid == static_cast<u8>(valid))
        return;
    if (valid)
    {
        self->m_bValid = 1;
        const s32* origin = Ent_GetOrigin_14085F010(self);
        self->m_origin[0] = origin[0];
        self->m_origin[1] = origin[1];
        self->m_origin[2] = origin[2];
    }
    else
    {
        self->m_bValid = 0;
    }
}

// @decomp va=0x14066d670 symbol=SpecOwner_MatchesCurrent_14066D670 status=cleaned name=sub_14066d670 subsys=client_entities
extern "C" DECOMP_NOINLINE bool SpecOwner_MatchesCurrent_14066D670(SpecOwner* self)
{
    SpecInfo* info = g_pEngineClient_14D415040->vtbl->GetSpecInfo(g_pEngineClient_14D415040);
    if (!info || !info->m_bActive || !info->m_nState)
        return false;
    return info->m_pTarget == self->m_pTarget;
}

// @decomp va=0x140625950 symbol=C_NPC_Dropship_vfunc7_140625950 status=cleaned name=C_NPC_Dropship::vfunc_7 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_NPC_Dropship_vfunc7_140625950(u8* self)
{
    Dropship_Base_1406085D0(self);
    if (self[0xA0E])
        self[0x19D1] = 0;
    u8* outer = self - 0x18;
    Ent_SetState_14089E300(outer, true, 0);
    reinterpret_cast<SpotlightOwner*>(outer)->vtbl->SetIntensity(outer, -1293.0f);
}

// @decomp va=0x1406e8390 symbol=Bounds_DrawIfAllowed_1406E8390 status=cleaned name=sub_1406e8390 subsys=client_entities
extern "C" DECOMP_NOINLINE void Bounds_DrawIfAllowed_1406E8390(const BoundsBox* box)
{
    Vec3 maxs = box->m_vecMaxs;
    Vec3 mins = box->m_vecMins;
    if (g_nBoundsMode_14232F64C <= 1)
        Bounds_Draw_1406E8070(&mins, &maxs, box->m_nFlags);
}

// @decomp va=0x1407368d0 symbol=FlagTree_ClearBits_1407368D0 status=cleaned name=sub_1407368d0 subsys=client_entities
extern "C" DECOMP_NOINLINE void FlagTree_ClearBits_1407368D0(FlagTreeNode* node, u32 bits)
{
    node->m_fFlags &= ~bits;
    for (FlagTreeNode* child = node->m_pFirstChild; child; child = child->m_pNext)
        FlagTree_ClearBits_1407368D0(child, bits);
}

// @decomp va=0x140736880 symbol=FlagTree_SetBits_140736880 status=cleaned name=sub_140736880 subsys=client_entities
extern "C" DECOMP_NOINLINE void FlagTree_SetBits_140736880(FlagTreeNode* node, u32 bits)
{
    node->m_fFlags |= bits;
    for (FlagTreeNode* child = node->m_pFirstChild; child; child = child->m_pNext)
        FlagTree_SetBits_140736880(child, bits);
}

// @decomp va=0x140771120 symbol=Model_IsResident_140771120 status=cleaned name=sub_140771120 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Model_IsResident_140771120(const char* name)
{
    u16 handle = Model_FindByName_140771020("StreamModelIsResident", name);
    if (handle != 0xFFFF && !g_ModelCache_14D40B328->vtbl->IsModelResident(g_ModelCache_14D40B328, handle))
        return false;
    return true;
}
} // namespace ag_u8

// --- Merged from c_client_ops_36.cpp ---
namespace ag_u9 {
// Wave 5 client_entities exact matches: entity lifecycle, script bridges, lists, and utilities.

// --- Section: ag_s1e_entity_batch5.cpp (4 functions) ---
namespace W5Sec_0
{
namespace ClientEntityBatch5E
{
struct EntInfo
{
    void* m_pEntity; // +0x00
    u32 m_nSerial;   // +0x08
    u8 m_pad0C[0x14];
};

struct GlobalVarsBase
{
    u8 m_pad00[0x08];
    s32 tickcount;   // +0x08
    u8 m_pad0C[0x04];
    float curtime;   // +0x10
    u8 m_pad14[0x14];
    float frametime; // +0x28
    u8 m_pad2C[0x04];
    float absframe;  // +0x30
};

struct ConVar
{
    u8 m_pad00[0x68];
    float m_fValue; // +0x68
    s32 m_nValue;   // +0x6C
};

struct Vec3
{
    float x, y, z;
};

struct Mat3x4
{
    float m[3][4];
};

struct PoseEntry
{
    u8 m_data[0x30];     // +0x00
    u8 m_pad30[0x0C];
    Vec3 m_vecVel;       // +0x3C
    s32 m_nTick;         // +0x48
    u8 m_nFlags;         // +0x4C
    u8 m_pad4D[0x03];
};

struct PoseList
{
    PoseEntry* m_pData; // +0x00
    u8 m_pad08[0x10];
    s32 m_nCount;       // +0x18
};

struct PlayerSlotEntVtbl
{
    u8 m_pad00[0x550];
    void* (*AsPlayer)(void* self);
};

struct PlayerSlotEnt
{
    PlayerSlotEntVtbl* vtbl;
    u8 m_pad08[0x16A8];
    u8 m_sub16B0[0x10]; // +0x16B0
    u8 m_pad16C0[0x1188];
    u32 m_hSlots[3];    // +0x2848
};

struct SqVMState
{
    u8 m_pad00[0x4428];
    void* m_pErrorCtx; // +0x4428
    u8 m_pad4430[0x08];
    s32 m_nHasError;   // +0x4438
};

struct SqString
{
    u8 m_pad00[0x40];
    char m_szText[1]; // +0x40
};

struct SqRefObj
{
    void** vtbl;
    s32 m_nRefCount; // +0x08
};

struct SqSlot
{
    u32 m_nType; // +0x00
    u8 m_pad04[0x04];
    union
    {
        s32 m_nVal;
        float m_flVal;
        SqRefObj* m_pRef;
    };
};

struct SqSlotVec
{
    u32 m_nType;
    float x, y, z;
};

struct SqVM
{
    u8 m_pad00[0x58];
    void* m_pArgs;        // +0x58
    SqVMState* m_pShared; // +0x60
    u8 m_pad68[0x10];
    s32 m_nTop;           // +0x78
    u8 m_pad7C[0x0C];
    SqSlot* m_pStack;     // +0x88
};

struct SqArgsAsset
{
    u8 m_pad00[0x18];
    SqString* m_pWeapon; // +0x18
    u32 m_nModsType;     // +0x20
    u8 m_pad24[0x14];
    SqString* m_pField;  // +0x38
};

struct KeyFieldResult
{
    void* m_pValue; // +0x00
    u8 m_pad08[0x06];
    u16 m_nType;    // +0x0E
};

struct SqArgs7B2
{
    u8 m_pad00[0x18];
    SqString* m_pStr; // +0x18
    u32 m_nTypeInt;   // +0x20
    u8 m_pad24[0x04];
    s32 m_nValInt;    // +0x28
    u8 m_pad2C[0x08];
    Vec3 m_v1;        // +0x34
    u8 m_pad40[0x04];
    Vec3 m_v2;        // +0x44
    u32 m_nTypeF1;    // +0x50
    u8 m_pad54[0x04];
    float m_fl1;      // +0x58
    u32 m_nTypeF2;    // +0x60
    u8 m_pad64[0x04];
    float m_fl2;      // +0x68
};

struct SqArgsStr1
{
    u8 m_pad00[0x18];
    SqString* m_pStr; // +0x18
};

struct SqArgsStr2
{
    u8 m_pad00[0x18];
    SqString* m_pStr1; // +0x18
    u8 m_pad20[0x08];
    SqString* m_pStr2; // +0x28
};

struct SqArgsNum1
{
    u8 m_pad00[0x10];
    u32 m_nType; // +0x10
    u8 m_pad14[0x04];
    float m_flVal; // +0x18
};

struct PassengerEntVtbl
{
    u8 m_pad00[0x4B8];
    bool (*IsPlayer)(void* self);
    u8 m_pad4C0[0x90];
    void* (*AsPlayer)(void* self);
};

struct PassengerEnt
{
    PassengerEntVtbl* vtbl;
};

struct VehiclePassEnt
{
    u8 m_pad00[0x1304];
    u32 m_hDriver;      // +0x1304
    u8 m_pad1308[0x04];
    u32 m_hPassengers[4]; // +0x130C
    u32 m_nPassCount;   // +0x131C
};

struct ChildCheckVtbl
{
    u8 m_pad00[0x628];
    bool (*Check628)(void* self);
};

struct ChildCheckEnt
{
    ChildCheckVtbl* vtbl;
    u8 m_pad08[0x434];
    u32 m_hOwner;   // +0x43C
    u8 m_pad440[0x3CC];
    u32 m_hChild;   // +0x80C
    u32 m_hSibling; // +0x810
};

struct ChildCheckWrap
{
    u8 m_pad00[0x08];
    ChildCheckEnt* m_pEnt; // +0x08
};

struct FlagEntVtbl
{
    u8 m_pad00[0x110];
    void* (*Func110)(void* self);
    void* (*Func118)(void* self);
    void* (*Func120)(void* self);
    u8 m_pad128[0x28];
    bool (*Func150)(void* self);
    u8 m_pad158[0x388];
    bool (*Func4E0)(void* self);
    u8 m_pad4E8[0x60];
    void* (*Func548)(void* self);
    void* (*Func550)(void* self);
    u8 m_pad558[0xB0];
    void* (*Func608)(void* self);
};

struct FlagEnt
{
    FlagEntVtbl* vtbl;
};

struct EngineVtbl
{
    u8 m_pad00[0x628];
    bool (*IsActive628)(void* self);
    u8 m_pad630[0x60];
    const char* (*GetStr690)(void* self);
    u8 m_pad698[0x100];
    bool (*IsActive798)(void* self);
    bool (*IsActive7A0)(void* self);
    bool (*IsActive7A8)(void* self);
    u8 m_pad7B0[0x38];
    bool (*IsActive7E8)(void* self);
    u8 m_pad7F0[0x08];
    bool (*IsActive7F8)(void* self);
    u8 m_pad800[0x18];
    bool (*IsActive818)(void* self);
    u8 m_pad820[0x408];
    bool (*IsActiveC28)(void* self, u64 key);
};

struct EngineClient
{
    EngineVtbl* vtbl;
};

struct Player150Vtbl
{
    u8 m_pad00[0x4B8];
    bool (*IsPlayer)(void* self);
    u8 m_pad4C0[0xD8];
    bool (*Check598)(void* self);
};

struct Player150
{
    Player150Vtbl* vtbl;
    u8 m_pad08[0x3A8A];
    u8 m_b3A92; // +0x3A92
};

struct MatVtbl
{
    u8 m_pad00[0x328];
    s16 (*FindVar)(void* self, const char* name, s32* out, void* token);
    u8 m_pad330[0x80];
    void (*SetInt)(void* self, u16 idx, s32 val);
};

struct MatObj
{
    MatVtbl* vtbl;
};

struct MatSysAVtbl
{
    u8 m_pad00[0xA8];
    void (*SetFrame)(void* self, u16 idx, float frame);
};

struct MatSysA
{
    MatSysAVtbl* vtbl;
};

struct MatSysBVtbl
{
    u8 m_pad00[0x1B0];
    void (*SetFrame)(void* self, u16 idx, float frame);
};

struct MatSysB
{
    MatSysBVtbl* vtbl;
};

struct MatHolder
{
    u16 m_nA;        // +0x00
    u16 m_nB;        // +0x02
    u8 m_pad04[0x0C];
    MatObj* m_pMats[8]; // +0x10
};

struct ModelObjVtbl
{
    u8 m_pad00[0x58];
    void* (*GetExtra)(void* self);
};

struct ModelObj
{
    ModelObjVtbl* vtbl;
};

struct ModelBase
{
    u8 m_pad00[0xB0];
    s32 m_nCount; // +0xB0
};

struct ModelData
{
    u8 m_pad00[0x08];
    ModelBase* m_pBase; // +0x08
};

struct Ent61E_SubVtbl
{
    u8 m_pad00[0x110];
    u8* (*GetOwner)(void* self);
};

struct Ent61E_Owner
{
    u8 m_pad00[0x10];
    ModelObj m_sub10; // +0x10
    u8 m_pad18[0x10C8];
    ModelData* m_pData; // +0x10E0
};

struct Ent61E
{
    Ent61E_SubVtbl* vtbl;
    u8 m_pad08[0x40];
    void* m_pModel;  // +0x48
    u8 m_pad50[0x58];
    u16 m_wA8;       // +0xA8
    u8 m_padAA[0x3D6];
    u8 m_b480;       // +0x480
    u8 m_pad481[0x03];
    u8 m_b484;       // +0x484
    u8 m_pad485[0x17];
    float m_fl49C;   // +0x49C
};

struct ModelSysVtbl
{
    u8 m_pad00[0x60];
    s32 (*GetType)(void* self, void* model);
};

struct ModelSys
{
    ModelSysVtbl* vtbl;
};

struct TeamCountVtbl
{
    u8 m_pad00[0x2C0];
    s32 (*GetTeam)(void* self);
};

struct TeamCountEnt
{
    TeamCountVtbl* vtbl;
    u8 m_pad08[0x50];
    u8 m_bFlags58;   // +0x58
    u8 m_pad59[0x6D7];
    u8 m_b730;       // +0x730
    u8 m_b731;       // +0x731
    u8 m_pad732[0x2CE];
    u32 m_hParent;   // +0xA00
};

struct Player78D_Info
{
    u8 m_pad00[0x91];
    u8 m_b91;       // +0x91
    u8 m_b92;       // +0x92
    u8 m_b93;       // +0x93
    u8 m_b94;       // +0x94
    u8 m_pad95[0x03];
    u32 m_n98;      // +0x98
    u8 m_pad9C[0x04];
    u64 m_uA0;      // +0xA0
    u64 m_uA8;      // +0xA8
    u8 m_padB0[0x30];
};

struct MemAllocVtbl
{
    u8 m_pad00[0x08];
    void* (*Alloc)(void* self, size_t size);
};

struct MemAlloc
{
    MemAllocVtbl* vtbl;
};

struct Ent66C
{
    u8 m_pad00[0x2FF5];
    u8 m_b2FF5;    // +0x2FF5
    u8 m_pad2FF6[0x02];
    float m_fl2FF8; // +0x2FF8
};

struct Ent66C_Other
{
    u8 m_pad00[0x730];
    u8 m_b730; // +0x730
};

struct UiLookupSysVtbl
{
    u8 m_pad00[0x98];
    void* (*FindByKey)(void* self, s64 key);
};

struct UiLookupSys
{
    UiLookupSysVtbl* vtbl;
};

struct UiMapSysVtbl
{
    u8 m_pad00[0x270];
    u8* (*Resolve)(void* self, void* obj, void* ctx);
};

struct UiMapSys
{
    UiMapSysVtbl* vtbl;
};

struct State92BVtbl
{
    u8 m_pad00[0x138];
    bool (*IsReady)(void* self);
};

struct State92B
{
    State92BVtbl* vtbl;
    u8 m_pad08[0x2CD];
    u8 m_b2D5;   // +0x2D5
    u8 m_pad2D6[0x82];
    s32 m_n358;  // +0x358
    u8 m_pad35C[0x04];
    u8 m_b360;   // +0x360
    u8 m_pad361[0x03];
    s32 m_n364;  // +0x364
    s32 m_n368;  // +0x368
    s32 m_n36C;  // +0x36C
    u8 m_pad370[0x08];
    u8 m_b378;   // +0x378
    u8 m_pad379[0x5F];
    s32 m_n3D8;  // +0x3D8
};

struct Ent5F0
{
    u8 m_pad00[0x118];
    u32 m_hTarget; // +0x118
    u8 m_pad11C[0x2D0];
    u32 m_fFlags;  // +0x3EC
    u8 m_pad3F0[0x62];
    u8 m_b452;     // +0x452
};

struct Ent5F0_Target
{
    u8 m_pad00[0x10];
    ModelObj m_sub10; // +0x10
};

struct ModelB4_Vtbl
{
    u8 m_pad00[0x110];
    u8* (*GetOwner)(void* self);
};

struct ModelB4_Ent
{
    ModelB4_Vtbl* vtbl;
};

struct ModelB4_Sub
{
    u8 m_pad00[0xB4];
    s32 m_nOffset; // +0xB4
};

struct ModelB4_Base
{
    u8 m_pad00[0x08];
    ModelB4_Sub* m_pSub; // +0x08
};

struct ModelB4_Table
{
    u8 m_pad00[0x04];
    s32 m_nCount; // +0x04
    s32 m_nData;  // +0x08
};

struct Ent619
{
    u8 m_pad00[0x2EC];
    float m_flTime; // +0x2EC
    u8 m_pad2F0[0x30];
    s32 m_nState;   // +0x320
    u8 m_pad324[0x1C];
    u8 m_cs340[0x40]; // +0x340
    u8 m_b380;      // +0x380
    u8 m_pad381[0x3C1];
    u16 m_nEdict;   // +0x742
};
} // namespace ClientEntityBatch5E
using namespace ClientEntityBatch5E;

extern "C" EngineClient* g_pEngineClient_14D415040;
extern "C" MemAlloc* g_pMemAlloc_14D40B538;
extern "C" MatSysA* g_pMatSysA_14C119A60;
extern "C" MatSysB* g_pMatSysB_14C119A68;
extern "C" u8 g_MatToken_14D46BBC0[];
extern "C" u8 g_bState92B_1427D7D71;
extern "C" void* g_p738Vtbl00_1414255A0;
extern "C" void* g_p738Vtbl10_14142AE18;
extern "C" void* g_p738Vtbl18_14142AF90;
extern "C" void* g_p738Vtbl20_141425568;
extern "C" void* g_p738Vtbl28_14142B1D8;
extern "C" void* g_p738Vtbl1300_141426A40;
extern "C" void* g_p738Vtbl1308_1414261A8;
extern "C" void Memset_14119FFD0(void* dst, s32 val, size_t size);
extern "C" void Ent738_BaseCtor_14062B7E0(u8* self);
extern "C" MemAlloc* MemAlloc_Get_140462930();

// @decomp va=0x140745ef0 symbol=MatHolder_SetFrame_140745EF0 status=cleaned name=sub_140745ef0 subsys=client_entities
extern "C" DECOMP_NOINLINE MatObj* MatHolder_SetFrame_140745EF0(MatHolder* self, s32 slot, s32 frame)
{
    if (slot == 6 || slot == 10)
        return nullptr;
    if (self->m_nA != 0xFFFF)
    {
        g_pMatSysA_14C119A60->vtbl->SetFrame(g_pMatSysA_14C119A60, self->m_nA, static_cast<float>(frame));
        return self->m_pMats[0];
    }
    if (self->m_nB != 0xFFFF)
    {
        g_pMatSysB_14C119A68->vtbl->SetFrame(g_pMatSysB_14C119A68, self->m_nB, static_cast<float>(frame));
        return self->m_pMats[0];
    }
    MatObj* mat = self->m_pMats[slot];
    if (!mat)
        return nullptr;
    s16 idx = mat->vtbl->FindVar(mat, "$frame", nullptr, g_MatToken_14D46BBC0);
    if (idx != -1)
        mat->vtbl->SetInt(mat, static_cast<u16>(idx), frame);
    return mat;
}

// @decomp va=0x140716240 symbol=ScriptType_GetName_140716240 status=cleaned name=sub_140716240 subsys=client_entities
extern "C" DECOMP_NOINLINE const char* ScriptType_GetName_140716240(s16 type)
{
    switch (type)
    {
    case 0: return "void";
    case 1: return "float";
    case 34: return "cstring";
    case 3: return "vector";
    case 5: return "integer";
    case 6: return "boolean";
    case 8: return "character";
    case 35: return "hscript";
    case 36: return "variant";
    case 13: return "entity";
    case 41: return "asset";
    case 42: return "string ornull";
    default: return "unknown_script_type";
    }
}

// @decomp va=0x14092b8c0 symbol=State92B_Update_14092B8C0 status=cleaned name=sub_14092b8c0 subsys=client_entities
extern "C" DECOMP_NOINLINE void State92B_Update_14092B8C0(State92B* self)
{
    if (g_bState92B_1427D7D71)
    {
        if (!self->m_b2D5)
            return;
        self->m_n36C = self->m_n364;
        g_bState92B_1427D7D71 = 0;
        self->m_n358 = 0;
        self->m_b360 = 1;
    }
    if (self->m_b378)
        return;
    if (g_pEngineClient_14D415040->vtbl->IsActive628(g_pEngineClient_14D415040))
        return;
    if (!self->vtbl->IsReady(self))
        return;
    if (!self->m_n3D8 || self->m_b360)
        return;
    const char* s = g_pEngineClient_14D415040->vtbl->GetStr690(g_pEngineClient_14D415040);
    if (s && s[0] && !g_pEngineClient_14D415040->vtbl->IsActive818(g_pEngineClient_14D415040))
    {
        self->m_n36C = -1;
        return;
    }
    self->m_n36C = self->m_n368;
    self->m_n358 = 0;
    self->m_b360 = 1;
}

// @decomp va=0x1407388a0 symbol=Ent738_Create_1407388A0 status=cleaned name=sub_1407388a0 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* Ent738_Create_1407388A0()
{
    MemAlloc* alloc = g_pMemAlloc_14D40B538;
    if (!alloc)
    {
        alloc = MemAlloc_Get_140462930();
        g_pMemAlloc_14D40B538 = alloc;
    }
    u8* obj = static_cast<u8*>(alloc->vtbl->Alloc(alloc, 0x13C0));
    Memset_14119FFD0(obj, 0, 0x13C0);
    if (obj)
    {
        Ent738_BaseCtor_14062B7E0(obj);
        *reinterpret_cast<void**>(obj) = &g_p738Vtbl00_1414255A0;
        *reinterpret_cast<void**>(obj + 0x10) = &g_p738Vtbl10_14142AE18;
        *reinterpret_cast<void**>(obj + 0x18) = &g_p738Vtbl18_14142AF90;
        *reinterpret_cast<void**>(obj + 0x20) = &g_p738Vtbl20_141425568;
        *reinterpret_cast<void**>(obj + 0x28) = &g_p738Vtbl28_14142B1D8;
        *reinterpret_cast<void**>(obj + 0x1300) = &g_p738Vtbl1300_141426A40;
        *reinterpret_cast<void**>(obj + 0x1308) = &g_p738Vtbl1308_1414261A8;
        *reinterpret_cast<u32*>(obj + 0x3E0) = 0;
        *reinterpret_cast<u64*>(obj + 0x1310) = 0;
        *reinterpret_cast<u32*>(obj + 0x1330) = 0;
        *reinterpret_cast<float*>(obj + 0x1318) = -1.0f;
        *reinterpret_cast<float*>(obj + 0x131C) = 1.0f;
        *reinterpret_cast<u64*>(obj + 0x1328) = 0x3F800000ull;
        return obj;
    }
    return nullptr;
}
} // namespace W5Sec_0

// --- Section: ag_s1e_entity_batch7.cpp (7 functions) ---
namespace W5Sec_1
{
namespace ClientEntityBatch7E
{
struct EntInfo
{
    void* m_pEntity; // +0x00
    u32 m_nSerial;   // +0x08
    u8 m_pad0C[0x14];
};

struct GlobalVarsBase
{
    u8 m_pad00[0x10];
    float curtime; // +0x10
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

struct MemAllocVtbl
{
    u8 m_pad00[0x28];
    void (*Free)(void* self, void* ptr);
};

struct MemAlloc
{
    MemAllocVtbl* vtbl;
};

struct SqObj16
{
    u64 value;
    u32 pad;
    u32 type;
};

struct SqVMState
{
    u8 m_pad00[0x4428];
    void* m_pErrorCtx; // +0x4428
    u8 m_pad4430[0x08];
    s32 m_nHasError;   // +0x4438
};

struct SqString
{
    u8 m_pad00[0x40];
    char m_szText[1]; // +0x40
};

struct SqArgs2Str
{
    u8 m_pad00[0x18];
    SqString* m_pStr1; // +0x18
    u8 m_pad20[0x08];
    SqString* m_pStr2; // +0x28
};

struct SqVM
{
    u8 m_pad00[0x58];
    void* m_pArgs;        // +0x58
    SqVMState* m_pShared; // +0x60
};

struct LocalPlayer1D18
{
    u8 m_pad00[0x1D18];
    float m_fl1D18; // +0x1D18
};

struct FreeNode16
{
    u16 m_nIdx;  // +0x00
    u16 m_nNext; // +0x02
    u8 m_pad04[0x0C];
};

struct FreeList841
{
    u8 m_pad00[0x08];
    FreeNode16* m_pMem; // +0x08
    u8 m_pad10[0x12];
    u16 m_nCount;       // +0x22
    u16 m_nHead;        // +0x24
};

struct CallSysVtbl
{
    u8 m_pad00[0x40];
    void (*SetFlag)(void* self, bool flag);
};

struct CallSys
{
    CallSysVtbl* vtbl;
};

struct CallItemVtbl
{
    u8 m_pad00[0x70];
    void (*Run)(void* self);
};

struct CallItem
{
    CallItemVtbl* vtbl;
};

struct Ent674
{
    u8 m_pad00[0x3E8];
    s32 m_n3E8;     // +0x3E8
    u8 m_pad3EC[0x24AC];
    u32 m_h2898;    // +0x2898
    u8 m_pad289C[0x2C];
    s32 m_n28C8;    // +0x28C8
};

struct Ent5F9Vtbl
{
    u8 m_pad00[0x198];
    bool (*Check)(void* self);
};

struct Ent5F9
{
    Ent5F9Vtbl* vtbl;
    u8 m_pad08[0x478];
    u32 m_fFlags; // +0x480
};

struct Ent5F9Param
{
    u8 m_pad00[0x5C];
    u8 m_b5C; // +0x5C
};

struct Ent5F9Info
{
    u8 m_pad00[0x30];
    float m_fl30; // +0x30
    u8 m_pad34[0x04];
    u8 m_b38;     // +0x38
    u8 m_b39;     // +0x39
};

struct Ent8CEVtbl
{
    u8 m_pad00[0x558];
    void* (*Get558)(void* self);
    u8 m_pad560[0x30];
    void* (*Get590)(void* self);
};

struct Ent8CE
{
    Ent8CEVtbl* vtbl;
    u8 m_pad08[0x38C];
    u32 m_f394; // +0x394
};

struct Vtbl74E
{
    u8 m_pad00[0x18];
    void (*Draw)(void* self, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i, const char* fmt, void* va);
    u8 m_pad20[0x08];
    void (*Draw2)(void* self, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i, s32 j, const char* fmt, void* va);
};

struct Obj74E
{
    Vtbl74E* vtbl;
};

struct StrObj8F7Vtbl
{
    u8 m_pad00[0x30];
    void (*Apply)(void* self, const char* s1, const char* s2);
};

struct StrObj8F7
{
    StrObj8F7Vtbl* vtbl;
};

struct PanelNode
{
    u8 m_pad00[0x18];
    PanelNode* m_pParent; // +0x18
};

struct PanelMeta
{
    u8 m_pad00[0xA8];
    PanelNode* m_pNode; // +0xA8
};

struct PanelInner
{
    u8 m_pad00[0x28];
    void* m_pResult; // +0x28
};

struct PanelLink
{
    u8 m_pad00[0x48];
    PanelMeta* m_pMeta;   // +0x48
    PanelInner* m_pInner; // +0x50
};

struct PanelRoot
{
    u32 m_nFlags;      // +0x00
    u8 m_pad04[0x04];
    PanelLink* m_pLink; // +0x08
};

struct StrTblVtbl
{
    u8 m_pad00[0x50];
    const char* (*GetString)(void* self, s32 idx);
};

struct StrTbl
{
    StrTblVtbl* vtbl;
};

struct Res789Cfg
{
    u8 m_pad00[0x4A8];
    s32 m_nIdx; // +0x4A8
};

struct Res789Mode
{
    u8 m_pad00[0x460];
    u32 m_fFlags; // +0x460
};

struct Res789
{
    u8 m_pad00[0x3F0];
    Res789Cfg* m_pCfg;   // +0x3F0
    u8 m_pad3F8[0x50];
    Res789Mode* m_pMode; // +0x448
    u8 m_pad450[0xD4];
    s32 m_nDims[1][5];   // +0x524
    u8 m_pad538[0x270];
    u8 m_b7A8;           // +0x7A8
};

struct ParentEnt
{
    u8 m_pad00[0x118];
    u32 m_hParent; // +0x118
    u8 m_pad11C[0x434];
};

struct PlayerAsVtbl
{
    u8 m_pad00[0x550];
    u8* (*AsPlayer)(void* self);
};

struct PlayerAs
{
    PlayerAsVtbl* vtbl;
};

struct LightEnt
{
    u8 m_pad00[0xA80];
    void* m_pObj; // +0xA80
    u8 m_padA88[0x38];
    s32 m_nVal;   // +0xAC0
};

struct TraceLookupVtbl
{
    u8 m_pad00[0x18];
    void* (*Lookup)(void* self, s32* key);
};

struct TraceLookup
{
    TraceLookupVtbl* vtbl;
};

struct TraceObjVtbl
{
    u8 m_pad00[0x30];
    void* (*GetEnt)(void* self);
};

struct TraceObj
{
    TraceObjVtbl* vtbl;
};

struct TeamEntVtbl
{
    u8 m_pad00[0x2C0];
    s32 (*GetTeam)(void* self);
};

struct TeamEnt
{
    TeamEntVtbl* vtbl;
};

struct SplashEnt
{
    u8 m_pad00[0x54];
    s32 m_nKey;     // +0x54
    float m_flSpeed; // +0x58
};

struct Prop5E2Vtbl
{
    u8 m_pad00[0x48];
    const Vec3* (*GetAngles)(void* self);
    u8 m_pad50[0x1D8];
    bool (*GetVel)(void* self, void* out);
    u8 m_pad230[0x90];
    s32 (*GetTeam)(void* self);
};

struct Prop5E2
{
    Prop5E2Vtbl* vtbl;
};

struct Prop5E2Out
{
    u8 m_pad00[0x0C];
    Vec3 m_vecDir;  // +0x0C
    u32 m_n18;      // +0x18
    u32 m_n1C;      // +0x1C
    u32 m_n20;      // +0x20
    u8 m_b24;       // +0x24
};

struct Pack87AVtbl
{
    u8 m_pad00[0x520];
    bool (*IsValid)(void* self);
};

struct Pack87A
{
    Pack87AVtbl* vtbl;
    u8 m_pad08[0xA00];
    u32 m_a0[13]; // +0xA08
    u32 m_a1[13]; // +0xA3C
    u32 m_a2[13]; // +0xA70
    u32 m_a3[13]; // +0xAA4
    u32 m_a4[13]; // +0xAD8
};

struct Arr841
{
    void** m_pData; // +0x00
    u8 m_pad08[0x98];
    s64 m_nCount;   // +0xA0
};

struct PropDef
{
    u16 m_nType; // +0x00
    u8 m_pad02[0x02];
    u32 m_nOff;  // +0x04
};

struct Copy826
{
    u8 m_pad00[0x98];
    u32 m_f98;     // +0x98
    u8 m_pad9C[0x259C];
    Vec3 m_v2638;  // +0x2638
    Vec3 m_v2644;  // +0x2644
    Vec3 m_v2650;  // +0x2650
    Vec3 m_v265C;  // +0x265C
};

struct Node90BVtbl
{
    u8 m_pad00[0x48];
    void (*SetFlag)(void* self, bool f);
    u8 m_pad50[0x38];
    void (*SetBits)(void* self, u16 bits);
    u16 (*GetBits)(void* self);
    u8 m_pad98[0x20];
    void (*Update)(void* self);
};

struct Node90B
{
    Node90BVtbl* vtbl;
};

struct Entry90B
{
    u8 m_pad00[0x18];
    Node90B* m_pObj; // +0x18
    u8 m_pad20[0x08];
};

struct List90B
{
    s32 m_nCount; // +0x00
};

struct AiSettingEntry
{
    u8 m_pad00[0x1AC0];
    void* m_pKv; // +0x1AC0
    u8 m_pad1AC8[0x00];
};

struct LinkNode16
{
    u64 m_uKey;  // +0x00
    u16 m_nPrev; // +0x08
    u16 m_nNext; // +0x0A
    u8 m_pad0C[0x04];
};

struct LinkList16
{
    LinkNode16* m_pMem; // +0x00
    u8 m_pad08[0x10];
    u16 m_nHead;        // +0x18
    u16 m_nTail;        // +0x1A
    u16 m_nFree;        // +0x1C
};

struct LinkNode24
{
    u8 m_pad00[0x10];
    u16 m_nPrev; // +0x10
    u16 m_nNext; // +0x12
    u8 m_pad14[0x04];
};

struct SoundNameSrc
{
    u8 m_pad00[0x20];
    const char* m_pszName; // +0x20
};

struct SoundNameDst
{
    u8 m_pad00[0x38];
    s32 m_nEnt;         // +0x38
    u8 m_pad3C[0xAC7];
    char m_szName[1];   // +0xB03
};
} // namespace ClientEntityBatch7E
using namespace ClientEntityBatch7E;

extern "C" EntInfo g_EntInfo_141F33F58[];
extern "C" CallSys* g_pCallSys_167F508D8;
extern "C" s32 g_nCallCount_1422CAE38;
extern "C" CallItem** g_ppCallItems_1422CAE20;
extern "C" ConVar* g_pCvA_141F30238;
extern "C" ConVar* g_pCvB_141F1AAE8;
extern "C" void FreeList_Grow_14084A4A0(FreeList841* self, u16 idx);
extern "C" void Pre74C_A_14074C220();
extern "C" void Pre74C_B_14074CDD0();
extern "C" s32 Ent674_GetState_140672250(Ent674* self, s32 zero);
extern "C" void Memmove_14119E100(void* dst, const void* src, size_t size);
extern "C" bool Check5F1_1407D9DC0(u8* outer);
extern "C" void* Check5F1_B_1405F0A60(u8* outer);
extern "C" void Prop5E2_Base_1405E1CC0(Prop5E2* self, Prop5E2Out* out);
extern "C" void Vec3_Transform_14042C150(const Vec3* in, Vec3* out);
extern "C" u32 Team_ToColor_1409A7410(s32 team);

// @decomp va=0x140841c50 symbol=FreeList841_Push_140841C50 status=cleaned name=sub_140841c50 subsys=client_entities
extern "C" DECOMP_NOINLINE void FreeList841_Push_140841C50(FreeList841* self, u16 idx)
{
    if (idx == 0xFFFF)
        return;
    FreeList_Grow_14084A4A0(self, idx);
    self->m_pMem[idx].m_nIdx = idx;
    self->m_pMem[idx].m_nNext = self->m_nHead;
    --self->m_nCount;
    self->m_nHead = idx;
}

// @decomp va=0x14074c7f0 symbol=CallItems_RunAll_14074C7F0 status=cleaned name=sub_14074c7f0 subsys=client_entities
extern "C" DECOMP_NOINLINE void CallItems_RunAll_14074C7F0()
{
    Pre74C_A_14074C220();
    Pre74C_B_14074CDD0();
    g_pCallSys_167F508D8->vtbl->SetFlag(g_pCallSys_167F508D8, false);
    for (s32 i = 0; i < g_nCallCount_1422CAE38; ++i)
        g_ppCallItems_1422CAE20[i]->vtbl->Run(g_ppCallItems_1422CAE20[i]);
}

// @decomp va=0x140674a50 symbol=Ent674_IsReady_140674A50 status=cleaned name=sub_140674a50 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Ent674_IsReady_140674A50(Ent674* self)
{
    if (Ent674_GetState_140672250(self, 0) == 2 && self->m_n3E8 != 0)
        return true;
    u32 h = self->m_h2898;
    if (h != 0xFFFFFFFF)
    {
        EntInfo& info = g_EntInfo_141F33F58[static_cast<u16>(h)];
        if (info.m_nSerial == (h >> 16) && info.m_pEntity && self->m_n28C8 > 0)
            return true;
    }
    return false;
}

// @decomp va=0x140759690 symbol=Flags_Remap_140759690 status=cleaned name=sub_140759690 subsys=client_entities
extern "C" DECOMP_NOINLINE u32 Flags_Remap_140759690(u32 in)
{
    u32 out = ((~(in >> 5)) & 0x400);
    if (in & 0x800)
        out |= 0x10;
    if (in & 0x40)
        out |= 1;
    if (in & 0x20)
        out |= 2;
    if (in & 0x40000)
        out |= 0x20;
    if (in & 0x300000)
    {
        out &= ~0x400u;
        if (in & 0x200000)
            out |= 0x1000;
    }
    if (in & 0x800000)
    {
        out &= ~0x400u;
        out |= 0x800;
    }
    return out;
}

// @decomp va=0x1405f1470 symbol=Ent5F1_GetSub18_1405F1470 status=cleaned name=sub_1405f1470 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Ent5F1_GetSub18_1405F1470(u8* self)
{
    if (!self[0xEE8])
        return nullptr;
    if (g_pCvA_141F30238->m_nValue != 1 || g_pCvB_141F1AAE8->m_nValue != 0)
        return nullptr;
    u8* outer = self - 0x10;
    if (Check5F1_1407D9DC0(outer) && !Check5F1_B_1405F0A60(outer))
        return nullptr;
    return outer ? (self + 0x18) : nullptr;
}

// @decomp va=0x1405e23b0 symbol=Prop5E2_Fill_1405E23B0 status=cleaned name=sub_1405e23b0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Prop5E2_Fill_1405E23B0(Prop5E2* self, Prop5E2Out* out)
{
    Prop5E2_Base_1405E1CC0(self, out);
    Vec3_Transform_14042C150(self->vtbl->GetAngles(self), &out->m_vecDir);
    out->m_n18 = 0;
    if (!self->vtbl->GetVel(self, &out->m_n1C))
        out->m_n1C = 0;
    out->m_n20 = Team_ToColor_1409A7410(self->vtbl->GetTeam(self));
    out->m_b24 = 0x32;
}

// @decomp va=0x140841cb0 symbol=Arr841_Remove_140841CB0 status=cleaned name=sub_140841cb0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Arr841_Remove_140841CB0(Arr841* self, void* const* item)
{
    s64 found = -1;
    for (s64 i = 0; i < self->m_nCount; ++i)
    {
        if (self->m_pData[i] == *item)
        {
            found = i;
            break;
        }
    }
    if (found == -1)
        return false;
    s64 move = self->m_nCount - found - 1;
    if (move > 0)
        Memmove_14119E100(&self->m_pData[found], &self->m_pData[found + 1], static_cast<size_t>(move) * sizeof(void*));
    --self->m_nCount;
    return true;
}
} // namespace W5Sec_1

// --- Section: ag_s1e_entity_batch8.cpp (5 functions) ---
namespace W5Sec_2
{
namespace ClientEntityBatch8E
{
struct EntInfo
{
    void* m_pEntity; // +0x00
    u32 m_nSerial;   // +0x08
    u8 m_pad0C[0x14];
};

struct GlobalVarsBase
{
    u8 m_pad00[0x10];
    float curtime; // +0x10
};

struct ConVar
{
    u8 m_pad00[0x68];
    float m_flValue; // +0x68
    s32 m_nValue;    // +0x6C
};

struct ConVarRef
{
    u8 m_pad00[0x2C];
    s32 m_nValue; // +0x2C
    u8 m_pad30[0x10];
    u8 m_sub40[1]; // +0x40
};

struct Vec3
{
    float x, y, z;
};

struct Vec4
{
    float x, y, z, w;
};

struct MemAllocVtbl
{
    u8 m_pad00[0x28];
    void (*Free)(void* self, void* ptr);
};

struct MemAlloc
{
    MemAllocVtbl* vtbl;
};

struct SqObj16
{
    u64 value;
    u32 pad;
    u32 type;
};

struct SqVMState
{
    u8 m_pad00[0x4428];
    void* m_pErrorCtx; // +0x4428
    u8 m_pad4430[0x08];
    s32 m_nHasError;   // +0x4438
};

struct SqVM
{
    u8 m_pad00[0x38];
    s32 m_nIdx38;         // +0x38
    u8 m_pad3C[0x1C];
    void* m_pArgs;        // +0x58
    SqVMState* m_pShared; // +0x60
};

struct FadeItemB
{
    u8 m_pad00[0x2D4];
    u16 m_hHandle; // +0x2D4
    u8 m_pad2D6[0x136];
    char m_szName[1]; // +0x40C
};

struct FadeMgrVtbl
{
    u8 m_pad00[0x1D8];
    void (*OnStop)(void* self, u16 handle);
};

struct FadeMgr
{
    FadeMgrVtbl* vtbl;
};

struct CVarSysVtbl
{
    u8 m_pad00[0x80];
    u8* (*FindVar)(void* self, const char* name);
};

struct CVarSys
{
    CVarSysVtbl* vtbl;
};

struct MatSysVtbl
{
    u8 m_pad00[0x280];
    void (*RemoveRelease)(void* self, void* fn);
    u8 m_pad288[0xF0];
    void* (*FindTexture)(void* self, const char* name, bool flag);
};

struct MatSys
{
    MatSysVtbl* vtbl;
};

struct EngineVtbl
{
    u8 m_pad00[0x808];
    bool (*Check808)(void* self);
};

struct EngineClient
{
    EngineVtbl* vtbl;
};

struct InputSysVtbl
{
    u8 m_pad00[0x108];
    bool (*Check108)(void* self);
};

struct InputSys
{
    InputSysVtbl* vtbl;
};

struct Ent61CVtbl
{
    u8 m_pad00[0x3C0];
    bool (*Check3C0)(void* self);
    u8 m_pad3C8[0x20];
    void* (*Get3E8)(void* self);
    void (*Call3F0)(void* self, void* a, void* b);
    u8 m_pad3F8[0x40];
    bool (*Check438)(void* self);
};

struct Ent61C
{
    Ent61CVtbl* vtbl;
    u8 m_pad08[0x778];
    u8 m_b780; // +0x780
    u8 m_pad781[0x11F];
    u8 m_b8A0; // +0x8A0
};

struct Sub86C
{
    u8 m_pad00[0x691];
    u8 m_b691; // +0x691
};

struct Ent86C
{
    u8 m_pad00[0x16B8];
    Sub86C* m_pSub;   // +0x16B8
    u8 m_pad16C0[0x1C];
    u32 m_hList[6];   // +0x16DC
    u32 m_hPrimary;   // +0x16F4
};

struct Ent719Vtbl
{
    u8 m_pad00[0x418];
    void (*Update)(void* self);
};

struct Ent719
{
    Ent719Vtbl* vtbl;
    u8 m_pad08[0x7F4];
    u8 m_b7FC; // +0x7FC
};

struct Group719
{
    u8 m_pad00[0x08];
    Ent719** m_ppItems; // +0x08
    u8 m_pad10[0x10];
    s32 m_nCount;       // +0x20
    u8 m_pad24[0x14];
};

struct StrBuf86F
{
    u8 m_pad00[0xE2];
    u16 m_buf[0x25]; // +0xE2
    s32 m_nLen;      // +0x12C
};

struct Slice86F
{
    s64 m_nStart;
    void* m_pBuf;
};

struct Node6B2
{
    u8 m_pad00[0x08];
    u16 m_nPrev; // +0x08
    u16 m_nNext; // +0x0A
};

struct List6B2
{
    Node6B2* m_pMem;   // +0x00
    s32 m_nNumAlloc;   // +0x08
    u8 m_pad0C[0x0C];
    u32 m_nHead;       // +0x18
    u32 m_nTail;       // +0x1C
    u32 m_nFree;       // +0x20
    u32 m_nCount;      // +0x24
    u8 m_pad28[0x04];
    s32 m_nMaxAlloc;   // +0x2C
};

struct Node6D5Vtbl
{
    u8 m_pad00[0x08];
    void (*Release)(void* self, s32 zero);
};

struct Node6D5
{
    Node6D5Vtbl* vtbl;
};

struct Elem6D5
{
    Node6D5* m_pObj; // +0x00
    u8 m_pad08[0x02];
    u16 m_nNext;     // +0x0A
    u8 m_pad0C[0x04];
};

struct List6D5
{
    u8 m_pad00[0x14];
    s32 m_nCount;     // +0x14
    u8 m_pad18[0x10];
    void* m_pFree;    // +0x28
    u8 m_pad30[0x08];
    Elem6D5* m_pMem;  // +0x38
    u8 m_pad40[0x10];
    u16 m_nHead;      // +0x50
};

struct Link647
{
    Link647* m_pNext; // +0x00
    Link647* m_pPrev; // +0x08
};

struct Owner647
{
    u8 m_pad00[0x778];
    Link647* m_pHead; // +0x778
    u8 m_pad780[0x20];
    u8 m_bFlags7A0;   // +0x7A0
};

struct Sys74DVtbl
{
    u8 m_pad00[0x1A8];
    void (*Fallback)(void* self, s32* c, s32* d);
};

struct Sys74D
{
    Sys74DVtbl* vtbl;
};

struct Sys702Vtbl
{
    u8 m_pad00[0x220];
    void (*Link)(void* self, s32 a, s32 b, s32 c);
};

struct Sys702
{
    Sys702Vtbl* vtbl;
};

struct Sys83CVtbl
{
    u8 m_pad00[0x50];
    void (*Find)(void* self, void* a, u16* outIdx, void* b);
    u8 m_pad58[0x40];
    void* (*GetBase)(void* self);
};

struct Sys83C
{
    Sys83CVtbl* vtbl;
};

struct Item83C
{
    u8 m_pad00[0x08];
    void* m_pBase; // +0x08
    u16 m_nIdx;    // +0x0E
    u8 m_pad10[0x40];
    void* m_pKey;  // +0x50
    u8 m_pad58[0x28];
    void* m_pArg;  // +0x80
    u8 m_pad88[0x08];
};

struct Item744Inner
{
    s32* m_pRef;    // +0x00
    u8 m_pad08[0x38];
    u8 m_bFlags40;  // +0x40
};

struct Item744ObjVtbl
{
    u8 m_pad00[0x140];
    void (*Accum)(void* self, Vec3* a, Vec3* b);
};

struct Item744Obj
{
    Item744ObjVtbl* vtbl;
    Item744Inner* m_pInner; // +0x08
};

struct Entry744
{
    u8 m_pad00[0x18];
    Item744Obj* m_pObj; // +0x18
    u8 m_pad20[0x08];
};

struct List744
{
    s32 m_nCount; // +0x00
};

struct Ent874Vtbl
{
    u8 m_pad00[0x550];
    u8* (*AsPlayer)(void* self);
};

struct Ent874
{
    Ent874Vtbl* vtbl;
};

struct Ent677SysVtbl
{
    u8 m_pad00[0x38];
    void (*Begin)(void* self, void* a, void* b);
    void (*End)(void* self, void* a, void* b, float f1, float f2);
};

struct Ent677Sys
{
    Ent677SysVtbl* vtbl;
};

struct Ent693Vtbl
{
    u8 m_pad00[0x118];
    bool (*Check)(void* self);
};

struct Ent693
{
    Ent693Vtbl* vtbl;
};
} // namespace ClientEntityBatch8E
using namespace ClientEntityBatch8E;

extern "C" u8 g_TypeTbl_164C68DB0[];
extern "C" s32 g_nFadeCount_1647B4FD0;
extern "C" FadeItemB** g_ppFadeItems_1647B4FB8;
extern "C" FadeMgr* g_pFadeMgr_14C119A68;
extern "C" s32 g_nSoundMode_1655B9644;
extern "C" u32 g_Bit74D_16447F760[];
extern "C" u8 g_b74DFlag_14D415264;
extern "C" void* g_p74DPtrs_14D474DF0[];
extern "C" s32 g_n74DMode_14171FDAC;
extern "C" s32 g_n74DData_16859ABF0[];
extern "C" Sys74D* g_pSys74D_14D40B3B0;
extern "C" void* g_pRtFullFrame_16447F8F8[];
extern "C" MatSys* g_pMatSys_14D40B378;
extern "C" Owner647* g_pOwner647_16434D958;
extern "C" Link647* g_pPrev647_16434D950;
extern "C" Link647* g_pNext647_16434D948;
extern "C" void Fade_StopA_14095B480(const char* name);
extern "C" void Fade_StopB_140956660(s32 code);
extern "C" void Snprintf_14047CBE0(char* dst, size_t size, const char* fmt, ...);
extern "C" void AssignTex_14032C520(void** dst, void* tex);

// @decomp va=0x1408e7610 symbol=TypeTbl_MapKind_1408E7610 status=cleaned name=sub_1408e7610 subsys=client_entities
extern "C" DECOMP_NOINLINE u8 TypeTbl_MapKind_1408E7610(u16 idx)
{
    switch (g_TypeTbl_164C68DB0[static_cast<size_t>(idx) * 32])
    {
    case 1:
    case 8:
        return 4;
    case 2:
        return 5;
    case 3:
        return 3;
    case 6:
        return 7;
    case 4:
    case 5:
        return 1;
    default:
        return 0;
    }
}

// @decomp va=0x140753ce0 symbol=Fade_StopAllB_140753CE0 status=cleaned name=sub_140753ce0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Fade_StopAllB_140753CE0()
{
    for (s32 i = g_nFadeCount_1647B4FD0 - 1; i >= 0; --i)
    {
        FadeItemB* item = g_ppFadeItems_1647B4FB8[i];
        if (item && item->m_hHandle != 0xFFFF)
        {
            g_pFadeMgr_14C119A68->vtbl->OnStop(g_pFadeMgr_14C119A68, item->m_hHandle);
            if (item->m_szName[0])
            {
                g_nSoundMode_1655B9644 = 2;
                Fade_StopA_14095B480(item->m_szName);
                Fade_StopB_140956660(4);
            }
        }
    }
}

// @decomp va=0x14074d3f0 symbol=Data74D_Read_14074D3F0 status=cleaned name=sub_14074d3f0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Data74D_Read_14074D3F0(s32 idx, s32* a, s32* b, s32* c, s32* d)
{
    bool bitSet = (g_Bit74D_16447F760[idx >> 5] & (1u << (idx & 0x1F))) != 0;
    if ((bitSet || (g_b74DFlag_14D415264 && g_p74DPtrs_14D474DF0[idx])) && g_n74DMode_14171FDAC != 1)
    {
        s32* src = g_n74DData_16859ABF0 + static_cast<s64>(idx) * 6;
        *a = src[0];
        *b = src[1];
        *c = src[2];
        *d = src[3];
    }
    else
    {
        Sys74D* sys = g_pSys74D_14D40B3B0;
        *b = 0;
        *a = 0;
        sys->vtbl->Fallback(sys, c, d);
    }
}

// @decomp va=0x140744940 symbol=RenderTarget_GetFullFrame_140744940 status=cleaned name=sub_140744940 subsys=client_entities
extern "C" DECOMP_NOINLINE void* RenderTarget_GetFullFrame_140744940(s32 idx)
{
    void** slot = &g_pRtFullFrame_16447F8F8[idx];
    if (!*slot)
    {
        char buf[0x100];
        if (idx != 0)
            Snprintf_14047CBE0(buf, sizeof(buf), "_rt_FullFrameFB%d", idx);
        else
        {
            const char* src = "_rt_FullFrameFB";
            size_t i = 0;
            char c;
            do
            {
                c = src[i];
                buf[i++] = c;
            } while (c);
        }
        AssignTex_14032C520(slot, g_pMatSys_14D40B378->vtbl->FindTexture(g_pMatSys_14D40B378, buf, true));
    }
    return *slot;
}

// @decomp va=0x140647af0 symbol=Owner647_Unlink_140647AF0 status=cleaned name=sub_140647af0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Owner647_Unlink_140647AF0()
{
    if (!g_pOwner647_16434D958)
        return;
    g_pOwner647_16434D958->m_bFlags7A0 |= 0x20;
    if (!g_pOwner647_16434D958)
        return;
    if (g_pPrev647_16434D950)
    {
        g_pPrev647_16434D950->m_pNext = g_pNext647_16434D948;
        if (g_pNext647_16434D948)
            g_pNext647_16434D948->m_pPrev = g_pPrev647_16434D950;
    }
    else if (g_pOwner647_16434D958->m_pHead == reinterpret_cast<Link647*>(&g_pNext647_16434D948))
    {
        Link647* next = g_pNext647_16434D948;
        g_pOwner647_16434D958->m_pHead = next;
        if (next)
            g_pNext647_16434D948->m_pPrev = nullptr;
    }
    g_pPrev647_16434D950 = nullptr;
    g_pNext647_16434D948 = nullptr;
    g_pOwner647_16434D958 = nullptr;
}
} // namespace W5Sec_2

// --- Section: ag_s1e_entity_batch9.cpp (4 functions) ---
namespace W5Sec_3
{
namespace ClientEntityBatch9E
{
struct EntInfo
{
    void* m_pEntity; // +0x00
    u32 m_nSerial;   // +0x08
    u8 m_pad0C[0x14];
};

struct ConVar
{
    u8 m_pad00[0x6C];
    s32 m_nValue; // +0x6C
};

struct MemAllocVtbl
{
    u8 m_pad00[0x28];
    void (*Free)(void* self, void* ptr);
};

struct MemAlloc
{
    MemAllocVtbl* vtbl;
};

struct SqVMState
{
    u8 m_pad00[0x4428];
    void* m_pErrorCtx; // +0x4428
    u8 m_pad4430[0x08];
    s32 m_nHasError;   // +0x4438
};

struct SqVM
{
    u8 m_pad00[0x60];
    SqVMState* m_pShared; // +0x60
};

struct NetVarDef
{
    u8 m_pad00[0x0C];
    s32 m_nType;   // +0x0C
    s32 m_nOffset; // +0x10
    u8 m_pad14[0x24];
};

struct NetVarEntVtbl
{
    u8 m_pad00[0x768];
    u32* (*GetHandle)(void* self, u32* out, s32 offset);
};

struct NetVarEnt
{
    NetVarEntVtbl* vtbl;
};

struct ListNode8
{
    u8 m_pad00[0x04];
    u16 m_nPrev; // +0x04
    u16 m_nNext; // +0x06
};

struct List8
{
    ListNode8* m_pMem; // +0x00
    s32 m_nNumAlloc;   // +0x08
    u8 m_pad0C[0x0C];
    u32 m_nHead;       // +0x18
    u32 m_nTail;       // +0x1C
    u32 m_nFree;       // +0x20
    u32 m_nCount;      // +0x24
    u8 m_pad28[0x04];
    s32 m_nMaxAlloc;   // +0x2C
};

struct ListNode24
{
    u8 m_pad00[0x14];
    u16 m_nPrev; // +0x14
    u16 m_nNext; // +0x16
};

struct ListBucket10
{
    u16 m_nPrev; // +0x00
    u16 m_nNext; // +0x02
    u16 m_nHead; // +0x04
    u8 m_pad06[0x02];
    u16 m_nNextBucket; // +0x08
};

struct List24
{
    ListNode24* m_pMem;    // +0x00
    u8 m_pad08[0x10];
    ListBucket10* m_pBuckets; // +0x18
    u8 m_pad20[0x10];
    u16 m_nBucketHead;     // +0x30
    u8 m_pad32[0x1E];
    u16 m_nCountA;         // +0x50
    u16 m_nCountB;         // +0x52
    s32 m_nNumAlloc;       // +0x54
};

struct LinkNode32
{
    u8 m_pad00[0x18];
    u16 m_nPrev; // +0x18
    u16 m_nNext; // +0x1A
    u8 m_pad1C[0x04];
};

struct LinkNode24
{
    u8 m_pad00[0x10];
    u16 m_nPrev; // +0x10
    u16 m_nNext; // +0x12
    u8 m_pad14[0x04];
};

struct QueueNode
{
    QueueNode* m_pNext; // +0x00
    u8 m_pad08[0x04];
    u32 m_nEnd;         // +0x0C
};

struct QueueFreeVtbl
{
    u8 m_pad00[0x08];
    void (*Free)(void* self, void* ptr);
};

struct QueueFree
{
    QueueFreeVtbl* vtbl;
};

struct CmdQueue
{
    QueueFree* m_pAlloc; // +0x00
    u8 m_pad08[0x04];
    u32 m_nPos;          // +0x0C
    QueueNode* m_pHead;  // +0x10
};

struct CmdItem
{
    u32 (*m_pFn)(void* self);
};

struct RingBuf
{
    u8 m_pad00[0x2EF0];
    s32 m_nHead;  // +0x2EF0
    s32 m_nCount; // +0x2EF4
    u8 m_pad2EF8[0x08];
    u64 m_uActive; // +0x2F00
};

struct SoundSysVtbl
{
    u8 m_pad00[0x20];
    void (*Play)(void* self, void* info, s32 a3, void* a4);
};

struct SoundSys
{
    SoundSysVtbl* vtbl;
};

struct Ent84FVtbl
{
    u8 m_pad00[0x488];
    s32 (*GetMask)(void* self);
};

struct Ent84F
{
    Ent84FVtbl* vtbl;
};

struct Ent5D6Vtbl
{
    u8 m_pad00[0x40];
    void (*Finish)(void* self, void* data);
};

struct Ent5D6
{
    Ent5D6Vtbl* vtbl;
};

struct Ent89BSubVtbl
{
    u8 m_pad00[0xD8];
    void (*CallD8)(void* self, s32 arg, void* out, void* buf);
};

struct Ent89BSub
{
    Ent89BSubVtbl* vtbl;
};

struct Ent89BVtbl
{
    u8 m_pad00[0x30];
    u8* (*Get30)(void* self);
};

struct Ent89B
{
    Ent89BVtbl* vtbl;
};

struct StrBuf86F
{
    u8 m_pad00[0xE2];
    u16 m_buf[0x25]; // +0xE2
    s32 m_nLen;      // +0x12C
};

struct Slice86F
{
    s64 m_nStart;
    void* m_pBuf;
};

struct ModelObjVtbl
{
    u8 m_pad00[0x58];
    void* (*GetExtra)(void* self);
    u8 m_pad60[0x08];
    s32 (*Get68)(void* self);
    u8 m_pad70[0x78];
    s32 (*GetE8)(void* self);
    u16 (*GetF0)(void* self);
};

struct ModelObj
{
    ModelObjVtbl* vtbl;
};

struct ModelSysVtbl
{
    u8 m_pad00[0x98];
    s32 (*Call98)(void* self, void* model, s32 e8, u16 f0, s32 g68, s32 arg);
    u8 m_padA0[0x58];
    u8* (*GetData)(void* self, void* extra);
};

struct ModelSys
{
    ModelSysVtbl* vtbl;
};

struct Ent61A4
{
    void* vtbl;
    u8 m_pad08[0x08];
    ModelObj m_sub10; // +0x10
    u8 m_pad18[0x30];
    void* m_pModel;   // +0x48
    u8 m_pad50[0x919];
    u8 m_b969;        // +0x969
};

struct Sys702Vtbl
{
    u8 m_pad00[0x230];
    void (*Notify)(void* self, s32 id);
};

struct Sys702
{
    Sys702Vtbl* vtbl;
};

struct HashSlot32
{
    u64 m_uKey;     // +0x00
    u8 m_pad08[0x08];
    u8* m_pVal;     // +0x10
    u8 m_pad18[0x08];
};

struct StrHashSlot32
{
    u8 m_pad00[0x08];
    const char* m_pszKey; // +0x08
    u8 m_pad10[0x10];
};

struct Vec6CD
{
    s32* m_pMem;   // +0x00
    s64 m_nCap;    // +0x08
    u8 m_pad10[0x08];
    s32 m_nCount;  // +0x18
};

struct Vec680Item
{
    u8 m_pad00[0x20];
    u8* m_pEnt; // +0x20
};

struct Vec680
{
    Vec680Item* m_pMem; // +0x00
    u8 m_pad08[0x10];
    s32 m_nCount;       // +0x18
};

struct Stream746
{
    u8 m_pad00[0x08];
    s64 m_nAvail;  // +0x08
    u8 m_pad10[0x08];
    s64 m_nPos;    // +0x18
    u8 m_pad20[0x08];
    u8 m_bFlags;   // +0x28
    u8 m_pad29[0x07];
    s64 m_nErr;    // +0x30
    s64 m_nRem;    // +0x38
    s32 (*m_pFlush)(void* self, s64 arg); // +0x40
};

struct RuiSlot
{
    u32 m_nHandle; // +0x00
    u8 m_pad04[0x02];
    u8 m_nState;   // +0x06
    u8 m_pad07[0x99];
};

struct RuiArg
{
    u8 m_pad00[0x08];
    u64 m_uVal; // +0x08
};
} // namespace ClientEntityBatch9E
using namespace ClientEntityBatch9E;

extern "C" s32 (*g_pInit764_14C1DF2F8)();
extern "C" void* (*g_pPush764_14C1DF318)(void* fn, s32 a, s32 b);
extern "C" void (*g_pCommit764_14C1DF328)(s32 a);
extern "C" void Fn764_14026AA50();
extern "C" u8 g_p764Obj_14D403A30[];
extern "C" void* g_p764Ptr_14171AE88;
extern "C" u8 g_Pool71E_1646E4680[];
extern "C" void Func764_1403B3720();
extern "C" void Ent5D6_Prep_1405D5DC0(void* sub, void* dst);
extern "C" void Ent5D6_Read_14074D610(s32 idx, void* a, void* b, void* c, void* d);
extern "C" void Pool71E_Run_14071DFA0(u8* entry);

// @decomp va=0x140764f10 symbol=Init764_Run_140764F10 status=cleaned name=sub_140764f10 subsys=client_entities
extern "C" DECOMP_NOINLINE void Init764_Run_140764F10()
{
    if (g_pInit764_14C1DF2F8())
    {
        u8* slot = static_cast<u8*>(g_pPush764_14C1DF318(Fn764_14026AA50, 8, 7));
        u32 off = *reinterpret_cast<u32*>(slot + 0x10);
        *reinterpret_cast<void (**)(void)>(*reinterpret_cast<u8**>(slot + 0x08) + off) = Init764_Run_140764F10;
        g_pCommit764_14C1DF328(8);
    }
    else
    {
        g_p764Ptr_14171AE88 = g_p764Obj_14D403A30;
        Func764_1403B3720();
    }
}

// @decomp va=0x1405d6050 symbol=Ent5D6_Dispatch_1405D6050 status=cleaned name=sub_1405d6050 subsys=client_entities
extern "C" DECOMP_NOINLINE void Ent5D6_Dispatch_1405D6050(Ent5D6* self, s32 idx)
{
    u8* base = reinterpret_cast<u8*>(self);
    u8* sub = (idx == -1) ? (base + 0x10) : (base + static_cast<s64>(idx) * 0x180 + 0x10);
    Ent5D6_Prep_1405D5DC0(sub, base + 0x1A90C0);
    Ent5D6_Read_14074D610(idx, base + 0x1A92F0, base + 0x1A92F4, base + 0x1A92F8, base + 0x1A92FC);
    self->vtbl->Finish(self, base + 0x1A90C0);
}

// @decomp va=0x14071e3e0 symbol=Pool71E_ScanRange_14071E3E0 status=cleaned name=sub_14071e3e0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Pool71E_ScanRange_14071E3E0(u64 range)
{
    u32 start = static_cast<u32>(range);
    u32 end = static_cast<u32>(range >> 32);
    for (u32 i = start; i < end; ++i)
    {
        u16 id = *reinterpret_cast<u16*>(g_Pool71E_1646E4680 + (static_cast<size_t>(i) + 0x17679) * 2);
        u8* entry = g_Pool71E_1646E4680 + static_cast<size_t>(id) * 40;
        if (*reinterpret_cast<u64*>(entry + 0x10) && *reinterpret_cast<s32*>(entry + 0x1C) == -1)
            Pool71E_Run_14071DFA0(entry);
    }
}

// @decomp va=0x1406220d0 symbol=RingBuf_PopOld_1406220D0 status=cleaned name=sub_1406220d0 subsys=client_entities
extern "C" DECOMP_NOINLINE void RingBuf_PopOld_1406220D0(u8* self, s32 limit)
{
    if (!self[0x8A0])
        return;
    RingBuf* rb = *reinterpret_cast<RingBuf**>(self + 0x8A8);
    if (!rb->m_uActive)
        return;
    u8* base = reinterpret_cast<u8*>(rb);
    u8* slot = base + static_cast<s64>(rb->m_nHead) * 16;
    while (slot[0] && *reinterpret_cast<s32*>(slot + 4) < limit)
    {
        slot[0] = 0;
        --rb->m_nCount;
        rb->m_nHead = static_cast<s32>((static_cast<u64>(rb->m_nHead) + 1) % 0x2EE);
        slot = base + static_cast<s64>(rb->m_nHead) * 16;
    }
}
} // namespace W5Sec_3

// --- Section: ag_s1e_entity_batch10.cpp (3 functions) ---
namespace W5Sec_4
{
namespace ClientEntityBatch10E
{
struct EntInfo
{
    void* m_pEntity; // +0x00
    u32 m_nSerial;   // +0x08
    u8 m_pad0C[0x14];
};

struct GlobalVarsBase
{
    u8 m_pad00[0x10];
    float curtime; // +0x10
};

struct ConVar
{
    u8 m_pad00[0x6C];
    s32 m_nValue; // +0x6C
};

struct MemAllocVtbl
{
    u8 m_pad00[0x08];
    void* (*Alloc)(void* self, size_t size);
    u8 m_pad10[0x18];
    void (*Free)(void* self, void* ptr);
};

struct MemAlloc
{
    MemAllocVtbl* vtbl;
};

struct SqObj16
{
    u64 value;
    u32 pad;
    u32 type;
};

struct FadeItemC
{
    u8 m_pad00[0x2D4];
    u16 m_hHandle; // +0x2D4
    u8 m_pad2D6[0x136];
    char m_szName[1]; // +0x40C
    u8 m_pad40D[0x63];
    s32 m_nFilter; // +0x470
};

struct FadeMgrVtbl
{
    u8 m_pad00[0x1D8];
    void (*OnStop)(void* self, u16 handle);
};

struct FadeMgr
{
    FadeMgrVtbl* vtbl;
};

struct ModelSysVtbl
{
    u8 m_pad00[0xA8];
    bool (*CheckA8)(void* self, void* model);
    u8 m_padB0[0x78];
    bool (*Check128)(void* self, void* model);
};

struct ModelSys
{
    ModelSysVtbl* vtbl;
};

struct Node729
{
    u8 m_pad00[0x18];
    void* m_pModel;   // +0x18
    u8 m_pad20[0x08];
    s32 m_nWeight;    // +0x28
    u8 m_pad2C[0x0C];
    Node729* m_pNext; // +0x38
};

struct MatVtbl
{
    u8 m_pad00[0x148];
    void (*SetFlag)(void* self, s32 bit, bool val);
    u8 m_pad150[0x1C8];
    u16 (*FindVar)(void* self, const char* name, s32 a3, s32 a4);
};

struct Material
{
    MatVtbl* vtbl;
};

struct Ent620Vtbl
{
    u8 m_pad00[0x3F8];
    void (*Func3F8)(void* self, s32 zero);
    u8 m_pad400[0x18];
    void (*Func418)(void* self);
};

struct Ent620
{
    Ent620Vtbl* vtbl;
};

struct Vec620
{
    void** m_pData; // +0x00
    u8 m_pad08[0x10];
    s32 m_nCount;   // +0x18
};

struct Ent896Vtbl
{
    u8 m_pad00[0x2E8];
    void (*Init)(void* self, s32 a, s32 b);
};

struct Ent896
{
    Ent896Vtbl* vtbl;
};

struct TraceLookupVtbl
{
    u8 m_pad00[0x18];
    void* (*Lookup)(void* self, s32* key);
};

struct TraceLookup
{
    TraceLookupVtbl* vtbl;
};

struct TraceObjVtbl
{
    u8 m_pad00[0x30];
    void* (*GetEnt)(void* self);
};

struct TraceObj
{
    TraceObjVtbl* vtbl;
};

struct AudioSysVtbl
{
    u8 m_pad00[0x6A0];
    bool (*IsReady)(void* self);
};

struct AudioSys
{
    AudioSysVtbl* vtbl;
};

struct SndOutVtbl
{
    u8 m_pad00[0x2B8];
    bool (*Check)(void* self, void* arg);
};

struct SndOut
{
    SndOutVtbl* vtbl;
};

struct Ent609Vtbl
{
    u8 m_pad00[0x3C0];
    bool (*Check3C0)(void* self);
};

struct Ent609
{
    Ent609Vtbl* vtbl;
    u8 m_pad08[0x75C];
    u32 m_f764; // +0x764
};

struct Pool625Vtbl
{
    u8 m_pad00[0x58];
    void (*Init)(void* self, s32 a, s32 b, bool flag);
};

struct Pool625
{
    Pool625Vtbl* vtbl;
};

struct Node6B7
{
    u8 m_pad00[0x130];
    u16 m_nPrev; // +0x130
    u16 m_nNext; // +0x132
    u8 m_pad134[0x0C];
};

struct List6B7
{
    Node6B7* m_pMem; // +0x00
    u16 m_nCap;      // +0x08
    u8 m_pad0A[0x0E];
    u16 m_nHead;     // +0x18
    u16 m_nTail;     // +0x1A
    u8 m_pad1C[0x02];
    u16 m_nCount;    // +0x1E
    u8 m_pad20[0x02];
    u16 m_nPeak;     // +0x22
};

struct Item76AVtbl
{
    u8 m_pad00[0x08];
    void (*Destroy)(void* self, s32 one);
};

struct Item76A
{
    Item76AVtbl* vtbl;
    u8 m_pad08[0x10];
    u16 m_hNode;      // +0x18
    u8 m_pad1A[0x06];
    u64 m_u20;        // +0x20
    u64 m_u28;        // +0x28
    u64 m_u30;        // +0x30
    u64 m_u38;        // +0x38
    u8 m_pad40[0x08];
    Item76A* m_pNext; // +0x48
    u64 m_u50;        // +0x50
    u8 m_pad58[0x330];
    u64 m_u388;       // +0x388
    u8 m_pad390[0x08];
    u8 m_b398;        // +0x398
    u8 m_pad399[0x03];
    float m_fl39C;    // +0x39C
};

struct Pool76A
{
    u8 m_pad00[0x10];
    Item76A* m_pFree; // +0x10
    s32 m_nCount;     // +0x18
};

struct BufPair788
{
    u8* m_pMem;     // +0x00
    s64 m_nCap;     // +0x08
    u8 m_pad10[0x08];
    s64 m_nSize;    // +0x18
};
} // namespace ClientEntityBatch10E
using namespace ClientEntityBatch10E;

extern "C" EntInfo W5S4_g_EntInfo_141F33F58[];
extern "C" s32 W5S4_g_nFadeCount_1647B4FD0;
extern "C" FadeItemC** W5S4_g_ppFadeItems_1647B4FB8;
extern "C" FadeMgr* W5S4_g_pFadeMgr_14C119A68;
extern "C" s32 W5S4_g_nSoundMode_1655B9644;
extern "C" ConVar* g_pCv6FE_142324568;
extern "C" void W5S4_Fade_StopA_14095B480(const char* name);
extern "C" void W5S4_Fade_StopB_140956660(s32 code);
extern "C" void* Get6FE_140672090(const void* a);
extern "C" u8* Get788_1407861B0();
extern "C" void Buf788_Clear_1401C8320(BufPair788* buf, s64 size);

// @decomp va=0x140750600 symbol=Fade_StopFiltered_140750600 status=cleaned name=sub_140750600 subsys=client_entities
extern "C" DECOMP_NOINLINE void Fade_StopFiltered_140750600(s32 filter)
{
    for (s32 i = W5S4_g_nFadeCount_1647B4FD0 - 1; i >= 0; --i)
    {
        FadeItemC* item = W5S4_g_ppFadeItems_1647B4FB8[i];
        if (item && (item->m_nFilter == filter || item->m_nFilter == 0 || filter == 0) && item->m_hHandle != 0xFFFF)
        {
            W5S4_g_pFadeMgr_14C119A68->vtbl->OnStop(W5S4_g_pFadeMgr_14C119A68, item->m_hHandle);
            if (item->m_szName[0])
            {
                W5S4_g_nSoundMode_1655B9644 = 2;
                W5S4_Fade_StopA_14095B480(item->m_szName);
                W5S4_Fade_StopB_140956660(4);
            }
        }
    }
}

// @decomp va=0x1406fe3b0 symbol=Ent6FE_CopyVec_1406FE3B0 status=cleaned name=sub_1406fe3b0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Ent6FE_CopyVec_1406FE3B0(const u8* src, u8* dst)
{
    if (!dst)
        return;
    void* cur = Get6FE_140672090(src);
    if (cur && cur != dst)
        return;
    u32 h = *reinterpret_cast<u32*>(dst + 0x2628);
    if (h != 0xFFFFFFFF && g_pCv6FE_142324568->m_nValue)
    {
        EntInfo& info = W5S4_g_EntInfo_141F33F58[static_cast<u16>(h)];
        if (info.m_nSerial == (h >> 16) && info.m_pEntity)
        {
            u8* ent = static_cast<u8*>(info.m_pEntity);
            *reinterpret_cast<u32*>(ent + 0x134C) = *reinterpret_cast<const u32*>(src + 0x0C);
            *reinterpret_cast<u32*>(ent + 0x1350) = *reinterpret_cast<const u32*>(src + 0x10);
            *reinterpret_cast<u32*>(ent + 0x1354) = *reinterpret_cast<const u32*>(src + 0x14);
            return;
        }
    }
    *reinterpret_cast<u32*>(dst + 0x2188) = *reinterpret_cast<const u32*>(src + 0x0C);
    *reinterpret_cast<u32*>(dst + 0x218C) = *reinterpret_cast<const u32*>(src + 0x10);
    *reinterpret_cast<u32*>(dst + 0x2190) = *reinterpret_cast<const u32*>(src + 0x14);
}

// @decomp va=0x140788e20 symbol=Buf788_ClearAll_140788E20 status=cleaned name=sub_140788e20 subsys=client_entities
extern "C" DECOMP_NOINLINE void Buf788_ClearAll_140788E20()
{
    u8* base = Get788_1407861B0();
    if (!base)
        return;
    for (s32 i = 0; i < *reinterpret_cast<s32*>(base + 0xC00); ++i)
    {
        BufPair788* pair = reinterpret_cast<BufPair788*>(base + static_cast<s64>(i) * 0x40 + 0x400);
        pair[0].m_nSize = 0;
        if (pair[0].m_nCap < 0)
        {
            Buf788_Clear_1401C8320(&pair[0], -pair[0].m_nCap);
            if (pair[0].m_nCap < 0)
                pair[0].m_nSize = pair[0].m_nCap;
        }
        pair[1].m_nSize = 0;
        if (pair[1].m_nCap < 0)
        {
            Buf788_Clear_1401C8320(&pair[1], -pair[1].m_nCap);
            if (pair[1].m_nCap < 0)
                pair[1].m_nSize = pair[1].m_nCap;
        }
    }
    *reinterpret_cast<s32*>(base + 0xC00) = 0;
}
} // namespace W5Sec_4

// --- Section: ag_s1e_entity_batch11.cpp (3 functions) ---
namespace W5Sec_5
{
namespace ClientEntityBatch11E
{
struct EntInfo
{
    void* m_pEntity; // +0x00
    u32 m_nSerial;   // +0x08
    u8 m_pad0C[0x14];
};

struct ConVar
{
    u8 m_pad00[0x6C];
    s32 m_nValue; // +0x6C
};

struct MemAllocVtbl
{
    u8 m_pad00[0x08];
    void* (*Alloc)(void* self, size_t size);
    u8 m_pad10[0x18];
    void (*Free)(void* self, void* ptr);
};

struct MemAlloc
{
    MemAllocVtbl* vtbl;
};

struct ListElem5EC
{
    void* m_pObj;  // +0x00
    u8 m_pad08[0x02];
    u16 m_nNext;   // +0x0A
    u8 m_pad0C[0x04];
};

struct MatSysVtbl
{
    u8 m_pad00[0x3F0];
    void* (*GetCtx)(void* self);
};

struct MatSys
{
    MatSysVtbl* vtbl;
};

struct MatCtxVtbl
{
    u8 m_pad00[0x08];
    void (*Release)(void* self);
    u8 m_pad10[0x128];
    void (*Bind)(void* self, void* target);
};

struct MatCtx
{
    MatCtxVtbl* vtbl;
};

struct HwCfgVtbl
{
    u8 m_pad00[0xD0];
    void* (*Query)(void* self, const char* name, void* a3);
    u8 m_padD8[0x10];
    u8* (*GetCaps)(void* self);
};

struct HwCfg
{
    HwCfgVtbl* vtbl;
};

struct Item728Vtbl
{
    u8 m_pad00[0x78];
    void (*Unbind)(void* self, s32 negOne);
    u8 m_pad80[0x70];
    void (*Release)(void* self);
};

struct Item728
{
    Item728Vtbl* vtbl;
};

struct Item6F1Vtbl
{
    u8 m_pad00[0x18];
    void (*StepA)(void* self);
    u8 m_pad20[0x10];
    void (*StepB)(void* self);
};

struct Item6F1
{
    Item6F1Vtbl* vtbl;
};

struct InputSys6F1Vtbl
{
    u8 m_pad00[0x58];
    u8* (*GetState)(void* self);
};

struct InputSys6F1
{
    InputSys6F1Vtbl* vtbl;
};

struct Sys702Vtbl
{
    u8 m_pad00[0x98];
    bool (*Check98)(void* self);
};

struct Sys702
{
    Sys702Vtbl* vtbl;
};

struct SqSlot
{
    u32 m_nType;
    u8 m_pad04[0x04];
    u8* m_pObj;
};

struct SqVM
{
    u8 m_pad00[0x54];
    s32 m_nBase;      // +0x54
    u8 m_pad58[0x20];
    s32 m_nTop;       // +0x78
    u8 m_pad7C[0x0C];
    SqSlot* m_pStack; // +0x88
};

struct HandlePair889
{
    u32 m_hEnt;  // +0x00
    s32 m_nKind; // +0x04
};

struct Owner889
{
    u8 m_pad00[0x04];
    HandlePair889 m_pairs[16]; // +0x04
    s32 m_nCount;              // +0x84
};
} // namespace ClientEntityBatch11E
using namespace ClientEntityBatch11E;

extern "C" MemAlloc* W5S5_g_pMemAlloc_14D40B538;
extern "C" MatSys* W5S5_g_pMatSys_14D40B378;
extern "C" InputSys6F1* g_pInputSys_167F508D8;
extern "C" void* g_p728Vtbl00_141429478;
extern "C" void* g_p728Vtbl18_14142AA78;
extern "C" void* g_p728VtblBase_1413EA028;
extern "C" MemAlloc* W5S5_MemAlloc_Get_140462930();
extern "C" void Func6F1_A_140486BD0(void* state, bool flag);
extern "C" void Func6F1_B_140487110(void* state, bool flag);
extern "C" void Str728_Reset_140479900(void* sub);
extern "C" void Base728_Dtor_14083B410(void* self);
extern "C" const char* StrChr_14119E744(const char* s, s32 ch);
extern "C" s32 StrCmpI_140466D30(const char* a, const char* b);
extern "C" void StrNCpy_1411BD6D0(char* dst, const char* src, size_t n);
extern "C" char* StrTok_1411BC25C(char* s, const char* delim);

// @decomp va=0x1406f16c0 symbol=List6F1_RunAll_1406F16C0 status=cleaned name=sub_1406f16c0 subsys=client_entities
extern "C" DECOMP_NOINLINE void List6F1_RunAll_1406F16C0(u8* self)
{
    for (s32 i = 0; i < *reinterpret_cast<s32*>(self + 0x28); ++i)
    {
        Item6F1* item = (*reinterpret_cast<Item6F1***>(self + 0x10))[i];
        item->vtbl->StepA(item);
    }
    u8* state = g_pInputSys_167F508D8->vtbl->GetState(g_pInputSys_167F508D8);
    *reinterpret_cast<s32*>(state + 0x2B8) = 0;
    *reinterpret_cast<s32*>(state + 0x2D8) = 0;
    for (s32 i = 0; i < *reinterpret_cast<s32*>(self + 0x28); ++i)
    {
        Item6F1* item = (*reinterpret_cast<Item6F1***>(self + 0x10))[i];
        item->vtbl->StepB(item);
    }
    u8* state2 = g_pInputSys_167F508D8->vtbl->GetState(g_pInputSys_167F508D8);
    Func6F1_A_140486BD0(state2, true);
    Func6F1_B_140487110(state2, true);
}

// @decomp va=0x1407288a0 symbol=Obj728_Dtor_1407288A0 status=cleaned name=sub_1407288a0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Obj728_Dtor_1407288A0(u8* self)
{
    *reinterpret_cast<void**>(self) = &g_p728Vtbl00_141429478;
    *reinterpret_cast<void**>(self + 0x18) = &g_p728Vtbl18_14142AA78;
    Str728_Reset_140479900(self + 0x20);
    Item728* item = *reinterpret_cast<Item728**>(self + 0x88);
    if (item && W5S5_g_pMatSys_14D40B378)
    {
        item->vtbl->Unbind(item, -1);
        (*reinterpret_cast<Item728**>(self + 0x88))->vtbl->Release(*reinterpret_cast<Item728**>(self + 0x88));
        *reinterpret_cast<Item728**>(self + 0x88) = nullptr;
    }
    if (*reinterpret_cast<void**>(self + 0x38))
        Str728_Reset_140479900(self + 0x20);
    MemAlloc* alloc = W5S5_g_pMemAlloc_14D40B538;
    if (!alloc)
    {
        alloc = W5S5_MemAlloc_Get_140462930();
        W5S5_g_pMemAlloc_14D40B538 = alloc;
    }
    alloc->vtbl->Free(alloc, *reinterpret_cast<void**>(self + 0x58));
    *reinterpret_cast<void**>(self) = &g_p728VtblBase_1413EA028;
    Base728_Dtor_14083B410(self);
}

// @decomp va=0x1405cd3b0 symbol=StrList_Contains_1405CD3B0 status=cleaned name=sub_1405cd3b0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool StrList_Contains_1405CD3B0(const char* list, const char* target)
{
    if (!StrChr_14119E744(list, ';'))
        return StrCmpI_140466D30(list, target) == 0;
    char buf[0x100];
    StrNCpy_1411BD6D0(buf, list, sizeof(buf));
    buf[0xFF] = '\0';
    for (char* tok = StrTok_1411BC25C(buf, ";"); tok; tok = StrTok_1411BC25C(nullptr, ";"))
    {
        if (StrCmpI_140466D30(target, tok) == 0)
            return true;
    }
    return false;
}
} // namespace W5Sec_5
} // namespace ag_u9

// --- Merged from c_client_ops_37.cpp ---
namespace ag_u10 {
// Wave 5 client_entities exact matches: small helpers, state mutators, and virtual methods.

// --- Section: ag_s1e_entity_small.cpp (12 functions) ---
namespace W5Sec_0
{
namespace ClientEntitySmallE
{
struct EntInfo
{
    void* m_pEntity; // +0x00
    u32 m_nSerial;   // +0x08
    u8 m_pad0C[0x14];
};

struct GlobalVarsBase
{
    u8 m_pad00[0x10];
    float curtime;  // +0x10
    u8 m_pad14[0x14];
    float frametime; // +0x28
};

struct NetworkFlagEntry
{
    u32 m_nFlags; // +0x00
    u8 m_pad04[0x0C];
};

struct NetworkDirtyEntry
{
    u8 m_pad00[0x2C44];
    u32 m_nFlags; // +0x2C44
    u8 m_pad2C48[0x0C];
};

struct NetworkDirtyTable
{
    u8 m_pad00[0x2C44];
    u32 m_nFlags; // +0x2C44
};

struct EntDirtyState
{
    u8 m_pad00[0x441];
    u8 m_nState441; // +0x441
    u8 m_pad442[0x0F];
    u8 m_nState451; // +0x451
    u8 m_pad452[0x2F0];
    u16 m_nEdict;   // +0x742
};

struct ScaledValueEnt
{
    u8 m_pad00[0x3C8];
    float m_flScale;     // +0x3C8
    u8 m_pad3CC[0x1E74];
    u8* m_pDataTable;    // +0x2240
};

struct EngineVtbl
{
    u8 m_pad00[0x220];
    const char* (*GetEntityField)(void* self, void* ent, const char* key);
    u8 m_pad228[0x400];
    bool (*IsServerActive)(void* self);
    u8 m_pad630[0x240];
    void (*ExecuteClientCmd)(void* self, const char* cmd);
};

struct EngineClient
{
    EngineVtbl* vtbl;
};

struct PlayerLocalVtbl
{
    u8 m_pad00[0x548];
    void (*OnLocalAction)(void* self);
};

struct PlayerLocal
{
    PlayerLocalVtbl* vtbl;
};

struct ParticleRenderVtbl
{
    u8 m_pad00[0x180];
    void* (*GetContext)(void* self);
    u8 m_pad188[0x68];
    void (*SetBounds)(void* self, s32* outA, s32* outB, void* ctx);
};

struct ParticleRenderSys
{
    ParticleRenderVtbl* vtbl;
};

struct ParticleData
{
    u8 m_pad00[0x1A0];
    float m_flLifetime; // +0x1A0
};

struct ParticleState
{
    u8 m_pad00[0x70];
    float m_flEndTime;   // +0x70
    float m_flStartTime; // +0x74
    u8 m_pad78[0x20];
    ParticleData* m_pData; // +0x98
};

struct ParticleSysEnt
{
    u8 m_pad00[0xAB8];
    ParticleState* m_pState; // +0xAB8
};

struct ParticleClock
{
    u8 m_pad00[0x250];
    float m_flTime; // +0x250
};

struct PlayerStringSysVtbl
{
    u8 m_pad00[0x20];
    const char* (*Lookup)(void* self, s32 id);
};

struct PlayerStringSys
{
    PlayerStringSysVtbl* vtbl;
};

struct PlayerNameEnt
{
    u8 m_pad00[0x2240];
    u8* m_pData;   // +0x2240
    u8 m_pad2248[0x1F58];
    s32 m_nNameId; // +0x41A0
};

struct PlayerFlagsVtbl
{
    u8 m_pad00[0x68];
    bool (*CheckBlocked)(void* self, void* player);
};

struct PlayerFlagsSys
{
    PlayerFlagsVtbl* vtbl;
};

struct PlayerFlagsEnt
{
    u8 m_pad00[0x741];
    u8 m_bFlag741; // +0x741
    u8 m_pad742[0x02];
    u8 m_bBit744;  // +0x744
};

struct PlayerPostThinkEnt
{
    u8 m_pad00[0xA2C];
    u8 m_bPrev;     // +0xA2C
    u8 m_padA2D;
    u8 m_bCur;      // +0xA2E
    u8 m_padA2F[0x1229];
    u8 m_bActive;   // +0x1C58
    u8 m_pad1C59[0x4AB];
    u8 m_bTarget;   // +0x2104
    u8 m_pad2105[0x198E];
    u8 m_bHasState; // +0x3A93
};

struct MoveLinearEnt
{
    u8 m_pad00[0x440];
    u8 m_sub440[0x2C]; // +0x440
    u8 m_nMode;        // +0x46C
};

struct ScrubReader
{
    u8 m_pad00[0x04];
    s32 m_nArgCount;    // +0x04
    u8 m_pad08[0x410];
    const char* m_pArg; // +0x418
};

struct SqVMState
{
    u8 m_pad00[0x4428];
    void* m_pErrorCtx; // +0x4428
    u8 m_pad4430[0x08];
    s32 m_nHasError;   // +0x4438
};

struct SqVM
{
    u8 m_pad00[0x60];
    SqVMState* m_pShared; // +0x60
};

struct SqObject
{
    u64 value;
    u32 pad;
    u32 type;
};

struct StatData
{
    u8 m_pad00[0x1B58];
    s32 m_nCount;  // +0x1B58
    u8 m_pad1B5C[0x28];
    u8 m_bInvalid; // +0x1B84
};

struct StatFadeData
{
    u8 m_pad00[0x1428];
    float m_flStartTime; // +0x1428
};

struct BucketEnt
{
    u8 m_pad00[0x8D8];
    u16 m_nSlot[1]; // +0x8D8
};

struct BucketTable
{
    volatile long m_nCount; // +0x00
    u8 m_pad04[0x04];
    void* m_pEntries[0x8000]; // +0x08
};

struct Vec4
{
    float x, y, z, w;
};

struct PackedRecord
{
    u64 a;
    u64 b;
    s32 c;
    float d;
};

struct AlignMsg
{
    u8 m_pad00[0x08];
    u64 m_uField08;  // +0x08
    Vec4 m_vec10;    // +0x10
    s32 m_nField20;  // +0x20
    float m_flField24; // +0x24
};

struct ListFreeNode
{
    u8 m_pad00[0x08];
    u8* m_pMem;   // +0x08
    u8 m_pad10[0x12];
    u16 m_nCount; // +0x22
    u16 m_nHead;  // +0x24
};

struct KeyEventCtx
{
    u8 m_pad00[0x10];
    void* m_pData; // +0x10
};

struct KeyValData
{
    u8 m_pad00[0x50];
    u64 m_uKey0;  // +0x50
    u32 m_uKey1;  // +0x58
};

struct SlotTrackerEnt
{
    u8 m_pad00[0x3E8];
    s32 m_nFlag3E8;     // +0x3E8
    u8 m_pad3EC[0x24AC];
    u32 m_hTarget;      // +0x2898
    u8 m_pad289C[0x2C];
    s32 m_nCount28C8;   // +0x28C8
};

struct EntityNodeBase
{
    u8 m_pad00[0x480];
    u32 m_fFlags; // +0x480
};

struct EntityNodeVtbl
{
    u8 m_pad00[0x198];
    bool (*Check)(void* self);
};

struct EntityNode
{
    EntityNodeVtbl* vtbl;
    u8 m_pad08[0x478];
    u32 m_fFlags; // +0x480
};

struct EntityCheckParam
{
    u8 m_pad00[0x5C];
    u8 m_bFlag5C; // +0x5C
};

struct EntityCheckInfo
{
    u8 m_pad00[0x30];
    float m_flValue; // +0x30
    u8 m_pad34[0x04];
    u8 m_bFlag38;    // +0x38
    u8 m_bFlag39;    // +0x39
};

struct MemAllocVtbl
{
    u8 m_pad00[0x08];
    void* (*Alloc)(void* self, size_t size);
    u8 m_pad10[0x18];
    void (*Free)(void* self, void* ptr);
};

struct MemAlloc
{
    MemAllocVtbl* vtbl;
};

struct AnimObj
{
    u8 m_pad00[0x18];
    u16 m_hNode; // +0x18
};

struct CInputObj
{
    void* vtbl;
    u8 m_pad08[0xE50];
    u8 m_subE58[0x28]; // +0xE58
};

struct Handle32Obj
{
    u8 m_pad00[0x94];
    float m_flValue; // +0x94
    u8 m_pad98[0x04];
};
} // namespace ClientEntitySmallE
namespace B4
{
struct EntInfo
{
    void* m_pEntity; // +0x00
    u32 m_nSerial;   // +0x08
    u8 m_pad0C[0x14];
};

struct ConVar
{
    u8 m_pad00[0x6C];
    s32 m_nValue; // +0x6C
};

struct SqVMState
{
    u8 m_pad00[0x4428];
    void* m_pErrorCtx; // +0x4428
    u8 m_pad4430[0x08];
    s32 m_nHasError;   // +0x4438
};

struct SqRefObj
{
    void** vtbl;
    s32 m_nRefCount; // +0x08
};

struct SqSlot
{
    u32 m_nType; // +0x00
    u8 m_pad04[0x04];
    union
    {
        s32 m_nVal;
        SqRefObj* m_pRef;
        u8* m_pStr;
    };
};

struct SqArgInt
{
    u8 m_pad00[0x10];
    u32 m_nType; // +0x10
    u8 m_pad14[0x04];
    s32 m_nVal;  // +0x18
};

struct SqArgIntBool
{
    u8 m_pad00[0x10];
    u32 m_nType; // +0x10
    u8 m_pad14[0x04];
    s32 m_nVal;  // +0x18
    u8 m_pad1C[0x0C];
    s32 m_nBool; // +0x28
};

struct SqArgTwoInt
{
    u8 m_pad00[0x10];
    u32 m_nType1; // +0x10
    u8 m_pad14[0x04];
    s32 m_nVal1;  // +0x18
    u32 m_nType2; // +0x20
    u8 m_pad24[0x04];
    s32 m_nVal2;  // +0x28
};

struct SqArgObjTwoInt
{
    u8 m_pad00[0x10];
    u8 m_obj10[0x10]; // +0x10
    u32 m_nType1;     // +0x20
    u8 m_pad24[0x04];
    s32 m_nVal1;      // +0x28
    u32 m_nType2;     // +0x30
    u8 m_pad34[0x04];
    s32 m_nVal2;      // +0x38
};

struct SqArgStr
{
    u8 m_pad00[0x18];
    u8* m_pStr; // +0x18
};

struct SqArgFloat2
{
    u8 m_pad00[0x24];
    float x; // +0x24
    float y; // +0x28
};

struct SqVM
{
    u8 m_pad00[0x58];
    void* m_pArgs;        // +0x58
    SqVMState* m_pShared; // +0x60
    u8 m_pad68[0x10];
    s32 m_nTop;           // +0x78
    u8 m_pad7C[0x0C];
    SqSlot* m_pStack;     // +0x88
};

struct SlotItem
{
    s32 m_nType;   // +0x00
    s32 m_nKey;    // +0x04
    u32 m_uHandle; // +0x08
    s32 m_nVal;    // +0x0C
    s32 m_v[3];    // +0x10
};

struct Entry11FD0
{
    u8 m_pad00[0x08];
    u8 m_pad08[0x0C];
    u8 m_bVal;   // +0x14
    u8 m_bValid; // +0x15
    u8 m_pad16[0x02];
};

struct Vec3
{
    float x, y, z;
};

struct MemAllocVtbl
{
    u8 m_pad00[0x28];
    void (*Free)(void* self, void* ptr);
};

struct MemAlloc
{
    MemAllocVtbl* vtbl;
};

struct StepEnt
{
    u8 m_pad00[0x1300];
    s32 m_nStep; // +0x1300
};

struct EntA0C_Vtbl
{
    u8 m_pad00[0x4E0];
    bool (*Check4E0)(void* self);
};

struct EntA0C
{
    EntA0C_Vtbl* vtbl;
    u8 m_pad08[0xA04];
    s32 m_nState; // +0xA0C
};

struct Ent2998
{
    u8 m_pad00[0x2998];
    u32 m_hTarget; // +0x2998
};

struct Shared5EE_Vtbl
{
    u8 m_pad00[0x800];
    bool (*IsReady)(void* self);
};

struct Shared5EE
{
    Shared5EE_Vtbl* vtbl;
    u8 m_pad08[0x10B0];
    u8* m_pData;   // +0x10B8
    u8 m_pad10C0[0x10];
    s32 m_nCount;  // +0x10D0
    u8 m_pad10D4[0x04];
    u8 m_bInit;    // +0x10D8
};

struct FadeItem
{
    u8 m_pad00[0x2D4];
    u16 m_hHandle; // +0x2D4
    u8 m_pad2D6[0x136];
    char m_szName[0x6F]; // +0x40C
    u8 m_bFlag47B;       // +0x47B
};

struct FadeMgrVtbl
{
    u8 m_pad00[0x1D0];
    void (*OnStop)(void* self, u16 handle);
};

struct FadeMgr
{
    FadeMgrVtbl* vtbl;
};

struct NestedItemVtbl
{
    u8 m_pad00[0x70];
    void (*Process)(void* self, void* data);
};

struct NestedItem
{
    NestedItemVtbl* vtbl;
};

struct NestedGroup
{
    u8 m_pad00[0x28];
    s32 m_nCount; // +0x28
    u8 m_pad2C[0x04];
    u8* m_pItems; // +0x30
    u8 m_pad38[0x08];
};

struct ViewRenderPair
{
    u8 m_pad00[0x48];
    u8* m_pInner; // +0x48
};

struct ViewRenderObjVtbl
{
    u8 m_pad00[0x08];
    void (*Func08)(void* self);
    u8 m_pad10[0x08];
    void (*Func18)(void* self, void* arg);
    u8 m_pad20[0x50];
    void (*Func70)(void* self, void* arg);
};

struct ViewRenderObj
{
    ViewRenderObjVtbl* vtbl;
    u8 m_pad08[0x48];
    void* m_pParam; // +0x50
};

struct EngineVtbl
{
    u8 m_pad00[0x6A8];
    void (*Func6A8)(void* self, s32 arg);
    u8 m_pad6B0[0x18];
    void (*Func6C8)(void* self);
};

struct EngineClient
{
    EngineVtbl* vtbl;
};

struct InputVtbl
{
    u8 m_pad00[0x240];
    void (*NotifyKey)(void* self, bool down, s32 code);
};

struct InputObj
{
    InputVtbl* vtbl;
    u8 m_pad08[0x84];
    u8 m_bFlag8C; // +0x8C
};

struct InputSysVtbl
{
    u8 m_pad00[0x70];
    s32 (*HandleKey)(void* self, bool down, s32 code);
};

struct InputSys
{
    InputSysVtbl* vtbl;
};

struct CollEntVtbl
{
    u8 m_pad00[0x08];
    bool (*IsIgnored)(void* self);
    u8 m_pad10[0x60];
    void* (*GetData)(void* self);
};

struct CollEnt
{
    CollEntVtbl* vtbl;
};

struct CollData
{
    CollEnt* m_pEnts[2]; // +0x00
    s32 m_nSlots[2];     // +0x10
    u8 m_pad18[0x08];
    float m_flEnergy;    // +0x20
};

struct ResetTargetVtbl
{
    u8 m_pad00[0x328];
    void (*Update)(void* self);
};

struct ResetTarget
{
    ResetTargetVtbl* vtbl;
    u8 m_pad08[0x3E0];
    s32 m_n3E8;     // +0x3E8
    u8 m_pad3EC[0x54];
    u8 m_b440;      // +0x440
    u8 m_pad441[0x300];
    u8 m_b741;      // +0x741
    u16 m_nEdict;   // +0x742
    u8 m_pad744[0x47C];
    u8 m_subBC0[0x10]; // +0xBC0
};

struct ResetOwner
{
    u8 m_pad00[0x452];
    u8 m_n452;        // +0x452
    u8 m_pad453[0x2319];
    u8 m_b276C;       // +0x276C
    u8 m_pad276D[0x9CF];
    u32 m_hTarget;    // +0x313C
};

struct MultiVtblObj
{
    void* vtbl00;
    u8 m_pad08[0x08];
    void* vtbl10;
    void* vtbl18;
    void* vtbl20;
    void* vtbl28;
    u8 m_pad30[0x12D0];
    u8 m_b1300; // +0x1300
};

struct Ent709
{
    u8 m_pad00[0x118];
    u32 m_h118;     // +0x118
    u8 m_pad11C[0x912];
    u8 m_bA2E;      // +0xA2E
    u8 m_padA2F[0x201D];
    s32 m_n2A4C;    // +0x2A4C
    u8 m_pad2A50[0x6E8];
    u32 m_h3138;    // +0x3138
};

struct DissolveOuterVtbl
{
    u8 m_pad00[0x40];
    const Vec3* (*GetOrigin)(void* self);
};

struct DissolveOuter
{
    DissolveOuterVtbl* vtbl;
};

struct DissolveSubVtbl
{
    u8 m_pad00[0x98];
    void (*GetBounds)(void* self, Vec3* outMins, Vec3* outMaxs);
};

struct DissolveSub
{
    DissolveSubVtbl* vtbl;
};

struct DissolveEnt
{
    u8 m_pad00[0x108];
    u32 m_hTarget; // +0x108
};

struct SlotMatchVtbl
{
    u8 m_pad00[0x518];
    bool (*IsValid)(void* self);
};

struct SlotMatchEnt
{
    SlotMatchVtbl* vtbl;
    u8 m_pad08[0xA00];
    u32 m_hSlots[8]; // +0xA08
};

struct NetVarDef
{
    u8 m_pad00[0x0C];
    s32 m_nType;   // +0x0C
    s32 m_nOffset; // +0x10
    u8 m_pad14[0x24];
};

struct NetVarSysVtbl
{
    u8 m_pad00[0x768];
    u32* (*GetHandle)(void* self, u32* out, s32 offset);
};

struct NetVarSys
{
    NetVarSysVtbl* vtbl;
};

struct ResObjVtbl
{
    u8 m_pad00[0x18];
    s32 (*GetId)(void* self);
    u8 m_pad20[0x58];
    void (*Unbind)(void* self, s32 id);
    u8 m_pad80[0x70];
    void (*Release)(void* self);
};

struct ResObj
{
    ResObjVtbl* vtbl;
};

struct Res3Obj
{
    void* vtbl;
    u8 m_pad08[0x1A93E0];
    ResObj* m_pResA; // +0x1A93E8
    u8 m_bOwnA;      // +0x1A93F0
    u8 m_pad1A93F1[0x07];
    ResObj* m_pResB; // +0x1A93F8
    u8 m_bOwnB;      // +0x1A9400
    u8 m_pad1A9401[0x9F];
    ResObj* m_pResC; // +0x1A94A0
    u8 m_bOwnC;      // +0x1A94A8
};

struct WeaponCloneVtbl
{
    u8 m_pad00[0x328];
    void (*Update)(void* self);
};

struct WeaponCloneEnt
{
    WeaponCloneVtbl* vtbl;
    u8 m_pad08[0x3E4];
    u32 m_nMode;     // +0x3EC
    u8 m_pad3F0[0x354];
    s32 m_n744;      // +0x744
    u8 m_pad748[0xBF0];
    u8* m_pOwner;    // +0x1338
};

struct NameEntryInner
{
    u8 m_pad00[0x1E8];
    const char* m_pszName; // +0x1E8
    u8 m_pad1F0[0x10];
    u64 m_uLen;            // +0x200
};

struct NameEntryItem
{
    u8 m_pad00[0x98];
    NameEntryInner* m_pInner; // +0x98
};

struct NameEntryWrap
{
    u8 m_pad00[0x20];
    NameEntryItem* m_pItem; // +0x20
};

struct NameEntryList
{
    u8 m_pad00[0x10];
    NameEntryWrap* m_pEntries; // +0x10
    u8 m_pad18[0x10];
    s32 m_nCount;              // +0x28
};

struct NamedRec80
{
    u8 m_pad00[0x08];
    const char* m_pszName; // +0x08
    u8 m_pad10[0x70];
};

struct NamedVec80
{
    NamedRec80* m_pData; // +0x00
    u8 m_pad08[0x10];
    s32 m_nCount;        // +0x18
};

struct NodeLink
{
    void* m_pKey;     // +0x00
    u8 m_pad08[0x08];
    NodeLink* m_pNext; // +0x10
    NodeLink* m_pPrev; // +0x18
};

struct NodeOwnerVtbl
{
    u8 m_pad00[0x08];
    NodeLink* (*GetList)(void* self);
};

struct NodeOwner
{
    NodeOwnerVtbl* vtbl;
};

struct UnlinkTarget
{
    u8 m_pad00[0x8BC];
    u32 m_bPad0 : 1; // +0x8BC
    u32 m_bActive : 1;
};

struct PropDef
{
    u16 m_nType; // +0x00
    u8 m_pad02[0x02];
    u32 m_nOff;  // +0x04
};

struct SqObj16
{
    u64 value;
    u32 pad;
    u32 type;
};

struct SettingTableVtbl
{
    u8 m_pad00[0x10];
    void (*Notify)(void* self, const char* str);
};

struct SettingTable
{
    SettingTableVtbl* vtbl;
};
} // namespace B4
using namespace ClientEntitySmallE;

extern "C" EngineClient* g_pEngineClient_14D415040;
extern "C" u32 g_nNameOffset_142385CC8;
extern "C" PlayerStringSys* g_pStringSys_14D413E20;
extern "C" u8 g_bScrubLoaded_142348AA1;
extern "C" u8 g_ScrubCtx_142348AC0[];
extern "C" const char g_szEmpty_141324120[];
extern "C" MemAlloc* g_pMemAlloc_14D40B538;
extern "C" void* g_pInputVtbl1_1413FFCE8;
extern "C" void* g_pInputVtbl2_1413F9BB0;
extern "C" void (*g_pSubDtor_1412969A0)(void*);
extern "C" void* g_pAllocObjVtbl_1413E3878;
extern "C" void Sq_RaiseError2_141055B50(void* ctx, SqVM* vm);
extern "C" void Player_ReparseSub_1407ECA50();
extern "C" s32 Sq_PushInt_1408B7B30(SqVM* vm, s32 a, s32 b);
extern "C" s32 Scrub_Validate_140645320(const char* path);
extern "C" void Scrub_Reset_140697C30(u8* ctx);
extern "C" void MoveLinear_Base_14061DE50(MoveLinearEnt* self, s32 state);
extern "C" void MoveLinear_Reset_1407F12F0(u8* sub);
extern "C" void CInput_Delete_14117FCF0(void* ptr, size_t size);
extern "C" MemAlloc* MemAlloc_Get_140462930();
extern "C" B4::ConVar* b4_WeaponCv_141F299A8;
extern "C" B4::FadeMgr* b4_pFadeMgr_14C119A68;
extern "C" s32 b4_nFadeCount_1647B4FD0;
extern "C" B4::FadeItem** b4_ppFadeItems_1647B4FB8;
extern "C" void* b4_pRenderSys_14D40B378;
extern "C" s32 b4_nCollFlag_1655B9644;
extern "C" void b4_Step_Base_1407D7E40(B4::StepEnt* self, s32 mode);
extern "C" void b4_Step_Apply_1407C0AF0(B4::StepEnt* self, s32 idx, B4::StepEnt* other);
extern "C" void b4_Fade_StopA_14095B480(const char* name);
extern "C" void b4_Fade_StopB_140956660(s32 code);
extern "C" void b4_Res_Create_14032C590(B4::ResObj** dst, void* a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7);
extern "C" bool b4_Weapon_CheckA_140A3AF50(u8* owner);
extern "C" bool b4_Weapon_CheckB_140A3ACA0(u8* owner);
extern "C" void b4_Weapon_Base_140617DC0(B4::WeaponCloneEnt* self);
extern "C" void b4_Weapon_AltA_1407D7290(B4::WeaponCloneEnt* self, float v, s32 zero);
extern "C" void b4_Weapon_AltB_1405FB4C0(B4::WeaponCloneEnt* self);

// @decomp va=0x1407896c0 symbol=Ent_GetName_1407896C0 status=cleaned name=sub_1407896c0 subsys=client_entities
extern "C" DECOMP_NOINLINE const char* Ent_GetName_1407896C0(void* ent)
{
    const char* name = g_pEngineClient_14D415040->vtbl->GetEntityField(g_pEngineClient_14D415040, ent, "name");
    const char* result = g_szEmpty_141324120;
    if (name)
        result = name;
    return result;
}

// @decomp va=0x14086b980 symbol=PlayerSettings_ReparseServer_14086B980 status=cleaned name=sub_14086b980 subsys=client_entities
extern "C" DECOMP_NOINLINE void PlayerSettings_ReparseServer_14086B980()
{
    if (g_pEngineClient_14D415040->vtbl->IsServerActive(g_pEngineClient_14D415040))
    {
        Player_ReparseSub_1407ECA50();
        g_pEngineClient_14D415040->vtbl->ExecuteClientCmd(g_pEngineClient_14D415040, "_playerSettings_reparse_Server");
    }
}

// @decomp va=0x1408edad0 symbol=Sq_PushPairAndCheck_1408EDAD0 status=cleaned name=sub_1408edad0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Sq_PushPairAndCheck_1408EDAD0(SqVM* vm)
{
    s32 ret = Sq_PushInt_1408B7B30(vm, 0x16, 2);
    if (vm->m_pShared->m_nHasError)
    {
        Sq_RaiseError2_141055B50(vm->m_pShared->m_pErrorCtx, vm);
        return -1;
    }
    return ret;
}

// @decomp va=0x140645430 symbol=Scrub_ResetIfValid_140645430 status=cleaned name=sub_140645430 subsys=client_entities
extern "C" DECOMP_NOINLINE void Scrub_ResetIfValid_140645430(ScrubReader* reader)
{
    if (reader->m_nArgCount < 2)
        return;
    const char* arg = reader->m_pArg;
    if (!arg || !arg[0])
        return;
    if (Scrub_Validate_140645320(arg) != 0)
        return;
    g_bScrubLoaded_142348AA1 = 0;
    Scrub_Reset_140697C30(g_ScrubCtx_142348AC0);
}

// @decomp va=0x14063bfa0 symbol=C_FuncMoveLinear_vfunc6_14063BFA0 status=cleaned name=C_FuncMoveLinear::vfunc_6 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_FuncMoveLinear_vfunc6_14063BFA0(MoveLinearEnt* self, s32 state)
{
    MoveLinear_Base_14061DE50(self, state);
    if (state == 1 && self->m_nMode != 6)
    {
        MoveLinear_Reset_1407F12F0(self->m_sub440);
        self->m_nMode = 6;
    }
}

// @decomp va=0x140866550 symbol=Player_GetDisplayName_140866550 status=cleaned name=sub_140866550 subsys=client_entities
extern "C" DECOMP_NOINLINE const char* Player_GetDisplayName_140866550(PlayerNameEnt* self)
{
    if (self->m_nNameId > 0)
    {
        const char* str = g_pStringSys_14D413E20->vtbl->Lookup(g_pStringSys_14D413E20, self->m_nNameId);
        if (str && str[0])
            return str;
    }
    return *reinterpret_cast<const char**>(self->m_pData + g_nNameOffset_142385CC8);
}

// @decomp va=0x1406fe560 symbol=CInput_VectorDtor_1406FE560 status=cleaned name=CInput::vector_dtor subsys=client_entities
extern "C" DECOMP_NOINLINE CInputObj* CInput_VectorDtor_1406FE560(CInputObj* self, u32 flags)
{
    self->vtbl = &g_pInputVtbl1_1413FFCE8;
    g_pSubDtor_1412969A0(self->m_subE58);
    self->vtbl = &g_pInputVtbl2_1413F9BB0;
    if (flags & 1)
        CInput_Delete_14117FCF0(self, 0xE80);
    return self;
}

// @decomp va=0x1405da400 symbol=AllocObj_Create_1405DA400 status=cleaned name=sub_1405da400 subsys=client_entities
extern "C" DECOMP_NOINLINE void* AllocObj_Create_1405DA400()
{
    MemAlloc* alloc = g_pMemAlloc_14D40B538;
    if (!alloc)
    {
        alloc = MemAlloc_Get_140462930();
        g_pMemAlloc_14D40B538 = alloc;
    }
    u8* obj = static_cast<u8*>(alloc->vtbl->Alloc(alloc, 0x20));
    if (obj)
    {
        *reinterpret_cast<void**>(obj) = &g_pAllocObjVtbl_1413E3878;
        *reinterpret_cast<u64*>(obj + 0x08) = 0;
        *reinterpret_cast<u32*>(obj + 0x10) = 9;
        *reinterpret_cast<u64*>(obj + 0x14) = 0xFFFF;
        *reinterpret_cast<float*>(obj + 0x1C) = 1.0f;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x140600780 symbol=StepEnt_SetStep_140600780 status=cleaned name=sub_140600780 subsys=client_entities
extern "C" DECOMP_NOINLINE void StepEnt_SetStep_140600780(B4::StepEnt* self, s32 target)
{
    s32 cur = self->m_nStep;
    if (target < cur)
    {
        b4_Step_Base_1407D7E40(self, 0x10);
        cur = self->m_nStep;
        while (cur >= target)
        {
            b4_Step_Apply_1407C0AF0(self, cur, self);
            --cur;
        }
    }
    else if (target > cur)
    {
        do
        {
            b4_Step_Apply_1407C0AF0(self, cur, self);
            ++cur;
        } while (cur < target);
    }
    self->m_nStep = target;
}

// @decomp va=0x140753c40 symbol=Fade_StopAllFlagged_140753C40 status=cleaned name=sub_140753c40 subsys=client_entities
extern "C" DECOMP_NOINLINE void Fade_StopAllFlagged_140753C40()
{
    for (s32 i = b4_nFadeCount_1647B4FD0 - 1; i >= 0; --i)
    {
        B4::FadeItem* item = b4_ppFadeItems_1647B4FB8[i];
        if (item && item->m_hHandle != 0xFFFF && item->m_bFlag47B)
        {
            b4_pFadeMgr_14C119A68->vtbl->OnStop(b4_pFadeMgr_14C119A68, item->m_hHandle);
            if (item->m_szName[0])
            {
                b4_nCollFlag_1655B9644 = 2;
                b4_Fade_StopA_14095B480(item->m_szName);
                b4_Fade_StopB_140956660(3);
            }
        }
    }
}

// @decomp va=0x1405cf2b0 symbol=Res_Recreate_1405CF2B0 status=cleaned name=sub_1405cf2b0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Res_Recreate_1405CF2B0(B4::ResObj** slot, s32 id, void* param)
{
    if (*slot && (*slot)->vtbl->GetId(*slot) == id)
        return false;
    if (*slot && b4_pRenderSys_14D40B378)
    {
        (*slot)->vtbl->Unbind(*slot, -1);
        (*slot)->vtbl->Release(*slot);
        *slot = nullptr;
    }
    b4_Res_Create_14032C590(slot, param, 0x0A, id, id, 0x1B, 0x104030C);
    return true;
}

// @decomp va=0x14062d620 symbol=C_CombatWeaponClone_vfunc101_14062D620 status=cleaned name=C_CombatWeaponClone::vfunc_101 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_CombatWeaponClone_vfunc101_14062D620(B4::WeaponCloneEnt* self)
{
    u32 mode = *reinterpret_cast<u32*>(self->m_pOwner + 0x3EC);
    if (b4_Weapon_CheckA_140A3AF50(self->m_pOwner))
    {
        mode &= ~0x20u;
        if (b4_Weapon_CheckB_140A3ACA0(self->m_pOwner))
            mode &= ~1u;
    }
    else
    {
        mode |= 0x20u;
    }
    if (mode != self->m_nMode)
    {
        self->m_nMode = mode;
        self->vtbl->Update(self);
    }
    b4_Weapon_Base_140617DC0(self);
    if (!self->m_n744 && !b4_WeaponCv_141F299A8->m_nValue)
        b4_Weapon_AltA_1407D7290(self, -1.0f, 0);
    else
        b4_Weapon_AltB_1405FB4C0(self);
}
} // namespace W5Sec_0

// --- Section: ag_s1e_entity_helpers.cpp (14 functions) ---
namespace W5Sec_1
{
namespace ClientEntityHelpersE
{
struct EntInfo
{
    void* m_pEntity; // +0x00
    u32 m_nSerial;   // +0x08
    u8 m_pad0C[0x14];
};

struct GlobalVarsBase
{
    u8 m_pad00[0x10];
    float curtime;   // +0x10
    u8 m_pad14[0x14];
    float frametime; // +0x28
};

struct ConVar
{
    u8 m_pad00[0x6C];
    s32 m_nValue; // +0x6C
};

struct ConVarVtbl
{
    u8 m_pad00[0x80];
    void (*SetBool)(void* self, bool value);
};

struct ConVarEx
{
    ConVarVtbl* vtbl;
    u8 m_pad08[0x64];
    s32 m_nValue; // +0x6C
};

struct Vec3
{
    float x, y, z;
};

struct SqVMState
{
    u8 m_pad00[0x4428];
    void* m_pErrorCtx; // +0x4428
    u8 m_pad4430[0x08];
    s32 m_nHasError;   // +0x4438
};

struct SqString
{
    u8 m_pad00[0x40];
    char m_szText[1]; // +0x40
};

struct SqSlot
{
    u32 m_nType;     // +0x00
    u8 m_pad04[0x04];
    SqString* m_pStr; // +0x08
};

struct SqParam
{
    u8 m_pad00[0x10];
    u8 m_obj10[0x10]; // +0x10
    u32 m_nType;      // +0x20
    u8 m_pad24[0x04];
    s32 m_nVal;       // +0x28
};

struct SqParam1
{
    u8 m_pad00[0x10];
    u32 m_nType; // +0x10
    u8 m_pad14[0x04];
    s32 m_nVal;  // +0x18
};

struct SqParamStr
{
    u8 m_pad00[0x18];
    SqString* m_pStr; // +0x18
};

struct SqVM
{
    u8 m_pad00[0x58];
    void* m_pArgs;        // +0x58
    SqVMState* m_pShared; // +0x60
    u8 m_pad68[0x10];
    s32 m_nTop;           // +0x78
    u8 m_pad7C[0x0C];
    SqSlot* m_pStack;     // +0x88
};

struct EngineVtbl
{
    u8 m_pad00[0xB8];
    void (*ExecuteClientCmd)(void* self, const char* cmd);
};

struct EngineClient
{
    EngineVtbl* vtbl;
};

struct StringTableVtbl
{
    u8 m_pad00[0x50];
    const char* (*GetString)(void* self, s32 index);
};

struct StringTable
{
    StringTableVtbl* vtbl;
};

struct MemAllocVtbl
{
    u8 m_pad00[0x08];
    void* (*Alloc)(void* self, size_t size);
    u8 m_pad10[0x18];
    void (*Free)(void* self, void* ptr);
};

struct MemAlloc
{
    MemAllocVtbl* vtbl;
};

struct URLButtonVtbl
{
    u8 m_pad00[0x240];
    void (*Repaint)(void* self, s32 a2, s32 a3);
    u8 m_pad248[0x6A0];
    void (*InvalidateLayout)(void* self);
};

struct URLButton
{
    URLButtonVtbl* vtbl;
    u8 m_pad08[0x316];
    u16 m_nFlags; // +0x31E
};

struct LoopEnt
{
    u8 m_pad00[0x520];
    u8 m_bFlag520; // +0x520
    u8 m_pad521[0x2DB];
    u8 m_bFlag7FC; // +0x7FC
};

struct StatFadeData
{
    u8 m_pad00[0x1428];
    float m_flStartTime; // +0x1428
};

struct SubRecord1A0
{
    u32 m_nVal;        // +0x00
    u8 m_bFlag;        // +0x04
    u8 m_pad05[0x03];
    u8 m_data[0x188];  // +0x08
    u8 m_pad190[0x10];
};

struct MultiVtblBase
{
    void* vtbl00;
    u8 m_pad08[0x08];
    void* vtbl10;
    void* vtbl18;
    void* vtbl20;
    void* vtbl28;
    u8 m_pad30[0x12D2];
    u16 m_w1302;  // +0x1302
    s32 m_n1304;  // +0x1304
    u8 m_pad1308[0x18];
    s32 m_n1320;  // +0x1320
    u8 m_pad1324[0xA4];
    u64 m_u13C8;  // +0x13C8
    s32 m_n13D0;  // +0x13D0
    u8 m_pad13D4[0x38];
    u8 m_b140C;   // +0x140C
    u8 m_pad140D[0x13];
    u8 m_b1420;   // +0x1420
};

struct KeyFieldResult
{
    void* m_pValue; // +0x00
    u8 m_pad08[0x06];
    u16 m_nType;    // +0x0E
};

struct KeyFieldOut
{
    void* m_pValue;
};

struct SimpleEmitter
{
    void* vtbl;
    const char* m_pszName; // +0x08
    u8 m_sub10[0x130];     // +0x10
    u64 m_u140;            // +0x140
    u32 m_u148;            // +0x148
    u32 m_u14C;            // +0x14C
    u32 m_u150;            // +0x150
};

struct SimpleColorSrc
{
    u8 m_pad00[0x40];
    u8 r, g, b; // +0x40
};

struct EntParentVtbl
{
    u8 m_pad00[0x558];
    void* (*GetChild)(void* self);
    u8 m_pad560[0x30];
    void* (*GetOwner)(void* self);
};

struct EntParent
{
    EntParentVtbl* vtbl;
    u8 m_pad08[0x38C];
    u32 m_fFlags; // +0x394
};

struct Player135Vtbl
{
    u8 m_pad00[0x4B8];
    bool (*CheckAllowed)(void* self);
};

struct Player135
{
    Player135Vtbl* vtbl;
    u8 m_pad08[0x38C];
    u32 m_fFlags;    // +0x394
    u8 m_pad398[0x690];
    u32 m_nMaskA28;  // +0xA28
    u8 m_bFlagA2C;   // +0xA2C
    u8 m_padA2D;
    u8 m_bFlagA2E;   // +0xA2E
    u8 m_padA2F[0x3063];
    u8 m_bFlag3A92;  // +0x3A92
};

struct VehicleEnt
{
    u8 m_pad00[0x1304];
    u32 m_hDriver;   // +0x1304
    u8 m_pad1308[0x18];
    u8 m_bFlag1320;  // +0x1320
};

struct StatusOwnerEnt
{
    u8 m_pad00[0x9D0];
    void* m_pPlugin; // +0x9D0
};

struct StatusPluginEnt
{
    u8 m_pad00[0x43C];
    u32 m_hOwner; // +0x43C
};

struct CascadeLightVtbl
{
    u8 m_pad00[0x328];
    void (*UpdateState)(void* self);
};

struct CascadeLight
{
    CascadeLightVtbl* vtbl;
    u8 m_pad08[0x3E4];
    u32 m_nMode;      // +0x3EC
    u8 m_pad3F0[0xE8];
    s32 m_nIndex;     // +0x4D8
    u8 m_pad4DC[0x2D0];
    float m_flTime;   // +0x7AC
    u8 m_pad7B0[0x27D];
    u8 m_bFlagA2D;    // +0xA2D
};

struct ShadowSysVtbl
{
    u8 m_pad00[0x1E8];
    void (*SetActive)(void* self, bool active);
};

struct ShadowSys
{
    ShadowSysVtbl* vtbl;
};

struct CollisionEventData
{
    u8 m_pad00[0x1C];
    float m_flSpeed;  // +0x1C
    float m_flEnergy; // +0x20
};

struct CollisionEventSys
{
    u8 m_pad00[0xA8];
    s32 m_nDepth; // +0xA8
};

struct SaveScopeVtbl
{
    void (*Restore)(void* self, s32 state);
    s32 (*Save)(void* self);
    u8 m_pad10[0x08];
    void (*Finish)(void* self, s32 a2, s32 a3);
};

struct SaveScope
{
    SaveScopeVtbl* vtbl;
};

struct PosHolder
{
    u8 m_pad00[0x124];
    Vec3 m_vecPos; // +0x124
};

struct PosOwner
{
    u8 m_pad00[0x2800];
    u8 m_bTransform; // +0x2800
};

struct PosCtx
{
    u8 m_pad00[0x08];
    PosOwner* m_pOwner;  // +0x08
    PosHolder* m_pHolder; // +0x10
};

struct BroadcastNode
{
    u8 m_pad00[0x31C];
    s32 m_nParam;         // +0x31C
    u8 m_pad320[0x10];
    BroadcastNode* m_pNext; // +0x330
};

struct SmoothEnt
{
    u8 m_pad00[0x4050];
    float m_flStartTime; // +0x4050
    float m_flDuration;  // +0x4054
    float m_flStartVal;  // +0x4058
    float m_flTargetVal; // +0x405C
};

struct ModelCheckVtbl
{
    u8 m_pad00[0x58];
    void* (*GetParent)(void* self);
};

struct ModelCheckSub
{
    ModelCheckVtbl* vtbl;
};

struct ModelCheckEntVtbl
{
    u8 m_pad00[0x2E0];
    void (*Func2E0)(void* self);
    u8 m_pad2E8[0x40];
    void (*Func328)(void* self);
};

struct ModelCheckEnt
{
    ModelCheckEntVtbl* vtbl;
    u8 m_pad08[0x08];
    ModelCheckSub m_sub10; // +0x10
    u8 m_pad18[0x90];
    s16 m_nIndex;          // +0xA8
    u8 m_padAA[0x3AE];
    u8 m_sub458[0x3C8];    // +0x458
    u8 m_sub820[0x10];     // +0x820
};

struct FlagTreeNode
{
    u8 m_pad00[0xE4];
    u32 m_fFlags;                // +0xE4
    u8 m_padE8[0x80];
    FlagTreeNode* m_pNext;       // +0x168
    u8 m_pad170[0x30];
    FlagTreeNode* m_pFirstChild; // +0x1A0
    u8 m_pad1A8[0x738];
    u8 m_bFlag8E0;               // +0x8E0
};

struct FlagTreeEntry
{
    u8 m_pad00[0x20];
    FlagTreeNode* m_pNode; // +0x20
};

struct FlagTreeList
{
    u8 m_pad00[0x10];
    FlagTreeEntry* m_pEntries; // +0x10
    u8 m_pad18[0x10];
    s32 m_nCount;              // +0x28
};

struct ViewModelEnt
{
    u8 m_pad00[0x16D8];
    u32 m_hOwner; // +0x16D8
};

struct VramObjVtbl
{
    u8 m_pad00[0x130];
    void (*SetLowVram)(void* self, bool low);
};

struct VramObj
{
    VramObjVtbl* vtbl;
};

struct VramCfg
{
    u8 m_pad00[0x4A8];
    u32 m_nVramMB; // +0x4A8
};

struct VramInfo
{
    u8 m_pad00[0x410];
    VramCfg* m_pCfg; // +0x410
    u8 m_pad418[0x98];
    VramObj* m_pObj; // +0x4B0
};

struct Shared693OuterVtbl
{
    u8 m_pad00[0x3A0];
    void (*SetVal)(void* self, float value);
};

struct Shared693Outer
{
    Shared693OuterVtbl* vtbl;
};

struct Shared693Ent
{
    u8 m_pad00[0x37C];
    u32 m_fFlags;  // +0x37C
    u8 m_pad380[0x696];
    u8 m_bFlagA16; // +0xA16
};

struct TitanEnt
{
    u8 m_pad00[0x1A40];
    u32 m_hTarget;       // +0x1A40
    u8 m_pad1A44[0x4C];
    u16 m_w1A90;         // +0x1A90
    u8 m_b1A92;          // +0x1A92
    u16 m_w1A93;         // +0x1A93
    u8 m_pad1A95[0x13];
    float m_flStartTime; // +0x1AA8
    u8 m_pad1AAC[0x10];
    s32 m_n1ABC;         // +0x1ABC
    float m_fl1AC0;      // +0x1AC0
};

struct ModelPropVtbl
{
    u8 m_pad00[0x58];
    void* (*GetExtra)(void* self);
};

struct ModelPropEnt
{
    ModelPropVtbl* vtbl;
    u8 m_pad08[0x10C8];
    void* m_pCached; // +0x10D0
};

struct NameEntry
{
    u8 m_pad00[0x38];
    s32 m_nIndex; // +0x38
};

struct CompareInner
{
    u8 m_pad00[0x1E8];
    const char* m_pszName; // +0x1E8
    u8 m_pad1F0[0x10];
    u64 m_uLen;            // +0x200
};

struct CompareOuter
{
    u8 m_pad00[0x98];
    CompareInner* m_pInner; // +0x98
};

struct RopeNode
{
    u8 m_pad00[0xE9C];
    s32 m_nData; // +0xE9C
};

struct RopeRegVtbl
{
    u8 m_pad00[0x10];
    bool (*Register)(void* self, void* ent);
};

struct RopeReg
{
    RopeRegVtbl* vtbl;
};

struct DispatchItemVtbl
{
    u8 m_pad00[0x198];
    void (*Notify)(void* self, void* ent, void* ctx);
};

struct DispatchItem
{
    DispatchItemVtbl* vtbl;
};

struct DispatchData
{
    u8 m_pad00[0x228];
    DispatchItem** m_ppItems; // +0x228
};

struct DispatchHolder
{
    u8 m_pad00[0x98];
    DispatchData* m_pData; // +0x98
};

struct DispatchNode
{
    DispatchHolder* m_pHolder; // +0x00
    u8 m_pad08[0x08];
    u16 m_nIndex;              // +0x10
    s16 m_nMode;               // +0x12
};

struct NotifyPanelVtbl
{
    u8 m_pad00[0x210];
    void (*SetInfo)(void* self, void* info);
};

struct NotifyPanel
{
    NotifyPanelVtbl* vtbl;
};

struct NotifyGlobal
{
    u8 m_pad00[0xA19];
    u8 m_bEnabled; // +0xA19
};

struct TriggerObj
{
    u8 m_pad00[0xA80];
    char m_szFlag[1]; // +0xA80
};

struct SqTriggerCfg
{
    u8 m_pad00[0x2B8];
    bool (*IsEnabled)(void* self);
};

struct SqTriggerSys
{
    SqTriggerCfg* vtbl;
};
} // namespace ClientEntityHelpersE
namespace ClientEntityBatch3E
{
struct EntInfo
{
    void* m_pEntity; // +0x00
    u32 m_nSerial;   // +0x08
    u8 m_pad0C[0x14];
};

struct ConVar
{
    u8 m_pad00[0x6C];
    s32 m_nValue; // +0x6C
};

struct EngineVtbl
{
    u8 m_pad00[0x28];
    void (*Func28)(void* self, const char* arg, void* out);
    u8 m_pad30[0x7C8];
    bool (*IsActive7F8)(void* self);
    u8 m_pad800[0x08];
    bool (*IsActive808)(void* self);
    u8 m_pad810[0x188];
    bool (*IsActive998)(void* self);
    u8 m_pad9A0[0xD0];
    s32 (*GetIntA70)(void* self);
    u8 m_padA78[0x2E0];
    void* (*GetSpecInfo)(void* self);
    u8 m_padD60[0x18];
    bool (*QueryD78)(void* self, void* a, void* b, void* c, u8* out);
};

struct EngineClient
{
    EngineVtbl* vtbl;
};

struct RenderSysVtbl
{
    u8 m_pad00[0x180];
    u8* (*GetMode)(void* self);
    u8 m_pad188[0x2B8];
    const char* (*Resolve440)(void* self, const char* arg);
};

struct RenderSys
{
    RenderSysVtbl* vtbl;
};

struct DisplaySysVtbl
{
    u8 m_pad00[0x18];
    void (*GetDims)(void* self, s32* outW, s32* outH);
};

struct DisplaySys
{
    DisplaySysVtbl* vtbl;
};

struct HudCheckSysVtbl
{
    u8 m_pad00[0x58];
    u8* (*GetState)(void* self);
    u8 m_pad60[0xA8];
    bool (*IsEnabled108)(void* self);
};

struct HudCheckSys
{
    HudCheckSysVtbl* vtbl;
};

struct GameUiSysVtbl
{
    u8 m_pad00[0xA0];
    s32 (*GetStateA0)(void* self);
};

struct GameUiSys
{
    GameUiSysVtbl* vtbl;
};

struct InputMapSysVtbl
{
    u8 m_pad00[0x78];
    bool (*Check78)(void* self, void* ptr);
};

struct InputMapSys
{
    InputMapSysVtbl* vtbl;
};

struct SqVMState
{
    u8 m_pad00[0x4428];
    void* m_pErrorCtx; // +0x4428
    u8 m_pad4430[0x08];
    s32 m_nHasError;   // +0x4438
};

struct SqString
{
    u8 m_pad00[0x40];
    char m_szText[1]; // +0x40
};

struct SqParam2Int
{
    u8 m_pad00[0x10];
    u8 m_obj10[0x10]; // +0x10
    u32 m_nType;      // +0x20
    u8 m_pad24[0x04];
    s32 m_nVal;       // +0x28
};

struct SqParam3IntBool
{
    u8 m_pad00[0x10];
    u8 m_obj10[0x10]; // +0x10
    u32 m_nType;      // +0x20
    u8 m_pad24[0x04];
    s32 m_nVal;       // +0x28
    u8 m_pad2C[0x0C];
    s32 m_nBool;      // +0x38
};

struct SqParam2StrOpt
{
    u8 m_pad00[0x10];
    u8 m_obj10[0x10]; // +0x10
    u8 m_pad20[0x08];
    SqString* m_pStr; // +0x28
    u32 m_nOptType;   // +0x30
};

struct SqParam3StrOpt
{
    u8 m_pad00[0x10];
    u8 m_obj10[0x10];  // +0x10
    u8 m_pad20[0x08];
    SqString* m_pStr1; // +0x28
    u8 m_pad30[0x08];
    SqString* m_pStr2; // +0x38
};

struct SqParam4Res
{
    u8 m_pad00[0x10];
    u32 m_nType1;      // +0x10
    u8 m_pad14[0x04];
    s32 m_nVal1;       // +0x18
    u8 m_pad1C[0x08];
    u8 m_pos24[0x0C];  // +0x24
    u8 m_obj30[0x10];  // +0x30
    u32 m_nType2;      // +0x40
    u8 m_pad44[0x04];
    s32 m_nVal2;       // +0x48
};

struct SqVM
{
    u8 m_pad00[0x58];
    void* m_pArgs;        // +0x58
    SqVMState* m_pShared; // +0x60
};

struct SqObj16
{
    u64 a;
    u64 b;
};

struct TeamCheckEnt
{
    u8 m_pad00[0xA8];
    s16 m_nTeam;       // +0xA8
    u8 m_padAA[0x776];
    u8 m_sub820[0x10]; // +0x820
    u8 m_pad830[0x1294];
    u32 m_hParent;     // +0x1AC4
    u8 m_pad1AC8[0x38];
    s32 m_nLastTeam;   // +0x1B00
};

struct ParentFlagEnt
{
    u8 m_pad00[0x26B2];
    u8 m_bActive; // +0x26B2
};

struct SlotItem
{
    s32 m_nType;   // +0x00
    s32 m_nKey;    // +0x04
    u32 m_uHandle; // +0x08
    s32 m_nVal;    // +0x0C
    s32 m_v[3];    // +0x10
};

struct SlotHandleSrc
{
    u8 m_pad00[0x08];
    u32 m_hEnt; // +0x08
};

struct LinkedNodeA
{
    u8 m_pad00[0x130];
    u16 m_nPrev; // +0x130
    u16 m_nNext; // +0x132
    u8 m_pad134[0x0C];
};

struct LinkedListA
{
    u8* m_pMem;   // +0x00
    u8 m_pad08[0x10];
    u16 m_nHead;  // +0x18
    u16 m_nTail;  // +0x1A
    u16 m_nFree;  // +0x1C
    u16 m_nCount; // +0x1E
    u8 m_pad20[0x02];
    u16 m_nPeak;  // +0x22
};

struct LinkedNodeB
{
    u8 m_pad00[0x04];
    u16 m_nPrev; // +0x04
    u16 m_nNext; // +0x06
};

struct LinkedListB
{
    LinkedNodeB* m_pMem; // +0x00
    u32 m_nAlloc;        // +0x08
    u8 m_pad0C[0x0C];
    u32 m_nHead;         // +0x18
    u32 m_nTail;         // +0x1C
    u32 m_nFree;         // +0x20
    u32 m_nCount;        // +0x24
    u8 m_pad28[0x04];
    u32 m_nPeak;         // +0x2C
};

struct LinkedNodeC
{
    u8 m_pad00[0x08];
    u16 m_nPrev; // +0x08
    u16 m_nNext; // +0x0A
};

struct LinkedListC
{
    LinkedNodeC* m_pMem; // +0x00
    u32 m_nAlloc;        // +0x08
    u8 m_pad0C[0x0C];
    u32 m_nHead;         // +0x18
    u32 m_nTail;         // +0x1C
    u32 m_nFree;         // +0x20
    u32 m_nCount;        // +0x24
    u8 m_pad28[0x04];
    u32 m_nPeak;         // +0x2C
};

struct LinkedNodeD
{
    u8 m_pad00[0x10];
    u16 m_nPrev; // +0x10
    u16 m_nNext; // +0x12
};

struct LinkedListD
{
    LinkedNodeD* m_pMem; // +0x00
    u16 m_nAlloc;        // +0x08
    u8 m_pad0A[0x0E];
    u16 m_nHead;         // +0x18
    u16 m_nTail;         // +0x1A
    u16 m_nFree;         // +0x1C
    u16 m_nCount;        // +0x1E
    u8 m_pad20[0x02];
    u16 m_nPeak;         // +0x22
};

struct NetVarDef
{
    u8 m_pad00[0x0C];
    s32 m_nType;   // +0x0C
    s32 m_nOffset; // +0x10
    u8 m_pad14[0x24];
};

struct NetVarSysVtbl
{
    u8 m_pad00[0x748];
    bool (*GetBool)(void* self, s32 offset);
};

struct NetVarSys
{
    NetVarSysVtbl* vtbl;
};

struct SpecInfo
{
    u8 m_pad00[0x178];
    s32 m_nCount; // +0x178
    u8 m_pad17C[0x83];
    u8 m_bActive; // +0x1FF
    u8 m_pad200[0x118];
    u8 m_entries[1]; // +0x318
};

struct PlayerCheckVtbl
{
    u8 m_pad00[0x550];
    u8* (*AsPlayer)(void* self);
};

struct PlayerCheckEnt
{
    PlayerCheckVtbl* vtbl;
};

struct Player2220
{
    u8 m_pad00[0x2220];
    void* m_pKey; // +0x2220
};

struct Player135Veh
{
    u8 m_pad00[0x1304];
    u32 m_hDriver; // +0x1304
};

struct Player135Loc
{
    u8 m_pad00[0x2628];
    u32 m_hVehicle; // +0x2628
};

struct ChildFlagEnt
{
    u8 m_pad00[0x58];
    u32 m_fFlags;    // +0x58
    u8 m_pad5C[0x7B0];
    u32 m_hChild;    // +0x80C
    u32 m_hSibling;  // +0x810
};

struct Node68C
{
    u8 m_pad00[0x08];
    u32 m_nId;    // +0x08
    u8 m_pad0C[0xCD0];
    u8 m_bAdded;  // +0xCDC
};

struct VecGrow
{
    s32* m_pMem;   // +0x00
    s64 m_nCap;    // +0x08
    u8 m_pad10[0x08];
    s32 m_nCount;  // +0x18
};

struct RingEntry
{
    u8 m_bValid; // +0x00
    u8 m_pad01[0x03];
    s32 m_nTick; // +0x04
    u8 m_pad08[0x08];
};

struct RingBuf
{
    RingEntry m_entries[0x2EE]; // +0x0000
    u8 m_bEnabled;              // +0x2EE0
    u8 m_pad2EE1[0x0F];
    s32 m_nHead;                // +0x2EF0
    s32 m_nCount;               // +0x2EF4
};

struct RingOwner
{
    u8 m_pad00[0x8A8];
    RingBuf* m_pBuf; // +0x8A8
};

struct SaveItem
{
    u8 m_pad00[0x20];
    s32 m_nValue; // +0x20
};

struct ModelPropSubVtbl
{
    u8 m_pad00[0x58];
    void* (*GetExtra)(void* self);
};

struct ModelPropSub
{
    ModelPropSubVtbl* vtbl;
};

struct ModelPropEnt
{
    u8 m_pad00[0x10];
    ModelPropSub m_sub10; // +0x10
    u8 m_pad18[0x10A0];
    u8 m_sub10B8[0x20];   // +0x10B8
    u8 m_bInit;           // +0x10D8
    u8 m_pad10D9[0x07];
    void* m_pData;        // +0x10E0
};

struct StateCopySrc
{
    u8 m_pad00[0x08];
    s32 m_nId;       // +0x08
    u8 m_pad0C[0x3A5C];
    u8 m_b3A68;      // +0x3A68
    u8 m_pad3A69[0x03];
    u32 m_hRef;      // +0x3A6C
    s32 m_v3A70[3];  // +0x3A70
    s32 m_v3A7C[3];  // +0x3A7C
    s32 m_n3A88;     // +0x3A88
};

struct StateCopyDst
{
    s32 m_v00[3];   // +0x00
    u8 m_pad0C[0x0C];
    s32 m_v18[3];   // +0x18
    u8 m_pad24[0x2C];
    s32 m_n50;      // +0x50
    u8 m_pad54[0x18];
    u8 m_b6C;       // +0x6C
    u8 m_pad6D[0x07];
    s32 m_n74;      // +0x74
    u8 m_pad78[0x04];
    s32 m_n7C;      // +0x7C
};

struct ItemState
{
    u8 m_pad00[0x08];
    u8 m_bFlag08; // +0x08
};

struct ItemCheckEnt
{
    u8 m_pad00[0x3E8];
    u8 m_pad3E8[0x00];
};

struct Ent3E8Vtbl
{
    u8 m_pad00[0x138];
    bool (*Check138)(void* self);
};

struct Ent3E8
{
    Ent3E8Vtbl* vtbl;
};

struct Ent3E8Holder
{
    u8 m_pad00[0x3E8];
    Ent3E8* m_pObj; // +0x3E8
};

struct DbgItemVtbl
{
    u8 m_pad00[0x30];
    void (*Reset)(void* self);
};

struct DbgItem
{
    DbgItemVtbl* vtbl;
};

struct DbgList
{
    u8 m_pad00[0x10];
    DbgItem** m_ppItems; // +0x10
    u8 m_pad18[0x10];
    s32 m_nCount;        // +0x28
};

struct DbgState
{
    u8 m_pad00[0x2B8];
    s32 m_n2B8; // +0x2B8
    u8 m_pad2BC[0x1C];
    s32 m_n2D8; // +0x2D8
};

struct PanelCanDraw
{
    u8 m_pad00[0xE48];
    void* m_pCtx; // +0xE48
};

struct GroupListEntry
{
    u8 m_pad00[0x18];
    s32 m_nCount;   // +0x18
    u8 m_pad1C[0x04];
    u8* m_pItem;    // +0x20
};

struct GroupList
{
    u8 m_pad00[0x10];
    GroupListEntry* m_pEntries; // +0x10
    u8 m_pad18[0x10];
    s32 m_nCount;               // +0x28
};

struct ChildEntAA
{
    u8 m_pad00[0x98];
    void* m_pModel; // +0x98
    u8 m_padA0[0x0A];
    u8 m_bAA;       // +0xAA
};

struct SubPtr40
{
    u8 m_pad00[0x10];
    void* m_pPtr; // +0x10
};

struct LinkNode4
{
    u8 m_pad00[0x08];
    s32 m_nPrev; // +0x08
    s32 m_nNext; // +0x0C
};

struct Vec2Int
{
    u8 m_pad00[0x2130];
    u64 m_uKey; // +0x2130
};
} // namespace ClientEntityBatch3E
using namespace ClientEntityHelpersE;

extern "C" EntInfo g_EntInfo_141F33F58[];
extern "C" const char W5S1_g_szEmpty_141324120[];
extern "C" NotifyGlobal* g_pNotifyGlobal_168160A78;
extern "C" SaveScope* g_pSaveScope_14D415020;
extern "C" u8 g_bSkipSaveA_1423312E8;
extern "C" u8 g_bSkipSaveB_1423312F8;
extern "C" void LoopEnt_Base_1405EC360(LoopEnt* self);
extern "C" void LoopEnt_StepA_1407C0BE0(LoopEnt* self, s32 i);
extern "C" void LoopEnt_StepB_1407C1360(LoopEnt* self, s32 i);
extern "C" void Notify_Build_14075E530(void* buf, const char* msg, float a3, float a4);
extern "C" void Weapon_GetKeyField_1408B3D10(KeyFieldResult* out, const char* weapon, const char* mods, const char* field);
extern "C" void Sq_Error_1408DDB70(const char* fmt, const char* fn, const char* field, const char* weapon);
extern "C" void Save_Run_1409A7570(void* self, void* arg);
extern "C" void ModelCheck_Base_1407D7E40(ModelCheckEnt* self, s32 mode);
extern "C" bool ModelCheck_Query_1407DBE00(ModelCheckEnt* self, s32 idx);
extern "C" void ModelCheck_Post_1409048D0(u8* sub, s32 arg);
extern "C" void ModelCheck_Reset_1407F17D0(u8* sub);
extern "C" void StatusPlugin_Base_140621D70(StatusPluginEnt* self);
extern "C" void Ent_SetState_14089E300(void* ent, bool a2, bool a3);
extern "C" ClientEntityBatch3E::EntInfo g_EntInfo3_141F33F58[];
extern "C" ClientEntityBatch3E::EngineClient* g_pEngineClient3_14D415040;
extern "C" ClientEntityBatch3E::HudCheckSys* g_pHudCheckSys_167F508D8;
extern "C" u8 g_bSkipSaveA3_1423312E8;
extern "C" u8 g_bSkipSaveB3_1423312F8;
extern "C" u8 g_bSaveCacheValid_167F507EC;
extern "C" u8 g_bSaveCacheReady_14D47521F;
extern "C" u8* g_pSaveSrc_14D414740;
extern "C" u8 g_SaveDst_1641FEDE0[];
extern "C" void TeamEnt_Post_1409048D0(u8* sub, s32 arg);
extern "C" void Memmove_14119E100(void* dst, const void* src, size_t size);
extern "C" void ModelProp_Init_1407CA870(ClientEntityBatch3E::ModelPropEnt* self);
extern "C" void ModelProp_Pre_1405EEA00(ClientEntityBatch3E::ModelPropEnt* self, void* data);
extern "C" void ModelProp_Eval_1405EEBC0(ClientEntityBatch3E::ModelPropEnt* self, u8* sub, s32 idx, void* a4, void* a5);
extern "C" void Dbg_FinishA_140486BD0(ClientEntityBatch3E::DbgState* state, bool flag);
extern "C" void Dbg_FinishB_140487110(ClientEntityBatch3E::DbgState* state, bool flag);

// @decomp va=0x140602100 symbol=shared_vfunc_602100_140602100 status=cleaned name=shared_vfunc_602100 subsys=client_entities
extern "C" DECOMP_NOINLINE void shared_vfunc_602100_140602100(LoopEnt* self)
{
    LoopEnt_Base_1405EC360(self);
    if (self->m_bFlag7FC || self->m_bFlag520)
    {
        for (s32 i = 0; i < 9; ++i)
            LoopEnt_StepA_1407C0BE0(self, i);
    }
    for (s32 i = 0; i < 4; ++i)
        LoopEnt_StepB_1407C1360(self, i);
}

// @decomp va=0x14075e600 symbol=NotifyPanel_Show_14075E600 status=cleaned name=sub_14075e600 subsys=client_entities
extern "C" DECOMP_NOINLINE void NotifyPanel_Show_14075E600(NotifyPanel* self, const char* msg)
{
    if (g_pNotifyGlobal_168160A78->m_bEnabled && msg && msg[0])
    {
        u8 buf[80];
        *reinterpret_cast<s32*>(buf) = 1;
        Notify_Build_14075E530(buf, msg, 0.0f, 1.0f);
        self->vtbl->SetInfo(self, buf);
    }
    else
    {
        self->vtbl->SetInfo(self, nullptr);
    }
}

// @decomp va=0x1408b4150 symbol=Weapon_GetKeyFieldAsset_WithMods_1408B4150 status=cleaned name=sub_1408b4150 subsys=client_entities
extern "C" DECOMP_NOINLINE KeyFieldOut* Weapon_GetKeyFieldAsset_WithMods_1408B4150(KeyFieldOut* out, const char* weapon, const char* mods, const char* field)
{
    KeyFieldResult res;
    Weapon_GetKeyField_1408B3D10(&res, weapon, mods, field);
    if (res.m_nType == 0)
    {
        out->m_pValue = const_cast<char*>(W5S1_g_szEmpty_141324120);
        return out;
    }
    if (res.m_nType != 0x22)
    {
        Sq_Error_1408DDB70("%s: Field %s for weapon %s is not an asset.", "Client_GetWeaponInfoFileKeyFieldAsset_WithMods_Global", field, weapon);
        out->m_pValue = const_cast<char*>(W5S1_g_szEmpty_141324120);
        return out;
    }
    out->m_pValue = res.m_pValue;
    return out;
}

// @decomp va=0x1408b40d0 symbol=Weapon_GetKeyFieldAsset_1408B40D0 status=cleaned name=sub_1408b40d0 subsys=client_entities
extern "C" DECOMP_NOINLINE KeyFieldOut* Weapon_GetKeyFieldAsset_1408B40D0(KeyFieldOut* out, const char* weapon, const char* field)
{
    KeyFieldResult res;
    Weapon_GetKeyField_1408B3D10(&res, weapon, nullptr, field);
    if (res.m_nType == 0)
    {
        out->m_pValue = const_cast<char*>(W5S1_g_szEmpty_141324120);
        return out;
    }
    if (res.m_nType != 0x22)
    {
        Sq_Error_1408DDB70("%s: Field %s for weapon %s is not an asset.", "Client_GetWeaponInfoFileKeyFieldAsset_Global", field, weapon);
        out->m_pValue = const_cast<char*>(W5S1_g_szEmpty_141324120);
        return out;
    }
    out->m_pValue = res.m_pValue;
    return out;
}

// @decomp va=0x140804b90 symbol=SaveScope_Execute_140804B90 status=cleaned name=sub_140804b90 subsys=client_entities
extern "C" DECOMP_NOINLINE void SaveScope_Execute_140804B90(void* self, void* arg)
{
    s32 saved = g_pSaveScope_14D415020->vtbl->Save(g_pSaveScope_14D415020);
    if (!g_bSkipSaveA_1423312E8 || g_bSkipSaveB_1423312F8)
        Save_Run_1409A7570(self, arg);
    g_pSaveScope_14D415020->vtbl->Restore(g_pSaveScope_14D415020, saved);
    g_pSaveScope_14D415020->vtbl->Finish(g_pSaveScope_14D415020, 0, 1);
}

// @decomp va=0x140623780 symbol=shared_vfunc_623780_140623780 status=cleaned name=shared_vfunc_623780 subsys=client_entities
extern "C" DECOMP_NOINLINE void shared_vfunc_623780_140623780(ModelCheckEnt* self)
{
    ModelCheck_Base_1407D7E40(self, 7);
    self->vtbl->Func2E0(self);
    ModelCheck_Reset_1407F17D0(self->m_sub458);
    self->vtbl->Func328(self);
    if (ModelCheck_Query_1407DBE00(self, self->m_nIndex) && !self->m_sub10.vtbl->GetParent(&self->m_sub10))
        ModelCheck_Post_1409048D0(self->m_sub820, 0);
}

// @decomp va=0x14089bd90 symbol=C_StatusEffectPlugin_vfunc122_14089BD90 status=cleaned name=C_StatusEffectPlugin::vfunc_122 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_StatusEffectPlugin_vfunc122_14089BD90(StatusPluginEnt* self)
{
    u32 h = self->m_hOwner;
    if (h != 0xFFFFFFFF)
    {
        EntInfo& info = g_EntInfo_141F33F58[static_cast<u16>(h)];
        if (info.m_nSerial == (h >> 16))
        {
            StatusOwnerEnt* owner = static_cast<StatusOwnerEnt*>(info.m_pEntity);
            if (owner && owner->m_pPlugin == self && owner->m_pPlugin)
            {
                Ent_SetState_14089E300(owner, false, true);
                owner->m_pPlugin = nullptr;
            }
        }
    }
    StatusPlugin_Base_140621D70(self);
}

// @decomp va=0x140629b70 symbol=TeamCheck_Update_140629B70 status=cleaned name=sub_140629b70 subsys=client_entities
extern "C" DECOMP_NOINLINE void TeamCheck_Update_140629B70(ClientEntityBatch3E::TeamCheckEnt* self)
{
    s32 team = self->m_nTeam;
    if (team == self->m_nLastTeam)
        return;
    if (g_bSkipSaveA3_1423312E8 && !g_bSkipSaveB3_1423312F8)
        return;
    u32 h = self->m_hParent;
    if (h != 0xFFFFFFFF)
    {
        ClientEntityBatch3E::EntInfo& info = g_EntInfo3_141F33F58[static_cast<u16>(h)];
        if (info.m_nSerial == (h >> 16))
        {
            ClientEntityBatch3E::ParentFlagEnt* parent = static_cast<ClientEntityBatch3E::ParentFlagEnt*>(info.m_pEntity);
            if (parent && parent->m_bActive)
                TeamEnt_Post_1409048D0(self->m_sub820, 0);
        }
    }
    self->m_nLastTeam = team;
}

// @decomp va=0x14068c300 symbol=SaveCache_Copy_14068C300 status=cleaned name=sub_14068c300 subsys=client_entities
extern "C" DECOMP_NOINLINE void SaveCache_Copy_14068C300(ClientEntityBatch3E::SaveItem* self, void*, s32* outVal)
{
    if (g_bSaveCacheReady_14D47521F && !g_pEngineClient3_14D415040->vtbl->IsActive7F8(g_pEngineClient3_14D415040))
    {
        if (!g_bSaveCacheValid_167F507EC && g_pSaveSrc_14D414740)
        {
            Memmove_14119E100(g_SaveDst_1641FEDE0, g_pSaveSrc_14D414740 + 0xA00, 0x2648);
            *outVal = self->m_nValue;
            g_bSaveCacheValid_167F507EC = 1;
            return;
        }
    }
    else
    {
        g_bSaveCacheValid_167F507EC = 0;
    }
    *outVal = self->m_nValue;
}

// @decomp va=0x1406b5c80 symbol=LinkedListB_Unlink_1406B5C80 status=cleaned name=sub_1406b5c80 subsys=client_entities
extern "C" DECOMP_NOINLINE void LinkedListB_Unlink_1406B5C80(ClientEntityBatch3E::LinkedListB* list, u32 idx)
{
    if (idx >= list->m_nAlloc || idx > list->m_nPeak)
        return;
    ClientEntityBatch3E::LinkedNodeB* mem = list->m_pMem;
    ClientEntityBatch3E::LinkedNodeB& node = mem[idx];
    if (node.m_nPrev == idx)
        return;
    u16 prev = node.m_nPrev;
    u16 next = node.m_nNext;
    if (prev != 0xFFFF)
        mem[prev].m_nNext = next;
    else
        list->m_nHead = next;
    prev = node.m_nPrev;
    next = node.m_nNext;
    if (next != 0xFFFF)
        list->m_pMem[next].m_nPrev = prev;
    else
        list->m_nTail = prev;
    node.m_nNext = static_cast<u16>(idx);
    node.m_nPrev = static_cast<u16>(idx);
    --list->m_nCount;
}

// @decomp va=0x1406b5f10 symbol=LinkedListC_Unlink_1406B5F10 status=cleaned name=sub_1406b5f10 subsys=client_entities
extern "C" DECOMP_NOINLINE void LinkedListC_Unlink_1406B5F10(ClientEntityBatch3E::LinkedListC* list, u32 idx)
{
    if (idx >= list->m_nAlloc || idx > list->m_nPeak)
        return;
    ClientEntityBatch3E::LinkedNodeC& node = list->m_pMem[idx];
    if (node.m_nPrev == idx)
        return;
    if (node.m_nPrev != 0xFFFF)
        list->m_pMem[node.m_nPrev].m_nNext = node.m_nNext;
    else
        list->m_nHead = node.m_nNext;
    if (node.m_nNext != 0xFFFF)
        list->m_pMem[node.m_nNext].m_nPrev = node.m_nPrev;
    else
        list->m_nTail = node.m_nPrev;
    node.m_nNext = static_cast<u16>(idx);
    node.m_nPrev = static_cast<u16>(idx);
    --list->m_nCount;
}

// @decomp va=0x1405eef10 symbol=shared_vfunc_5eef10_1405EEF10 status=cleaned name=shared_vfunc_5eef10 subsys=client_entities
extern "C" DECOMP_NOINLINE void shared_vfunc_5eef10_1405EEF10(ClientEntityBatch3E::ModelPropEnt* self, s32 idx, void* a3, void* a4)
{
    if (!self->m_bInit)
    {
        if (!self->m_pData && self->m_sub10.vtbl->GetExtra(&self->m_sub10))
            ModelProp_Init_1407CA870(self);
        ModelProp_Pre_1405EEA00(self, self->m_pData);
    }
    ModelProp_Eval_1405EEBC0(self, self->m_sub10B8, idx + 1, a3, a4);
}

// @decomp va=0x1406fa3d0 symbol=DbgList_ResetAll_1406FA3D0 status=cleaned name=sub_1406fa3d0 subsys=client_entities
extern "C" DECOMP_NOINLINE void DbgList_ResetAll_1406FA3D0(ClientEntityBatch3E::DbgList* list)
{
    ClientEntityBatch3E::DbgState* state = reinterpret_cast<ClientEntityBatch3E::DbgState*>(g_pHudCheckSys_167F508D8->vtbl->GetState(g_pHudCheckSys_167F508D8));
    state->m_n2B8 = 0;
    state->m_n2D8 = 0;
    for (s32 i = 0; i < list->m_nCount; ++i)
        list->m_ppItems[i]->vtbl->Reset(list->m_ppItems[i]);
    state = reinterpret_cast<ClientEntityBatch3E::DbgState*>(g_pHudCheckSys_167F508D8->vtbl->GetState(g_pHudCheckSys_167F508D8));
    Dbg_FinishA_140486BD0(state, true);
    Dbg_FinishB_140487110(state, true);
}

// @decomp va=0x140804ca0 symbol=StateCopy_Fill_140804CA0 status=cleaned name=sub_140804ca0 subsys=client_entities
extern "C" DECOMP_NOINLINE void StateCopy_Fill_140804CA0(ClientEntityBatch3E::StateCopySrc* src, ClientEntityBatch3E::StateCopyDst* dst)
{
    dst->m_n50 = src ? src->m_nId : -1;
    dst->m_n7C = src->m_n3A88;
    dst->m_b6C = src->m_b3A68;
    u32 h = src->m_hRef;
    if (h != 0xFFFFFFFF)
    {
        ClientEntityBatch3E::EntInfo& info = g_EntInfo3_141F33F58[static_cast<u16>(h)];
        u8* ref = (info.m_nSerial == (h >> 16)) ? static_cast<u8*>(info.m_pEntity) : nullptr;
        dst->m_n74 = *reinterpret_cast<s32*>(ref + 0x38);
    }
    dst->m_v00[0] = src->m_v3A7C[0];
    dst->m_v00[1] = src->m_v3A7C[1];
    dst->m_v00[2] = src->m_v3A7C[2];
    dst->m_v18[0] = src->m_v3A70[0];
    dst->m_v18[1] = src->m_v3A70[1];
    dst->m_v18[2] = src->m_v3A70[2];
}
} // namespace W5Sec_1
} // namespace ag_u10

// --- Merged from c_client_ops_38.cpp ---
namespace ag_u11 {
// Wave 6 client_entities exact matches: small helpers, script bindings, jobs, and state updates.

namespace W6Sec_Small
{
struct JobChunk
{
    u8 m_pad00[0x08];
    u8* m_pBase;   // +0x08
    u32 m_nOffset; // +0x10
};

struct FloatJobNode
{
    void* m_pFn;    // +0x00
    float m_flVal;  // +0x08
    u32 m_pad0C;    // +0x0C
};

struct ByteJobNode
{
    void* m_pFn;   // +0x00
    u8 m_nFlag;    // +0x08
    u8 m_pad09[7]; // +0x09
};

struct StateJobNode
{
    void* m_pFn;   // +0x00
    u16 m_nIndex;  // +0x08
    u8 m_nValue;   // +0x0A
    u8 m_pad0B[5]; // +0x0B
};

struct SqArgValue
{
    u32 m_nType;
    u32 m_pad04;
    union
    {
        s32 m_nInt;
        float m_flVal;
    };
};

struct SqVMState
{
    u8 m_pad00[0x58];
    u8* m_pArgs; // +0x58
    u8* m_pEnv;  // +0x60
};

struct PayloadVec4
{
    u32 x, y, z, w;
};

struct AlignedPayload
{
    u8 m_pad00[0x08];
    void* m_pContext;   // +0x08
    PayloadVec4 m_vec;  // +0x10
    u32 m_nKey;         // +0x20
    u32 m_nArgE;      // +0x24
    u32 m_nRefF;      // +0x28
    u32 m_nArgG;      // +0x2C
    u32 m_nArgH;      // +0x30
    u32 m_pad34;      // +0x34
    u8 m_tail;        // +0x38
};

struct DListEntry
{
    u8 m_pad00[0x130];
    u16 m_nPrev;     // +0x130
    u16 m_nNext;     // +0x132
    u8 m_pad134[0x0C];
};

struct DListHeader
{
    DListEntry* m_pBase; // +0x00
    u16 m_nAllocCount;   // +0x08
    u8 m_pad0A[0x0E];
    u16 m_nHead;         // +0x18
    u16 m_nTail;         // +0x1A
    u16 m_pad1C;         // +0x1C
    u16 m_nCount;        // +0x1E
    u16 m_pad20;         // +0x20
    u16 m_nMaxElem;      // +0x22
};

extern "C" {
extern void* g_pMatSys_14D40B350;
extern void* g_pMatCtx_14D40B3B0;
extern void* g_pViewSys_14D40B358;
extern u8 g_bSavedRT_1422C75D9;
extern u8 g_SavedRT_1422C7620[];
extern void* g_pSavedCtx_1422C75F8;
extern int g_nSavedW_1422C7608;
extern int g_nSavedH_1422C760C;
extern u8 g_bFlag_14D4108BC;

extern int(__cdecl* g_pIsMainThread_14C1DF2F8)();
extern float g_flState_14198A014;
extern void* g_pAllocator_14D40B538;
extern s32 g_nAllocDepth_14D4138EC;

extern s32 g_nTableCountA_16447CA58;
extern u8** g_ppTableA_16447CA40;
extern s32 g_nTableCountB_16447CA28;
extern u8** g_ppTableB_16447CA10;

extern s32 g_nSoundCount_1647B4FD0;
extern u8** g_ppSoundEntries_1647B4FB8;
extern void* g_pSoundSys_14C119A68;
extern u32 g_nSoundStopState_1655B9644;

extern u32 g_nPendingMaskDisabled_164713270;
extern u32 g_nPendingMaskQueued_164713274;
extern u8 g_bPendingSingleBit_164714892;
extern u8(__cdecl* g_pQueryPendingState_14D410A20)(u16 idx);
extern void*(__cdecl* g_pAllocJobChunk_14C1DF318)(void* fn, u32 size, u32 align);
extern void(__cdecl* g_pCommitJobNode_14C1DF328)(u32 size, void* node);

extern u8 g_bScriptSystemActive_167171C48;
extern void* g_pScriptVM_14D4D9700;
extern u8 g_ScriptRegsA_141722EA0[];
extern u8 g_ScriptRegsB_141721BF0[];
extern void* g_pGameSystem_14D40B328;

extern void __cdecl Fn_140722880(void* a, void* b, void* c, u32 d, u32 e, u32* f, u32 g, u32 h);
extern void* __cdecl Fn_1403DE660(void* fn, u32 size, u32 align);
extern void __cdecl Fn_1403DF1B0(u32 size, void* node);
extern void __cdecl Fn_1403AB1E0();
extern void __cdecl Fn_1403AB240();
extern void __cdecl Fn_1403B3A40();
extern void __cdecl Warning_1408DDB70(const char* fmt, ...);
extern bool __cdecl Fn_1405ABFB0(void* vm, int idx, int flag);
extern void __cdecl Sq_PushBool_141061CD0(void* vm, int val);
extern void __cdecl Sq_Error_141055B50(void* env, void* vm);
extern u64* __cdecl Fn_1401B5A00();
extern int __cdecl __stdio_common_vsprintf(u64 options, char* buf, u64 len, const char* fmt, void* locale, va_list ap);
extern bool __cdecl Fn_1406EC790(void* self, void* entry);
extern int __cdecl Fn_1406EADB0(void* self, int a, void* b, int c);
extern void __cdecl Fn_1402EC5A0(void* dst, void* src, float scale);
extern void __cdecl Fn_14095B480(void* p);
extern void __cdecl Fn_140956660(int val);
extern void __cdecl Fn_1406B4580();
extern void __cdecl Fn_1405B9300();
extern void* __cdecl Fn_140462930();
extern void* __cdecl memset(void* dst, int val, size_t n);
extern void* __cdecl Fn_1406928A0(void* obj);
extern bool __cdecl Fn_140692FE0(void* obj, void* a, void* b, void* c);
extern void __cdecl Fn_1406EAB70();
extern void __cdecl Fn_140771CE0();
extern void __cdecl Fn_140782EF0();
extern void __cdecl Fn_140967AD0();
extern void __cdecl Fn_1408DDEF0(void* vm, void* tbl, int count);
extern void __cdecl Fn_1408DE080();
extern void __cdecl Fn_140781A50();

// @decomp va=0x1407b50a0 symbol=StreamPayload_Dispatch_1407B50A0 status=cleaned name=sub_1407b50a0 subsys=client_entities
void* __cdecl StreamPayload_Dispatch_1407B50A0(u8* pCursor)
{
    AlignedPayload* pArgs = (AlignedPayload*)(pCursor + ((-(int)(u32)(u64)pCursor) & 7));
    __declspec(align(16)) PayloadVec4 localVec = pArgs->m_vec;
    u32 localRef = pArgs->m_nRefF;
    Fn_140722880(pCursor, pArgs->m_pContext, &localVec, pArgs->m_nKey, pArgs->m_nArgE, &localRef, pArgs->m_nArgG, pArgs->m_nArgH);
    return &pArgs->m_tail;
}

// @decomp va=0x140764c40 symbol=RenderParam_SetOrQueue_140764C40 status=cleaned name=sub_140764c40 subsys=client_entities
void __cdecl RenderParam_SetOrQueue_140764C40(float flVal)
{
    if (g_pIsMainThread_14C1DF2F8())
    {
        JobChunk* pChunk = (JobChunk*)Fn_1403DE660((void*)Fn_1403AB1E0, 0x10, 7);
        FloatJobNode* pNode = (FloatJobNode*)(pChunk->m_pBase + pChunk->m_nOffset);
        memset(&pNode->m_flVal, 0, 8);
        pNode->m_pFn = (void*)RenderParam_SetOrQueue_140764C40;
        pNode->m_flVal = flVal;
        Fn_1403DF1B0(0x10, pNode);
    }
    else
    {
        g_flState_14198A014 = flVal;
    }
}

// @decomp va=0x1406ef6f0 symbol=ViewTarget_RestoreSaved_1406EF6F0 status=cleaned name=sub_1406ef6f0 subsys=client_entities
void __cdecl ViewTarget_RestoreSaved_1406EF6F0()
{
    if (!g_bSavedRT_1422C75D9)
        return;
    typedef void(__cdecl* SetTargetFn)(void*, void*);
    (*(SetTargetFn*)(*(u8**)g_pMatSys_14D40B350 + 0x48))(g_pMatSys_14D40B350, g_SavedRT_1422C7620);
    typedef void(__cdecl* ResetCtxFn)(void*, int);
    (*(ResetCtxFn*)(*(u8**)g_pMatCtx_14D40B3B0 + 0x228))(g_pMatCtx_14D40B3B0, 0);
    g_bFlag_14D4108BC = 0;
    if (g_pSavedCtx_1422C75F8)
    {
        typedef void(__cdecl* SetViewportFn)(void*, int, int);
        int nWidth = (int)(float)g_nSavedW_1422C7608;
        int nHeight = (int)(float)g_nSavedH_1422C760C;
        (*(SetViewportFn*)(*(u8**)g_pViewSys_14D40B358 + 0x40))(g_pViewSys_14D40B358, nWidth, nHeight);
    }
    g_bSavedRT_1422C75D9 = 0;
}

// @decomp va=0x1406b2ad0 symbol=ScriptColorCorrection_PollAsync_1406B2AD0 status=cleaned name=sub_1406b2ad0 subsys=client_entities
int __cdecl ScriptColorCorrection_PollAsync_1406B2AD0(u8* pVM)
{
    SqVMState* v = (SqVMState*)pVM;
    SqArgValue* pArg = (SqArgValue*)(v->m_pArgs + 0x10);
    int nIndex = (pArg->m_nType == 0x5000002) ? pArg->m_nInt : (int)pArg->m_flVal;
    bool bDone;
    if ((u32)nIndex <= 0x1F)
    {
        bDone = Fn_1405ABFB0(pVM, nIndex, 0);
    }
    else
    {
        Warning_1408DDB70("ScriptColorCorrection_PollAsync: Invalid colorcorrection index: %d\n");
        bDone = true;
    }
    Sq_PushBool_141061CD0(pVM, bDone ? 1 : 0);
    u8* pEnv = v->m_pEnv;
    if (*(s32*)(pEnv + 0x4438) == 0)
        return 1;
    Sq_Error_141055B50(*(void**)(pEnv + 0x4428), pVM);
    return -1;
}

// @decomp va=0x14074ec50 symbol=CMessageChars_vfunc7_14074EC50 status=cleaned name=CMessageChars::vfunc_7 subsys=client_entities
void __cdecl CMessageChars_vfunc7_14074EC50(u8* pSelf, int nX, void* pY, void* pColor, const char* pszFmt, ...)
{
    if (!*(void**)(pSelf + 8))
        return;
    char szBuf[0x400];
    va_list args;
    va_start(args, pszFmt);
    __stdio_common_vsprintf(*Fn_1401B5A00() | 1, szBuf, sizeof(szBuf), pszFmt, 0, args);
    szBuf[sizeof(szBuf) - 1] = '\0';
    va_end(args);
    void* pTarget = *(void**)(pSelf + 8);
    typedef void(__cdecl* DrawTextFn)(void*, int, void*, void*, const char*);
    (*(DrawTextFn*)(*(u8**)pTarget + 0x780))(pTarget, nX, pY, pColor, szBuf);
}

// @decomp va=0x1406edc40 symbol=Entry_RefreshActiveItems_1406EDC40 status=cleaned name=sub_1406edc40 subsys=client_entities
void __cdecl Entry_RefreshActiveItems_1406EDC40(void* pSelf, u8* pEntry)
{
    u8* pHeader = *(u8**)pEntry;
    if (pHeader[2] == 0)
        return;
    if (!Fn_1406EC790(pSelf, pEntry))
        return;
    u32 nCount = *(u32*)(pEntry + 0x10);
    for (u32 i = 0; i < nCount; ++i)
    {
        u8* pSub = *(u8**)(*(u8**)(pHeader + 0x10) + (s64)(s32)i * 0x20 + 0x18);
        int nKey = *(s32*)pSub;
        if (nKey != 0)
        {
            int nWeight = *(s32*)(pSub + 0xC8);
            if (nWeight > 0)
            {
                s32* pValue = (s32*)(*(u8**)(pEntry + 8) + (s64)i * 0x1C + 0x0C);
                *pValue = Fn_1406EADB0(pSelf, nKey, pSub, nWeight);
            }
        }
    }
}

// @decomp va=0x1406dabe0 symbol=BindingTableA_BindMatching_1406DABE0 status=cleaned name=sub_1406dabe0 subsys=client_entities
void __cdecl BindingTableA_BindMatching_1406DABE0(int nMatchId, u8* pObject)
{
    s64 nCount = g_nTableCountA_16447CA58;
    if (nCount <= 0)
        return;
    for (s64 i = 0; i < nCount; ++i)
    {
        u8* pEntry = g_ppTableA_16447CA40[i];
        if (*(s32*)(pEntry + 0xAC0) == nMatchId)
        {
            *(void**)(pEntry + 0xAC8) = pObject;
            u8* pUpdated = g_ppTableA_16447CA40[i];
            if (pObject)
            {
                typedef void*(__cdecl* GetDataFn)(void*);
                void* pData = (*(GetDataFn*)(*(u8**)pObject + 0xC0))(pObject);
                Fn_1402EC5A0(*(void**)(pUpdated + 0xA80), pData, 1.0f);
            }
        }
    }
}

// @decomp va=0x1406db200 symbol=BindingTableB_BindMatching_1406DB200 status=cleaned name=sub_1406db200 subsys=client_entities
void __cdecl BindingTableB_BindMatching_1406DB200(int nMatchId, u8* pObject)
{
    s64 nCount = g_nTableCountB_16447CA28;
    if (nCount <= 0)
        return;
    for (s64 i = 0; i < nCount; ++i)
    {
        u8* pEntry = g_ppTableB_16447CA10[i];
        int nEntryId = *(s32*)(pEntry + 0xAC4);
        if (nEntryId != 0 && nEntryId == nMatchId)
        {
            *(void**)(pEntry + 0xAC8) = pObject;
            u8* pUpdated = g_ppTableB_16447CA10[i];
            if (pObject)
            {
                typedef void*(__cdecl* GetDataFn)(void*);
                void* pData = (*(GetDataFn*)(*(u8**)pObject + 0xC0))(pObject);
                Fn_1402EC5A0(*(void**)(pUpdated + 0xA80), pData, 1.0f);
            }
        }
    }
}

// @decomp va=0x140750540 symbol=SoundFade_StopForTeam_140750540 status=cleaned name=sub_140750540 subsys=client_entities
void __cdecl SoundFade_StopForTeam_140750540(int nTeam)
{
    for (s64 i = (s64)(g_nSoundCount_1647B4FD0 - 1); i >= 0; --i)
    {
        u8* pEntry = g_ppSoundEntries_1647B4FB8[i];
        if (!pEntry)
            continue;
        int nEntryTeam = *(s32*)(pEntry + 0x470);
        if (nEntryTeam != nTeam && nEntryTeam != 0 && nTeam != 0)
            continue;
        u16 nHandle = *(u16*)(pEntry + 0x2D4);
        if (nHandle == 0xFFFF)
            continue;
        if (pEntry[0x47B] == 0)
            continue;
        typedef void(__cdecl* StopHandleFn)(void*, u16);
        (*(StopHandleFn*)(*(u8**)g_pSoundSys_14C119A68 + 0x1D0))(g_pSoundSys_14C119A68, nHandle);
        u8* pEvent = pEntry + 0x40C;
        if (*pEvent != 0)
        {
            g_nSoundStopState_1655B9644 = 2;
            Fn_14095B480(pEvent);
            Fn_140956660(3);
        }
    }
}

// @decomp va=0x14071fe70 symbol=PendingFlag_QueueUpdate_14071FE70 status=cleaned name=sub_14071fe70 subsys=client_entities
void __cdecl PendingFlag_QueueUpdate_14071FE70(u8 nBit)
{
    u32 nMask = 1u << nBit;
    u32 nEnabled = ~g_nPendingMaskDisabled_164713270;
    if ((nEnabled & nMask) & 0xC0)
        return;
    u32 nQueued = g_nPendingMaskQueued_164713274;
    if (!(nQueued & nMask))
    {
        nQueued |= nMask;
        g_nPendingMaskQueued_164713274 = nQueued;
        if ((nQueued & nEnabled) == nMask)
            g_bPendingSingleBit_164714892 = 1;
    }
    u16 nIndex = nBit;
    u8 nState = g_pQueryPendingState_14D410A20(nIndex);
    JobChunk* pChunk = (JobChunk*)g_pAllocJobChunk_14C1DF318((void*)Fn_1406B4580, 0x10, 7);
    StateJobNode* pNode = (StateJobNode*)(pChunk->m_pBase + pChunk->m_nOffset);
    memset(&pNode->m_nIndex, 0, 8);
    pNode->m_pFn = (void*)Fn_1405B9300;
    pNode->m_nIndex = nIndex;
    pNode->m_nValue = nState;
    g_pCommitJobNode_14C1DF328(0x10, pNode);
}

// @decomp va=0x140693900 symbol=ClientEnt_CreateAndInit_140693900 status=cleaned name=sub_140693900 subsys=client_entities
u8* __cdecl ClientEnt_CreateAndInit_140693900(void* pArgA, void* pArgB, void* pArgC)
{
    ++g_nAllocDepth_14D4138EC;
    void* pAlloc = g_pAllocator_14D40B538;
    if (!pAlloc)
    {
        pAlloc = Fn_140462930();
        g_pAllocator_14D40B538 = pAlloc;
    }
    typedef void*(__cdecl* AllocFn)(void*, u32);
    void* pRaw = (*(AllocFn*)(*(u8**)pAlloc + 8))(pAlloc, 0x1340);
    memset(pRaw, 0, 0x1340);
    u8* pObj = pRaw ? (u8*)Fn_1406928A0(pRaw) : 0;
    --g_nAllocDepth_14D4138EC;
    if (!pObj)
        return 0;
    pObj[0x1300] = 1;
    if (!Fn_140692FE0(pObj, pArgA, pArgB, pArgC))
    {
        u8* pSub = pObj + 0x18;
        typedef void(__cdecl* ReleaseFn)(void*);
        (*(ReleaseFn*)(*(u8**)pSub + 0x10))(pSub);
        return 0;
    }
    return pObj;
}

// @decomp va=0x1406b7440 symbol=IndexedList_Unlink_1406B7440 status=cleaned name=sub_1406b7440 subsys=client_entities
void __cdecl IndexedList_Unlink_1406B7440(u8* pList, u16 nIdx)
{
    DListHeader* pHdr = (DListHeader*)pList;
    if (nIdx >= pHdr->m_nAllocCount)
        return;
    if (nIdx > pHdr->m_nMaxElem)
        return;
    DListEntry* pBase = pHdr->m_pBase;
    if (pBase[nIdx].m_nPrev == nIdx)
        return;
    u16 nNext = pBase[nIdx].m_nNext;
    u16 nPrev = pBase[nIdx].m_nPrev;
    if (nPrev != 0xFFFF)
        pBase[nPrev].m_nNext = nNext;
    else
        pHdr->m_nHead = nNext;

    u16 nNext2 = pBase[nIdx].m_nNext;
    u16 nPrev2 = pBase[nIdx].m_nPrev;
    if (nNext2 != 0xFFFF)
        pHdr->m_pBase[nNext2].m_nPrev = nPrev2;
    else
        pHdr->m_nTail = nPrev2;

    pBase[nIdx].m_nNext = nIdx;
    pBase[nIdx].m_nPrev = nIdx;
    --pHdr->m_nCount;
}

// @decomp va=0x140782250 symbol=CVScriptGameSystem_vfunc7_140782250 status=cleaned name=CVScriptGameSystem::vfunc_7 subsys=client_entities
void __cdecl CVScriptGameSystem_vfunc7_140782250()
{
    Fn_1406EAB70();
    g_bScriptSystemActive_167171C48 = 0;
    JobChunk* pChunk = (JobChunk*)Fn_1403DE660((void*)Fn_1403AB240, 0x10, 7);
    ByteJobNode* pNode = (ByteJobNode*)(pChunk->m_pBase + pChunk->m_nOffset);
    memset(&pNode->m_nFlag, 0, 8);
    pNode->m_pFn = (void*)Fn_1403B3A40;
    pNode->m_nFlag = 0;
    Fn_1403DF1B0(0x10, pNode);
    Fn_140771CE0();
    Fn_140782EF0();
    Fn_140967AD0();
    Fn_1408DDEF0(g_pScriptVM_14D4D9700, g_ScriptRegsA_141722EA0, 0x36);
    Fn_1408DDEF0(g_pScriptVM_14D4D9700, g_ScriptRegsB_141721BF0, 0x5C);
    Fn_1408DE080();
    typedef void(__cdecl* ResetFn)(void*, int, int);
    (*(ResetFn*)(*(u8**)g_pGameSystem_14D40B328 + 0x1D0))(g_pGameSystem_14D40B328, 0, 0);
    (*(ResetFn*)(*(u8**)g_pGameSystem_14D40B328 + 0x1C0))(g_pGameSystem_14D40B328, 0, 0);
    Fn_140781A50();
}

} // extern "C"
} // namespace W6Sec_Small
} // namespace ag_u11

// --- Merged from c_client_ops_39.cpp ---
namespace ag_u12 {
// Source Engine client entities: movement helpers, UI/VGUI panel routines, script bindings, and resource management (200-399 B).

namespace
{
struct Vec3
{
    float x, y, z;
};

struct GlobalVarsLike
{
    u8 pad_00[0x10];
    u32 m_curTimeBits;       // +0x10
};

struct MemAllocVtbl
{
    u8 pad_00[0x08];
    void* (*Alloc)(void* self, size_t sz);
};

struct MemAlloc
{
    MemAllocVtbl* vtbl;
};

struct SQObject
{
    u32 m_type;              // +0x00
    u32 m_pad;               // +0x04
    union
    {
        s32 m_int;
        float m_float;
        u64 m_u64;
        void* m_ptr;
    };
};

struct SQSharedState
{
    u8 pad_00[0x4428];
    void* m_pErrHandler4428; // +0x4428
    u8 pad_4430[0x08];
    s32 m_errState4438;      // +0x4438
};

struct SQVM
{
    u8 pad_00[0x58];
    SQObject* m_pStack58;    // +0x58
    SQSharedState* m_pSS60;  // +0x60
};

struct RngSysVtbl
{
    u8 pad_00[0x18];
    s32 (*RandomInt)(void* self, s32 minVal, s32 maxVal);
};

struct RngSys
{
    RngSysVtbl* vtbl;
};

// --- ScriptMover_MoveTo_1408903A0 ---
struct ScriptMoverVtbl
{
    u8 pad_00[0x40];
    const Vec3* (*GetAbsOrigin)(void* self);
};

struct ScriptMover
{
    ScriptMoverVtbl* vtbl;
    u8 pad_08[0x150];
    Vec3 m_origin158;        // +0x158
    u8 pad_164[0x12DC];
    u8 m_bClientCreated1440; // +0x1440
    u8 pad_1441[0x03];
    s32 m_moveMode1444;      // +0x1444
    u8 m_bUseLocalOrg1448;   // +0x1448
    u8 pad_1449[0x03];
    Vec3 m_startOrigin144C;  // +0x144C
    u8 pad_1458[0x0C];
    u32 m_startTick1464;     // +0x1464
    u8 pad_1468[0x0C];
    Vec3 m_target1_1474;     // +0x1474
    Vec3 m_target2_1480;     // +0x1480
    u8 pad_148C[0xA8];
    u8 m_bPhysics1534;       // +0x1534
};

// --- CPlayer_vfunc276_140860A50 ---
struct Player276Entry
{
    Vec3 m_v00;              // +0x00
    s32 m_id0C;              // +0x0C
    Vec3 m_v10;              // +0x10
    u32 m_val1C;             // +0x1C
    s32 m_id20;              // +0x20
};

struct TargetWithIdVtbl
{
    u8 pad_00[0x608];
    void* (*GetSub)(void* self);
};

struct TargetWithId
{
    TargetWithIdVtbl* vtbl;
    s32 m_id08;              // +0x08
};

struct CPlayer276
{
    u8 pad_00[0x2F50];
    void* m_pObj2F50;        // +0x2F50
    u8 pad_2F58[0xCA8];
    Player276Entry m_entries[16]; // +0x3C00 (stride 0x24)
    s32 m_count3E40;         // +0x3E40
};

// --- MatObj_BindAndDraw_140759770 ---
struct MatCtxVtbl
{
    u8 pad_00[0x1A8];
    void (*EndPass)(void* self, u32 a);
    u8 pad_1B0[0x08];
    void (*SetConstBuf)(void* self, u32 slot, const void* buf);
};

struct MatCtx
{
    MatCtxVtbl* vtbl;
};

struct MatSysVtbl
{
    u8 pad_00[0x90];
    void (*Update)(void* self, u32 a, const void* obj, const void* p3, const void* p4, const void* p5, float f1, float f2);
};

struct MatSys
{
    MatSysVtbl* vtbl;
};

struct MatObj
{
    u8 pad_00[0x10];
    u8 m_f10[0x10];          // +0x10
    u8 m_f20[0x10];          // +0x20
    u8 m_f30[0x10];          // +0x30
    u8 pad_40[0x40];
    u8 m_f80[0xC0];          // +0x80
    u8 m_f140[0x50];         // +0x140
    float m_val190;          // +0x190
    u8 pad_194[0x14];
    s32 m_int1A8;            // +0x1A8
};

// --- CTriggerSoundscape_Parse_1406C9F30 ---
struct SoundscapeEntVtbl
{
    u8 pad_00[0x2E8];
    void (*PreInit)(void* self, int a, int b);
};

struct SoundscapeEnt
{
    SoundscapeEntVtbl* vtbl;
    u8 pad_08[0xA90];
    void* m_pDataA98;        // +0xA98
};

struct SoundscapeDef
{
    u8 pad_00[0x10];
    void* m_pNext10;         // +0x10
};

// --- InitUIVM_1407A0760 ---
struct UIVM
{
    u8 pad_00[0x08];
    void* m_pSub08;          // +0x08
};

struct CVarInt
{
    u8 pad_00[0x6C];
    s32 m_nValue;            // +0x6C
};

// --- Panel751_SetActive_140751680 ---
struct Panel751Vtbl
{
    u8 pad_00[0x130];
    void (*SetEnabled)(void* self, bool b);
};

struct Panel751
{
    Panel751Vtbl* vtbl;
    u8 pad_08[0x2CC];
    u16 m_handle2D4;         // +0x2D4
    u8 pad_2D6[0x02];
    u64 m_q2D8;              // +0x2D8
    u8 pad_2E0[0x08];
    u8 m_timer2E8[0x08];     // +0x2E8
    s64 m_time2F0;           // +0x2F0
    u8 pad_2F8[0x08];
    s64 m_rem300;            // +0x300
    u8 pad_308[0x164];
    s32 m_state46C;          // +0x46C
};

struct HandleMgrVtbl
{
    u8 pad_00[0x48];
    void (*Release)(void* self, u16 h);
};

struct HandleMgr
{
    HandleMgrVtbl* vtbl;
};

// --- Pool8AD_Reset_1408ADCF0 ---
struct PoolHeader8AD
{
    u64 m_q00;               // +0x00
    u64 m_q08;               // +0x08
    u64 m_q10;               // +0x10
    u8 m_bInit18;            // +0x18
    u8 pad_19[0x03];
    u32 m_h1C;               // +0x1C
    u32 m_h20;               // +0x20
};

// --- Panel6F4_SetState_1406F4150 ---
struct InputSys6F4Vtbl
{
    u8 pad_00[0x4F0];
    bool (*IsActive)(void* self);
};

struct InputSys6F4
{
    InputSys6F4Vtbl* vtbl;
};

struct SubPanel6F4Vtbl
{
    u8 pad_00[0x780];
    void (*SetText)(void* self, const char* s);
};

struct SubPanel6F4
{
    SubPanel6F4Vtbl* vtbl;
    u8 pad_08[0x760];
    u32 m_frame768;          // +0x768
};

struct ChildObj6F4Vtbl
{
    u8 pad_00[0x78];
    void (*Reset)(void* self, int a);
};

struct ChildObj6F4
{
    ChildObj6F4Vtbl* vtbl;
    u8 pad_08[0x280];
    SubPanel6F4* m_pSub288;  // +0x288
};

struct BarObj6F4Vtbl
{
    u8 pad_00[0x850];
    void (*SetVisible)(void* self, bool b);
    u8 pad_858[0x20];
    void (*SetAlpha)(void* self, bool b, int a, float f);
};

struct BarObj6F4
{
    BarObj6F4Vtbl* vtbl;
};

struct Panel6F4Vtbl
{
    u8 pad_00[0x470];
    void (*SetFlag470)(void* self, bool b);
    void (*SetFlag478)(void* self, bool b);
};

struct Panel6F4
{
    Panel6F4Vtbl* vtbl;
    u8 pad_08[0x2E8];
    s32 m_mode2F0;           // +0x2F0
    u8 pad_2F4[0x2C];
    ChildObj6F4* m_pChild320;// +0x320
    BarObj6F4* m_pBar328;    // +0x328
};

struct GlobalVars6F4
{
    u8 pad_00[0x08];
    u32 m_tickCount08;       // +0x08
};

// --- CBoneFollower_vfunc48_1405FB6C0 ---
namespace BoneFollowerClient
{
struct Entity;
struct Entry { Entity* entity; u32 serial; u8 gap[0x20 - 0xc]; };
extern "C" Entry g_Entries_141F33F58[];

struct Handle
{
    u32 value;
    Entity* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entries_141F33F58[value & 0xFFFF];
        return entry.serial == (value >> 16) ? entry.entity : nullptr;
    }
};

struct Vector { float x, y, z; };
struct Shape
{
    s32 type;
    u32 data, indices, geometry;
    Vector center;
    float radius;
};
struct CollisionData
{
    s32 vertices, planes, edges, count;
    Shape shapes[1];
};
struct Bone { u8 pad[0xb4]; s32 shape; };
struct Studio
{
    u8 pad[0xa4];
    s32 boneOffset;
    u8 gap[0x214 - 0xa8];
    s32 collisionOffset;
    Bone* Bones() { return reinterpret_cast<Bone*>(reinterpret_cast<char*>(this) + boneOffset); }
};
struct Header { void* methods; Studio* studio; };
struct Entity
{
    u8 pad[0x10];
    struct ModelRefVtbl { u8 pad[0x58]; void* (*GetModel)(void*); } *modelVtbl;
    u8 gap[0x10e0 - 0x18];
    Header* header;
};
struct FollowerVtbl { u8 pad[0x10]; void* (*GetUser)(void*); };
struct Follower
{
    FollowerVtbl* vtbl;
    u8 pad[0x43c - 0x08];
    Handle owner;
    u8 gap1[0x458 - 0x440];
    u8 collision[0xA04 - 0x458];
    s32 bone;
};
struct ShapeInfo
{
    char *data, *planes, *geometry, *indices, *vertices, *edges;
    s32 type, flags;
    Vector center;
    float radius;
};
struct Matrix { float transform[3][4]; };

extern "C" void LoadHeader_1407CA870(Entity*);
extern "C" Matrix* GetTransform_1407EF950(void*, Matrix*);
extern "C" void AddShape_1402DCBF0(void*, ShapeInfo*, Matrix*, void*, s32);
}

// --- Script_CallWithStr_140782830 ---
namespace ScriptCall782
{
using namespace ScriptNumeric;
struct Script { void* methods; VM* vm; };
extern "C" Script* g_pScript_14D4D9700;
extern "C" const Value* g_pTarget_1417226C8;
extern "C" const Value g_Key_142348B20;
extern "C" void PushString_141061B50(VM*, const char*, s32);
extern "C" void Call_141055F90(Script*, s32, bool);

static FORCEINLINE void Pop(VM* vm)
{
    u32 index = vm->top - 1;
    vm->top = index;
    Value& slot = vm->stack[index];
    RefCounted* empty;
    std::memset(&empty, 0, sizeof(empty));
    u32 previous;
    _addcarry_u32(0, slot.type & 0x08000000, 0, &previous);
    slot.tag = 0x01000001;
    if (previous)
    {
        RefCounted* old = slot.object;
        slot.object = empty;
        if (--old->refs == 0)
            old->Release();
    }
    else
        slot.object = empty;
}

static FORCEINLINE void PushValue(VM* vm, const Value* src)
{
    Value source = *src;
    u32 ref = source.type & 0x08000000;
    RefCounted* object = static_cast<volatile Value&>(source).object;
    if (ref)
        ++object->refs;
    u32 top = vm->top++;
    Value& dest = vm->stack[top];
    if (ref)
        ++object->refs;
    if (dest.type & 0x08000000)
    {
        RefCounted* old = dest.object;
        dest = source;
        if (--old->refs == 0)
            old->Release();
    }
    else
        dest = source;
    if (ref && --object->refs == 0)
        object->Release();
}

static FORCEINLINE void PushGlobal(VM* vm, const Value& src)
{
    u32 top = vm->top++;
    Value& dest = vm->stack[top];
    if (src.type & 0x08000000)
        ++src.object->refs;
    if (dest.type & 0x08000000)
    {
        RefCounted* old = dest.object;
        dest = src;
        if (--old->refs == 0)
            old->Release();
    }
    else
        dest = src;
}
}

// --- CHudTrain_MsgFunc_140747D90 ---
static const u32 g_BitMasks_141314490[] = {
    0x0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff,
    0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x7fff, 0xffff,
    0x1ffff, 0x3ffff, 0x7ffff, 0xfffff, 0x1fffff, 0x3fffff, 0x7fffff, 0xffffff,
    0x1ffffff, 0x3ffffff, 0x7ffffff, 0xfffffff, 0x1fffffff, 0x3fffffff, 0x7fffffff, 0xffffffff
};

struct MessageReader747
{
    u8 pad[8];
    bool overflow;
    u8 reserved[23];
    u32 word;
    s32 available;
    const u32* next;
    const u32* end;

    FORCEINLINE void Grab(bool immediate)
    {
        if (next == end)
        {
            available = 1;
            word = 0;
            ++next;
            if (immediate) overflow = true;
        }
        else if (next > end)
        {
            if (!overflow) overflow = true;
            word = 0;
        }
        else
            word = *next++;
    }

    FORCEINLINE u32 Read(s32 bits)
    {
        if (available >= bits)
        {
            u32 result = word & g_BitMasks_141314490[bits];
            available -= bits;
            if (available)
                word >>= bits;
            else
            {
                available = 32;
                Grab(false);
            }
            return result;
        }
        else
        {
            u32 result = word;
            bits -= available;
            Grab(true);
            if (overflow)
                return 0;
            result |= (word & g_BitMasks_141314490[bits]) << available;
            available = 32 - bits;
            word >>= bits;
            return result;
        }
    }
};

struct CHudTrain
{
    u8 pad_00[0x2CC];
    s32 m_iPos2CC;           // +0x2CC
};

// --- SectionedListPanel_ApplyScheme_1409264F0 ---
struct Color926 { u32 rgba; };
struct Scheme926Vtbl
{
    u8 pad_00[0x08];
    const char* (*GetResourceString)(void* self, const char* name);
    void* (*GetBorder)(void* self, const char* name);
    u32 (*GetFont)(void* self, const char* name, bool prop);
};
struct Scheme926 { Scheme926Vtbl* vtbl; };
struct SecEntry926
{
    u8* m_pPanel;
    u32 pad_08;
    s32 m_next;
};
struct ListPanel926Vtbl
{
    u8 pad_00[0xD8];
    bool (*IsProportional)(void* self);
    u8 pad_E0[0x130];
    void (*SetBgColor)(void* self, Color926 c);
    u8 pad_218[0x38];
    void (*SetBorder)(void* self, void* b);
    u8 pad_258[0x88];
    Color926* (*GetSchemeColor)(void* self, Color926* out, const char* name, Color926 def, Scheme926* scheme);
};
struct ListPanel926
{
    ListPanel926Vtbl* vtbl;
    u8 pad_08[0xDC];
    Color926 m_bgE4;
    u8 pad_E8[0x1D0];
    SecEntry926* m_pSections2B8;
    u8 pad_2C0[0x10];
    s32 m_head2D0;
    u8 pad_2D4[0xBC];
    float m_maxVel390;
    u8 pad_394[0x0C];
    float m_deadZone3A0;
    u8 pad_3A4;
    u8 m_flag3A5;
    u8 pad_3A6[0x0A];
    u32 m_font3B0;
};

// --- ReleaseResource_140745210 ---
struct ResObj745Vtbl
{
    u8 pad_00[0x78];
    void (*Unbind)(void* self, s32 idx);
    u8 pad_80[0x70];
    void (*Release)(void* self);
};
struct ResObj745 { ResObj745Vtbl* vtbl; };
struct ResSlot745
{
    ResObj745* m_pObj;
    u8 pad_08[0x8020];
};

// --- CCvarSlider_GetSettings_140922C70 ---
struct Label922Vtbl
{
    u8 pad_00[0x120];
    void (*GetText)(void* self, char* buf, s32 len);
};
struct Label922 { Label922Vtbl* vtbl; };
struct KeyValues922
{
    u8 pad_00[0x18];
    union
    {
        s32 m_iValue;
        float m_flValue;
    };
    u8 pad_1C[0x0C];
    u8 m_iDataType;
};
struct CvarSlider922
{
    u8 pad_00[0x2C8];
    Label922* m_pLeft2C8;
    Label922* m_pRight2D0;
    u8 pad_2D8[0x25];
    u8 m_bAllowOutOfRange2FD;
    u8 pad_2FE[0x12];
    char m_szCvar310[0x40];
    u8 m_bNoSettings350;
    u8 pad_351[0x03];
    float m_flMin354;
    float m_flMax358;
};

extern "C"
{
    void sub_1408ddb70(const char* fmt, ...);
    void sub_14088e9c0(void* self);
    extern GlobalVarsLike* g_pGlobals_14171f448;
    extern u8 g_Byte_1423312e8;
    extern u8 g_Byte_1423312f8;
    void sub_140a359d0(void* p, const Vec3* v1, const Vec3* v2, TargetWithId* t2, u32 val);
    extern MatSys* g_pMatSys_14d40b330;
    void sub_140753f60(MatObj* obj, u8* bufA, u8* bufB);

    extern s32 g_AllocScope_14d4138ec;
    extern MemAlloc* g_pMemAlloc_14d40b538;
    MemAlloc* sub_140462930();
    void* memset_14119ffd0(void* dst, int val, size_t n);
    SoundscapeEnt* sub_1406c8690(SoundscapeEnt* self);
    void sub_1407d57a0(SoundscapeEnt* self, SoundscapeDef* def);
    void sub_1406c8c30(SoundscapeEnt* self);

    extern UIVM* g_pUIVM_14d4151f0;
    extern u8 g_bStartingUI_168590b37;
    extern u32 g_UIState_16859acb0;
    extern CVarInt* g_pCVar_1422e10c8;
    double sub_140466c00();
    UIVM* sub_141052d30(double t, int mode, float ft);
    void sub_140464c60(const char* fmt, ...);
    void sub_1408b1980(UIVM* vm);
    void sub_141058ba0(UIVM* vm, void* tbl);
    extern u8 g_TblA_1423376f0[];
    extern u8 g_TblB_142337a70[];
    void sub_1408b0e00(void* sub, int mode);
    void sub_1407a01e0();
    void sub_1408d6640(UIVM* vm);
    void sub_14077fa50(UIVM* vm);
    void sub_1409a9420();
    void sub_140791b80();
    void sub_14082da70(UIVM* vm);
    void sub_140752bc0(UIVM* vm);
    void sub_14077fec0(UIVM* vm);
    void sub_140830850(UIVM* vm);
    void sub_140784ed0(UIVM* vm);
    void sub_140833ea0(UIVM* vm);
    void sub_140834a00(UIVM* vm);
    void sub_1407834b0(UIVM* vm, void* arg);
    extern u8 g_UIArg_14d46bbc8[];
    bool sub_1407a08b0();

    void sub_1401c8320(void* timer, s64 delta);
    void sub_140751760(Panel751* self);
    extern HandleMgr* g_pHandleMgr_14c119a68;
    extern void* g_NotifyPtr_1417200e8;
    extern void* g_NotifyCtx_14d4151f0;
    void sub_141055bf0(void* vm, void* fn, void* args, u32 nArgs, u64 a, u64 b);

    void sub_14045bf20(u32 a, u32 b, s64 c);
    extern u8 g_Pool_1647d8c00[];
    extern void (*g_Lock_141296960)(void* cs);
    extern void (*g_Unlock_141296968)(void* cs);

    extern InputSys6F4* g_pInputSys_14d415040;
    extern const char g_EmptyStr_141357d40[];
    extern float g_OneFloat_1415bc4b8;

    char* sub_140222110(char* buf, const char* fmt, s32 a, s32 b);
    void sub_1410651e0(SQVM* vm, const char* msg);
    extern RngSys* g_pRng_14d415020;
    void sub_141061c70(SQVM* vm, s32 val);
    void sub_141055b50(void* handler, SQVM* vm);

    extern const char g_Empty_141324120[];

    extern u8 g_HudMgr_1422cae10[];
    CHudTrain* FindHudElement_1406f1780(void* mgr, const char* name);

    void sub_1404c98c0(void* self, void* scheme);
    double atof_1411b2f0c(const char* s);

    extern ResSlot745 g_ResSlots_164734d20[];
    extern void* g_pMatSys_14d40b378;
    extern u32 g_ResCap_164734cec;
    extern u32 g_ResStride_164734ce8;
    extern u8* g_ResStorage_164734cf0;
    extern u32 g_ResFreeHead_164734ce0;
    extern u32 g_ResFreeTail_164734ce4;
    extern u32 g_ResUsed_164734cf8;

    void sub_1404cbd80(void* self, KeyValues922* kv);
    KeyValues922* sub_1404744e0(KeyValues922* kv, const char* name, bool create);
    void sub_140474fd0(KeyValues922* kv, const char* val);
}

static FORCEINLINE void CopyVec3(Vec3& dst, const Vec3& src)
{
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
}

static FORCEINLINE void SetTargetId(s32& dst, TargetWithId* t)
{
    dst = t ? t->m_id08 : -1;
}

static FORCEINLINE void ReadSQIntOut(const SQObject* obj, s32* out)
{
    if (obj->m_type & 0x04000000u)
    {
        if (obj->m_type == 0x05000004u)
            *out = static_cast<s32>(obj->m_float);
        else
            *out = obj->m_int;
    }
}

static FORCEINLINE __m128 FastSinCosVec_8A0(float x)
{
    const float kHalfPi = 1.5707963705062866f;
    __m128 vx = _mm_set1_ps(x);
    vx = _mm_add_ps(vx, _mm_set_ss(kHalfPi));

    __m128 v2oPi = _mm_set1_ps(0.6366197466850281f);
    __m128i j = _mm_cvtps_epi32(_mm_mul_ps(v2oPi, vx));
    __m128 fj = _mm_cvtepi32_ps(j);

    __m128i one = _mm_set1_epi32(1);
    __m128i two = _mm_set1_epi32(2);
    __m128i odd = _mm_cmpeq_epi32(_mm_and_si128(j, one), _mm_setzero_si128());
    __m128i sign = _mm_slli_epi32(_mm_and_si128(j, two), 30);

    vx = _mm_sub_ps(vx, _mm_mul_ps(_mm_set1_ps(1.57080078125f), fj));
    vx = _mm_sub_ps(vx, _mm_mul_ps(_mm_set1_ps(-4.453584551811218e-06f), fj));
    vx = _mm_sub_ps(vx, _mm_mul_ps(_mm_set1_ps(-8.705515197604541e-10f), fj));

    __m128 x2 = _mm_mul_ps(vx, vx);
    __m128 c = _mm_set1_ps(2.468598904670216e-05f);
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(-0.0013888815883547068f));
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(0.0416666604578495f));
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(-0.5f));
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(1.0f));

    __m128 s = _mm_set1_ps(-0.0001958646171260625f);
    s = _mm_add_ps(_mm_mul_ps(s, x2), _mm_set1_ps(0.008332686498761177f));
    s = _mm_add_ps(_mm_mul_ps(s, x2), _mm_set1_ps(-0.16666662693023682f));
    s = _mm_add_ps(_mm_mul_ps(s, _mm_mul_ps(x2, vx)), vx);

    __m128 fmask = _mm_castsi128_ps(odd);
    __m128 res = _mm_or_ps(_mm_andnot_ps(fmask, c), _mm_and_ps(s, fmask));
    return _mm_xor_ps(res, _mm_castsi128_ps(sign));
}

static FORCEINLINE void SetFloat922(KeyValues922* kv, const char* name, float val)
{
    KeyValues922* sub = sub_1404744e0(kv, name, true);
    if (sub)
    {
        sub->m_flValue = val;
        sub->m_iDataType = 3;
    }
}

static FORCEINLINE void SetBool922(KeyValues922* kv, const char* name, bool val)
{
    KeyValues922* sub = sub_1404744e0(kv, name, true);
    if (sub)
    {
        sub->m_iValue = val ? 1 : 0;
        sub->m_iDataType = 2;
    }
}

} // namespace

// @decomp va=0x1408903a0 symbol=ScriptMover_MoveTo_1408903A0 status=cleaned name=ScriptMover_Client::MoveTo_1408903A0 subsys=client_entities
extern "C" DECOMP_NOINLINE void ScriptMover_MoveTo_1408903A0(ScriptMover* self, const Vec3* target1, const Vec3* target2)
{
    if (self->m_bPhysics1534)
    {
        sub_1408ddb70("This function is not valid with physics-movement scriptmovers.\n");
        return;
    }

    if (!self->m_bClientCreated1440)
    {
        sub_1408ddb70("Client script can only call this on client-created script movers.\n");
        return;
    }

    self->m_moveMode1444 = 3;
    if (self->m_bUseLocalOrg1448)
    {
        CopyVec3(self->m_startOrigin144C, self->m_origin158);
    }
    else
    {
        CopyVec3(self->m_startOrigin144C, *self->vtbl->GetAbsOrigin(self));
    }

    CopyVec3(self->m_target1_1474, *target1);
    CopyVec3(self->m_target2_1480, *target2);
    self->m_startTick1464 = g_pGlobals_14171f448->m_curTimeBits;
    sub_14088e9c0(self);
}

// @decomp va=0x140860a50 symbol=CPlayer_vfunc276_140860A50 status=cleaned name=C_Player::vfunc_276 subsys=client_entities
extern "C" DECOMP_NOINLINE void CPlayer_vfunc276_140860A50(
    CPlayer276* self, const Vec3* v1, const Vec3* v2, TargetWithId* t1, TargetWithId* t2, u32 val)
{
    if (self->m_pObj2F50)
    {
        if (g_Byte_1423312e8 && !g_Byte_1423312f8)
            return;

        if (self->m_count3E40 < 16)
        {
            CopyVec3(self->m_entries[self->m_count3E40].m_v00, *v1);
            SetTargetId(self->m_entries[self->m_count3E40].m_id0C, t1);
            CopyVec3(self->m_entries[self->m_count3E40].m_v10, *v2);
            SetTargetId(self->m_entries[self->m_count3E40].m_id20, t2);
            self->m_entries[self->m_count3E40].m_val1C = val;
            ++self->m_count3E40;
        }
    }
    else
    {
        void* sub = t1->vtbl->GetSub(t1);
        if (sub)
            sub_140a359d0(sub, v1, v2, t2, val);
    }
}

// @decomp va=0x140759770 symbol=MatObj_BindAndDraw_140759770 status=cleaned name=sub_140759770 subsys=client_entities
extern "C" DECOMP_NOINLINE void MatObj_BindAndDraw_140759770(MatObj* self, MatCtx* ctx, bool bUpdate)
{
    if (bUpdate)
    {
        g_pMatSys_14d40b330->vtbl->Update(
            g_pMatSys_14d40b330, 0, self, self->m_f20, self->m_f30, self->m_f10,
            self->m_val190, static_cast<float>(self->m_int1A8));
    }

    u8 bufA[0x40];
    u8 bufB[0x40];
    sub_140753f60(self, bufA, bufB);
    ctx->vtbl->SetConstBuf(ctx, 2, self->m_f80);
    ctx->vtbl->SetConstBuf(ctx, 1, bufA);
    ctx->vtbl->SetConstBuf(ctx, 5, self->m_f140);
    ctx->vtbl->SetConstBuf(ctx, 4, bufB);
    ctx->vtbl->EndPass(ctx, 0);
}

// @decomp va=0x1406c9f30 symbol=CTriggerSoundscape_Parse_1406C9F30 status=cleaned name=sub_1406C9F30 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CTriggerSoundscape_Parse_1406C9F30(SoundscapeDef* def)
{
    ++g_AllocScope_14d4138ec;
    MemAlloc* alloc = g_pMemAlloc_14d40b538;
    if (!alloc)
    {
        alloc = sub_140462930();
        g_pMemAlloc_14d40b538 = alloc;
    }
    SoundscapeEnt* ent = static_cast<SoundscapeEnt*>(alloc->vtbl->Alloc(alloc, 0xB80));
    memset_14119ffd0(ent, 0, 0xB80);
    if (ent)
    {
        ent = sub_1406c8690(ent);
    }
    --g_AllocScope_14d4138ec;

    if (ent)
    {
        ent->vtbl->PreInit(ent, 0, 0);
        u8 buf[0x140];
        memset_14119ffd0(buf, 0, sizeof(buf));
        ent->m_pDataA98 = buf;
        sub_1407d57a0(ent, def);
        sub_1406c8c30(ent);
    }
    else
    {
        sub_1408ddb70("C_TriggerSoundscape_ParseEntityClientside(): NEW_AND_DONT_NOTIFY_SCRIPT failed.\n");
    }
    return def->m_pNext10;
}

// @decomp va=0x1407a0760 symbol=InitUIVM_1407A0760 status=cleaned name=sub_1407A0760 subsys=client_entities
extern "C" DECOMP_NOINLINE bool InitUIVM_1407A0760()
{
    g_bStartingUI_168590b37 = 1;
    UIVM* vm = g_pUIVM_14d4151f0;
    if (!vm)
    {
        double t = sub_140466c00();
        vm = sub_141052d30(t, 2, static_cast<float>(t));
        g_pUIVM_14d4151f0 = vm;
        if (!vm)
        {
            sub_140464c60("Couldn't start UI VM.\n");
            return false;
        }
    }

    sub_1408b1980(vm);
    sub_141058ba0(vm, g_TblA_1423376f0);
    sub_141058ba0(g_pUIVM_14d4151f0, g_TblB_142337a70);
    sub_1408b0e00(g_pUIVM_14d4151f0->m_pSub08, 2);
    sub_1407a01e0();
    sub_1408d6640(g_pUIVM_14d4151f0);
    sub_14077fa50(g_pUIVM_14d4151f0);
    sub_1409a9420();
    sub_140791b80();
    sub_14082da70(g_pUIVM_14d4151f0);
    sub_140752bc0(g_pUIVM_14d4151f0);
    sub_14077fec0(g_pUIVM_14d4151f0);
    sub_140830850(g_pUIVM_14d4151f0);
    sub_140784ed0(g_pUIVM_14d4151f0);
    sub_140833ea0(g_pUIVM_14d4151f0);
    sub_140834a00(g_pUIVM_14d4151f0);
    sub_1407834b0(g_pUIVM_14d4151f0, g_UIArg_14d46bbc8);
    g_UIState_16859acb0 = 0;
    g_bStartingUI_168590b37 = 0;
    if (g_pCVar_1422e10c8->m_nValue != 0)
        return true;
    return sub_1407a08b0();
}

// @decomp va=0x140751680 symbol=Panel751_SetActive_140751680 status=cleaned name=sub_140751680 subsys=client_entities
extern "C" DECOMP_NOINLINE void Panel751_SetActive_140751680(Panel751* self, bool bActive)
{
    self->vtbl->SetEnabled(self, false);
    if (!bActive)
    {
        self->m_state46C = 1;
    }
    else
    {
        volatile s32& st = self->m_state46C;
        st = 0;
        s64 t = self->m_time2F0;
        self->m_rem300 = 0;
        if (t < 0)
        {
            sub_1401c8320(self->m_timer2E8, -t);
            if (self->m_time2F0 < 0)
                self->m_rem300 = self->m_time2F0;
        }
        sub_140751760(self);
        if (self->m_handle2D4 != 0xFFFF)
        {
            g_pHandleMgr_14c119a68->vtbl->Release(g_pHandleMgr_14c119a68, self->m_handle2D4);
            self->m_handle2D4 = 0xFFFF;
            self->m_q2D8 = 0;
        }
    }

    if (g_NotifyPtr_1417200e8)
    {
        sub_141055bf0(g_NotifyCtx_14d4151f0, g_NotifyPtr_1417200e8, nullptr, 0, 0, 0);
    }
}

// @decomp va=0x1408adcf0 symbol=Pool8AD_Reset_1408ADCF0 status=cleaned name=sub_1408ADCF0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Pool8AD_Reset_1408ADCF0()
{
    PoolHeader8AD* hdr = reinterpret_cast<PoolHeader8AD*>(g_Pool_1647d8c00);
    if (hdr->m_bInit18)
    {
        sub_14045bf20(hdr->m_h20, 0, -1);
        sub_14045bf20(hdr->m_h1C, 0, -1);
        hdr->m_q00 = hdr->m_q08;
        hdr->m_bInit18 = 0;
    }

    for (u64 i = 0; i != 0x2000; ++i)
    {
        u8* entry = g_Pool_1647d8c00 + i * 0x240;
        if (*reinterpret_cast<s32*>(g_Pool_1647d8c00 + i * 0x240 + 0x10044) != 0)
        {
            g_Lock_141296960(entry + 0x10080);
            if (*reinterpret_cast<s32*>(g_Pool_1647d8c00 + i * 0x240 + 0x10044) != 0)
            {
                *reinterpret_cast<s32*>(g_Pool_1647d8c00 + i * 0x240 + 0x10044) = 3;
            }
            g_Unlock_141296968(entry + 0x10080);
        }
    }

    hdr->m_q10 = 0;
    hdr->m_q00 = 0;
    hdr->m_q08 = 0;
}

// @decomp va=0x1406f4150 symbol=Panel6F4_SetState_1406F4150 status=cleaned name=sub_1406F4150 subsys=client_entities
extern "C" DECOMP_NOINLINE void Panel6F4_SetState_1406F4150(Panel6F4* self, s32 mode, bool bReset)
{
    if (g_pInputSys_14d415040->vtbl->IsActive(g_pInputSys_14d415040))
        return;
    if (self->m_mode2F0 == 2)
        return;

    self->m_mode2F0 = mode;
    self->m_pChild320->m_pSub288->vtbl->SetText(self->m_pChild320->m_pSub288, g_EmptyStr_141357d40);
    self->m_pBar328->vtbl->SetVisible(self->m_pBar328, true);
    self->m_pBar328->vtbl->SetAlpha(self->m_pBar328, true, 0, g_OneFloat_1415bc4b8);
    self->vtbl->SetFlag478(self, true);
    self->vtbl->SetFlag470(self, mode == 2);
    if (bReset)
    {
        self->m_pChild320->vtbl->Reset(self->m_pChild320, 0);
    }
    self->m_pChild320->m_pSub288->m_frame768 = reinterpret_cast<GlobalVars6F4*>(g_pGlobals_14171f448)->m_tickCount08;
}

// @decomp va=0x1408f17f0 symbol=Script_RandomIntRange_1408F17F0 status=cleaned name=sub_1408F17F0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Script_RandomIntRange_1408F17F0(SQVM* vm)
{
    SQObject* stack = vm->m_pStack58;
    s32 minVal;
    s32 maxVal;
    ReadSQIntOut(&stack[1], &minVal);
    ReadSQIntOut(&stack[2], &maxVal);
    s32 ret;
    if (maxVal <= minVal)
    {
        char buf[0x120];
        char* msg = sub_140222110(buf, "RandomIntRange: min value (%i) must be less than max value (%i)", minVal, maxVal);
        sub_1410651e0(vm, msg + 9);
        ret = -1;
    }
    else
    {
        s32 r = g_pRng_14d415020->vtbl->RandomInt(g_pRng_14d415020, minVal, maxVal - 1);
        sub_141061c70(vm, r);
        ret = 1;
    }
    if (vm->m_pSS60->m_errState4438 != 0)
    {
        sub_141055b50(vm->m_pSS60->m_pErrHandler4428, vm);
        return -1;
    }
    return ret;
}

// @decomp va=0x1408f18d0 symbol=Script_RandomIntRangeInclusive_1408F18D0 status=cleaned name=sub_1408F18D0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Script_RandomIntRangeInclusive_1408F18D0(SQVM* vm)
{
    SQObject* stack = vm->m_pStack58;
    s32 minVal;
    s32 maxVal;
    ReadSQIntOut(&stack[1], &minVal);
    ReadSQIntOut(&stack[2], &maxVal);
    s32 ret;
    if (maxVal < minVal)
    {
        char buf[0x120];
        char* msg = sub_140222110(buf, "RandomIntRangeInclusive: min value (%i) must be less than or equal to max value (%i)", minVal, maxVal);
        sub_1410651e0(vm, msg + 9);
        ret = -1;
    }
    else
    {
        s32 r = g_pRng_14d415020->vtbl->RandomInt(g_pRng_14d415020, minVal, maxVal);
        sub_141061c70(vm, r);
        ret = 1;
    }
    if (vm->m_pSS60->m_errState4438 != 0)
    {
        sub_141055b50(vm->m_pSS60->m_pErrHandler4428, vm);
        return -1;
    }
    return ret;
}

// @decomp va=0x140875de0 symbol=Client_GetSlotBuffer_140875DE0 status=cleaned name=sub_140875DE0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Client_GetSlotBuffer_140875DE0(u8* self, s32 slot)
{
    if (static_cast<u32>(slot) <= 12)
    {
        int off;
        switch (slot)
        {
        case 1:  off = 0xc1c; break;
        case 2:  off = 0xc5c; break;
        case 3:  off = 0xc9c; break;
        case 4:  off = 0xcdc; break;
        case 5:  off = 0xd1c; break;
        case 6:  off = 0xd5c; break;
        case 7:  off = 0xd9c; break;
        case 8:  off = 0xddc; break;
        case 9:  off = 0xe1c; break;
        case 10: off = 0xe5c; break;
        case 11: off = 0xe9c; break;
        case 12: off = 0xedc; break;
        default: off = 0xbdc; break;
        }
        void* p = self + off;
        if (p)
            return p;
    }
    sub_1408ddb70("Given index %d not in range [0,%d).\n", slot, 13);
    return const_cast<char*>(g_Empty_141324120);
}

// @decomp va=0x1405fb6c0 symbol=CBoneFollower_vfunc48_1405FB6C0 status=cleaned name=C_BoneFollower::vfunc_48 subsys=client_entities
extern "C" DECOMP_NOINLINE void CBoneFollower_vfunc48_1405FB6C0(BoneFollowerClient::Follower* self, void* output)
{
    using namespace BoneFollowerClient;
    Entity* entity = self->owner.Get();
    if (!entity->header && entity->modelVtbl->GetModel(&entity->modelVtbl))
        LoadHeader_1407CA870(entity);
    Header* header = entity->header;
    Studio* studio = header->studio;
    if (!studio->collisionOffset)
        return;
    s32 index = studio->Bones()[self->bone].shape;
    if (index < 0)
        return;
    char* base = reinterpret_cast<char*>(studio) + studio->collisionOffset;
    CollisionData* collision = reinterpret_cast<CollisionData*>(base);
    Shape& shape = collision->shapes[index];
    ShapeInfo info;
    info.data = base + shape.data;
    info.planes = base + collision->planes;
    info.geometry = base + shape.geometry;
    info.indices = base + shape.indices;
    info.vertices = base + collision->vertices;
    info.edges = base + collision->edges;
    info.type = shape.type;
    info.flags = 0;
    info.center = shape.center;
    info.radius = shape.radius;
    Matrix matrix;
    Matrix* matPtr = GetTransform_1407EF950(self->collision, &matrix);
    void* user = self->vtbl->GetUser(self);
    AddShape_1402DCBF0(output, &info, matPtr, user, 0);
}

// @decomp va=0x140782830 symbol=Script_CallWithStr_140782830 status=cleaned name=sub_140782830 subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_CallWithStr_140782830(const char* str)
{
    using namespace ScriptCall782;
    VM* vm = g_pScript_14D4D9700->vm;
    PushValue(vm, g_pTarget_1417226C8);
    PushGlobal(vm, g_Key_142348B20);
    PushString_141061B50(vm, str, -1);
    Call_141055F90(g_pScript_14D4D9700, 2, false);
    Pop(vm);
}

// @decomp va=0x140747d90 symbol=CHudTrain_MsgFunc_140747D90 status=cleaned name=sub_140747D90 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHudTrain_MsgFunc_140747D90(MessageReader747* reader)
{
    CHudTrain* hud = FindHudElement_1406f1780(g_HudMgr_1422cae10, "CHudTrain");
    if (hud)
        hud->m_iPos2CC = static_cast<u8>(reader->Read(8));
}

// @decomp va=0x1408a07e0 symbol=FadeInOutEase_1408A07E0 status=cleaned name=sub_1408A07E0 subsys=client_entities
extern "C" DECOMP_NOINLINE float FadeInOutEase_1408A07E0(float t, float fadeOut, float hold, float fadeIn)
{
    const float one = 1.0f;
    float edge = one - fadeOut;
    if (t > edge)
    {
        float x = (one - (t - edge) / fadeOut) * 3.1415927410125732f;
        return (one - _mm_cvtss_f32(FastSinCosVec_8A0(x))) * 0.5f;
    }
    edge = one - (fadeOut + hold);
    if (t > edge)
        return one;
    edge = one - (fadeOut + hold + fadeIn);
    if (t > edge)
    {
        float x = ((t - edge) / fadeIn) * 3.1415927410125732f;
        return (one - _mm_cvtss_f32(FastSinCosVec_8A0(x))) * 0.5f;
    }
    return 0.0f;
}

// @decomp va=0x1409264f0 symbol=SectionedListPanel_ApplyScheme_1409264F0 status=cleaned name=sub_1409264F0 subsys=client_entities
extern "C" DECOMP_NOINLINE void SectionedListPanel_ApplyScheme_1409264F0(ListPanel926* self, Scheme926* scheme)
{
    sub_1404c98c0(self, scheme);
    Color926 c;
    self->vtbl->SetBgColor(self, *self->vtbl->GetSchemeColor(self, &c, "SectionedListPanel.BgColor", self->m_bgE4, scheme));
    self->vtbl->SetBorder(self, scheme->vtbl->GetBorder(scheme, "ButtonDepressedBorder"));
    for (s32 i = self->m_head2D0; i != -1; i = self->m_pSections2B8[i].m_next)
        self->m_pSections2B8[i].m_pPanel[0x38A] = self->m_flag3A5;
    self->m_deadZone3A0 = static_cast<float>(atof_1411b2f0c(scheme->vtbl->GetResourceString(scheme, "SectionedListPanel.JoystickDeadZone")));
    self->m_maxVel390 = static_cast<float>(atof_1411b2f0c(scheme->vtbl->GetResourceString(scheme, "SectionedListPanel.MaxScrollVel")));
    self->m_font3B0 = scheme->vtbl->GetFont(scheme, "Default", self->vtbl->IsProportional(self));
}

// @decomp va=0x140745210 symbol=ReleaseResource_140745210 status=cleaned name=sub_140745210 subsys=client_entities
extern "C" DECOMP_NOINLINE void ReleaseResource_140745210(u32 handle)
{
    ResSlot745* slot = &g_ResSlots_164734d20[handle & 0xF];
    if (slot->m_pObj && g_pMatSys_14d40b378)
    {
        slot->m_pObj->vtbl->Unbind(slot->m_pObj, -1);
        slot->m_pObj->vtbl->Release(slot->m_pObj);
        slot->m_pObj = nullptr;
    }
    const u32 capacity = g_ResCap_164734cec;
    unsigned long highest;
    const u32 width = _BitScanReverse(&highest, capacity - 1) ? highest + 1 : 0;
    const u32 range = 1u << (width + 1);
    const u32 mask = range - 1;
    const u32 index = handle & mask;
    u32* slotPtr = reinterpret_cast<u32*>(g_ResStorage_164734cf0 + g_ResStride_164734ce8 * index);
    *slotPtr = (handle & ~mask) + range + capacity;
    u32* tail = g_ResFreeHead_164734ce0 == capacity
        ? &g_ResFreeHead_164734ce0
        : reinterpret_cast<u32*>(g_ResStorage_164734cf0 + g_ResStride_164734ce8 * g_ResFreeTail_164734ce4);
    *tail = (*tail & ~mask) | index;
    --g_ResUsed_164734cf8;
    g_ResFreeTail_164734ce4 = index;
}

// @decomp va=0x140922c70 symbol=CCvarSlider_GetSettings_140922C70 status=cleaned name=sub_140922C70 subsys=client_entities
extern "C" DECOMP_NOINLINE void CCvarSlider_GetSettings_140922C70(CvarSlider922* self, KeyValues922* outResourceData)
{
    sub_1404cbd80(self, outResourceData);
    char buf[256];
    if (self->m_pLeft2C8)
    {
        self->m_pLeft2C8->vtbl->GetText(self->m_pLeft2C8, buf, sizeof(buf));
        KeyValues922* sub = sub_1404744e0(outResourceData, "leftText", true);
        if (sub)
            sub_140474fd0(sub, buf);
    }
    if (self->m_pRight2D0)
    {
        self->m_pRight2D0->vtbl->GetText(self->m_pRight2D0, buf, sizeof(buf));
        KeyValues922* sub = sub_1404744e0(outResourceData, "rightText", true);
        if (sub)
            sub_140474fd0(sub, buf);
    }
    if (!self->m_bNoSettings350)
    {
        SetFloat922(outResourceData, "minvalue", self->m_flMin354);
        SetFloat922(outResourceData, "maxvalue", self->m_flMax358);
        KeyValues922* cvarKv = sub_1404744e0(outResourceData, "cvar_name", true);
        if (cvarKv)
            sub_140474fd0(cvarKv, self->m_szCvar310);
        SetBool922(outResourceData, "allowoutofrange", self->m_bAllowOutOfRange2FD != 0);
    }
}
} // namespace ag_u12

// --- Merged from c_client_ops_4.cpp ---
namespace ag_u13 {
// CEntitySonarColorProxy::Init material proxy initialization.

namespace EntitySonarColorInit
{
struct KeyValues;

struct IMaterialVtbl
{
    u8 m_pad00[0x318];
    s16 (*FindVar)(void* self, const char* name, s32 defaultType, bool complain);
};

struct IMaterial
{
    IMaterialVtbl* vtbl;
};

struct CEntitySonarColorProxy
{
    void* vtbl;              // +0x00
    IMaterial* m_pMaterial;  // +0x08
    u16 m_nResultVar;        // +0x10
    u8 m_pad12[0x0e];
    s16 m_nSameTeamVar;      // +0x20
    s16 m_nOtherTeamVar;     // +0x22
    s16 m_nNeutralTeamVar;   // +0x24
};

extern "C" const char* KV_GetString_140474AE0(KeyValues* kv, const char* key, const char* defaultValue);
extern "C" bool InitResultBase_1406E7860(void* self, IMaterial* mat, KeyValues* kv, s32 varType);
} // namespace EntitySonarColorInit

using namespace EntitySonarColorInit;

// @decomp va=0x14073b2d0 symbol=EntitySonarColorProxy_Init_14073B2D0 status=cleaned name=CEntitySonarColorProxy::Init subsys=client_entities
extern "C" DECOMP_NOINLINE bool EntitySonarColorProxy_Init_14073B2D0(CEntitySonarColorProxy* self, IMaterial* mat, KeyValues* kv)
{
    const char* sameName = KV_GetString_140474AE0(kv, "sameTeamColorVar", "");
    if (!sameName)
        return false;
    s16 sameVar = mat->vtbl->FindVar(mat, sameName, 3, false);
    self->m_nSameTeamVar = static_cast<u16>(sameVar);
    if (sameVar == -1)
        return false;

    const char* otherName = KV_GetString_140474AE0(kv, "otherTeamColorVar", "");
    if (!otherName)
        return false;
    s16 otherVar = mat->vtbl->FindVar(mat, otherName, 3, false);
    self->m_nOtherTeamVar = static_cast<u16>(otherVar);
    if (otherVar == -1)
        return false;

    self->m_nNeutralTeamVar = -1;
    const char* neutralName = KV_GetString_140474AE0(kv, "neutralTeamColorVar", "");
    if (neutralName && neutralName[0] != '\0')
    {
        s16 neutralVar = mat->vtbl->FindVar(mat, neutralName, 3, false);
        self->m_nNeutralTeamVar = static_cast<u16>(neutralVar);
        if (neutralVar == -1)
            return false;
    }

    if (!InitResultBase_1406E7860(self, mat, kv, 3))
        return false;
    return true;
}
} // namespace ag_u13

// --- Merged from c_client_ops_40.cpp ---
namespace ag_u14 {
// Source Engine client entities: ambient generic, handle cleanup, entity queries, and render checks (200-399 B).

namespace
{
struct Vec3
{
    float x, y, z;
};

struct EntHandleEntry
{
    void* m_pEntity;
    s32   m_SerialNumber;
    u8    pad_0C[0x14];
};

struct GlobalVarsLike
{
    u8    pad_00[0x10];
    float m_curTime10;
    u8    pad_14[0x1C];
    float m_f30;
    s32   m_maxClients34;
};

struct ConVarInt
{
    u8  pad_00[0x68];
    float m_fVal;
    s32 m_nVal;
};

struct HashNode5E2
{
    u32 m_next;
    u32 m_pad;
    u64 m_hash;
    u8  m_val[0x20];
};

struct Ambient5E2
{
    u8  pad_00[0xA08];
    u64 m_soundHashA08;
};

struct DebugOverlayMgr
{
    void* m_a00;
    void* m_b08;
};

struct DebugLinePacket
{
    void* m_self;
    Vec3  m_v1;
    Vec3  m_v2;
    Vec3  m_v3;
    Vec3  m_v4;
    float m_f38;
    u8    m_b3C;
};

struct PlayerSubVtbl
{
    u8 pad_00[0x4B8];
    bool (*IsActive)(void* self);
};
struct PlayerSub { PlayerSubVtbl* vtbl; };

struct Player5C2Vtbl
{
    u8 pad_00[0x550];
    PlayerSub* (*GetSub)(void* self);
};
struct Player5C2 { Player5C2Vtbl* vtbl; };

struct Ent5C2Vtbl
{
    u8 pad_00[0x30];
    Player5C2* (*GetPlayer)(void* self);
};
struct Ent5C2 { Ent5C2Vtbl* vtbl; };

struct Graph916
{
    u8  pad_0000[0x2DF0];
    u16 m_adj[0x8000];
    u16 m_count[0x400];
    u32 m_offset[0x3FF];
    u16 m_visited[0xBFD];
    u16 m_depth[0x3FF];
    s32 m_state[0x400];
};

struct Node84C
{
    u32      m_handle;
    u32      m_pad;
    Node84C* m_next;
};
struct List84C
{
    u8       pad_00[0x08];
    Node84C* m_head;
};
struct Mgr84CVtbl
{
    u8 pad_00[0x08];
    List84C* (*Find)(void* self, void* ent);
};
struct Mgr84C { Mgr84CVtbl* vtbl; };
struct Ent84C
{
    u8  pad_00[0x8BC];
    u32 m_flags8BC;
};

struct Ent6C3Vtbl
{
    u8 pad_00[0x328];
    void (*OnUpdate)(void* self);
    u8 pad_330[0x70];
    void (*OnFloat)(void* self, float v);
};
struct Ent6C3
{
    Ent6C3Vtbl* vtbl;
    u8          pad_08[0xB48];
    u8          m_flagsB50;
    u8          pad_B51[0x28B];
    u32         m_hDDC;
    u32         m_hDE0;
    u8          pad_DE4[0xED];
    u8          m_bitsED1;
};

struct Ent883Vtbl
{
    u8 pad_00[0x2C0];
    s32 (*GetTeam)(void* self);
    u8 pad_2C8[0x3F0];
    bool (*IsSpecial)(void* self);
};
struct Ent883
{
    Ent883Vtbl* vtbl;
    u8          pad_08[0x9E0];
    u64         m_mask9E8;
    u8          pad_9F0[0x9E0];
    s32         m_mode13D0;
};
struct Filter883
{
    u8 pad_00[0x2488];
    u8 m_sameTeam;
    u8 m_enemyTeam;
    u8 m_neutral;
    u8 m_special;
};

struct Engine85EVtbl
{
    u8 pad_00[0x7B0];
    bool (*IsPlayingDemo)(void* self);
};
struct Engine85E { Engine85EVtbl* vtbl; };
struct Ent85E
{
    u8  pad_00[0x452];
    u8  m_b452;
    u8  pad_453[0x1311];
    s32 m_n1764;
    u8  pad_1768[0xAD8];
    u8* m_p2240;
    u8  pad_2248[0x5B8];
    u8  m_b2800;
};

struct Arg84D
{
    u8    pad_00[0x28];
    float m_f28;
    u8    pad_2C[0x34];
    void* m_p60;
};
struct Ent84DVtbl
{
    u8 pad_00[0x2F8];
    bool (*Check2F8)(void* self, void* arg);
    u8 pad_300[0x370];
    float (*GetFloat670)(void* self);
};
struct Ent84D
{
    Ent84DVtbl* vtbl;
    u8          pad_08[0x138];
    Vec3        m_v140;
    u8          pad_14C[0x284];
    Vec3        m_v3D0;
};

struct Render5FCVtbl
{
    u8 pad_00[0x20];
    bool (*ShouldDraw)(void* self);
};
struct Render5FC { Render5FCVtbl* vtbl; };
struct Ent5FCVtbl
{
    u8 pad_00[0x138];
    bool (*Check138)(void* self);
    bool (*Check140)(void* self);
    u8 pad_148[0x280];
    bool (*Check3C8)(void* self);
    u8 pad_3D0[0x218];
    bool (*Check5E8)(void* self);
    u8 pad_5F0[0x208];
    bool (*Check7F8)(void* self);
};
struct Ent5FC
{
    Ent5FCVtbl* vtbl;
    u8          pad_08[0x08];
    Render5FC   m_render10;
    u8          pad_18[0x72C];
    s32         m_n744;
    u8          pad_748[0x2E6];
    u8          m_bA2E;
};
struct Spec5FCVtbl
{
    u8 pad_00[0x110];
    bool (*Check110)(void* self, s32 idx);
};
struct Spec5FC { Spec5FCVtbl* vtbl; };

struct Obj16 { u64 a, b; };
struct Slot8EF { u8 pad_00[8]; u32 m_handle; };
struct EntRefVtbl
{
    u8 pad_00[0x30];
    void* (*GetEnt)(void* self);
};
struct EntRef { EntRefVtbl* vtbl; };
struct EntListVtbl
{
    u8 pad_00[0x28];
    EntRef* (*GetByHandle28)(void* self, const u32* h);
};
struct EntList { EntListVtbl* vtbl; };
struct SqSub8EF
{
    u8    pad_00[0x4428];
    void* m_p4428;
    u8    pad_4430[8];
    s32   m_n4438;
};
struct SqVM8EF
{
    u8        pad_00[0x60];
    SqSub8EF* m_sub60;
};
struct Ent8EF
{
    u8  pad_00[0x58];
    u32 m_flags58;
    u8  pad_5C[0x6D4];
    u8  m_b730;
};

extern "C"
{
    extern EntHandleEntry g_EntityList_141f33f58[];
    extern GlobalVarsLike* g_14171f448;

    extern u32 g_Buckets5E2_14d4e0ae8[];
    extern HashNode5E2* g_Nodes5E2_14d4e4ae8;
    extern void sub_1408ddb70(const char* fmt, ...);

    extern DebugOverlayMgr* g_Mgr63C_1417242e8;
    extern u8 g_Flag63C_14d4dd016;
    extern void sub_14069aee0(void* self, const DebugLinePacket* pkt);
    extern void sub_14063c0f0(void* self, const Vec3* a, const Vec3* b, const Vec3* c, const Vec3* d, float f);

    extern Graph916 g_Graph_164c7c9c0;

    extern Mgr84C* g_Mgr84C_142322ce8;
    extern Node84C* g_Free84C_14232b490;
    extern s32 g_Count84C_14232b47c;
    extern void sub_14084c870(Ent84C* self, void* target);
    extern void sub_14084c500(Ent84C* self, s32 zero);

    extern bool sub_1406c3800(void* p);

    extern Engine85E* g_14d415040;
    extern u32 g_1423880e0;
    extern bool sub_140869ea0(Ent85E* self);
    extern void sub_140858710(Ent85E* self, Vec3* out, bool flag);
    extern void sub_140856db0(Ent85E* self, Vec3* out);
    extern s32 sub_14085d900(Ent85E* self, const Vec3* a, const Vec3* b, float dist, u8 flag);

    extern void sub_140620060(Ent84D* self);
    extern void sub_14061ef30(Ent84D* self, const Vec3* v);
    extern void sub_14084eeb0(Ent84D* self, void* arg);
    extern ConVarInt* g_14231ed78;

    extern ConVarInt* g_141f20b88;
    extern Spec5FC g_1422d0710;

    extern EntList g_1421b3fa8;
    extern s32 g_164c7c8f8;
    extern Slot8EF** g_164c7c8e0;
    extern void sub_141062040(SqVM8EF* vm, s32 n);
    extern Obj16* sub_1407d9330(Ent8EF* ent);
    extern void sub_141065150(SqVM8EF* vm, Obj16 obj);
    extern void sub_1410621f0(SqVM8EF* vm, s32 idx);
    extern void sub_141055b50(void* p, SqVM8EF* vm);
}

static FORCEINLINE u64 Fnv1aLowerDot(const char* s)
{
    u64 h = 0xCBF29CE484222325ull;
    for (; *s; ++s)
    {
        u8 c = (u8)*s;
        if ((u8)(c - 'A') <= 25u)
            c += 32;
        else if (c == '.')
            c = '_';
        h *= 0x100000001B3ull;
        h ^= c;
    }
    return h;
}

static FORCEINLINE void* ResolveHandleRef(const u32& h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    EntHandleEntry* e = &g_EntityList_141f33f58[h & 0xFFFFu];
    return (e->m_SerialNumber == (s32)(h >> 16)) ? e->m_pEntity : nullptr;
}

static FORCEINLINE void* ResolveHandleDirect(const u32& h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    if (g_EntityList_141f33f58[h & 0xFFFFu].m_SerialNumber == (s32)(h >> 16))
        return g_EntityList_141f33f58[h & 0xFFFFu].m_pEntity;
    return nullptr;
}

static FORCEINLINE void VectorAdd(Vec3* out, const Vec3& a, const Vec3& b)
{
    out->x = a.x + b.x;
    out->y = a.y + b.y;
    out->z = a.z + b.z;
}
} // namespace

// @decomp va=0x1405e2cb0 symbol=sub_1405e2cb0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void sub_1405e2cb0(Ambient5E2* self, const char* name)
{
    if (!name || !name[0])
    {
        sub_1408ddb70("Empty soundName specified for AmbientGeneric.");
        return;
    }

    u64 h = Fnv1aLowerDot(name);
    u32 idx = g_Buckets5E2_14d4e0ae8[h & 0xFFF];
    HashNode5E2* node = &g_Nodes5E2_14d4e4ae8[idx];
    while (node->m_hash != h && node->m_next != 0)
        node = &g_Nodes5E2_14d4e4ae8[node->m_next];

    u64 h2 = Fnv1aLowerDot(name);
    if (!h2)
    {
        sub_1408ddb70("Tried to set soundName %s for the AmbientGeneric, but no corresponding soundID could be found.", name);
        return;
    }
    self->m_soundHashA08 = h2;
}

// @decomp va=0x14063c5d0 symbol=sub_14063c5d0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void sub_14063c5d0(
    void* self, const Vec3* v1, const Vec3* v2, const Vec3* v3, const Vec3* v4, float f)
{
    if (g_Mgr63C_1417242e8 && g_Mgr63C_1417242e8->m_a00 && g_Mgr63C_1417242e8->m_b08 && g_Flag63C_14d4dd016)
    {
        DebugLinePacket pkt;
        pkt.m_self = self;
        pkt.m_v1.x = v1->x; pkt.m_v1.y = v1->y; pkt.m_v1.z = v1->z;
        pkt.m_v2.x = v2->x; pkt.m_v2.y = v2->y; pkt.m_v2.z = v2->z;
        pkt.m_v3.x = v3->x; pkt.m_v3.y = v3->y; pkt.m_v3.z = v3->z;
        pkt.m_v4.x = v4->x; pkt.m_v4.y = v4->y; pkt.m_v4.z = v4->z;
        pkt.m_f38 = f;
        pkt.m_b3C = 0;
        sub_14069aee0(self, &pkt);
        return;
    }
    sub_14063c0f0(self, v1, v2, v3, v4, f);
}

// @decomp va=0x1405c22a0 symbol=sub_1405c22a0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE s32 sub_1405c22a0()
{
    s32 count = 0;
    for (s32 i = 1; i <= g_14171f448->m_maxClients34; ++i)
    {
        Ent5C2* e = nullptr;
        if (i >= 1 && i <= g_14171f448->m_maxClients34)
        {
            s64 idx = (s64)i;
            if (idx <= -2)
                e = (Ent5C2*)g_EntityList_141f33f58[0x3FFE - idx].m_pEntity;
            else if (idx >= 0)
                e = (Ent5C2*)g_EntityList_141f33f58[idx].m_pEntity;
        }
        if (e)
        {
            Player5C2* p = e->vtbl->GetPlayer(e);
            if (p)
            {
                PlayerSub* s = p->vtbl->GetSub(p);
                if (s && s->vtbl->IsActive(s))
                    ++count;
            }
        }
    }
    return count;
}

// @decomp va=0x140916350 symbol=sub_140916350 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void sub_140916350(u32 node, u32 minDepth)
{
    s32 st = g_Graph_164c7c9c0.m_state[node];
    if (st == -3)
    {
        g_Graph_164c7c9c0.m_state[node] = -2;
        return;
    }
    if (st != -4)
        return;

    u16* adj = &g_Graph_164c7c9c0.m_adj[g_Graph_164c7c9c0.m_offset[node]];
    for (u32 i = 0; i < g_Graph_164c7c9c0.m_count[node]; ++i)
    {
        u16* pn = &adj[i];
        ++g_Graph_164c7c9c0.m_visited[*pn];
        if (g_Graph_164c7c9c0.m_visited[*pn] == 1 && g_Graph_164c7c9c0.m_depth[*pn] >= minDepth)
            sub_140916350(*pn, minDepth);
    }
    g_Graph_164c7c9c0.m_state[node] = -1;
}

// @decomp va=0x14084c9a0 symbol=sub_14084c9a0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void sub_14084c9a0(Ent84C* self)
{
    if (!(self->m_flags8BC & 1) || !g_Mgr84C_142322ce8)
        return;

    List84C* list = g_Mgr84C_142322ce8->vtbl->Find(g_Mgr84C_142322ce8, self);
    if (!list)
        return;

    for (Node84C* cur = list->m_head; cur && cur != (Node84C*)list; )
    {
        Node84C* next = cur->m_next;
        sub_14084c870(self, ResolveHandleRef(cur->m_handle));
        --g_Count84C_14232b47c;
        *(Node84C**)cur = g_Free84C_14232b490;
        g_Free84C_14232b490 = cur;
        cur = next;
    }
    sub_14084c500(self, 0);
}

// @decomp va=0x1406c3880 symbol=sub_1406c3880 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void sub_1406c3880(Ent6C3* self)
{
    bool active = sub_1406c3800(ResolveHandleDirect(self->m_hDDC)) || sub_1406c3800(ResolveHandleDirect(self->m_hDE0));
    bool cur = (self->m_bitsED1 >> 3) & 1;
    if (active != cur)
    {
        self->m_bitsED1 = (self->m_bitsED1 & ~0x08) | ((u8)active << 3);
        self->m_bitsED1 &= ~0x04;
        if ((self->m_bitsED1 & 0x08) && (self->m_flagsB50 & 0x08))
            self->vtbl->OnFloat(self, -1293.0f);
        self->vtbl->OnUpdate(self);
    }
}

// @decomp va=0x1408838f0 symbol=sub_1408838f0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE bool sub_1408838f0(Ent883* a, Ent883* b, Filter883* flt, s32 mode)
{
    s32 ta = a->vtbl->GetTeam(a);
    s32 tb = b->vtbl->GetTeam(b);
    if ((u32)ta <= 1u) { if (!flt->m_neutral) return false; }
    else if (tb == ta) { if (!flt->m_sameTeam) return false; }
    else if (!flt->m_enemyTeam) return false;
    if (!(static_cast<volatile Ent883*>(b)->m_mask9E8 & a->m_mask9E8)) return false;
    if (a->vtbl->IsSpecial(a) && !flt->m_special) return false;
    s32 ma = a->m_mode13D0;
    if (ma == 3 && mode != 3) return false;
    return ma == 4 || mode == 4 || ma == mode;
}

// @decomp va=0x14085e8c0 symbol=sub_14085e8c0 status=cleaned subsys=client_entities
extern "C" s32 sub_14085e8c0(Ent85E* self, bool flag)
{
    if (g_14d415040->vtbl->IsPlayingDemo(g_14d415040))
        return 0;
    if (self->m_b452 == 12)
        return 0;
    if (self->m_n1764 && !sub_140869ea0(self))
        return 0;
    if (self->m_b2800)
        return 0;
    s32 st = *(s32*)(self->m_p2240 + g_1423880e0);
    float dist = 0.0f;
    if (st == 0 || st == 2 || st == 4)
        dist = 210.0f;
    else if (st == 1 || st == 3)
        dist = 450.0f;
    if (dist == 0.0f)
        return 0;
    Vec3 a, b;
    sub_140858710(self, &a, true);
    sub_140856db0(self, &b);
    return sub_14085d900(self, &a, &b, dist, flag);
}

// @decomp va=0x14084ddb0 symbol=shared_vfunc_84ddb0 status=cleaned subsys=client_entities
extern "C" void shared_vfunc_84ddb0(Ent84D* self, Arg84D* arg, Vec3* out)
{
    if ((double)arg->m_f28 <= 0.7)
        return;
    sub_140620060(self);
    VectorAdd(out, self->m_v140, self->m_v3D0);
    void* p = arg->m_p60;
    if (self->vtbl->GetFloat670(self) * g_14231ed78->m_fVal * g_14171f448->m_f30 > out->z)
    {
        sub_140620060(self);
        Vec3 v = self->m_v140;
        v.z = 0.0f;
        sub_14061ef30(self, &v);
    }
    if (self->vtbl->Check2F8(self, p))
        sub_14084eeb0(self, p);
}

// @decomp va=0x1405fc6f0 symbol=sub_1405fc6f0 status=cleaned subsys=client_entities
extern "C" bool sub_1405fc6f0(Ent5FC* self)
{
    if (!self->m_n744 && !self->vtbl->Check140(self) && !self->vtbl->Check7F8(self) && !self->vtbl->Check138(self))
        return true;
    if (self->vtbl->Check3C8(self))
        return true;
    if (!self->m_render10.vtbl->ShouldDraw(&self->m_render10))
        return true;
    if (self->vtbl->Check5E8(self))
    {
        if (self->m_bA2E)
            return false;
        return g_141f20b88->m_nVal != 0;
    }
    if (g_1422d0710.vtbl->Check110(&g_1422d0710, -1))
    {
        if (self->vtbl->Check140(self) || self->vtbl->Check138(self))
            return true;
    }
    return false;
}

// @decomp va=0x1408efae0 symbol=sub_1408efae0 status=cleaned subsys=client_entities
extern "C" s32 sub_1408efae0(SqVM8EF* vm)
{
    sub_141062040(vm, 0);
    for (s32 i = 0; i < g_164c7c8f8; ++i)
    {
        Slot8EF* s = g_164c7c8e0[i];
        if (!s)
            continue;
        u32 h = s->m_handle;
        EntRef* ref = g_1421b3fa8.vtbl->GetByHandle28(&g_1421b3fa8, &h);
        if (!ref)
            continue;
        Ent8EF* ent = (Ent8EF*)ref->vtbl->GetEnt(ref);
        if (!ent || (ent->m_flags58 & 1) || ent->m_b730)
            continue;
        Obj16* obj = sub_1407d9330(ent);
        if (!obj)
            continue;
        sub_141065150(vm, *obj);
        sub_1410621f0(vm, -2);
    }
    if (!vm->m_sub60->m_n4438)
        return 1;
    sub_141055b50(vm->m_sub60->m_p4428, vm);
    return -1;
}
} // namespace ag_u14

// --- Merged from c_client_ops_41.cpp ---
namespace ag_u15 {
// Source Engine client entities: logging, MD5 hashing, UI asset loading, entity property setter,
// and Squirrel player enumeration helpers (200-399 B).

namespace
{
struct EntHandleEntry
{
    void* m_pEntity;
    s32   m_SerialNumber;
    u8    pad_0C[0x14];
};

struct GlobalVarsLike
{
    u8  pad_00[0x34];
    s32 m_maxClients34;
};

struct ConVarInt
{
    u8    pad_00[0x68];
    float m_fVal;
    s32   m_nVal;
};

struct LogInfo908
{
    s32         m_type00;
    u32         pad_04;
    const char* m_file08;
    u8          pad_10[0x08];
    u32         m_flags18;
};

struct LogCtx908
{
    u8          pad_00[0x10];
    const char* m_name10;
};

typedef void (*LogCb908)(const char*, const char*, const char*, bool, bool, bool, bool, const char*);

struct Logger908
{
    u8       pad_00[0x30];
    LogCb908 m_cb30;
};

struct MD5Ctx
{
    u32 m_state[4];
    u32 m_bits[2];
    u8  m_buf[0x40];
};

struct Param6E7
{
    void* m_obj;
    u16   m_idx;
    u16   pad_0A;
    s32   m_type;
    u32   pad_10;
    s32   m_comp;
};

struct Obj16
{
    u64 a;
    u64 b;
};

struct SqObj
{
    s32 type;
    u32 pad_04;
    union
    {
        s32   nVal;
        float fVal;
        u64   uVal;
    };
};

struct SqSub8EF
{
    u8    pad_00[0x4428];
    void* m_p4428;
    u8    pad_4430[8];
    s32   m_n4438;
};

struct SqVM8EF
{
    u8        pad_00[0x58];
    SqObj*    m_stackBase58;
    SqSub8EF* m_sub60;
};

struct EntRefVtbl
{
    u8    pad_00[0x30];
    void* (*GetEnt)(void* self);
};
struct EntRef
{
    EntRefVtbl* vtbl;
};

struct PlayerVtbl
{
    u8  pad_00[0x2C0];
    s32 (*GetTeam)(void* self);
};

struct Player8EF
{
    PlayerVtbl* vtbl;
    u8          pad_08[0x50];
    u8          m_flags58;
    u8          pad_59[0x397];
    s32         m_team3F0;
    u8          pad_3F4[0x33C];
    u8          m_b730;
    u8          m_b731;
    u8          pad_732[0x2CE];
    u32         m_handleA00;
    u8          pad_A04[0x183C];
    u8*         m_p2240;
};

struct EntWrapVtbl
{
    u8         pad_00[0x550];
    Player8EF* (*GetPlayer550)(void* self);
};
struct EntWrap
{
    EntWrapVtbl* vtbl;
};
} // namespace

extern "C"
{
    extern EntHandleEntry g_EntityList_141f33f58[];
    extern GlobalVarsLike* g_14171f448;
    extern u32 g_1423880e0;

    extern const char* g_14131a530[];

    extern ConVarInt* g_142323fb8;
    extern u32 sub_14046ea40(u32 id);
    extern void sub_14046e940(MD5Ctx* ctx, const void* data, u32 len);
    extern void sub_14046e150(MD5Ctx* ctx, const u8* block);

    extern void sub_1408ddb70(const char* fmt, ...);
    extern s32 sub_140466d30(const char* a, const char* b);
    extern void* sub_14046cd60(const char* s);
    extern void* sub_14046cd70(const char* s);
    extern void* sub_140442170(void* asset);

    extern void sub_141062040(SqVM8EF* vm, s32 n);
    extern Obj16* sub_1407d9330(Player8EF* ent);
    extern void sub_141065150(SqVM8EF* vm, Obj16 obj);
    extern void sub_1410621f0(SqVM8EF* vm, s32 idx);
    extern void sub_141055b50(void* p, SqVM8EF* vm);
    extern bool sub_14082d8a0(s32 a, s32 b);
}

static FORCEINLINE bool StartsWithNoCase(const char* a, const char* b, size_t n)
{
    while (n--)
    {
        int ca = *a++;
        int cb = *b++;
        if (ca != cb)
        {
            if ((unsigned)(ca - 'a') <= 25u)
                ca -= 32;
            if ((unsigned)(cb - 'a') <= 25u)
                cb -= 32;
            if (ca != cb)
                return false;
        }
        if (!ca)
            return true;
    }
    return true;
}

static FORCEINLINE void* GetEntRefByIndex(s64 idx)
{
    if (idx <= -2)
        return g_EntityList_141f33f58[0x3FFE - idx].m_pEntity;
    if (idx >= 0)
        return g_EntityList_141f33f58[idx].m_pEntity;
    return nullptr;
}

static FORCEINLINE Player8EF* GetPlayerByIndex(s32 idx)
{
    if (idx < 1 || idx > g_14171f448->m_maxClients34)
        return nullptr;
    EntRef* r = (EntRef*)GetEntRefByIndex(idx);
    if (!r)
        return nullptr;
    EntWrap* w = (EntWrap*)r->vtbl->GetEnt(r);
    return w ? w->vtbl->GetPlayer550(w) : nullptr;
}

static FORCEINLINE void GetSqInt(SqVM8EF* vm, s32 idx, s32* out)
{
    SqObj* o = &vm->m_stackBase58[idx];
    if (o->type & 0x04000000)
        *out = (o->type == 0x05000004) ? (s32)o->fVal : o->nVal;
}

static FORCEINLINE bool MatchTeamFilter(u32 filterTeam, u32 entTeam)
{
    if (filterTeam == (u32)-1)
        return true;
    if (filterTeam == (u32)-2)
        return entTeam != 1;
    return filterTeam == entTeam;
}

static FORCEINLINE bool CheckState2240(Player8EF* p)
{
    u32 s = *(u32*)(p->m_p2240 + g_1423880e0);
    return (s & 0xFFFFFFF9u) == 0 && s != 6;
}

static void SetParamValueImpl(Param6E7* self, float val)
{
    s32 type = self->m_type;
    float buf[4];
    if (type == 1)
    {
        (*(void (**)(void*, u16, float))(*(u8**)self->m_obj + 0x3B8))(self->m_obj, self->m_idx, val);
    }
    else if (type == 0)
    {
        (*(void (**)(void*, u16, s32))(*(u8**)self->m_obj + 0x3B0))(self->m_obj, self->m_idx, (s32)val);
    }
    else if (self->m_comp < type)
    {
        switch (type)
        {
        case 2:
            (*(void (**)(void*, u16, float*))(*(u8**)self->m_obj + 0x370))(self->m_obj, self->m_idx, buf);
            buf[self->m_comp] = val;
            (*(void (**)(void*, u16, float*))(*(u8**)self->m_obj + 0x3C0))(self->m_obj, self->m_idx, buf);
            break;
        case 3:
            (*(void (**)(void*, u16, float*))(*(u8**)self->m_obj + 0x378))(self->m_obj, self->m_idx, buf);
            buf[self->m_comp] = val;
            (*(void (**)(void*, u16, float*))(*(u8**)self->m_obj + 0x3D0))(self->m_obj, self->m_idx, buf);
            break;
        case 4:
            (*(void (**)(void*, u16, float*))(*(u8**)self->m_obj + 0x380))(self->m_obj, self->m_idx, buf);
            buf[self->m_comp] = val;
            (*(void (**)(void*, u16, float*))(*(u8**)self->m_obj + 0x3E0))(self->m_obj, self->m_idx, buf);
            break;
        }
    }
}

// @decomp va=0x140908670 symbol=sub_140908670 status=cleaned subsys=client_entities
extern "C" void sub_140908670(Logger908* self, LogCtx908* ctx, LogInfo908* info, s32 mode, const char* fmt, ...)
{
    if (!self->m_cb30)
        return;
    const char* file = "empty";
    const char* name = "empty";
    u32 flags = 0;
    if (info)
    {
        file = info->m_file08 ? info->m_file08 : "NULL";
        flags = info->m_flags18;
        name = ctx->m_name10;
    }
    char buf[0x1000];
    va_list args;
    va_start(args, fmt);
    int n = _vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    if (n < 0 || n >= (int)sizeof(buf))
        buf[sizeof(buf) - 1] = '\0';
    self->m_cb30(
        name,
        file,
        g_14131a530[info->m_type00],
        (flags & 0x2100u) != 0,
        ((flags >> 10) & 1) != 0,
        mode != 1,
        mode == 2,
        buf);
}

// @decomp va=0x1408ac6d0 symbol=sub_1408ac6d0 status=cleaned subsys=client_entities
extern "C" void sub_1408ac6d0(u8* self)
{
    u32 h;
    if (g_142323fb8->m_nVal)
    {
        h = sub_14046ea40(*(u32*)self);
    }
    else
    {
        MD5Ctx ctx;
        ctx.m_state[0] = 0x67452301;
        ctx.m_state[1] = 0xEFCDAB89;
        ctx.m_state[2] = 0x98BADCFE;
        ctx.m_state[3] = 0x10325476;
        ctx.m_bits[0] = 0;
        ctx.m_bits[1] = 0;
        sub_14046e940(&ctx, self + 0x260, 4);
        sub_14046e940(&ctx, self + 8, 4);
        sub_14046e940(&ctx, self + 0xC, 0xC);
        sub_14046e940(&ctx, self + 0x264, 4);
        u32 idx = (ctx.m_bits[0] >> 3) & 0x3F;
        u8* p = ctx.m_buf + idx;
        *p++ = 0x80;
        u32 rem = 0x3F - idx;
        if (rem < 8)
        {
            memset(p, 0, rem);
            sub_14046e150(&ctx, ctx.m_buf);
            memset(ctx.m_buf, 0, 56);
        }
        else
        {
            memset(p, 0, rem - 8);
        }
        *(u32*)(ctx.m_buf + 56) = ctx.m_bits[0];
        *(u32*)(ctx.m_buf + 60) = ctx.m_bits[1];
        sub_14046e150(&ctx, ctx.m_buf);
        h = ctx.m_state[0];
    }
    *(u32*)(self + 0x184) = h & 0x7FFFFFFFu;
}

// @decomp va=0x1406e7720 symbol=sub_1406e7720 status=cleaned subsys=client_entities
extern "C" void sub_1406e7720(Param6E7* self, float val)
{
    SetParamValueImpl(self, val);
}

// @decomp va=0x140720ea0 symbol=RuiCl_LoadAsset status=cleaned subsys=client_entities
extern "C" void* RuiCl_LoadAsset(const char* name)
{
    if (!StartsWithNoCase(name, "ui/", 3))
    {
        sub_1408ddb70("Asset \"%s\" doesn't start with \"ui/\"", name);
        return nullptr;
    }
    const char* ext = nullptr;
    const char* p = name;
    while (*p)
    {
        if (*p == '.')
            ext = p;
        else if (*p == '\\' || *p == '/')
            ext = nullptr;
        ++p;
    }
    if (sub_140466d30(ext ? ext : p, ".rpak") != 0)
    {
        sub_1408ddb70("Asset \"%s\" doesn't end with \".rpak\"", name);
        return nullptr;
    }
    void* (*hashFn)(const char*) = ((uintptr_t)name & 3) ? sub_14046cd70 : sub_14046cd60;
    void* h = hashFn(name);
    if (h)
    {
        void* asset = sub_140442170(h);
        if (asset)
            return asset;
    }
    sub_1408ddb70("Couldn't find asset \"%s\"", name);
    return nullptr;
}

// @decomp va=0x1408eebb0 symbol=sub_1408eebb0 status=cleaned subsys=client_entities
extern "C" s32 sub_1408eebb0(SqVM8EF* vm)
{
    sub_141062040(vm, 0);
    for (s32 i = 1; i <= g_14171f448->m_maxClients34; ++i)
    {
        Player8EF* p = GetPlayerByIndex(i);
        if (!p || p->m_team3F0 == 1)
            continue;
        Obj16* obj = sub_1407d9330(p);
        if (!obj)
            continue;
        sub_141065150(vm, *obj);
        sub_1410621f0(vm, -2);
    }
    if (!vm->m_sub60->m_n4438)
        return 1;
    sub_141055b50(vm->m_sub60->m_p4428, vm);
    return -1;
}

// @decomp va=0x1408eefe0 symbol=sub_1408eefe0 status=cleaned subsys=client_entities
extern "C" s32 sub_1408eefe0(SqVM8EF* vm)
{
    sub_141062040(vm, 0);
    for (s32 i = 1; i <= g_14171f448->m_maxClients34; ++i)
    {
        Player8EF* p = GetPlayerByIndex(i);
        if (!p || p->m_team3F0 == 1 || p->m_b730)
            continue;
        Obj16* obj = sub_1407d9330(p);
        if (!obj)
            continue;
        sub_141065150(vm, *obj);
        sub_1410621f0(vm, -2);
    }
    if (!vm->m_sub60->m_n4438)
        return 1;
    sub_141055b50(vm->m_sub60->m_p4428, vm);
    return -1;
}

// @decomp va=0x1408ef440 symbol=sub_1408ef440 status=cleaned subsys=client_entities
extern "C" s32 sub_1408ef440(SqVM8EF* vm)
{
    sub_141062040(vm, 0);
    for (s32 i = 1; i <= g_14171f448->m_maxClients34; ++i)
    {
        Player8EF* p = GetPlayerByIndex(i);
        if (!p || p->m_team3F0 == 1 || !CheckState2240(p))
            continue;
        Obj16* obj = sub_1407d9330(p);
        if (!obj)
            continue;
        sub_141065150(vm, *obj);
        sub_1410621f0(vm, -2);
    }
    if (!vm->m_sub60->m_n4438)
        return 1;
    sub_141055b50(vm->m_sub60->m_p4428, vm);
    return -1;
}

// @decomp va=0x1408ef780 symbol=sub_1408ef780 status=cleaned subsys=client_entities
extern "C" s32 sub_1408ef780(SqVM8EF* vm)
{
    sub_141062040(vm, 0);
    for (s32 i = 1; i <= g_14171f448->m_maxClients34; ++i)
    {
        Player8EF* p = GetPlayerByIndex(i);
        if (!p || p->m_team3F0 == 1 || !CheckState2240(p) || p->m_b730)
            continue;
        Obj16* obj = sub_1407d9330(p);
        if (!obj)
            continue;
        sub_141065150(vm, *obj);
        sub_1410621f0(vm, -2);
    }
    if (!vm->m_sub60->m_n4438)
        return 1;
    sub_141055b50(vm->m_sub60->m_p4428, vm);
    return -1;
}

// @decomp va=0x1408eee60 symbol=sub_1408eee60 status=cleaned subsys=client_entities
extern "C" s32 sub_1408eee60(SqVM8EF* vm)
{
    s32 team;
    GetSqInt(vm, 1, &team);
    sub_141062040(vm, 0);
    for (s32 i = 1; i <= g_14171f448->m_maxClients34; ++i)
    {
        Player8EF* p = GetPlayerByIndex(i);
        if (!p || !sub_14082d8a0(team, p->m_team3F0))
            continue;
        Obj16* obj = sub_1407d9330(p);
        if (!obj)
            continue;
        sub_141065150(vm, *obj);
        sub_1410621f0(vm, -2);
    }
    if (!vm->m_sub60->m_n4438)
        return 1;
    sub_141055b50(vm->m_sub60->m_p4428, vm);
    return -1;
}

// @decomp va=0x1408eece0 symbol=sub_1408eece0 status=cleaned subsys=client_entities
extern "C" s32 sub_1408eece0(SqVM8EF* vm)
{
    s32 team;
    GetSqInt(vm, 1, &team);
    sub_141062040(vm, 0);
    for (s32 i = 1; i <= g_14171f448->m_maxClients34; ++i)
    {
        Player8EF* p = GetPlayerByIndex(i);
        if (!p || !MatchTeamFilter(team, p->m_team3F0))
            continue;
        Obj16* obj = sub_1407d9330(p);
        if (!obj)
            continue;
        sub_141065150(vm, *obj);
        sub_1410621f0(vm, -2);
    }
    if (!vm->m_sub60->m_n4438)
        return 1;
    sub_141055b50(vm->m_sub60->m_p4428, vm);
    return -1;
}

// @decomp va=0x1408cb790 symbol=sub_1408cb790 status=cleaned subsys=client_entities
extern "C" s32 sub_1408cb790(SqVM8EF* vm)
{
    s32 team;
    GetSqInt(vm, 1, &team);
    sub_141062040(vm, 0);
    for (s32 i = 1; i <= g_14171f448->m_maxClients34; ++i)
    {
        Player8EF* p = GetPlayerByIndex(i);
        if (!p || !MatchTeamFilter(team, p->m_team3F0) || !CheckState2240(p))
            continue;
        Obj16* obj = sub_1407d9330(p);
        if (!obj)
            continue;
        sub_141065150(vm, *obj);
        sub_1410621f0(vm, -2);
    }
    return 1;
}

// @decomp va=0x1408cb910 symbol=sub_1408cb910 status=cleaned subsys=client_entities
extern "C" s32 sub_1408cb910(SqVM8EF* vm)
{
    s32 team;
    GetSqInt(vm, 1, &team);
    sub_141062040(vm, 0);
    for (s32 i = 1; i <= g_14171f448->m_maxClients34; ++i)
    {
        Player8EF* p = GetPlayerByIndex(i);
        if (!p || !MatchTeamFilter(team, p->m_team3F0) || !CheckState2240(p) || p->m_b730)
            continue;
        Obj16* obj = sub_1407d9330(p);
        if (!obj)
            continue;
        sub_141065150(vm, *obj);
        sub_1410621f0(vm, -2);
    }
    return 1;
}
} // namespace ag_u15

// --- Merged from c_client_ops_42.cpp ---
namespace ag_u16 {
// Client entities: verified entity accessors, UI handlers, and constructors (16-199B).

namespace AgW1aClientEntities
{

struct CGlobalVarsFloat
{
    u8 m_pad00[0x10];
    float m_flCurTime; // +0x10
};

struct ClientEntVtbl
{
    u8 m_pad00[0x550];
    void* (*GetBasePlayer)(void* self); // +0x550
};

struct ClientEnt
{
    ClientEntVtbl* vtbl;
    u8 m_pad08[0x150];
    float m_vecViewOrigin[3]; // +0x158
    u8 m_pad164[0x191E];
    u8 m_bUseFlag;            // +0x1A82
    u8 m_pad1A83[0x705];
    float m_angLocalView[3];  // +0x2188
    u8 m_pad2194[0xDB4];
    u32 m_nMoveFlags;         // +0x2F48
};

struct EntHandleEntry
{
    ClientEnt* m_pEnt;
    u32 m_nSerial;
    u8 m_pad[0x14];
};

struct TriggerMove
{
    u8 m_pad00[0x94];
    u32 m_fFlags; // +0x94
};

struct EntVarBase
{
    u8 m_pad00[0x98];
    u32 m_nFlags;          // +0x98
    u8 m_pad9C[0x21A4];
    u8* m_pNetData;        // +0x2240
    u8 m_pad2248[0x3F0];
    u8 m_data2638[0x0C];   // +0x2638
    u8 m_data2644[0x0C];   // +0x2644
    u8 m_data2650[0x0C];   // +0x2650
    u8 m_data265C[0x0C];   // +0x265C
};

struct PersSysVtbl
{
    u8 m_pad00[0xAC8];
    bool (*IsReady)(void* self, s32 idx);                                     // +0xAC8
    bool (*FindVar)(void* self, s32 idx, const char* name, void** outHandle); // +0xAD0
    s32 (*GetVarType)(void* self, s32 idx, void* handle);                     // +0xAD8
    void* m_padAE0;
    s32 (*GetInt)(void* self, s32 idx, void* handle);                         // +0xAE8
};

struct PersSys
{
    PersSysVtbl* vtbl;
};

struct MoveEnt
{
    u8 m_pad00[0x98];
    u32 m_nFlags; // +0x98
};

struct GameMovement
{
    u8 m_pad00[0x08];
    MoveEnt* m_pPlayer; // +0x08
};

struct ParticleSysV97
{
    u8 m_pad00[0x3EC];
    u32 m_fFlags;   // +0x3EC
    u8 m_pad3F0[0x61B];
    bool m_bFlagA0B; // +0xA0B
};

struct BitEnt394
{
    u8 m_pad00[0x394];
    u32 m_fFlags;   // +0x394
    u8 m_pad398[0x398];
    u8 m_bFlag730;  // +0x730
};

struct RopeItem
{
    u8 m_pad00[0x408];
    s32 m_nFlag; // +0x408
    s32 m_nPad;
};

struct RopeMgr
{
    void* m_pVtbl;     // +0x00
    RopeItem* m_pData; // +0x08
    u8 m_pad10[0x10];
    s32 m_nCount;      // +0x20
};

struct Ent62BBaseVtbl
{
    u8 m_pad00[0x3A0];
    void (*SetNextThink)(void* self, float time); // +0x3A0
};

struct Ent62B
{
    u8 m_pad00[0xA4];
    float m_flA4;    // +0xA4
    u8 m_padA8[0x2CC];
    u32 m_nFlags374; // +0x374
    u8 m_pad378[0x696];
    u8 m_bA0E;       // +0xA0E
};

struct MsgCharNode
{
    MsgCharNode* m_pNext; // +0x00
    u8 m_pad08[0x1C];
    float m_flTime;       // +0x24
    s32 m_nId;            // +0x28
};

struct MsgCharsInner
{
    u8 m_pad00[0xC280];
    MsgCharNode* m_pHead; // +0xC280
};

struct MsgChars
{
    u8 m_pad00[0x08];
    MsgCharsInner* m_pInner; // +0x08
};

struct PlayerV91
{
    u8 m_pad00[0x194];
    u8 m_b194;   // +0x194
    u8 m_pad195[0x38FD];
    u8 m_b3A92;  // +0x3A92
};

struct ShadowSysVtbl
{
    u8 m_pad00[0x180];
    void* (*GetA)(void* self);
    u8 m_pad188[0x68];
    void (*GetSize)(void* self, s32* w, s32* h, void* ctx);
};

struct ShadowSys
{
    ShadowSysVtbl* vtbl;
};

struct KvAllocVtbl
{
    u8 m_pad00[0x08];
    void* (*Alloc)(void* self, size_t size);
};

struct KvAlloc
{
    KvAllocVtbl* vtbl;
};

struct UrlBtn131Vtbl
{
    u8 m_pad00[0x380];
    void (*OnKey380)(void* self, s32 code);  // +0x380
    u8 m_pad388[0x540];
    void (*SetFlag)(void* self, bool state); // +0x8C8
};

struct UrlBtn131
{
    UrlBtn131Vtbl* vtbl;
    u8 m_pad08[0x316];
    u16 m_nFlags; // +0x31E
};

struct Ent84FVtbl
{
    u8 m_pad00[0x488];
    s32 (*GetMask)(void* self); // +0x488
};

struct Ent84F
{
    Ent84FVtbl* vtbl;
};

struct CShadowMgrVtbl
{
    u8 m_pad00[0xE8];
    u8* (*GetInfo)(void* self); // +0xE8
};

struct CShadowMgr
{
    CShadowMgrVtbl* vtbl;
};

extern "C" u32 g_hEntB_141732B04;
extern "C" EntHandleEntry g_EntList_141F33F58[];
extern "C" u32 g_nEntFieldBase_1423864AC;
extern "C" u32 g_nEntFieldOffA_142387D60;
extern "C" u32 g_nEntFieldOffB_142387E38;
extern "C" PersSys* g_pPersSys_14D415040;
extern "C" CGlobalVarsFloat* g_pGlobals_14171F448;
extern "C" ShadowSys* g_pShadowSys_14D40B378;
extern "C" KvAlloc g_KvAlloc_141F105C0;
extern "C" CShadowMgr* g_pVGuiInput_14D40B320;
extern "C" u8 g_ShadowTable_164734D20[];
extern "C" void* g_pEngineClient_14D415040;
extern "C" u8 g_ImpactTable_1681A1398[];
extern "C" void* g_pSleepFn_1412968F8;
extern "C" u8 g_bStateA_1655B9606;
extern "C" u8 g_bStateB_1655B9607;
extern "C" u8 g_bStateC_1655B9608;
extern "C" u64 g_nTick_1655B9610;
extern "C" void* g_Vt_1413F4520;
extern "C" void* g_Vt_1413FEF18;
extern "C" void* g_Vt_1413FCB30;
extern "C" void* g_Vt_1413FFCB0;
extern "C" void* g_Vt_1413F1FF0;

extern "C" s32 EntVar_GetKind_14066D190(EntVarBase* ent);
extern "C" void Error(const char* fmt, ...);
extern "C" void Sub_1407C17F0(void* base, float time, bool flag);
extern "C" s32 Player_GetState_140672250(PlayerV91* self, s32 arg);
extern "C" void* Kv_InitInt_140472FB0(void* mem, const char* name, const char* key, s32 val);
extern "C" void Panel_PostMsg_1404C4FB0(void* self, void* kv);
extern "C" void Sub_1408AEEC0(void* self, void* a, void* b, s32 mask, void* self2, s32 flag, void* out);
extern "C" void Impact_Reparse_1406E8B00(s32 idx, void* entry);
extern "C" void BaseCtor_1406161B0(void* self);
extern "C" void Sub_14090D200(void* vec, s32 idx);
extern "C" void Sub_140B18DF0(void* item, s32 a, bool b, s32 c, u8 d);
extern "C" void Shared_Vfunc_1405EC2D0(void* self);

static DECOMP_FORCEINLINE ClientEnt* ResolveEntHandle(u32 handle)
{
    if (handle == 0xFFFFFFFFu)
        return nullptr;
    EntHandleEntry* entry = &g_EntList_141F33F58[handle & 0xFFFFu];
    if (entry->m_nSerial == (handle >> 16))
        return entry->m_pEnt;
    return nullptr;
}

} // namespace AgW1aClientEntities

using namespace AgW1aClientEntities;

// @decomp va=0x14071b700 symbol=CPrediction_GetViewOrigin_14071B700 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void CPrediction_GetViewOrigin_14071B700(void*, float* out)
{
    ClientEnt* player = ResolveEntHandle(g_hEntB_141732B04);
    if (!player)
    {
        out[0] = 0.0f;
        out[1] = 0.0f;
        out[2] = 0.0f;
        return;
    }
    out[0] = player->m_vecViewOrigin[0];
    out[1] = player->m_vecViewOrigin[1];
    out[2] = player->m_vecViewOrigin[2];
}

// @decomp va=0x14071b950 symbol=CPrediction_GetLocalViewAngles_14071B950 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void CPrediction_GetLocalViewAngles_14071B950(void*, float* out)
{
    ClientEnt* player = ResolveEntHandle(g_hEntB_141732B04);
    if (!player)
    {
        out[0] = 0.0f;
        out[1] = 0.0f;
        out[2] = 0.0f;
        return;
    }
    out[0] = player->m_angLocalView[0];
    out[1] = player->m_angLocalView[1];
    out[2] = player->m_angLocalView[2];
}

// @decomp va=0x1408a5680 symbol=TriggerMove_Enable_1408A5680 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void TriggerMove_Enable_1408A5680(TriggerMove* self, ClientEnt* ent)
{
    if (!ent)
        return;
    ClientEnt* player = static_cast<ClientEnt*>(ent->vtbl->GetBasePlayer(ent));
    if (!player)
        return;
    u32* pFlags = reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0x94);
    bool b11 = (*pFlags >> 11) & 1;
    if (b11)
        player->m_nMoveFlags |= 4;
    bool b12 = (*pFlags >> 12) & 1;
    if (b12)
        player->m_nMoveFlags |= 0x8000;
    bool b7 = (*pFlags >> 7) & 1;
    if (b7)
        player->m_bUseFlag = 0;
}

// @decomp va=0x1408a56f0 symbol=TriggerMove_Disable_1408A56F0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void TriggerMove_Disable_1408A56F0(TriggerMove* self, ClientEnt* ent)
{
    if (!ent)
        return;
    ClientEnt* player = static_cast<ClientEnt*>(ent->vtbl->GetBasePlayer(ent));
    if (!player)
        return;
    u32* pFlags = reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0x94);
    bool b11 = (*pFlags >> 11) & 1;
    if (b11)
        player->m_nMoveFlags &= ~4u;
    bool b12 = (*pFlags >> 12) & 1;
    if (b12)
        player->m_nMoveFlags &= ~0x8000u;
    bool b7 = (*pFlags >> 7) & 1;
    if (b7)
        player->m_bUseFlag = 1;
}

// @decomp va=0x14086bc40 symbol=EntVar_GetFieldPtrA_14086BC40 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void* EntVar_GetFieldPtrA_14086BC40(EntVarBase* ent)
{
    s32 kind = EntVar_GetKind_14066D190(ent);
    if ((kind & ~5) == 0 && kind != 1)
    {
        bool b = (*reinterpret_cast<u32*>(reinterpret_cast<u8*>(ent) + 0x98) >> 1) & 1;
        if (b)
            return ent->m_data2650;
        return ent->m_data2638;
    }
    return ent->m_pNetData + g_nEntFieldBase_1423864AC + g_nEntFieldOffA_142387D60;
}

// @decomp va=0x14086bca0 symbol=EntVar_GetFieldPtrB_14086BCA0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void* EntVar_GetFieldPtrB_14086BCA0(EntVarBase* ent)
{
    s32 kind = EntVar_GetKind_14066D190(ent);
    if ((kind & ~5) == 0 && kind != 1)
    {
        bool b = (*reinterpret_cast<u32*>(reinterpret_cast<u8*>(ent) + 0x98) >> 1) & 1;
        if (b)
            return ent->m_data265C;
        return ent->m_data2644;
    }
    return ent->m_pNetData + g_nEntFieldBase_1423864AC + g_nEntFieldOffB_142387E38;
}

// @decomp va=0x1408ce4a0 symbol=Pers_GetGen_1408CE4A0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Pers_GetGen_1408CE4A0(void*)
{
    if (!g_pPersSys_14D415040->vtbl->IsReady(g_pPersSys_14D415040, 0))
        return 0;

    void* handle;
    if (!g_pPersSys_14D415040->vtbl->FindVar(g_pPersSys_14D415040, 0, "gen", &handle))
    {
        Error("Couldn't find persistent var \"gen\"\n");
        return 0;
    }
    if (g_pPersSys_14D415040->vtbl->GetVarType(g_pPersSys_14D415040, 0, handle) != 1)
    {
        Error("Persistent var \"gen\" is not an int\n");
        return 0;
    }
    s32 val = g_pPersSys_14D415040->vtbl->GetInt(g_pPersSys_14D415040, 0, handle);
    return val < 0 ? 0 : val;
}

// @decomp va=0x1408ce550 symbol=Pers_GetCurrentRank_1408CE550 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Pers_GetCurrentRank_1408CE550(void*)
{
    if (!g_pPersSys_14D415040->vtbl->IsReady(g_pPersSys_14D415040, 0))
        return 0;

    void* handle;
    if (!g_pPersSys_14D415040->vtbl->FindVar(g_pPersSys_14D415040, 0, "ranked.currentRank", &handle))
    {
        Error("Couldn't find persistent var \"ranked.currentRank\"\n");
        return 0;
    }
    if (g_pPersSys_14D415040->vtbl->GetVarType(g_pPersSys_14D415040, 0, handle) != 1)
    {
        Error("Persistent var \"ranked.currentRank\" is not an int\n");
        return 0;
    }
    s32 val = g_pPersSys_14D415040->vtbl->GetInt(g_pPersSys_14D415040, 0, handle);
    return val < 0 ? 0 : val;
}

// @decomp va=0x1408060b0 symbol=CGameMovement_StartTrackPredictionErrors_1408060B0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void CGameMovement_StartTrackPredictionErrors_1408060B0(GameMovement* self, MoveEnt* player)
{
    bool b = (*reinterpret_cast<u32*>(reinterpret_cast<u8*>(player) + 0x98) >> 7) & 1;
    if (!b)
        self->m_pPlayer = player;
}

// @decomp va=0x1406437c0 symbol=CParticleSystem_Vfunc97_1406437C0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE bool CParticleSystem_Vfunc97_1406437C0(ParticleSysV97* self)
{
    bool b = (*reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0x3EC) >> 14) & 1;
    if (b)
        return true;
    return self->m_bFlagA0B;
}

// @decomp va=0x1406258b0 symbol=BitEnt_Check_1406258B0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE bool BitEnt_Check_1406258B0(BitEnt394* self)
{
    bool b = (*reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0x394) >> 10) & 1;
    if (b)
        return true;
    return self->m_bFlag730 != 0;
}

// @decomp va=0x1406be9c0 symbol=CRopeManager_Vfunc1_1406BE9C0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void CRopeManager_Vfunc1_1406BE9C0(RopeMgr* self)
{
    s32 count = self->m_nCount;
    for (s32 i = 0; i < count; ++i)
        self->m_pData[i].m_nFlag = 0;
    self->m_nCount = 0;
}

// @decomp va=0x14062b8a0 symbol=Shared_Vfunc_14062B8A0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void Shared_Vfunc_14062B8A0(Ent62B* self)
{
    if (self->m_bA0E)
    {
        bool b = (self->m_nFlags374 >> 2) & 1;
        if (!b)
        {
            Sub_1407C17F0(reinterpret_cast<u8*>(self) - 0x20, self->m_flA4, true);
            return;
        }
    }
    u8* base = reinterpret_cast<u8*>(self) - 0x20;
    reinterpret_cast<Ent62BBaseVtbl**>(base)[0]->SetNextThink(base, -1.0f);
}

// @decomp va=0x14074eb60 symbol=CMessageChars_Vfunc6_14074EB60 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void CMessageChars_Vfunc6_14074EB60(MsgChars* self, s32 id)
{
    MsgCharNode* n = self->m_pInner->m_pHead;
    if (!n)
        return;
    CGlobalVarsFloat* globals = g_pGlobals_14171F448;
    const float kOffset = 1000.0f;
    do
    {
        if (n->m_nId == id)
            n->m_flTime = globals->m_flCurTime - kOffset;
        n = n->m_pNext;
    } while (n);
}

// @decomp va=0x140681300 symbol=CPlayer_Vfunc91_140681300 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE bool CPlayer_Vfunc91_140681300(PlayerV91* self)
{
    if (!self->m_b3A92)
        return true;
    if (self->m_b194)
        return true;
    return Player_GetState_140672250(self, 0) == 2;
}

// @decomp va=0x140634760 symbol=Shadow_QuerySize_140634760 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void Shadow_QuerySize_140634760(void*)
{
    void* ctx = g_pShadowSys_14D40B378->vtbl->GetA(g_pShadowSys_14D40B378);
    s32 w = 0;
    s32 h = 0;
    g_pShadowSys_14D40B378->vtbl->GetSize(g_pShadowSys_14D40B378, &w, &h, ctx);
}

// @decomp va=0x1409263e0 symbol=URLButton_Vfunc131_1409263E0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void URLButton_Vfunc131_1409263E0(UrlBtn131* self, s32 code)
{
    bool bit5 = (self->m_nFlags >> 5) & 1;
    if (bit5 && (code == 0x40 || code == 0x41))
    {
        self->vtbl->SetFlag(self, true);
        self->vtbl->OnKey380(self, 0x6C);
    }
    else
    {
        void* mem = g_KvAlloc_141F105C0.vtbl->Alloc(&g_KvAlloc_141F105C0, 0x50);
        void* kv = mem ? Kv_InitInt_140472FB0(mem, "KeyCodeReleased", "code", code) : nullptr;
        Panel_PostMsg_1404C4FB0(self, kv);
    }
    self->m_nFlags &= ~0x20u;
    self->vtbl->SetFlag(self, false);
}

// @decomp va=0x14084f5f0 symbol=Ent84F_Check_14084F5F0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE bool Ent84F_Check_14084F5F0(Ent84F* self, u8* arg)
{
    if (arg[0x38])
        return false;
    u8 out[0x180];
    Sub_1408AEEC0(self, arg + 0x10, arg + 0x10, self->vtbl->GetMask(self), self, 8, out);
    return out[0x39] == 0;
}

// @decomp va=0x1405d2730 symbol=CClientShadowMgr_Vfunc24_1405D2730 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void* CClientShadowMgr_Vfunc24_1405D2730(u8* self)
{
    u8* info = g_pVGuiInput_14D40B320->vtbl->GetInfo(g_pVGuiInput_14D40B320);
    bool b = (*reinterpret_cast<u32*>(info + 0x14) >> 0x19) & 1;
    if (b && self[0x290])
    {
        s64 idx = *reinterpret_cast<u32*>(self + 8) & 0xF;
        return *reinterpret_cast<void**>(g_ShadowTable_164734D20 + idx * 0x8028);
    }
    return nullptr;
}

// @decomp va=0x1406e9a20 symbol=FxImpactReparse_1406E9A20 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void FxImpactReparse_1406E9A20()
{
    typedef void (*Fn)(void*, const char*, u8);
    reinterpret_cast<Fn>((*reinterpret_cast<void***>(g_pEngineClient_14D415040))[0xB0 / 8])(
        g_pEngineClient_14D415040, "fx_impact_reparse_server", 1);
    u8* entry = g_ImpactTable_1681A1398;
    for (s32 i = 0; i != 0x100; ++i, entry += 0x3EF8)
    {
        if (entry[0])
            Impact_Reparse_1406E8B00(i, entry);
    }
}

// @decomp va=0x1407387c0 symbol=Shared_Vfunc_1407387C0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void Shared_Vfunc_1407387C0(u8* self, void* a, void* b)
{
    typedef void (*Fn)(void*, void*, void*);
    Fn fn = *reinterpret_cast<Fn*>(self + 0x718);
    if (fn)
        fn(self + *reinterpret_cast<s32*>(self + 0x720), a, b);
}

// @decomp va=0x1405c2810 symbol=CHLClient_Vfunc126_1405C2810 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_Vfunc126_1405C2810(void*, u8 val)
{
    u8 prev = g_bStateC_1655B9608;
    g_bStateB_1655B9607 = val;
    u8 next = (g_bStateA_1655B9606 || val) ? 1 : 0;
    g_bStateC_1655B9608 = next;
    if (next != prev)
    {
        typedef void (*SleepFn)(s32);
        u64 end = g_nTick_1655B9610 + 4;
        while (g_nTick_1655B9610 < end)
            reinterpret_cast<SleepFn>(g_pSleepFn_1412968F8)(1);
    }
}

// @decomp va=0x1406e6e20 symbol=Ent6E6_Ctor_1406E6E20 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void* Ent6E6_Ctor_1406E6E20(u8* self)
{
    BaseCtor_1406161B0(self);
    *reinterpret_cast<void***>(self) = &g_Vt_1413F4520;
    *reinterpret_cast<void***>(self + 0x10) = &g_Vt_1413FEF18;
    *reinterpret_cast<void***>(self + 0x18) = &g_Vt_1413FCB30;
    *reinterpret_cast<void***>(self + 0x20) = &g_Vt_1413FFCB0;
    *reinterpret_cast<void***>(self + 0x28) = &g_Vt_1413F1FF0;
    *reinterpret_cast<s32*>(self + 0xA00) = -1;
    s64* arr = reinterpret_cast<s64*>(self + 0xE04);
    for (s32 i = 0; i < 0x10 * 8; ++i)
        arr[i] = -1;
    return self;
}

// @decomp va=0x140680a10 symbol=C_Player_Vfunc73_140680A10 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void C_Player_Vfunc73_140680A10(u8* self)
{
    s32 count = *reinterpret_cast<s32*>(self + 0x848);
    for (s32 i = count - 1; i >= 0; --i)
    {
        u8* arr = *reinterpret_cast<u8**>(self + 0x830);
        u8* item = *reinterpret_cast<u8**>(arr + static_cast<s64>(i) * 0x28 + 0x20);
        Sub_14090D200(self + 0x830, i);
        *reinterpret_cast<s32*>(item + 0x7B0) = -1;
        Sub_140B18DF0(item, 0, true, 0, 0);
        item[0x7A0] |= 0x20;
    }
    Shared_Vfunc_1405EC2D0(self);
}
} // namespace ag_u16

// --- Merged from c_client_ops_43.cpp ---
namespace ag_u17 {
// Client entities: script event dispatchers and Squirrel push helpers.

namespace AgW1aScriptDispatch
{

struct ScriptArg
{
    union
    {
        void* object;
        s32 value;
    };
    s32 length;
    union
    {
        s32 type;
        struct
        {
            s16 flags;
            s16 kind;
        };
    };
};

struct ScriptState
{
    u8 m_pad00[0x4428];
    void* m_pErrorCtx; // +0x4428
    u8 m_pad4430[0x08];
    s32 m_nErrorFlag;  // +0x4438
};

struct ScriptContext
{
    u8 m_pad00[0x60];
    ScriptState* m_pState; // +0x60
};

struct SysVtbl_1408F51D0
{
    u8 m_pad00[0x98];
    bool (*Check)(void* self); // +0x98
};

struct Sys_1408F51D0
{
    SysVtbl_1408F51D0* vtbl;
};

extern "C" void* g_pScriptVM_14D4151F0;
extern "C" void* g_pScriptVM_14D4D9700;
extern "C" void* g_pEvent_1417202C8;
extern "C" void* g_pEvent_141720368;
extern "C" void* g_pEvent_141721C28;
extern "C" const char* g_Strings_14131A2A0[];
extern "C" Sys_1408F51D0 g_Sys8F5_1422D0710;

extern "C" void Script_CallEvent_141055BF0(void* vm, void* cb, ScriptArg* args, s32 argc, void* ctx, void* out);
extern "C" void* C_BaseEntity__GetScriptInstance_1407D9330(void* ent);
extern "C" void V_snprintf_14047CBE0(char* dst, s32 maxLen, const char* fmt, ...);
extern "C" void Script_SetError_141055B50(void* errCtx, ScriptContext* ctx);

} // namespace AgW1aScriptDispatch

using namespace AgW1aScriptDispatch;

// @decomp va=0x14069a7c0 symbol=Script_Dispatch1_14069A7C0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_Dispatch1_14069A7C0(void* vm, void* cb, s32, s32, void* ctx, void* arg0)
{
    ScriptArg args[1];
    args[0].object = arg0;
    args[0].flags = 0;
    args[0].kind = 35;
    Script_CallEvent_141055BF0(vm, cb, args, 1, ctx, nullptr);
}

// @decomp va=0x1407a6080 symbol=Script_Dispatch2a_1407A6080 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_Dispatch2a_1407A6080(void* vm, void* cb, s32, s32, s32, void* arg0, void* arg1)
{
    ScriptArg args[2];
    args[0].object = arg0;
    args[0].flags = 0;
    args[0].kind = 35;
    args[1].flags = 0;
    args[1].kind = 34;
    args[1].object = arg1;
    Script_CallEvent_141055BF0(vm, cb, args, 2, nullptr, nullptr);
}

// @decomp va=0x1407a7f10 symbol=Script_Dispatch2b_1407A7F10 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_Dispatch2b_1407A7F10(void* vm, void* cb, s32, s32, void* ctx, void* arg0, void* arg1)
{
    ScriptArg args[2];
    args[0].object = arg0;
    args[0].flags = 0;
    args[0].kind = 35;
    args[1].object = arg1;
    args[1].flags = 0;
    args[1].kind = 35;
    Script_CallEvent_141055BF0(vm, cb, args, 2, ctx, nullptr);
}

// @decomp va=0x140841d30 symbol=Script_Dispatch3a_140841D30 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_Dispatch3a_140841D30(void* vm, void* cb, s32, s32, void* ctx, void* arg0, void* arg1, void* arg2)
{
    ScriptArg args[3];
    args[0].object = arg0;
    args[0].flags = 0;
    args[0].kind = 35;
    args[1].object = arg1;
    args[1].flags = 0;
    args[1].kind = 35;
    args[2].object = arg2;
    args[2].flags = 0;
    args[2].kind = 34;
    Script_CallEvent_141055BF0(vm, cb, args, 3, ctx, nullptr);
}

// @decomp va=0x140841ef0 symbol=Script_Dispatch3b_140841EF0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_Dispatch3b_140841EF0(void* vm, void* cb, s32, s32, void* ctx, void* arg0, void* arg1, s32 arg2)
{
    ScriptArg args[3];
    args[0].object = arg0;
    args[0].flags = 0;
    args[0].kind = 35;
    args[1].object = arg1;
    args[1].flags = 0;
    args[1].kind = 35;
    args[2].object = nullptr;
    args[2].flags = 0;
    args[2].kind = 5;
    args[2].value = arg2;
    Script_CallEvent_141055BF0(vm, cb, args, 3, ctx, nullptr);
}

// @decomp va=0x1407a67d0 symbol=Script_Dispatch3c_1407A67D0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_Dispatch3c_1407A67D0(void* vm, void* cb, s32, s32, s32, s32 arg0, s32 arg1, s32 arg2)
{
    ScriptArg args[3];
    args[0].object = nullptr;
    args[0].flags = 0;
    args[0].kind = 5;
    args[0].value = arg0;
    args[1].object = nullptr;
    args[1].flags = 0;
    args[1].kind = 5;
    args[1].value = arg1;
    args[2].object = nullptr;
    args[2].flags = 0;
    args[2].kind = 5;
    args[2].value = arg2;
    Script_CallEvent_141055BF0(vm, cb, args, 3, nullptr, nullptr);
}

// @decomp va=0x1407a6000 symbol=Script_Dispatch3d_1407A6000 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_Dispatch3d_1407A6000(void* vm, void* cb, s32, s32, void* ctx, void* arg0, s32 arg1, s32 arg2)
{
    ScriptArg args[3];
    args[0].object = arg0;
    args[0].flags = 0;
    args[0].kind = 35;
    args[1].object = nullptr;
    args[1].flags = 0;
    args[1].kind = 5;
    args[1].value = arg1;
    args[2].object = nullptr;
    args[2].flags = 0;
    args[2].kind = 5;
    args[2].value = arg2;
    Script_CallEvent_141055BF0(vm, cb, args, 3, ctx, nullptr);
}

// @decomp va=0x1408f51d0 symbol=Script_PushSysCheck_1408F51D0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Script_PushSysCheck_1408F51D0(ScriptContext* ctx)
{
    bool val = g_Sys8F5_1422D0710.vtbl->Check(&g_Sys8F5_1422D0710);
    ScriptNative::PushBool(ctx, val);
    ScriptState* state = ctx->m_pState;
    if (!state->m_nErrorFlag)
        return 1;
    Script_SetError_141055B50(state->m_pErrorCtx, ctx);
    return -1;
}

// @decomp va=0x140617950 symbol=Script_DispatchEnt_140617950 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_DispatchEnt_140617950(u8* self)
{
    if (self[0x505])
    {
        void* ev = g_pEvent_141721C28;
        if (ev)
        {
            void* inst = C_BaseEntity__GetScriptInstance_1407D9330(self);
            ScriptArg args[1];
            args[0].flags = 0;
            args[0].kind = 35;
            args[0].object = inst;
            Script_CallEvent_141055BF0(g_pScriptVM_14D4D9700, ev, args, 1, nullptr, nullptr);
        }
    }
}

// @decomp va=0x1405c2a90 symbol=CHLClient_Vfunc132_1405C2A90 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_Vfunc132_1405C2A90(void*, void* arg)
{
    if (arg && g_pEvent_141720368)
    {
        ScriptArg args[1];
        args[0].flags = 0;
        args[0].kind = 34;
        args[0].object = arg;
        Script_CallEvent_141055BF0(g_pScriptVM_14D4151F0, g_pEvent_141720368, args, 1, nullptr, nullptr);
    }
}

// @decomp va=0x1408a60c0 symbol=Script_DispatchPair_1408A60C0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_DispatchPair_1408A60C0(u8* self, u8* other)
{
    if (*reinterpret_cast<s32*>(self + 0xAE8) != 0x1000001)
    {
        void* otherInst = C_BaseEntity__GetScriptInstance_1407D9330(other);
        void* selfInst = C_BaseEntity__GetScriptInstance_1407D9330(self);
        ScriptArg args[2];
        args[0].flags = 0;
        args[0].kind = 35;
        args[1].flags = 0;
        args[1].kind = 35;
        args[0].object = selfInst;
        args[1].object = otherInst;
        Script_CallEvent_141055BF0(g_pScriptVM_14D4D9700, self + 0xAE8, args, 2, nullptr, nullptr);
    }
}

// @decomp va=0x14078e990 symbol=Script_DispatchU64_14078E990 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_DispatchU64_14078E990(u8 idx, u64 val)
{
    void* ev = g_pEvent_1417202C8;
    if (ev)
    {
        char buf[0x40];
        V_snprintf_14047CBE0(buf, 0x40, "%llu", val);
        const char* s = g_Strings_14131A2A0[idx];
        if (!s)
            s = "<unknown>";
        ScriptArg args[2];
        args[0].flags = 0;
        args[0].kind = 34;
        args[1].flags = 0;
        args[1].kind = 34;
        args[0].object = const_cast<char*>(s);
        args[1].object = buf;
        Script_CallEvent_141055BF0(g_pScriptVM_14D4151F0, ev, args, 2, nullptr, nullptr);
    }
}
} // namespace ag_u17

// --- Merged from c_client_ops_44.cpp ---
namespace ag_u18 {
// Client entities (< 200 B): list tracking, move completion, encoding, and collection helpers.

namespace AgW1cC2Promoted
{

struct Entry683
{
    u8 pad00[0x20];
    void* ptr;
};

struct List683
{
    u8 pad00[0x10];
    Entry683* data;
    u8 pad18[0x10];
    s32 count;
};

struct Vec3
{
    float x, y, z;
};

struct MoveData717
{
    u32 pad00;
    u32 f04;
    u8 pad08[0x1c];
    u32 f24;
    u8 pad28[0x50];
    Vec3 vec78;
    u8 pad84[0x94];
    Vec3 vec118;
    Vec3 vec124;
};

struct Out86F
{
    u64 offset;
    void* buf;
};

struct EntVtbl627
{
    u8 pad00[0x550];
    void* (*Check550)(void* self);
};

struct SubVtbl5EC
{
    u8 pad00[0x58];
    void* (*GetHdr)(void* self);
};

struct EngineVtbl643
{
    u8 pad00[0xa70];
    s32 (*GetTick)(void* self);
};

struct EngineObj643
{
    EngineVtbl643* vtbl;
};

struct EntVtbl643
{
    u8 pad00[0x3a0];
    void (*SetTime)(void* self, float t);
};

struct HandleEntry
{
    void* ptr;
    u32 serial;
    u32 pad0C;
    u8 pad10[0x10];
};

extern "C"
{
    extern HandleEntry g_HandleTable_141F33F58[];
    extern u8* g_Cvar627_142346888;
    extern EngineObj643* g_Engine_14D415040;
    extern u8* g_Globals_14171F448;

    void Remove683_1409045F0(List683* list, void* ptr, s32 a, s32 b, u8 c, u8 d);
    u64 Encode86F_140A25FB0(void* src, u32* outBuf);
    void FinishMoveA_14061EF30(u8* player, Vec3* v);
    void FinishMoveB_14061E9A0(u8* player, Vec3* v);
    bool Check5EC_1405F5580(u8* self);
    void InitModel_1407CA870(u8* self);
    void UpdateVm_140629380(u8* self);
    void BaseInit_14061E8E0(u8* self);
}

static DECOMP_FORCEINLINE u8* ResolveHandle(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    HandleEntry* e = &g_HandleTable_141F33F58[static_cast<u16>(h)];
    if (e->serial != (h >> 16))
        return nullptr;
    return static_cast<u8*>(e->ptr);
}

} // namespace AgW1cC2Promoted

using namespace AgW1cC2Promoted;

// @decomp va=0x140683c70 symbol=RemoveTracked683_140683C70 status=cleaned name=sub_140683c70 subsys=client_entities
extern "C" DECOMP_NOINLINE void RemoveTracked683_140683C70(u8* self)
{
    void* ptr = *reinterpret_cast<void**>(self + 0x19d8);
    if (!ptr)
        return;
    List683* list = reinterpret_cast<List683*>(self + 0x820);
    for (s32 i = 0; i < list->count; ++i)
    {
        if (ptr == list->data[i].ptr)
        {
            Remove683_1409045F0(list, ptr, 0, 0, 0, 1);
            *reinterpret_cast<u32*>(self + 0x1a20) = 0xffffffffu;
            self[0x19e0] = 0;
            return;
        }
    }
}

// @decomp va=0x14086fea0 symbol=AppendEncoded86F_14086FEA0 status=cleaned name=sub_14086fea0 subsys=client_entities
extern "C" DECOMP_NOINLINE Out86F* AppendEncoded86F_14086FEA0(const u8* self, Out86F* out, void* src)
{
    u8* buf = *reinterpret_cast<u8* const*>(self + 0x3068);
    if (!buf)
    {
        out->offset = 0;
        out->buf = nullptr;
        return out;
    }
    u32 tmp[3] = { 0xffffffffu, 0xffffffffu, 0xffffffffu };
    u64 n = Encode86F_140A25FB0(src, tmp);
    u32 pos = *reinterpret_cast<u32*>(buf + 0x12c);
    out->offset = pos;
    out->buf = buf;
    memcpy(buf + (static_cast<u64>(pos) + 0x71u) * 2, tmp, n * 2);
    *reinterpret_cast<u32*>(buf + 0x12c) += static_cast<u32>(n);
    return out;
}

// @decomp va=0x140717aa0 symbol=CPrediction_FinishMove_140717AA0 status=cleaned name=CPrediction::FinishMove subsys=client_entities
extern "C" DECOMP_NOINLINE void CPrediction_FinishMove_140717AA0(void* unused, u8* player, void* cmd, MoveData717* mv)
{
    (void)unused;
    (void)cmd;
    *reinterpret_cast<u32*>(player + 0x08) = mv->f04;
    FinishMoveA_14061EF30(player, &mv->vec124);
    FinishMoveB_14061E9A0(player, &mv->vec118);
    *reinterpret_cast<float*>(player + 0x309c) = mv->vec118.x;
    *reinterpret_cast<float*>(player + 0x30a0) = mv->vec118.y;
    *reinterpret_cast<float*>(player + 0x30a4) = mv->vec118.z;
    *reinterpret_cast<u32*>(player + 0x1a3c) = mv->f24;
    *reinterpret_cast<float*>(player + 0x2a0c) = mv->vec78.x;
    *reinterpret_cast<float*>(player + 0x2a10) = mv->vec78.y;
    *reinterpret_cast<float*>(player + 0x2a14) = mv->vec78.z;
}

// @decomp va=0x1405ec1c0 symbol=SharedCollect5EC_1405EC1C0 status=cleaned name=shared_vfunc_5ec1c0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SharedCollect5EC_1405EC1C0(u8* self, void** out, s32 maxOut)
{
    if (Check5EC_1405F5580(self))
    {
        u8* list = *reinterpret_cast<u8**>(self + 0xb88);
        s32 i = 0;
        for (; i < *reinterpret_cast<s32*>(list) && i < maxOut; ++i)
        {
            out[i] = *reinterpret_cast<void**>(list + i * 0x28 + 0x18);
            list = *reinterpret_cast<u8**>(self + 0xb88);
        }
        return i;
    }
    void* p = *reinterpret_cast<void**>(self + 0x778);
    if (p && maxOut > 0)
    {
        out[0] = p;
        return 1;
    }
    return 0;
}

// @decomp va=0x140627120 symbol=C_BaseViewModel_vfunc109_140627120 status=cleaned name=C_BaseViewModel::vfunc_109 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_BaseViewModel_vfunc109_140627120(u8* self)
{
    if (!*reinterpret_cast<void**>(self + 0x10e0))
    {
        u8* sub = self + 0x10;
        if ((*reinterpret_cast<SubVtbl5EC**>(sub))->GetHdr(sub))
            InitModel_1407CA870(self);
    }
    if (!*reinterpret_cast<void**>(self + 0x10e0))
        return;
    if (*reinterpret_cast<s32*>(g_Cvar627_142346888 + 0x6c) == 0)
    {
        u8* owner = ResolveHandle(*reinterpret_cast<u32*>(self + 0x16d8));
        if (!owner || !(*reinterpret_cast<EntVtbl627**>(owner))->Check550(owner))
            return;
    }
    UpdateVm_140629380(self);
}

// @decomp va=0x140643380 symbol=C_ParticleSystem_vfunc22_140643380 status=cleaned name=C_ParticleSystem::vfunc_22 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_ParticleSystem_vfunc22_140643380(u8* self)
{
    BaseInit_14061E8E0(self);
    if (self[0x9f1])
    {
        u8* base = self - 0x18;
        EntVtbl643* vtbl = *reinterpret_cast<EntVtbl643**>(base);
        s32 tick = g_Engine_14D415040->vtbl->GetTick(g_Engine_14D415040);
        vtbl->SetTime(base, static_cast<float>(tick) * *reinterpret_cast<float*>(g_Globals_14171F448 + 0x44));
    }
}
} // namespace ag_u18

// --- Merged from c_client_ops_45.cpp ---
namespace ag_u19 {
// Client entities (< 200 B): entity handle team comparisons, 3-element key sort,
// state table field setter, and handle-dispatched virtual query.

namespace AgW1cEntities
{

struct EntityHandle
{
    u16 index;
    u16 serial;
};

struct EntInfo
{
    u8* entity;
    u32 serial;
    u8 pad0C[0x14];
};

struct EntVtbl2C0
{
    u8 pad00[0x2c0];
    u32 (*GetTeam)(void* self);
};

struct Vtbl128
{
    u8 pad00[0x128];
    u8 (*Func)(void* self);
};

struct Target4B8Vtbl
{
    u8 pad00[0x4b8];
    bool (*CheckReady)(void* self);
};

struct Target4B8
{
    Target4B8Vtbl* vtbl;
    u8 pad08[0x3a8a];
    u8 m_bActive;
};

struct State622Entry
{
    u32 bits;
    u32 pad[3];
};

extern "C"
{
    extern EntityHandle g_HandleA_14172E9CC;
    extern EntityHandle g_HandleB_141732B04;
    extern EntInfo g_EntList_141F33F58[];
    extern u16 g_SortKeys_164C7C9C0[];
    extern State622Entry g_State622_1643F2B60[];

    bool CompareTeam_14082D8A0(u32 a, u32 b);
}

static __forceinline u8* ResolveHandle(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    EntInfo* info = &g_EntList_141F33F58[static_cast<u16>(h)];
    if (info->serial != (h >> 16))
        return nullptr;
    return info->entity;
}

static __forceinline s32 CompareEntityHandle(u8* self, EntityHandle* handle)
{
    u8* other;
    if (*reinterpret_cast<u32*>(handle) == 0xffffffffu)
    {
        other = nullptr;
    }
    else
    {
        EntInfo* info = &g_EntList_141F33F58[handle->index];
        if (info->serial == handle->serial)
            other = info->entity;
        else
            other = nullptr;
    }
    if (!self || !other)
        return 0;

    u32 team = reinterpret_cast<EntVtbl2C0*>(*reinterpret_cast<void**>(self))->GetTeam(self);
    if (team <= 1)
        return 0;

    return CompareTeam_14082D8A0(team, *reinterpret_cast<u32*>(other + 0x3f0)) ? -1 : 1;
}

} // namespace AgW1cEntities

using namespace AgW1cEntities;

// @decomp va=0x14071bb40 symbol=CompareEntHandleA_14071BB40 status=cleaned name=sub_14071bb40 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 CompareEntHandleA_14071BB40(u8* self)
{
    return CompareEntityHandle(self, &g_HandleA_14172E9CC);
}

// @decomp va=0x14071bbc0 symbol=CompareEntHandleB_14071BBC0 status=cleaned name=sub_14071bbc0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 CompareEntHandleB_14071BBC0(u8* self)
{
    return CompareEntityHandle(self, &g_HandleB_141732B04);
}

// @decomp va=0x14091d110 symbol=Sort3ByKey_14091D110 status=cleaned name=sub_14091d110 subsys=client_entities
extern "C" DECOMP_NOINLINE void Sort3ByKey_14091D110(u16* a, u16* b, u16* c)
{
    u16* keys = reinterpret_cast<u16*>(reinterpret_cast<u8*>(g_SortKeys_164C7C9C0) + 0x12df0);
    if (keys[*b] < keys[*a])
    {
        u16 t = *b;
        *b = *a;
        *a = t;
    }
    if (keys[*c] < keys[*b])
    {
        u16 t = *c;
        *c = *b;
        *b = t;
        if (*b < 0 || keys[*b] < keys[*a])
        {
            u16 t2 = *b;
            *b = *a;
            *a = t2;
        }
    }
}

// @decomp va=0x140622fb0 symbol=SetState622Field_140622FB0 status=cleaned name=sub_140622fb0 subsys=client_entities
extern "C" DECOMP_NOINLINE void SetState622Field_140622FB0(u8* self, u32 val)
{
    if (val != self[0x451])
    {
        u16 slot = *reinterpret_cast<u16*>(self + 0x742);
        self[0x451] = static_cast<u8>(val);
        g_State622_1643F2B60[slot].bits = (g_State622_1643F2B60[slot].bits & 0xfffffe1fu) | ((val & 0xfu) << 5);
    }
}

// @decomp va=0x140693b70 symbol=SharedHandleVtbl128_140693B70 status=cleaned name=shared_vfunc_693b70 subsys=client_entities
extern "C" DECOMP_NOINLINE u8 SharedHandleVtbl128_140693B70(u8* self)
{
    u8* ent = ResolveHandle(*reinterpret_cast<u32*>(self + 0x108));
    if (ent)
    {
        u8* iface = ent + 0x10;
        return reinterpret_cast<Vtbl128*>(*reinterpret_cast<void**>(iface))->Func(iface);
    }
    return self[0x430];
}

// @decomp va=0x140628540 symbol=CBaseViewModel_vfunc135_140628540 status=cleaned name=C_BaseViewModel::vfunc_135 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CBaseViewModel_vfunc135_140628540(u8* self)
{
    Target4B8* target = reinterpret_cast<Target4B8*>(ResolveHandle(*reinterpret_cast<u32*>(self + 0x16d8)));
    if (target && target->vtbl->CheckReady(target) && target->m_bActive)
        return true;
    return false;
}
} // namespace ag_u19
