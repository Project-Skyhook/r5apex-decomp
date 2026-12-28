#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <string.h>

// ---------------------------------------------------------------------------
// Source Engine client player, CInput, CPrediction, C_GameMovement,
// CHLClient interface helpers, and client trace / debug script utilities
// ---------------------------------------------------------------------------

class IInputSystemPlayer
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
    virtual void GetCursorPosition(int* x, int* y) = 0; // +0x120
};

class IVGuiSurfacePlayer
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
    virtual void vf1a0() = 0;
    virtual void GetScreenSize(int& wide, int& tall) = 0; // +0x1a8
    virtual void vf1b0() = 0; virtual void vf1b8() = 0; virtual void vf1c0() = 0; virtual void vf1c8() = 0;
    virtual void vf1d0() = 0; virtual void vf1d8() = 0; virtual void vf1e0() = 0; virtual void vf1e8() = 0;
    virtual void vf1f0() = 0; virtual void vf1f8() = 0; virtual void vf200() = 0; virtual void vf208() = 0;
    virtual void vf210() = 0; virtual void vf218() = 0; virtual void vf220() = 0; virtual void vf228() = 0;
    virtual void vf230() = 0; virtual void vf238() = 0; virtual void vf240() = 0; virtual void vf248() = 0;
    virtual void vf250() = 0; virtual void vf258() = 0; virtual void vf260() = 0; virtual void vf268() = 0;
    virtual void vf270() = 0; virtual void vf278() = 0; virtual void vf280() = 0; virtual void vf288() = 0;
    virtual void vf290() = 0; virtual void vf298() = 0; virtual void vf2a0() = 0; virtual void vf2a8() = 0;
    virtual void vf2b0() = 0; virtual void vf2b8() = 0; virtual void vf2c0() = 0; virtual void vf2c8() = 0;
    virtual void vf2d0() = 0; virtual void vf2d8() = 0; virtual void vf2e0() = 0; virtual void vf2e8() = 0;
    virtual void vf2f0() = 0; virtual void vf2f8() = 0; virtual void vf300() = 0; virtual void vf308() = 0;
    virtual void vf310() = 0; virtual void vf318() = 0; virtual void vf320() = 0; virtual void vf328() = 0;
    virtual void vf330() = 0;
    virtual void PlaySound(const char* fileName) = 0; // +0x338
};

class IClientModeCHL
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
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0;
    virtual void OnReplayModeChanged() = 0; // +0x118
};

class IViewEffectsCHL
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0;
    virtual void ClearPermanentFades() = 0; // +0x38
};

class IKeyBindingMgrCHL
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0;
    virtual void vfa0() = 0; virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0;
    virtual void vfc0() = 0; virtual void vfc8() = 0;
    virtual void OnKeyCodePressed(u16 key) = 0; // +0xd0
};

struct MapSettingsCHL_t
{
    u8 pad00[0xa24];
    float m_flScaleX; // +0xa24
    float m_flScaleY; // +0xa28
};

struct CInputPlayer
{
    void* vftable;
    u8 pad08[0x84];
    bool m_bCamMouseMove;       // +0x8c
    bool m_bCamThirdPerson;     // +0x8d
    bool m_bCamMovingWithMouse; // +0x8e
    u8 pad8f[0x0d];
    bool m_bCamDistanceMove;    // +0x9c
    u8 pad9d[0x03];
    int m_nCamOldX;             // +0xa0
    int m_nCamOldY;             // +0xa4
    int m_nCamMouseX;           // +0xa8
    int m_nCamMouseY;           // +0xac
    u8 padb0[0xe0];
    int m_nCamTransition;       // +0x190
};

class C_PlayerEntity
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0;
    virtual void* GetCollideable() = 0; // +0x10

    u32 m_RefEHandle;           // +0x08
    u8 pad0c[0x188];
    bool m_bOverrideCamera;     // +0x194
    u8 pad195[0x667];
    bool m_bPredictable;        // +0x7fc
    u8 pad7fd[0x633];
    int m_nSavedVal0;           // +0xe30
    u8 pade34[0x204];
    int m_nSavedVal1;           // +0x1038
    u8 pad103c[0x114c];
    QAngle m_angLocalViewAngles;// +0x2188
    u8 pad2194[0xac];
    u8* m_pPlayerSettings;      // +0x2240
    u8 pad2248[0xd64];
    bool m_bSavedFlag0;         // +0x2fac
    bool m_bSavedFlag1;         // +0x2fad
    u8 pad2fae[0xae2];
    bool m_bCamStateA;          // +0x3a90
    bool m_bCamStateB;          // +0x3a91
    bool m_bCustomCamA;         // +0x3a92
};

class IPhysicsCollisionGM
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0;
    virtual void DestroyCollide(void* pCollide) = 0; // +0x78
};

struct C_GameMovementPlayer
{
    void* vftable;
    C_PlayerEntity* m_pPlayer; // +0x08
    u8 pad10[0x468];
    void* m_pCollide;          // +0x478
};

struct SQStackArg_t
{
    u32 type;
    u32 pad04;
    union
    {
        float fval;
        int ival;
        u8* pStringObj;
    };
};

struct SQVMContext_t
{
    u8 pad00[0x4428];
    void* m_pErrorCtx;  // +0x4428
    u8 pad4430[0x08];
    int m_nErrorFlag;   // +0x4438
};

struct SQVM_t
{
    u8 pad00[0x58];
    SQStackArg_t* m_pStackBase; // +0x58
    SQVMContext_t* m_pShared;   // +0x60
};

extern "C" {
extern IInputSystemPlayer* g_pInputSystemPlayer;
extern IVGuiSurfacePlayer* g_pVGuiSurfacePlayer;
extern IClientModeCHL* g_pClientModeCHL;
extern u8 g_ViewEffectsCHL[];
extern u8 g_KeyBindingMgrCHL[];
extern u16 g_KeyCodeTableCHL[];
extern MapSettingsCHL_t* g_pMapSettingsCHL;
extern u8 g_ClientClearBuf[0xa4];
extern bool g_bAudioDuckActive;
extern float g_flAudioDuckScale;
extern void* g_pScriptVMClient;
extern void* g_pScriptVMUI;
extern void* g_pScriptCb_VFunc61;
extern void* g_pScriptCb_VFunc133;
extern void* g_pScriptCb_VFunc143;
extern void* g_pScriptCb_VFunc144;
extern void* g_pScriptCb_VFunc145;
extern void* g_pScriptCb_VFunc146;
extern void* g_pScriptCb_VFunc151;
extern void* g_pScriptCb_VFunc156;
extern int g_nStackTopCount;
extern void** g_ppStackEntries;
extern C_PlayerEntity** g_ppPredictablesList;
extern int g_nPredictablesCount;
extern u32 g_PredictedHandlesScratch[];
extern void* g_CGameMovementVftable;
extern void* g_IGameMovementVftablePlayer;
extern IPhysicsCollisionGM* g_pPhysicsCollisionGM;
extern u32 g_nPlayerSettingsOff_Ptr;
extern u32 g_nPlayerSettingsOff_Int;
extern u32 g_nPlayerSettingsOff_Class;
extern u32 g_nPlayerSettingsOff_Byte;
extern int g_nPlayerSettingsOff_Table;
extern u32 g_nPlayerSettingsOff_Name;

void* ParticleMgr_Get();
void ParticleMgr_OnLevelShutdown(void* pMgr);
void ScriptVM_CallCallback(void* pVM, void* pCallback, void* pArgs, int nArgCount, void* pRet, void* pReserved);
void Rui_DispatchEventA(void* a, void* b, void* c);
void Rui_DispatchEventB(void* a, void* b, int c, bool d);
void Rui_DispatchEventC(void* a, int b, int c);
void HudCloseCaption_Dispatch(void* a, void* b, int c);
void CHLClient_UpdateHudA(void* a, void* b);
void CHLClient_UpdateHudB(void* a, void* b);
void CInput_UpdateThirdPersonCamera();
int C_Player_GetObserverMode(C_PlayerEntity* self, int nUnused);
int ComparePredictedHandles(const void* a, const void* b);
void QSortPlayer(void* base, s64 num, s64 width, int (*cmp)(const void*, const void*));
void FreeSizedPlayer(void* pMem, size_t nSize);
void GameMovement_BuildTraceParams(C_PlayerEntity* pPlayer, void* pCollide, void* pOutParams);
void GameMovement_RunTrace(void* pParams, const Vector* pStart, const Vector* pEnd, float flRadius, void* pTrace, bool bFlag, void* pUnused0, void* pUnused1);
bool TraceEntity_TryFastPath(C_PlayerEntity* pEnt, const Vector* pStart, const Vector* pEnd, u32 nMask, void* pFilter, void* pTrace);
void TraceEntity_SlowPath(C_PlayerEntity* pEnt, const Vector* pStart, const Vector* pEnd, u32 nMask, void* pFilter, void* pTrace);
void DebugScreenText_WithColorImpl(float x, float y, const char* pszText, const Vector* pColor);
void SQ_ReportError(void* pErrorCtx, SQVM_t* sqvm);
}

// @decomp va=0x1405c06c0 symbol=CHLClient_ShutdownParticles status=cleaned name=CHLClient::vfunc_57 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_ShutdownParticles(void* self)
{
    (void)self;
    ParticleMgr_OnLevelShutdown(ParticleMgr_Get());
}

// @decomp va=0x1405c0700 symbol=CHLClient_DispatchClientCallback61 status=cleaned name=CHLClient::vfunc_61 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_DispatchClientCallback61(void* self)
{
    (void)self;
    if (g_pScriptCb_VFunc61)
    {
        ScriptVM_CallCallback(g_pScriptVMClient, g_pScriptCb_VFunc61, nullptr, 0, nullptr, nullptr);
    }
}

// @decomp va=0x1405c0be0 symbol=CHLClient_ClearClientStateBuffer status=cleaned name=CHLClient::vfunc_66 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_ClearClientStateBuffer(void* self)
{
    (void)self;
    memset(g_ClientClearBuf, 0, 0xa4);
}

// @decomp va=0x1405c0c00 symbol=CHLClient_GetScreenWidth status=cleaned name=CHLClient::vfunc_69 subsys=client_entities
extern "C" DECOMP_NOINLINE int CHLClient_GetScreenWidth(void* self)
{
    (void)self;
    int wide, tall;
    g_pVGuiSurfacePlayer->GetScreenSize(wide, tall);
    return wide;
}

// @decomp va=0x1405c0c30 symbol=CHLClient_GetScreenHeight status=cleaned name=CHLClient::vfunc_70 subsys=client_entities
extern "C" DECOMP_NOINLINE int CHLClient_GetScreenHeight(void* self)
{
    (void)self;
    int wide, tall;
    g_pVGuiSurfacePlayer->GetScreenSize(wide, tall);
    return tall;
}

// @decomp va=0x1405c0ea0 symbol=CHLClient_ClearPermanentViewFades status=cleaned name=CHLClient::vfunc_77 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_ClearPermanentViewFades(void* self)
{
    (void)self;
    reinterpret_cast<IViewEffectsCHL*>(g_ViewEffectsCHL)->ClearPermanentFades();
}

// @decomp va=0x1405c1770 symbol=CHLClient_OnReplayModeChanged status=cleaned name=CHLClient::vfunc_83 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_OnReplayModeChanged(void* self)
{
    (void)self;
    if (g_pClientModeCHL)
    {
        g_pClientModeCHL->OnReplayModeChanged();
    }
}

// @decomp va=0x1405c1870 symbol=CHLClient_ForwardRuiEventA status=cleaned name=CHLClient::vfunc_92 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_ForwardRuiEventA(void* self, void* a, void* b, void* c)
{
    (void)self;
    Rui_DispatchEventA(a, b, c);
}

// @decomp va=0x1405c1890 symbol=CHLClient_ForwardRuiEventB status=cleaned name=CHLClient::vfunc_93 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_ForwardRuiEventB(void* self, void* a, void* b, int c, bool d)
{
    (void)self;
    Rui_DispatchEventB(a, b, c, d);
}

// @decomp va=0x1405c2780 symbol=CHLClient_GetAudioDuckScale status=cleaned name=CHLClient::vfunc_122 subsys=client_entities
extern "C" DECOMP_NOINLINE float CHLClient_GetAudioDuckScale(void* self)
{
    (void)self;
    if (g_bAudioDuckActive)
    {
        return g_flAudioDuckScale;
    }
    return 1.0f;
}

// @decomp va=0x1405c2880 symbol=CHLClient_ForwardRuiEventC status=cleaned name=CHLClient::vfunc_124 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_ForwardRuiEventC(void* self, void* a, int b, int c)
{
    (void)self;
    Rui_DispatchEventC(a, b, c);
}

// @decomp va=0x1405c2ae0 symbol=CHLClient_DispatchUICallback133 status=cleaned name=CHLClient::vfunc_133 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_DispatchUICallback133(void* self)
{
    (void)self;
    if (g_pScriptCb_VFunc133)
    {
        ScriptVM_CallCallback(g_pScriptVMUI, g_pScriptCb_VFunc133, nullptr, 0, nullptr, nullptr);
    }
}

// @decomp va=0x1405c2b60 symbol=CHLClient_PlayMenuAcceptSound status=cleaned name=CHLClient::vfunc_129 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_PlayMenuAcceptSound(void* self)
{
    (void)self;
    g_pVGuiSurfacePlayer->PlaySound("UI_Menu_Accept");
}

// @decomp va=0x1405c2b80 symbol=CHLClient_PlayMenuBackSound status=cleaned name=CHLClient::vfunc_130 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_PlayMenuBackSound(void* self)
{
    (void)self;
    g_pVGuiSurfacePlayer->PlaySound("UI_Menu_Back");
}

// @decomp va=0x1405c3110 symbol=CHLClient_DispatchUICallback151 status=cleaned name=CHLClient::vfunc_151 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_DispatchUICallback151(void* self)
{
    (void)self;
    if (g_pScriptCb_VFunc151)
    {
        ScriptVM_CallCallback(g_pScriptVMUI, g_pScriptCb_VFunc151, nullptr, 0, nullptr, nullptr);
    }
}

// @decomp va=0x1405c31c0 symbol=CHLClient_ForwardCloseCaption status=cleaned name=CHLClient::vfunc_141 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_ForwardCloseCaption(void* self, void* a, void* b, int c)
{
    (void)self;
    HudCloseCaption_Dispatch(a, b, c);
}

// @decomp va=0x1405c3270 symbol=CHLClient_DispatchUICallback145 status=cleaned name=CHLClient::vfunc_145 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_DispatchUICallback145(void* self)
{
    (void)self;
    if (g_pScriptCb_VFunc145)
    {
        ScriptVM_CallCallback(g_pScriptVMUI, g_pScriptCb_VFunc145, nullptr, 0, nullptr, nullptr);
    }
}

// @decomp va=0x1405c32b0 symbol=CHLClient_DispatchUICallback143 status=cleaned name=CHLClient::vfunc_143 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_DispatchUICallback143(void* self)
{
    (void)self;
    if (g_pScriptCb_VFunc143)
    {
        ScriptVM_CallCallback(g_pScriptVMUI, g_pScriptCb_VFunc143, nullptr, 0, nullptr, nullptr);
    }
}

// @decomp va=0x1405c32f0 symbol=CHLClient_DispatchUICallback144 status=cleaned name=CHLClient::vfunc_144 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_DispatchUICallback144(void* self)
{
    (void)self;
    if (g_pScriptCb_VFunc144)
    {
        ScriptVM_CallCallback(g_pScriptVMUI, g_pScriptCb_VFunc144, nullptr, 0, nullptr, nullptr);
    }
}

// @decomp va=0x1405c3330 symbol=CHLClient_DispatchUICallback146 status=cleaned name=CHLClient::vfunc_146 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_DispatchUICallback146(void* self)
{
    (void)self;
    if (g_pScriptCb_VFunc146)
    {
        ScriptVM_CallCallback(g_pScriptVMUI, g_pScriptCb_VFunc146, nullptr, 0, nullptr, nullptr);
    }
}

// @decomp va=0x1405c3490 symbol=CHLClient_UpdateHudPair status=cleaned name=CHLClient::vfunc_150 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_UpdateHudPair(void* self, void* a, void* b)
{
    (void)self;
    CHLClient_UpdateHudA(a, b);
    CHLClient_UpdateHudB(a, b);
}

// @decomp va=0x1405c3670 symbol=CHLClient_DispatchUICallback156 status=cleaned name=CHLClient::vfunc_156 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_DispatchUICallback156(void* self)
{
    (void)self;
    if (g_pScriptCb_VFunc156)
    {
        ScriptVM_CallCallback(g_pScriptVMUI, g_pScriptCb_VFunc156, nullptr, 0, nullptr, nullptr);
    }
}

// @decomp va=0x14066d6c0 symbol=C_Player_SavePredictionSnapshot status=cleaned name=C_Player::vfunc_5 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_Player_SavePredictionSnapshot(C_PlayerEntity* self)
{
    self->m_nSavedVal1 = self->m_nSavedVal0;
    self->m_bSavedFlag1 = self->m_bSavedFlag0;
}

// @decomp va=0x14066da70 symbol=C_Player_HasCameraStateChanged status=cleaned name=C_Player::vfunc_111 subsys=client_entities
extern "C" DECOMP_NOINLINE bool C_Player_HasCameraStateChanged(C_PlayerEntity* self)
{
    return self->m_bCamStateA != self->m_bCamStateB;
}

// @decomp va=0x1406fccb0 symbol=CInput_CAM_StartMouseMove status=cleaned name=CInput::CAM_StartMouseMove subsys=client_entities
extern "C" DECOMP_NOINLINE void CInput_CAM_StartMouseMove(CInputPlayer* self)
{
    if (self->m_bCamThirdPerson)
    {
        self->m_bCamThirdPerson = false;
        CInput_UpdateThirdPersonCamera();
        self->m_nCamTransition = 0;
    }
    else
    {
        self->m_nCamTransition = 0;
    }
}

// @decomp va=0x1406fccf0 symbol=CInput_CAM_EndMouseMove status=cleaned name=CInput::CAM_EndMouseMove subsys=client_entities
extern "C" DECOMP_NOINLINE void CInput_CAM_EndMouseMove(CInputPlayer* self)
{
    if (self->m_bCamThirdPerson)
    {
        if (!self->m_bCamMovingWithMouse)
        {
            self->m_bCamMovingWithMouse = true;
            self->m_bCamMouseMove = true;
            int x, y;
            g_pInputSystemPlayer->GetCursorPosition(&x, &y);
            self->m_nCamMouseX = x;
            self->m_nCamMouseY = y;
            self->m_nCamOldX = x;
            self->m_nCamOldY = y;
        }
    }
    else
    {
        self->m_bCamMovingWithMouse = false;
        self->m_bCamMouseMove = false;
    }
}

// @decomp va=0x1406fcd80 symbol=CInput_CAM_EndDistance status=cleaned name=CInput::CAM_EndDistance subsys=client_entities
extern "C" DECOMP_NOINLINE void CInput_CAM_EndDistance(CInputPlayer* self)
{
    if (self->m_bCamThirdPerson)
    {
        if (!self->m_bCamDistanceMove)
        {
            self->m_bCamDistanceMove = true;
            self->m_bCamMovingWithMouse = true;
            self->m_bCamMouseMove = true;
            int x, y;
            g_pInputSystemPlayer->GetCursorPosition(&x, &y);
            self->m_nCamMouseX = x;
            self->m_nCamMouseY = y;
            self->m_nCamOldX = x;
            self->m_nCamOldY = y;
        }
    }
    else
    {
        self->m_bCamDistanceMove = false;
        self->m_bCamMovingWithMouse = false;
        self->m_bCamMouseMove = false;
    }
}

// @decomp va=0x1406fce30 symbol=CInput_CAM_GetCameraOffset status=cleaned name=CInput::CAM_GetCameraOffset subsys=client_entities
extern "C" DECOMP_NOINLINE int CInput_CAM_GetCameraOffset(u8* self, int nSlot)
{
    if (nSlot == -1)
    {
        return self[0x8d];
    }
    return self[static_cast<s64>(nSlot) * 0xe30 + 0x8d];
}

// @decomp va=0x14071b570 symbol=CPrediction_GetPredictedEntityHandles status=cleaned name=CPrediction::GetPredictedEntityHandles subsys=client_entities
extern "C" DECOMP_NOINLINE int CPrediction_GetPredictedEntityHandles(void* self, u32** ppOutHandles)
{
    (void)self;
    *ppOutHandles = g_PredictedHandlesScratch;
    int nOut = 0;
    int nCount = g_nPredictablesCount;
    for (int i = 0; i < nCount; ++i)
    {
        C_PlayerEntity* pEnt = g_ppPredictablesList[i];
        if (pEnt->m_bPredictable)
        {
            g_PredictedHandlesScratch[nOut++] = pEnt->m_RefEHandle;
        }
    }
    QSortPlayer(g_PredictedHandlesScratch, nOut, sizeof(u32), &ComparePredictedHandles);
    return nOut;
}

// @decomp va=0x140805670 symbol=C_GameMovement_VectorDeletingDtor status=cleaned name=C_GameMovement::`vector deleting destructor' subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_GameMovement_VectorDeletingDtor(C_GameMovementPlayer* self, u32 flags)
{
    self->vftable = &g_CGameMovementVftable;
    if (g_pPhysicsCollisionGM)
    {
        g_pPhysicsCollisionGM->DestroyCollide(self->m_pCollide);
    }
    self->vftable = &g_IGameMovementVftablePlayer;
    if (flags & 1)
    {
        FreeSizedPlayer(self, 0x630);
    }
    return self;
}

// @decomp va=0x14081e620 symbol=C_GameMovement_PlayerMoveTrace status=cleaned name=C_GameMovement::PlayerMoveTrace subsys=client_entities
extern "C" DECOMP_NOINLINE void C_GameMovement_PlayerMoveTrace(C_GameMovementPlayer* self, const Vector* pStart, const Vector* pEnd, float flRadius, void* pTrace)
{
    u8 params[0x60];
    GameMovement_BuildTraceParams(self->m_pPlayer, self->m_pCollide, params);
    GameMovement_RunTrace(params, pStart, pEnd, flRadius, pTrace, true, nullptr, nullptr);
}

// @decomp va=0x1408564d0 symbol=C_Player_GetSettingsPtrField status=cleaned name=C_Player::vfunc_263 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_Player_GetSettingsPtrField(C_PlayerEntity* self)
{
    return *reinterpret_cast<void**>(self->m_pPlayerSettings + g_nPlayerSettingsOff_Ptr);
}

// @decomp va=0x1408565f0 symbol=C_Player_GetSettingsIntField status=cleaned name=C_Player::vfunc_22 subsys=client_entities
extern "C" DECOMP_NOINLINE int C_Player_GetSettingsIntField(C_PlayerEntity* self)
{
    return *reinterpret_cast<int*>(self->m_pPlayerSettings + g_nPlayerSettingsOff_Int);
}

// @decomp va=0x140868220 symbol=C_Player_GetSettingsByteField status=cleaned name=C_Player::vfunc_132 subsys=client_entities
extern "C" DECOMP_NOINLINE u8 C_Player_GetSettingsByteField(C_PlayerEntity* self)
{
    return self->m_pPlayerSettings[g_nPlayerSettingsOff_Byte];
}

// @decomp va=0x1408aefd0 symbol=UTIL_TraceEntity_Filter_Client status=cleaned name=UTIL_TraceEntity_Filter_Client subsys=client_entities
extern "C" DECOMP_NOINLINE void UTIL_TraceEntity_Filter_Client(C_PlayerEntity* pEnt, const Vector* pStart, const Vector* pEnd, u32 nMask, void* pFilter, void* pTrace)
{
    if (!TraceEntity_TryFastPath(pEnt, pStart, pEnd, nMask, pFilter, pTrace))
    {
        pEnt->GetCollideable();
        TraceEntity_SlowPath(pEnt, pStart, pEnd, nMask, pFilter, pTrace);
    }
}

// @decomp va=0x1408f9900 symbol=ClientScript_DebugScreenTextWithColor status=cleaned name=ClientScript_DebugScreenTextWithColor subsys=client_entities
extern "C" DECOMP_NOINLINE int ClientScript_DebugScreenTextWithColor(SQVM_t* sqvm)
{
    SQStackArg_t* args = sqvm->m_pStackBase;
    float y = (args[2].type == 0x5000004) ? args[2].fval : static_cast<float>(args[2].ival);
    float x = (args[1].type == 0x5000004) ? args[1].fval : static_cast<float>(args[1].ival);
    const char* pszText = reinterpret_cast<const char*>(args[3].pStringObj + 0x40);
    const Vector* pColor = reinterpret_cast<const Vector*>(&args[4].pad04);
    DebugScreenText_WithColorImpl(x, y, pszText, pColor);
    if (!sqvm->m_pShared->m_nErrorFlag)
    {
        return 0;
    }
    SQ_ReportError(sqvm->m_pShared->m_pErrorCtx, sqvm);
    return -1;
}
