// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include "vscript/script_diagnostics.h"

// ---------------------------------------------------------------------------
// Source Engine client subsystem helpers: TSAA_ApplyJitter,
// CCascadeLightManager, C_BaseEntity, C_DataObjectAccessSystem,
// CGameUI, C_GameStringPool, and Script_RegisterClientPlayerDecoyClassFuncs
// ---------------------------------------------------------------------------

class IEngineClient_CH
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0;
    virtual void vfa0() = 0; virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0;
    virtual void vfc0() = 0; virtual void vfc8() = 0; virtual void vfd0() = 0; virtual void vfd8() = 0;
    virtual void vfe0() = 0; virtual void vfe8() = 0; virtual void vff0() = 0; virtual void vff8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0;
    virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0;
    virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0;
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0;
    virtual void vf1a0() = 0; virtual void vf1a8() = 0; virtual void vf1b0() = 0; virtual void vf1b8() = 0;
    virtual void vf1c0() = 0; virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0;
    virtual void vf1e0() = 0; virtual void vf1e8() = 0; virtual void vf1f0() = 0; virtual void vf1f8() = 0;
    virtual void vf200() = 0; virtual void vf208() = 0; virtual void vf210() = 0; virtual void vf218() = 0;
    virtual void vf220() = 0; virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void vf240() = 0; virtual void vf248() = 0; virtual void vf250() = 0; virtual void vf258() = 0;
    virtual void vf260() = 0; virtual void vf268() = 0; virtual void vf270() = 0; virtual void vf278() = 0;
    virtual void vf280() = 0; virtual void vf288() = 0; virtual void vf290() = 0; virtual void vf298() = 0;
    virtual void vf2a0() = 0; virtual void vf2a8() = 0; virtual void vf2b0() = 0; virtual void vf2b8() = 0;
    virtual void vf2c0() = 0; virtual void vf2c8() = 0; virtual void vf2d0() = 0; virtual void vf2d8() = 0;
    virtual void vf2e0() = 0; virtual void vf2e8() = 0; virtual void vf2f0() = 0; virtual void vf2f8() = 0;
    virtual void vf300() = 0; virtual void vf308() = 0; virtual void vf310() = 0; virtual void vf318() = 0;
    virtual void vf320() = 0; virtual void vf328() = 0; virtual void vf330() = 0; virtual void vf338() = 0;
    virtual void vf340() = 0; virtual void vf348() = 0; virtual void vf350() = 0; virtual void vf358() = 0;
    virtual void vf360() = 0; virtual void vf368() = 0; virtual void vf370() = 0; virtual void vf378() = 0;
    virtual void vf380() = 0; virtual void vf388() = 0; virtual void vf390() = 0; virtual void vf398() = 0;
    virtual void vf3a0() = 0; virtual void vf3a8() = 0; virtual void vf3b0() = 0; virtual void vf3b8() = 0;
    virtual void vf3c0() = 0; virtual void vf3c8() = 0; virtual void vf3d0() = 0; virtual void vf3d8() = 0;
    virtual void vf3e0() = 0; virtual void vf3e8() = 0; virtual void vf3f0() = 0; virtual void vf3f8() = 0;
    virtual void vf400() = 0; virtual void vf408() = 0; virtual void vf410() = 0; virtual void vf418() = 0;
    virtual void vf420() = 0; virtual void vf428() = 0; virtual void vf430() = 0; virtual void vf438() = 0;
    virtual void vf440() = 0; virtual void vf448() = 0; virtual void vf450() = 0; virtual void vf458() = 0;
    virtual void vf460() = 0; virtual void vf468() = 0; virtual void vf470() = 0; virtual void vf478() = 0;
    virtual void vf480() = 0; virtual void vf488() = 0; virtual void vf490() = 0; virtual void vf498() = 0;
    virtual void vf4a0() = 0; virtual void vf4a8() = 0; virtual void vf4b0() = 0; virtual void vf4b8() = 0;
    virtual void vf4c0() = 0; virtual void vf4c8() = 0; virtual void vf4d0() = 0; virtual void vf4d8() = 0;
    virtual void vf4e0() = 0; virtual void vf4e8() = 0; virtual void vf4f0() = 0; virtual void vf4f8() = 0;
    virtual void vf500() = 0; virtual void vf508() = 0; virtual void vf510() = 0; virtual void vf518() = 0;
    virtual void vf520() = 0; virtual void vf528() = 0; virtual void vf530() = 0; virtual void vf538() = 0;
    virtual void vf540() = 0; virtual void vf548() = 0; virtual void vf550() = 0; virtual void vf558() = 0;
    virtual void vf560() = 0; virtual void vf568() = 0; virtual void vf570() = 0; virtual void vf578() = 0;
    virtual void vf580() = 0; virtual void vf588() = 0; virtual void vf590() = 0; virtual void vf598() = 0;
    virtual void vf5a0() = 0; virtual void vf5a8() = 0; virtual void vf5b0() = 0; virtual void vf5b8() = 0;
    virtual void vf5c0() = 0; virtual void vf5c8() = 0; virtual void vf5d0() = 0; virtual void vf5d8() = 0;
    virtual void vf5e0() = 0; virtual void vf5e8() = 0; virtual void vf5f0() = 0; virtual void vf5f8() = 0;
    virtual void vf600() = 0; virtual void vf608() = 0; virtual void vf610() = 0; virtual void vf618() = 0;
    virtual void vf620() = 0; virtual void vf628() = 0; virtual void vf630() = 0; virtual void vf638() = 0;
    virtual void vf640() = 0; virtual void vf648() = 0; virtual void vf650() = 0; virtual void vf658() = 0;
    virtual void vf660() = 0; virtual void vf668() = 0; virtual void vf670() = 0; virtual void vf678() = 0;
    virtual void vf680() = 0; virtual void vf688() = 0; virtual void vf690() = 0; virtual void vf698() = 0;
    virtual void vf6a0() = 0; virtual void vf6a8() = 0; virtual void vf6b0() = 0; virtual void vf6b8() = 0;
    virtual void vf6c0() = 0; virtual void vf6c8() = 0; virtual void vf6d0() = 0; virtual void vf6d8() = 0;
    virtual void vf6e0() = 0; virtual void vf6e8() = 0; virtual void vf6f0() = 0; virtual void vf6f8() = 0;
    virtual void vf700() = 0; virtual void vf708() = 0; virtual void vf710() = 0; virtual void vf718() = 0;
    virtual void vf720() = 0; virtual void vf728() = 0; virtual void vf730() = 0; virtual void vf738() = 0;
    virtual void vf740() = 0; virtual void vf748() = 0; virtual void vf750() = 0; virtual void vf758() = 0;
    virtual void vf760() = 0; virtual void vf768() = 0; virtual void vf770() = 0; virtual void vf778() = 0;
    virtual void vf780() = 0; virtual void vf788() = 0; virtual void vf790() = 0; virtual void vf798() = 0;
    virtual void vf7a0() = 0; virtual void vf7a8() = 0; virtual void vf7b0() = 0; virtual void vf7b8() = 0;
    virtual void vf7c0() = 0; virtual void vf7c8() = 0; virtual void vf7d0() = 0; virtual void vf7d8() = 0;
    virtual void vf7e0() = 0; virtual void vf7e8() = 0; virtual void vf7f0() = 0; virtual void vf7f8() = 0;
    virtual void vf800() = 0; virtual void vf808() = 0; virtual void vf810() = 0; virtual void vf818() = 0;
    virtual void vf820() = 0; virtual void vf828() = 0; virtual void vf830() = 0; virtual void vf838() = 0;
    virtual void vf840() = 0; virtual void vf848() = 0; virtual void vf850() = 0; virtual void vf858() = 0;
    virtual void vf860() = 0; virtual void vf868() = 0; virtual void vf870() = 0; virtual void vf878() = 0;
    virtual void vf880() = 0; virtual void vf888() = 0; virtual void vf890() = 0; virtual void vf898() = 0;
    virtual void vf8a0() = 0; virtual void vf8a8() = 0; virtual void vf8b0() = 0;
    virtual s32 GetActiveSplitScreenPlayerSlot() = 0; // +0x8b8
};

class IMaterialSystem_CH
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0;
    virtual void vfa0() = 0; virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0;
    virtual void vfc0() = 0; virtual void vfc8() = 0; virtual void vfd0() = 0; virtual void vfd8() = 0;
    virtual void vfe0() = 0; virtual void vfe8() = 0; virtual void vff0() = 0; virtual void vff8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0;
    virtual void vf140() = 0; virtual void vf148() = 0;
    virtual void AddReleaseFunc(void* pfn) = 0;    // +0x150
    virtual void vf158() = 0;
    virtual void RemoveReleaseFunc(void* pfn) = 0; // +0x160
};

class IDataObjectSlot_CH
{
public:
    virtual void Destroy(s32 flags) = 0; // +0x00
};

struct CTSAAContext_CH
{
    u8 pad_00[0x40];
    u8 m_MatA[0x40];      // +0x40
    u8 m_MatB[0x40];      // +0x80
    u8 m_MatOut[0x40];    // +0xc0
    u8 pad_100[0xa8];
    s32 m_nWidth;         // +0x1a8
    s32 m_nHeight;        // +0x1ac
};

struct CCascadeLightMgr_CH
{
    u8 pad_00[0x4c];
    s32 m_nState;      // +0x4c
    u8 pad_50[0x05];
    bool m_bActive;    // +0x55
};

struct CBaseEntity_CH
{
    u8 pad_00[0x520];
    bool m_bClientSide; // +0x520
};

struct CDataObjectSys_CH
{
    u8 pad_00[0x18];
    IDataObjectSlot_CH* m_pSlots[0x20]; // +0x18
};

struct CScriptClassDesc_CH
{
    const char* m_pszScriptName; // +0x00
    const char* m_pszClassName;  // +0x08
    const char* m_pszHelp;       // +0x10
    void* m_pBaseDesc;           // +0x18
    u8 pad_20[0x50];
    void* m_pExtra;              // +0x70
};

struct CGameUI_CH
{
    u8 pad_00[0x10];
    u8 m_nFlags; // +0x10
};

struct CGameStringPool_CH
{
    u8 pad_00[0x08];
    u8 m_Pool[0x38];     // +0x08
    const char* m_pSelf; // +0x40
    const char* m_pNone; // +0x48
};

extern "C" {
extern IMaterialSystem_CH* g_pMaterialSystem_CH;
extern IEngineClient_CH* g_pEngineClient_CH;
extern void* g_pBaseDialog_CH;
extern s32 g_nActiveSplitSlot_CH;
extern s32 g_nStringPoolGen_CH;
extern bool g_bDecoyScriptRegistered_CH;
extern CScriptClassDesc_CH g_DecoyScriptDesc_CH;
extern u8 g_BaseEntityScriptDesc_CH[];
extern const char g_szErrNullEnt_CH[];
extern const char g_szErrNonClientEntA_CH[];
extern const char g_szErrNonClientEntB_CH[];

void TSAA_ComputeJitter_CH(s64 width, s64 height, void* outX, void* outY);
void MatrixMultiply_CH(const void* a, const void* b, void* out);
void CascadeLight_ReleaseCallback_CH();
void BaseEntity_SetParent_CH(CBaseEntity_CH* ent, void* pParent, s32 attach, s32 flags);
void BaseDialog_OnActivated_CH(void* pDlg);
void StringPool_FreeAll_CH(void* pPool);
void GameStringPool_Reset_CH(CGameStringPool_CH* self);
const char* StringPool_Alloc_CH(void* pPool, const char* pszStr);
}

extern "C" {

// @decomp va=0x140755d40 symbol=TSAA_ApplyJitter_755d40 status=cleaned name=TSAA_ApplyJitter subsys=client_entities
DECOMP_NOINLINE void TSAA_ApplyJitter_755d40(CTSAAContext_CH* ctx)
{
    TSAA_ComputeJitter_CH((s64)ctx->m_nWidth, (s64)ctx->m_nHeight, ctx->m_MatB + 0x08, ctx->m_MatB + 0x18);
    MatrixMultiply_CH(ctx->m_MatB, ctx->m_MatA, ctx->m_MatOut);
}

// @decomp va=0x140633a30 symbol=CCascadeLightManager_LevelInitPostEntity_633a30 status=cleaned name=CCascadeLightManager::LevelInitPostEntity subsys=client_entities
DECOMP_NOINLINE void CCascadeLightManager_LevelInitPostEntity_633a30(CCascadeLightMgr_CH* self)
{
    self->m_nState = 0;
    g_pMaterialSystem_CH->RemoveReleaseFunc((void*)&CascadeLight_ReleaseCallback_CH);
    g_pMaterialSystem_CH->AddReleaseFunc((void*)&CascadeLight_ReleaseCallback_CH);
    self->m_bActive = false;
}

// @decomp va=0x140853060 symbol=Script_RegisterClientPlayerDecoyClassFuncs_853060 status=cleaned name=Script_RegisterClientPlayerDecoyClassFuncs subsys=client_entities
DECOMP_NOINLINE void Script_RegisterClientPlayerDecoyClassFuncs_853060()
{
    if (!g_bDecoyScriptRegistered_CH)
    {
        g_bDecoyScriptRegistered_CH = true;
        g_DecoyScriptDesc_CH.m_pszHelp = "Player decoy client-side";
        g_DecoyScriptDesc_CH.m_pszScriptName = "C_PlayerDecoy";
        g_DecoyScriptDesc_CH.m_pszClassName = "C_PlayerDecoy";
        g_DecoyScriptDesc_CH.m_pBaseDesc = g_BaseEntityScriptDesc_CH;
        g_DecoyScriptDesc_CH.m_pExtra = nullptr;
    }
}

// @decomp va=0x140624910 symbol=CBaseEntity_ScriptClearParent_624910 status=cleaned name=C_BaseEntity::ScriptClearParent subsys=client_entities
DECOMP_NOINLINE void CBaseEntity_ScriptClearParent_624910(CBaseEntity_CH* self)
{
    if (!self)
    {
        DevWarning_8ddb70(g_szErrNullEnt_CH);
        DevWarning_8ddb70(g_szErrNonClientEntA_CH);
        return;
    }
    if (!self->m_bClientSide)
    {
        DevWarning_8ddb70(g_szErrNonClientEntB_CH);
        return;
    }
    BaseEntity_SetParent_CH(self, nullptr, 0, 0);
}

// @decomp va=0x14084c470 symbol=CDataObjectAccessSystem_Shutdown_84c470 status=cleaned name=C_DataObjectAccessSystem::Shutdown subsys=client_entities
DECOMP_NOINLINE void CDataObjectAccessSystem_Shutdown_84c470(CDataObjectSys_CH* self)
{
    for (s32 i = 0; i < 0x20; i++)
    {
        IDataObjectSlot_CH* pSlot = self->m_pSlots[i];
        if (pSlot)
            pSlot->Destroy(1);
        self->m_pSlots[i] = nullptr;
    }
}

// @decomp va=0x140923e20 symbol=CGameUI_OnGameUIActivated_923e20 status=cleaned name=CGameUI::OnGameUIActivated subsys=client_entities
DECOMP_NOINLINE void CGameUI_OnGameUIActivated_923e20(CGameUI_CH* self)
{
    u8 flags = self->m_nFlags;
    self->m_nFlags = flags | 2;
    if (!(flags & 2))
    {
        s32 slot = g_pEngineClient_CH->GetActiveSplitScreenPlayerSlot();
        g_nActiveSplitSlot_CH = (g_nActiveSplitSlot_CH != slot) ? slot : g_nActiveSplitSlot_CH;
    }
    self->m_nFlags &= ~8u;
    BaseDialog_OnActivated_CH(g_pBaseDialog_CH);
}

// @decomp va=0x1408392e0 symbol=CGameStringPool_LevelShutdownPostEntity_8392e0 status=cleaned name=C_GameStringPool::LevelShutdownPostEntity subsys=client_entities
DECOMP_NOINLINE void CGameStringPool_LevelShutdownPostEntity_8392e0(CGameStringPool_CH* self)
{
    StringPool_FreeAll_CH(self->m_Pool);
    GameStringPool_Reset_CH(self);
    g_nStringPoolGen_CH++;
    self->m_pSelf = StringPool_Alloc_CH(self->m_Pool, "!self");
    self->m_pNone = StringPool_Alloc_CH(self->m_Pool, "none");
}

// Script class descriptors for rope and mover entities.
extern u8 g_BaseEntityDesc_141F30CF0[];
extern u8 g_ScriptMoverDesc_14231FF90[];

extern bool g_bRopeKeyframeScriptRegistered;
extern CScriptClassDesc_CH g_RopeKeyframeScriptDesc;

// @decomp va=0x1406bde10 symbol=GetRopeKeyframeScriptDesc status=cleaned name=C_RopeKeyframe::GetScriptDesc subsys=client_entities
DECOMP_NOINLINE CScriptClassDesc_CH* GetRopeKeyframeScriptDesc()
{
    return &g_RopeKeyframeScriptDesc;
}

// @decomp va=0x1406bde20 symbol=InitC_RopeKeyframeScriptDesc status=cleaned name=InitC_RopeKeyframeScriptDesc subsys=client_entities
DECOMP_NOINLINE void InitC_RopeKeyframeScriptDesc()
{
    if (!g_bRopeKeyframeScriptRegistered)
    {
        g_bRopeKeyframeScriptRegistered = true;
        g_RopeKeyframeScriptDesc.m_pszHelp = "Rope";
        g_RopeKeyframeScriptDesc.m_pszScriptName = "C_RopeKeyframe";
        g_RopeKeyframeScriptDesc.m_pszClassName = "C_RopeKeyframe";
        g_RopeKeyframeScriptDesc.m_pBaseDesc = g_BaseEntityDesc_141F30CF0;
        g_RopeKeyframeScriptDesc.m_pExtra = nullptr;
    }
}

extern bool g_bScriptMoverLightweightScriptRegistered;
extern CScriptClassDesc_CH g_ScriptMoverLightweightScriptDesc;

// @decomp va=0x140895a70 symbol=GetScriptMoverLightweightScriptDesc status=cleaned name=ScriptMoverLightweight_Client::GetScriptDesc subsys=client_entities
DECOMP_NOINLINE CScriptClassDesc_CH* GetScriptMoverLightweightScriptDesc()
{
    return &g_ScriptMoverLightweightScriptDesc;
}

// @decomp va=0x140895a80 symbol=InitScriptMoverLightweight_ClientScriptDesc status=cleaned name=InitScriptMoverLightweight_ClientScriptDesc subsys=client_entities
DECOMP_NOINLINE void InitScriptMoverLightweight_ClientScriptDesc()
{
    if (!g_bScriptMoverLightweightScriptRegistered)
    {
        g_bScriptMoverLightweightScriptRegistered = true;
        g_ScriptMoverLightweightScriptDesc.m_pszHelp = "Script Mover Lightweight";
        g_ScriptMoverLightweightScriptDesc.m_pszScriptName = "ScriptMoverLightweight_Client";
        g_ScriptMoverLightweightScriptDesc.m_pszClassName = "ScriptMoverLightweight_Client";
        g_ScriptMoverLightweightScriptDesc.m_pBaseDesc = g_ScriptMoverDesc_14231FF90;
        g_ScriptMoverLightweightScriptDesc.m_pExtra = nullptr;
    }
}

extern bool g_bScriptMoverTrainNodeScriptRegistered;
extern CScriptClassDesc_CH g_ScriptMoverTrainNodeScriptDesc;

// @decomp va=0x140897870 symbol=GetScriptMoverTrainNodeScriptDesc status=cleaned name=C_ScriptMoverTrainNode::GetScriptDesc subsys=client_entities
DECOMP_NOINLINE CScriptClassDesc_CH* GetScriptMoverTrainNodeScriptDesc()
{
    return &g_ScriptMoverTrainNodeScriptDesc;
}

// @decomp va=0x140897880 symbol=InitC_ScriptMoverTrainNodeScriptDesc status=cleaned name=InitC_ScriptMoverTrainNodeScriptDesc subsys=client_entities
DECOMP_NOINLINE void InitC_ScriptMoverTrainNodeScriptDesc()
{
    if (!g_bScriptMoverTrainNodeScriptRegistered)
    {
        g_bScriptMoverTrainNodeScriptRegistered = true;
        g_ScriptMoverTrainNodeScriptDesc.m_pszHelp = "Script Mover Train Node";
        g_ScriptMoverTrainNodeScriptDesc.m_pszScriptName = "C_ScriptMoverTrainNode";
        g_ScriptMoverTrainNodeScriptDesc.m_pszClassName = "C_ScriptMoverTrainNode";
        g_ScriptMoverTrainNodeScriptDesc.m_pBaseDesc = g_BaseEntityDesc_141F30CF0;
        g_ScriptMoverTrainNodeScriptDesc.m_pExtra = nullptr;
    }
}

} // extern "C"
