#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client material proxies, HUD fonts, bitmap controls, and ropes
// ---------------------------------------------------------------------------

class IKeyValues
{
public:
    virtual void v0() = 0;
};

struct Color32
{
    u8 r, g, b, a;
};

struct IMaterialVarStub
{
    u8 pad[0x18];
};

class IMaterialStub
{
public:
    u8 pad[8];
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0;
    virtual void vf0a0() = 0; virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual void vf0c0() = 0; virtual void vf0c8() = 0; virtual void vf0d0() = 0; virtual void vf0d8() = 0;
    virtual void vf0e0() = 0; virtual void vf0e8() = 0; virtual void vf0f0() = 0; virtual void vf0f8() = 0;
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
    virtual void vf300() = 0; virtual void vf308() = 0; virtual void vf310() = 0;
    virtual s16 FindVarIndex(const char* pVarName, u32 expectedType, int bComplain) = 0; // +0x318
};

class ISchemeStub
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual u32 GetFont(const char* fontName, bool proportional) = 0; // +0x18
};

class ISchemeManagerStub
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual void vf18() = 0; virtual void vf20() = 0;
    virtual u32 GetScheme(const char* tag) = 0; // +0x28
    virtual void vf30() = 0; virtual void vf38() = 0; virtual void vf40() = 0;
    virtual ISchemeStub* GetIScheme(u32 scheme) = 0; // +0x48
};

class IMatSystemSurfaceStub
{
public:
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0;
    virtual void vf0a0() = 0; virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual void vf0c0() = 0; virtual void vf0c8() = 0; virtual void vf0d0() = 0; virtual void vf0d8() = 0;
    virtual void vf0e0() = 0; virtual void vf0e8() = 0; virtual void vf0f0() = 0; virtual void vf0f8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0;
    virtual int DrawGetTextureId(const char* filename) = 0; // +0x130
    virtual void vf138() = 0;
    virtual void DrawSetTextureFile(int id, const char* filename, int hardwareFilter, bool forceReload) = 0; // +0x140
    virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0;
    virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0;
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0;
    virtual int CreateNewTextureID(bool procedural) = 0; // +0x1a0
};

class CFooterBitmapButtonStub
{
public:
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0;
    virtual void vf0a0() = 0; virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual void vf0c0() = 0; virtual void vf0c8() = 0; virtual void vf0d0() = 0; virtual void vf0d8() = 0;
    virtual void vf0e0() = 0; virtual void vf0e8() = 0; virtual void vf0f0() = 0; virtual void vf0f8() = 0;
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
    virtual void vf2e0() = 0;
    virtual Color32 GetSchemeColor(const char* keyName, ISchemeStub* pScheme) = 0; // +0x2e8

    u8 pad_008[0x463];
    Color32 m_BorderColor;          // +0x46b
    Color32 m_BorderArmedColor;     // +0x46f
    Color32 m_BorderDepressedColor; // +0x473
    u8 pad_477[1];
    int m_nTextureDefault;          // +0x478
    int m_nTextureArmed;            // +0x47c
    int m_nTextureDepressed;        // +0x480
};

class CBitmapButtonStub
{
public:
    virtual void* GetVPanel() = 0; // +0x00
    u8 pad_008[0x460];
    u8 m_Image[4][0x58];            // +0x468
    bool m_bImageLoaded[4];         // +0x5c8
};

struct CResultProxy
{
    void* vtbl;
    IMaterialStub* m_pMaterial;
    u8 pad_10[0x10];
    IMaterialVarStub m_Min; // +0x20 (noise)
    IMaterialVarStub m_Max; // +0x38 (noise)
};

struct CFunctionProxy
{
    void* vtbl;
    IMaterialStub* m_pMaterial;
    u8 pad_10[0x20];
    IMaterialVarStub m_Min; // +0x30
    IMaterialVarStub m_Max; // +0x48
};

struct CWaterLODMaterialProxy
{
    void* vtbl;
    IMaterialStub* m_pMaterial;         // +0x08
    s16 m_nCheapWaterStartDistanceVar;  // +0x10
    s16 m_nCheapWaterEndDistanceVar;    // +0x12
};

struct CEnginePostMaterialProxy
{
    void* vtbl;
    IMaterialStub* m_pMaterial;               // +0x08
    u16 m_nAAInternal1Var;                    // +0x10
    u16 m_nAAInternal3Var;                    // +0x12
    u16 m_nBloomEnableVar;                    // +0x14
    u16 m_nBloomAmountVar;                    // +0x16
    u16 m_nColCorrectEnableVar;               // +0x18
    u16 m_nColCorrectNumLookupsVar;           // +0x1a
    u16 m_nColCorrectDefaultWeightVar;        // +0x1c
    u16 m_nColCorrectLookupWeightsVar;        // +0x1e
    u16 m_nLocalContrastVignetteStartVar;     // +0x20
    u16 m_nLocalContrastVignetteEndVar;       // +0x22
    u16 m_nBlurredVignetteEnableVar;          // +0x24
    u16 m_nBlurredVignetteScaleVar;           // +0x26
    u16 m_nDofEnableVar;                      // +0x28
    u16 m_nZNearVar;                          // +0x2a
    u16 m_nFadeToBlackScaleVar;               // +0x2c
    u16 m_nScreenBlurStrengthVar;             // +0x2e
    u16 m_nFadeColorVar;                      // +0x30
    u16 m_nFadeVar;                           // +0x32
};

struct CPupilProxy
{
    void* vtbl;
    IMaterialStub* m_pMaterial;         // +0x08
    s16 m_nTextureVar;                  // +0x10
    s16 m_nTextureFrameNumVar;          // +0x12
    s16 m_nLightingVar;                 // +0x14
    u8 pad_16[2];
    IMaterialVarStub m_CloseRate;       // +0x18
    IMaterialVarStub m_OpenRate;        // +0x30
};

struct CHudFontHolder
{
    u8 pad_000[0x4d8];
    u32 m_hFontSecondary;   // +0x4d8
    u32 m_hFontCenterPrint; // +0x4dc
};

struct CMatrixRotateProxy
{
    void* vtbl;
    u8 pad_08[0x18];
    s16 m_nAxisVar;          // +0x20
    u8 pad_22[6];
    IMaterialVarStub m_Angle; // +0x28
};

struct CTextureAtlasProxy
{
    void* vtbl;
    u8 pad_08[0x18];
    s16 m_nFrameSizeVar;     // +0x20
    s16 m_nFrameStartVar;    // +0x22
    s16 m_nFrameCountVar;    // +0x24
};

struct CEntitySonarColorProxy
{
    void* vtbl;
    u8 pad_08[0x18];
    s16 m_nSameTeamColorVar;    // +0x20
    s16 m_nOtherTeamColorVar;   // +0x22
    s16 m_nNeutralTeamColorVar; // +0x24
};

struct CBaseToggleTextureProxy
{
    void* vtbl;
    IMaterialStub* m_pMaterial;         // +0x08
    s16 m_nTextureVar;                  // +0x10
    s16 m_nTextureFrameNumVar;          // +0x12
    bool m_bWrapAnimation;              // +0x14
};

struct CHudCloseCaptionStub
{
    u8 pad_000[0x338];
    u32 m_hFontNormal;      // +0x338
    u32 m_hFontItalic;      // +0x33c
    u32 m_hFontBold;        // +0x340
    u32 m_hFontItalicBold;  // +0x344
};

struct IStringTableClientStub
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual int GetNumStrings() = 0; // +0x20
    virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0; virtual void vf40() = 0;
    virtual void vf48() = 0;
    virtual const char* GetString(int stringNumber) = 0; // +0x50
};

class C_RopeKeyframeRenderable
{
public:
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0;
    virtual void vf0a0() = 0; virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual void vf0c0() = 0; virtual void vf0c8() = 0; virtual void vf0d0() = 0; virtual void vf0d8() = 0;
    virtual void vf0e0() = 0; virtual void vf0e8() = 0; virtual void vf0f0() = 0; virtual void vf0f8() = 0;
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
    virtual void SetRopeRenderPriority(float prio) = 0; // +0x3a0
};

struct C_RopeKeyframeNet
{
    u8 pad_000[0xb38];
    u8 m_RopeFlags;             // +0xb38
    u8 pad_b39[3];
    int m_iRopeMaterialModelIndex; // +0xb3c
    u8 pad_b40[0x28];
    int m_nSegments;            // +0xb68
    u8 pad_b6c[4];
    float m_flCurSlack;         // +0xb70
    float m_flCurSlackSqr;      // +0xb74
    int m_nSubdiv;              // +0xb78
    u8 pad_b7c[0x14];
    float m_flScrollSpeed;      // +0xb90
    u8 pad_b94[4];
    float m_flTextureScale;     // +0xb98
    float m_flScrollFactor;     // +0xb9c
    u8 pad_ba0[0x264];
    int m_nBaseLength;          // +0xe04
    u8 pad_e08[4];
    int m_nTargetSubdiv;        // +0xe0c
    float m_flTargetTexScale;   // +0xe10
    int m_Slack;                // +0xe14
    u8 pad_e18[0xa1];
    u8 m_bDirty;                // +0xeb9
};

struct IParticleSystemStub
{
    virtual void Dispatch(int a, const char* name, bool b, void* pData) = 0;
};

struct CEngineClientStub
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0;
    virtual void vf0a0() = 0; virtual void vf0a8() = 0; virtual void vf0b0() = 0;
    virtual void ClientCmd_Unrestricted(const char* cmd) = 0; // +0xb8
};

struct CClientEntityEntry
{
    void* m_pNetworkable;
    void* m_pOther;
    u8 pad[0x10];
};

class IClientNetworkableStub
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual void vf18() = 0; virtual void vf20() = 0; virtual void vf28() = 0;
    virtual void* GetBaseEntity() = 0; // +0x30
};

struct CPredictionState
{
    u8 pad_000[0xb9];
    bool m_bInPrediction;           // +0xb9
    u8 pad_ba[2];
    int m_nLastGround;              // +0xbc
    u8 pad_c0[0xc];
    int m_nCommandsPredicted;       // +0xcc
    bool m_bEnginePaused;           // +0xd0
    u8 pad_d1[0xb];
    int m_nPreviousStartFrame;      // +0xdc
};

extern "C" {
extern ISchemeManagerStub* g_pVGuiSchemeManager;
extern IMatSystemSurfaceStub* g_pMatSystemSurface;
extern IStringTableClientStub* g_pMaterialNameTable;
extern CEngineClientStub* g_pEngineClient;
extern char g_szNavEntityName[0x100];
extern CClientEntityEntry g_ClientEntList[1];
extern void* g_pPredictablesList;
extern void* g_pGameGlobals;

bool CFunctionProxy_Init(void* self, IMaterialStub* pMaterial, void* pKeyValues);
bool CResultProxy_Init(void* self, IMaterialStub* pMaterial, void* pKeyValues);
bool CFloatInput_InitFromKeyValues(void* pInput, IMaterialStub* pMaterial, void* pKeyValues, const char* pName, bool bOptional, float flDefault);
bool CResultProxy_InitTyped(void* self, IMaterialStub* pMaterial, void* pKeyValues, int expectedType);
const char* KeyValues_GetString(void* pKeyValues, const char* pKey, const char* pDefault);
int KeyValues_GetInt(void* pKeyValues, const char* pKey, int nDefault);
void* KeyValues_FindKey(void* pKeyValues, const char* pKey, bool bCreate);
void VGuiButton_ApplySettings(void* self, void* pKeyValues);
bool VGuiBitmapButton_LoadImage(void* pImage, void* pVPanel, void* pKeyValues);
void CFooterBitmapButton_BaseApplySchemeSettings(void* self, ISchemeStub* pScheme);
void CBaseEntity_OnDataChanged_Base(void* self, int updateType);
float Rope_ComputeScrollFactor(float flTexScale, float flScrollSpeed);
char* V_strncpy_Bounded(char* pDest, const char* pSrc, int maxLen);
void C_RopeKeyframe_SetMaterialName(void* pRenderable, const char* pName);
int V_stricmp_Client(const char* s1, const char* s2);
char* V_snprintf_Nav(char* buf, const char* fmt, ...);
void C_BaseEntity_ReinitPredictable(void* pEnt, const char* reason);
}

// @decomp va=0x1406f8310 symbol=CHudCloseCaption_CreateFonts status=cleaned name=CHudCloseCaption::CreateFonts subsys=client_entities
extern "C" DECOMP_NOINLINE void CHudCloseCaption_CreateFonts(CHudCloseCaptionStub* self)
{
    ISchemeManagerStub* pMgr = g_pVGuiSchemeManager;
    ISchemeStub* pScheme = pMgr->GetIScheme(pMgr->GetScheme("basemodui_scheme"));
    self->m_hFontNormal = pScheme->GetFont("CloseCaption_Normal", true);
    self->m_hFontBold = pScheme->GetFont("CloseCaption_Bold", true);
    self->m_hFontItalic = pScheme->GetFont("CloseCaption_Italic", true);
    self->m_hFontItalicBold = pScheme->GetFont("CloseCaption_BoldItalic", true);
}

// @decomp va=0x140707b40 symbol=CClampProxy_Init status=cleaned name=CClampProxy::Init subsys=client_entities
extern "C" DECOMP_NOINLINE bool CClampProxy_Init(CFunctionProxy* self, IMaterialStub* pMaterial, void* pKeyValues)
{
    if (!CFunctionProxy_Init(self, pMaterial, pKeyValues))
        return false;
    if (!CFloatInput_InitFromKeyValues(&self->m_Min, pMaterial, pKeyValues, "min", true, 0.0f))
        return false;
    if (!CFloatInput_InitFromKeyValues(&self->m_Max, pMaterial, pKeyValues, "max", true, 1.0f))
        return false;
    return true;
}

// @decomp va=0x1407085d0 symbol=CUniformNoiseProxy_Init status=cleaned name=CUniformNoiseProxy::Init subsys=client_entities
extern "C" DECOMP_NOINLINE bool CUniformNoiseProxy_Init(CResultProxy* self, IMaterialStub* pMaterial, void* pKeyValues)
{
    if (!CResultProxy_Init(self, pMaterial, pKeyValues))
        return false;
    if (!CFloatInput_InitFromKeyValues(&self->m_Min, pMaterial, pKeyValues, "minVal", true, 0.0f))
        return false;
    if (!CFloatInput_InitFromKeyValues(&self->m_Max, pMaterial, pKeyValues, "maxVal", true, 1.0f))
        return false;
    return true;
}

// @decomp va=0x1407090c0 symbol=CWrapMinMaxProxy_Init status=cleaned name=CWrapMinMaxProxy::Init subsys=client_entities
extern "C" DECOMP_NOINLINE bool CWrapMinMaxProxy_Init(CFunctionProxy* self, IMaterialStub* pMaterial, void* pKeyValues)
{
    if (!CFunctionProxy_Init(self, pMaterial, pKeyValues))
        return false;
    if (!CFloatInput_InitFromKeyValues(&self->m_Min, pMaterial, pKeyValues, "minVal", true, 0.0f))
        return false;
    if (!CFloatInput_InitFromKeyValues(&self->m_Max, pMaterial, pKeyValues, "maxVal", true, 1.0f))
        return false;
    return true;
}

// @decomp va=0x140747950 symbol=CBaseToggleTextureProxy_Init status=cleaned name=CBaseToggleTextureProxy::Init subsys=client_entities
extern "C" DECOMP_NOINLINE bool CBaseToggleTextureProxy_Init(CBaseToggleTextureProxy* self, IMaterialStub* pMaterial, void* pKeyValues)
{
    self->m_pMaterial = pMaterial;
    const char* pTextureVarName = KeyValues_GetString(pKeyValues, "toggleTextureVar", "");
    if (!pTextureVarName)
        return false;
    self->m_nTextureVar = pMaterial->FindVarIndex(pTextureVarName, 8, 0);
    if (self->m_nTextureVar == -1)
        return false;

    const char* pFrameVarName = KeyValues_GetString(pKeyValues, "toggleTextureFrameNumVar", "");
    if (!pFrameVarName)
        return false;
    self->m_nTextureFrameNumVar = pMaterial->FindVarIndex(pFrameVarName, 0, 0);
    if (self->m_nTextureFrameNumVar == -1)
        return false;

    self->m_bWrapAnimation = KeyValues_GetInt(pKeyValues, "toggleShouldWrap", 1) != 0;
    return true;
}

static void EnsureSurfaceTexture(int* pOut, const char* pszPath)
{
    int texId = g_pMatSystemSurface->DrawGetTextureId(pszPath);
    if (texId == -1)
    {
        texId = g_pMatSystemSurface->CreateNewTextureID(false);
        g_pMatSystemSurface->DrawSetTextureFile(texId, pszPath, 1, false);
    }
    *pOut = texId;
}

static bool InitializeButtonImage(void* pInitData, const char* pSectionName, CBitmapButtonStub* pPanel, void* pImage)
{
    void* pKey = pSectionName ? KeyValues_FindKey(pInitData, pSectionName, false) : pInitData;
    if (!pKey)
        return false;
    return VGuiBitmapButton_LoadImage(pImage, pPanel->GetVPanel(), pKey);
}

// @decomp va=0x1407a1820 symbol=CWaterLODMaterialProxy_Init status=cleaned name=CWaterLODMaterialProxy::Init subsys=client_entities
extern "C" DECOMP_NOINLINE bool CWaterLODMaterialProxy_Init(CWaterLODMaterialProxy* self, IMaterialStub* pMaterial, void* pKeyValues)
{
    self->m_nCheapWaterStartDistanceVar = pMaterial->FindVarIndex("$CHEAPWATERSTARTDISTANCE", 1, 0);
    if (self->m_nCheapWaterStartDistanceVar == -1)
        return false;
    self->m_nCheapWaterEndDistanceVar = pMaterial->FindVarIndex("$CHEAPWATERENDDISTANCE", 1, 0);
    if (self->m_nCheapWaterEndDistanceVar == -1)
        return false;
    self->m_pMaterial = pMaterial;
    return true;
}

// @decomp va=0x14092a1a0 symbol=BaseModUI_NavigateToEntity status=cleaned name=BaseModUI::NavigateToEntity subsys=client_entities
extern "C" DECOMP_NOINLINE void BaseModUI_NavigateToEntity(void* self, const char* pszEntName)
{
    char szCmd[0x118];
    if (V_stricmp_Client(pszEntName, g_szNavEntityName) == 0)
        return;

    if (g_szNavEntityName[0] != '\0')
    {
        char* pCmd = V_snprintf_Nav(szCmd, "ent_fire %s fireuser2", g_szNavEntityName);
        g_pEngineClient->ClientCmd_Unrestricted(pCmd + 9);
    }

    V_strncpy_Bounded(g_szNavEntityName, pszEntName, sizeof(g_szNavEntityName));
    g_szNavEntityName[sizeof(g_szNavEntityName) - 1] = '\0';

    if (g_szNavEntityName[0] != '\0')
    {
        char* pCmd = V_snprintf_Nav(szCmd, "ent_fire %s fireuser1", g_szNavEntityName);
        g_pEngineClient->ClientCmd_Unrestricted(pCmd + 9);
    }
}

// @decomp va=0x140728530 symbol=CHud_InitFonts status=cleaned name=CHud::InitFonts subsys=client_entities
extern "C" DECOMP_NOINLINE void CHud_InitFonts(CHudFontHolder* self)
{
    u32 hScheme = g_pVGuiSchemeManager->GetScheme("basemodui_scheme");
    ISchemeStub* pScheme = g_pVGuiSchemeManager->GetIScheme(hScheme);
    u32 hFont = pScheme->GetFont("CenterPrintText", true);
    self->m_hFontCenterPrint = hFont;
    if (self->m_hFontSecondary == hFont)
    {
        self->m_hFontSecondary = hFont;
    }
}

// @decomp va=0x14073da90 symbol=CPupilProxy_Init status=cleaned name=CPupilProxy::Init subsys=client_entities
extern "C" DECOMP_NOINLINE bool CPupilProxy_Init(CPupilProxy* self, IMaterialStub* pMaterial, void* pKeyValues)
{
    self->m_pMaterial = pMaterial;
    const char* pTextureVarName = KeyValues_GetString(pKeyValues, "TextureVar", "");
    if (!pTextureVarName)
        return false;
    self->m_nTextureVar = pMaterial->FindVarIndex(pTextureVarName, 8, 0);
    if (self->m_nTextureVar == -1)
        return false;

    const char* pFrameVarName = KeyValues_GetString(pKeyValues, "TextureFrameNumVar", "");
    if (!pFrameVarName)
        return false;
    self->m_nTextureFrameNumVar = pMaterial->FindVarIndex(pFrameVarName, 0, 0);
    if (self->m_nTextureFrameNumVar == -1)
        return false;

    self->m_nLightingVar = pMaterial->FindVarIndex("$lighting", 0, 1);
    if (self->m_nLightingVar == -1)
        return false;

    CFloatInput_InitFromKeyValues(&self->m_CloseRate, pMaterial, pKeyValues, "PupilCloseRate", true, 0.1f);
    CFloatInput_InitFromKeyValues(&self->m_OpenRate, pMaterial, pKeyValues, "PupilOpenRate", true, 0.03f);
    return true;
}

// @decomp va=0x140723560 symbol=CMatrixRotateProxy_Init status=cleaned name=CMatrixRotateProxy::Init subsys=client_entities
extern "C" DECOMP_NOINLINE bool CMatrixRotateProxy_Init(CMatrixRotateProxy* self, IMaterialStub* pMaterial, void* pKeyValues)
{
    self->m_nAxisVar = -1;
    const char* pAxisVarName = KeyValues_GetString(pKeyValues, "axisVar", "");
    if (pAxisVarName && pAxisVarName[0] != '\0')
    {
        self->m_nAxisVar = pMaterial->FindVarIndex(pAxisVarName, 3, 1);
    }
    if (!CFloatInput_InitFromKeyValues(&self->m_Angle, pMaterial, pKeyValues, "angle", true, 0.0f))
        return false;
    return CResultProxy_InitTyped(self, pMaterial, pKeyValues, 6);
}

// @decomp va=0x1407237a0 symbol=CTextureAtlasProxy_Init status=cleaned name=CTextureAtlasProxy::Init subsys=client_entities
extern "C" DECOMP_NOINLINE bool CTextureAtlasProxy_Init(CTextureAtlasProxy* self, IMaterialStub* pMaterial, void* pKeyValues)
{
    const char* pFrameSizeName = KeyValues_GetString(pKeyValues, "frameSize", "");
    if (!pFrameSizeName)
        return false;
    self->m_nFrameSizeVar = pMaterial->FindVarIndex(pFrameSizeName, 2, 0);
    if (self->m_nFrameSizeVar == -1)
        return false;

    const char* pFrameStartName = KeyValues_GetString(pKeyValues, "frameStart", "");
    if (!pFrameStartName)
        return false;
    self->m_nFrameStartVar = pMaterial->FindVarIndex(pFrameStartName, 2, 0);
    if (self->m_nFrameStartVar == -1)
        return false;

    self->m_nFrameCountVar = -1;
    const char* pFrameCountName = KeyValues_GetString(pKeyValues, "frameCount", "");
    if (pFrameCountName && pFrameCountName[0] != '\0')
    {
        self->m_nFrameCountVar = pMaterial->FindVarIndex(pFrameCountName, 2, 1);
    }
    return CResultProxy_InitTyped(self, pMaterial, pKeyValues, 6);
}

// @decomp va=0x1407552b0 symbol=CEnginePostMaterialProxy_Init status=cleaned name=CEnginePostMaterialProxy::Init subsys=client_entities
extern "C" DECOMP_NOINLINE bool CEnginePostMaterialProxy_Init(CEnginePostMaterialProxy* self, IMaterialStub* pMaterial, void* pKeyValues)
{
    self->m_pMaterial = pMaterial;
    self->m_nAAInternal1Var = pMaterial->FindVarIndex("$AAInternal1", 4, 1);
    self->m_nAAInternal3Var = pMaterial->FindVarIndex("$AAInternal3", 4, 1);
    self->m_nBloomEnableVar = pMaterial->FindVarIndex("$bloomEnable", 0, 1);
    self->m_nBloomAmountVar = pMaterial->FindVarIndex("$bloomAmount", 1, 1);
    self->m_nColCorrectEnableVar = pMaterial->FindVarIndex("$colCorrectEnable", 1, 1);
    self->m_nColCorrectNumLookupsVar = pMaterial->FindVarIndex("$colCorrect_NumLookups", 1, 1);
    self->m_nColCorrectDefaultWeightVar = pMaterial->FindVarIndex("$colCorrect_DefaultWeight", 1, 1);
    self->m_nColCorrectLookupWeightsVar = pMaterial->FindVarIndex("$colCorrect_LookupWeights", 1, 1);
    self->m_nLocalContrastVignetteStartVar = pMaterial->FindVarIndex("$localContrastVignetteStart", 1, 1);
    self->m_nLocalContrastVignetteEndVar = pMaterial->FindVarIndex("$localContrastVignetteEnd", 1, 1);
    self->m_nBlurredVignetteEnableVar = pMaterial->FindVarIndex("$blurredVignetteEnable", 0, 1);
    self->m_nBlurredVignetteScaleVar = pMaterial->FindVarIndex("$blurredVignetteScale", 1, 1);
    self->m_nFadeToBlackScaleVar = pMaterial->FindVarIndex("$fadeToBlackScale", 1, 1);
    self->m_nDofEnableVar = pMaterial->FindVarIndex("$dofenable", 0, 0);
    self->m_nZNearVar = pMaterial->FindVarIndex("$znear", 1, 0);
    self->m_nScreenBlurStrengthVar = pMaterial->FindVarIndex("$screenBlurStrength", 1, 1);
    self->m_nFadeColorVar = pMaterial->FindVarIndex("$fadeColor", 4, 1);
    self->m_nFadeVar = pMaterial->FindVarIndex("$fade", 0, 1);
    return true;
}
