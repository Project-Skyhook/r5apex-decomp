#include "tier0/platform.h"
#include "tier0/sized_delete.h"
#include "mathlib/vector.h"

// ---------------------------------------------------------------------------
// Source Engine client view rendering, screen-space effects, center print,
// bitmap image/button, loading disc, HUD text message, and client mode
// ---------------------------------------------------------------------------

class IClientModeVGuiPanel
{
public:
    virtual void* GetVPanel() = 0; // +0x00
    virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0;
    virtual void vfa0() = 0; virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0;
    virtual void vfc0() = 0; virtual void vfc8() = 0; virtual void vfd0() = 0; virtual void vfd8() = 0;
    virtual void vfe0() = 0; virtual void vfe8() = 0; virtual void vff0() = 0; virtual void vff8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0;
    virtual void Destroy(int flags) = 0; // +0x128
    virtual void SetVisible(bool bState) = 0; // +0x130
    virtual void vf138() = 0; virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0;
    virtual void vf158() = 0; virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0;
    virtual void vf178() = 0; virtual void vf180() = 0;
    virtual void SetParent(void* pParent) = 0; // +0x188
    virtual void vf190() = 0; virtual void vf198() = 0; virtual void vf1a0() = 0; virtual void vf1a8() = 0;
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
    virtual void vf330() = 0; virtual void vf338() = 0; virtual void vf340() = 0; virtual void vf348() = 0;
    virtual void vf350() = 0; virtual void vf358() = 0; virtual void vf360() = 0; virtual void vf368() = 0;
    virtual void vf370() = 0; virtual void vf378() = 0; virtual void vf380() = 0; virtual void vf388() = 0;
    virtual void vf390() = 0; virtual void vf398() = 0; virtual void vf3a0() = 0; virtual void vf3a8() = 0;
    virtual void vf3b0() = 0; virtual void vf3b8() = 0; virtual void vf3c0() = 0; virtual void vf3c8() = 0;
    virtual void vf3d0() = 0; virtual void vf3d8() = 0; virtual void vf3e0() = 0; virtual void vf3e8() = 0;
    virtual void vf3f0() = 0; virtual void vf3f8() = 0; virtual void vf400() = 0; virtual void vf408() = 0;
    virtual void vf410() = 0; virtual void vf418() = 0; virtual void vf420() = 0; virtual void vf428() = 0;
    virtual void vf430() = 0; virtual void vf438() = 0; virtual void vf440() = 0; virtual void vf448() = 0;
    virtual void vf450() = 0; virtual void vf458() = 0; virtual void vf460() = 0; virtual void vf468() = 0;
    virtual void vf470() = 0; virtual void vf478() = 0; virtual void vf480() = 0; virtual void vf488() = 0;
    virtual void vf490() = 0; virtual void vf498() = 0; virtual void vf4a0() = 0; virtual void vf4a8() = 0;
    virtual void vf4b0() = 0; virtual void vf4b8() = 0; virtual void vf4c0() = 0; virtual void vf4c8() = 0;
    virtual void vf4d0() = 0; virtual void vf4d8() = 0; virtual void vf4e0() = 0; virtual void vf4e8() = 0;
    virtual void vf4f0() = 0; virtual void vf4f8() = 0; virtual void vf500() = 0; virtual void vf508() = 0;
    virtual void vf510() = 0; virtual void vf518() = 0; virtual void vf520() = 0; virtual void vf528() = 0;
    virtual void vf530() = 0; virtual void vf538() = 0; virtual void vf540() = 0; virtual void vf548() = 0;
    virtual void vf550() = 0; virtual void vf558() = 0; virtual void vf560() = 0; virtual void vf568() = 0;
    virtual void vf570() = 0; virtual void vf578() = 0; virtual void vf580() = 0; virtual void vf588() = 0;
    virtual void vf590() = 0; virtual void vf598() = 0; virtual void vf5a0() = 0; virtual void vf5a8() = 0;
    virtual void vf5b0() = 0; virtual void vf5b8() = 0; virtual void vf5c0() = 0; virtual void vf5c8() = 0;
    virtual void vf5d0() = 0; virtual void vf5d8() = 0; virtual void vf5e0() = 0; virtual void vf5e8() = 0;
    virtual void vf5f0() = 0; virtual void vf5f8() = 0; virtual void vf600() = 0; virtual void vf608() = 0;
    virtual void vf610() = 0; virtual void vf618() = 0; virtual void vf620() = 0; virtual void vf628() = 0;
    virtual void vf630() = 0; virtual void vf638() = 0; virtual void vf640() = 0; virtual void vf648() = 0;
    virtual void vf650() = 0; virtual void vf658() = 0; virtual void vf660() = 0; virtual void vf668() = 0;
    virtual void vf670() = 0; virtual void vf678() = 0; virtual void vf680() = 0; virtual void vf688() = 0;
    virtual void vf690() = 0; virtual void vf698() = 0; virtual void vf6a0() = 0; virtual void vf6a8() = 0;
    virtual void vf6b0() = 0; virtual void vf6b8() = 0; virtual void vf6c0() = 0; virtual void vf6c8() = 0;
    virtual void vf6d0() = 0; virtual void vf6d8() = 0; virtual void vf6e0() = 0; virtual void vf6e8() = 0;
    virtual void vf6f0() = 0; virtual void vf6f8() = 0; virtual void vf700() = 0; virtual void vf708() = 0;
    virtual void vf710() = 0; virtual void vf718() = 0; virtual void vf720() = 0; virtual void vf728() = 0;
    virtual void vf730() = 0; virtual void vf738() = 0; virtual void vf740() = 0; virtual void vf748() = 0;
    virtual void vf750() = 0; virtual void vf758() = 0; virtual void vf760() = 0; virtual void vf768() = 0;
    virtual void vf770() = 0; virtual void vf778() = 0; virtual void vf780() = 0; virtual void vf788() = 0;
    virtual void vf790() = 0; virtual void vf798() = 0; virtual void vf7a0() = 0; virtual void vf7a8() = 0;
    virtual void vf7b0() = 0; virtual void vf7b8() = 0; virtual void vf7c0() = 0; virtual void vf7c8() = 0;
    virtual void vf7d0() = 0; virtual void vf7d8() = 0; virtual void vf7e0() = 0; virtual void vf7e8() = 0;
    virtual void vf7f0() = 0; virtual void vf7f8() = 0; virtual void vf800() = 0; virtual void vf808() = 0;
    virtual void vf810() = 0; virtual void vf818() = 0; virtual void vf820() = 0; virtual void vf828() = 0;
    virtual void vf830() = 0; virtual void vf838() = 0;
    virtual void SetTextToken(const char* pszToken) = 0; // +0x840
    virtual void vf848() = 0; virtual void vf850() = 0; virtual void vf858() = 0; virtual void vf860() = 0;
    virtual void vf868() = 0; virtual void vf870() = 0; virtual void vf878() = 0; virtual void vf880() = 0;
    virtual void vf888() = 0; virtual void vf890() = 0; virtual void vf898() = 0; virtual void vf8a0() = 0;
    virtual void vf8a8() = 0; virtual void vf8b0() = 0; virtual void vf8b8() = 0; virtual void vf8c0() = 0;
    virtual void vf8c8() = 0; virtual void vf8d0() = 0; virtual void vf8d8() = 0;
    virtual void ColorPrintW(int r, int g, int b, int a, const wchar_t* text) = 0; // +0x8e0
    virtual void ColorPrintA(int r, int g, int b, int a, const char* text) = 0; // +0x8e8
    virtual void Clear() = 0; // +0x8f0
};

class IVGuiSurfaceView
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
    virtual void DrawSetTextureFile(int id, const char* filename, int hardwareFilter, bool forceReload) = 0; // +0x140
    virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0;
    virtual void DrawGetTextureSize(int id, int& wide, int& tall) = 0; // +0x160
    virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0; virtual void vf180() = 0;
    virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0;
    virtual int CreateNewTextureID(bool procedural) = 0; // +0x1a0
    virtual void vf1a8() = 0; virtual void vf1b0() = 0; virtual void vf1b8() = 0; virtual void vf1c0() = 0;
    virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0; virtual void vf1e0() = 0;
    virtual void vf1e8() = 0; virtual void vf1f0() = 0; virtual void vf1f8() = 0; virtual void vf200() = 0;
    virtual void vf208() = 0; virtual void vf210() = 0; virtual void vf218() = 0; virtual void vf220() = 0;
    virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0; virtual void vf240() = 0;
    virtual void vf248() = 0; virtual void vf250() = 0; virtual void vf258() = 0; virtual void vf260() = 0;
    virtual void vf268() = 0; virtual void vf270() = 0; virtual void vf278() = 0; virtual void vf280() = 0;
    virtual void vf288() = 0; virtual void vf290() = 0; virtual void vf298() = 0; virtual void vf2a0() = 0;
    virtual void vf2a8() = 0; virtual void vf2b0() = 0; virtual void vf2b8() = 0; virtual void vf2c0() = 0;
    virtual void vf2c8() = 0; virtual void vf2d0() = 0; virtual void vf2d8() = 0; virtual void vf2e0() = 0;
    virtual void vf2e8() = 0; virtual void vf2f0() = 0; virtual void vf2f8() = 0; virtual void vf300() = 0;
    virtual void vf308() = 0; virtual void vf310() = 0; virtual void vf318() = 0; virtual void vf320() = 0;
    virtual void vf328() = 0; virtual void vf330() = 0; virtual void vf338() = 0; virtual void vf340() = 0;
    virtual void vf348() = 0; virtual void vf350() = 0; virtual void vf358() = 0; virtual void vf360() = 0;
    virtual void vf368() = 0; virtual void vf370() = 0; virtual void vf378() = 0;
    virtual void SetAllowHTMLJavaScript(void* vpanel, bool bState) = 0; // +0x380
    virtual void vf388() = 0; virtual void vf390() = 0; virtual void vf398() = 0; virtual void vf3a0() = 0;
    virtual void vf3a8() = 0; virtual void vf3b0() = 0; virtual void vf3b8() = 0; virtual void vf3c0() = 0;
    virtual void vf3c8() = 0; virtual void vf3d0() = 0; virtual void vf3d8() = 0; virtual void vf3e0() = 0;
    virtual void vf3e8() = 0; virtual void vf3f0() = 0; virtual void vf3f8() = 0; virtual void vf400() = 0;
    virtual void vf408() = 0; virtual void vf410() = 0; virtual void vf418() = 0; virtual void vf420() = 0;
    virtual void vf428() = 0; virtual void vf430() = 0; virtual void vf438() = 0; virtual void vf440() = 0;
    virtual void vf448() = 0; virtual void vf450() = 0; virtual void vf458() = 0; virtual void vf460() = 0;
    virtual void vf468() = 0; virtual void vf470() = 0; virtual void vf478() = 0; virtual void vf480() = 0;
    virtual void vf488() = 0; virtual void vf490() = 0; virtual void vf498() = 0; virtual void vf4a0() = 0;
    virtual void vf4a8() = 0; virtual void vf4b0() = 0; virtual void vf4b8() = 0; virtual void vf4c0() = 0;
    virtual void vf4c8() = 0; virtual void vf4d0() = 0; virtual void vf4d8() = 0; virtual void vf4e0() = 0;
    virtual void vf4e8() = 0; virtual void vf4f0() = 0; virtual void vf4f8() = 0; virtual void vf500() = 0;
    virtual void vf508() = 0; virtual void vf510() = 0; virtual void vf518() = 0; virtual void vf520() = 0;
    virtual void vf528() = 0; virtual void vf530() = 0; virtual void vf538() = 0; virtual void vf540() = 0;
    virtual void vf548() = 0; virtual void vf550() = 0; virtual void vf558() = 0; virtual void vf560() = 0;
    virtual void vf568() = 0; virtual void vf570() = 0;
    virtual void DestroyTextureID(int id) = 0; // +0x578
};

class IVGuiContextMgrView
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0;
    virtual void vfa0() = 0; virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0;
    virtual void vfc0() = 0; virtual void vfc8() = 0; virtual void vfd0() = 0;
    virtual void DestroyContext(int ctx) = 0; // +0xd8
};

class IVGuiScheme
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual u32 GetFont(const char* fontName, bool proportional) = 0; // +0x18
};

class IVGuiSchemeManager
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0;
    virtual u32 GetScheme(const char* tag) = 0; // +0x28
    virtual void vf30() = 0; virtual void vf38() = 0; virtual void vf40() = 0;
    virtual IVGuiScheme* GetIScheme(u32 scheme) = 0; // +0x48
};

struct client_textmessage_t
{
    int effect;
    u8 pad04[0x34];
    const char* pMessage;
};

class IEngineClientView
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0;
    virtual void vfa0() = 0; virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0;
    virtual void vfc0() = 0; virtual void vfc8() = 0;
    virtual client_textmessage_t* TextMessageGet(const char* pName) = 0; // +0xd0
};

struct ClientModeSharedRaw
{
    void* vftable;
};

struct ColorCorrectionEntry_t
{
    u8 data[0x188];
};

class IScreenSpaceEffectView
{
public:
    virtual void vf00() = 0;
    virtual void Shutdown() = 0; // +0x08
    virtual void SetParameters(void* pParams) = 0; // +0x10
    virtual void Render(int x, int y, int w, int h) = 0; // +0x18
    virtual void Enable(bool bEnable) = 0; // +0x20
};

struct CScreenSpaceEffectRegView
{
    const char* m_pszName;
    IScreenSpaceEffectView* m_pEffect;
    CScreenSpaceEffectRegView* m_pNext;
};

class CHudTextMessageView
{
public:
    virtual char* LocaliseTextString(const char* msg, char* dst_buffer, int buffer_size) = 0; // +0x00
};

class BitmapImageView
{
public:
    virtual void vf00() = 0;
    virtual void vf08() = 0;
    virtual void vf10() = 0;
    virtual void GetSize(int& wide, int& tall) = 0; // +0x18

    u8 pad08[0x18];
    int m_nTextureId; // +0x20
    u8 pad24[0x0c];
    int m_nWide;      // +0x30
    int m_nTall;      // +0x34
    void* m_pPanel;   // +0x38
};

struct BitmapImageRaw
{
    void* vftable;
    u8 pad08[0x18];
    int m_nTextureId;
};

struct BitmapImageSlot_t
{
    u8 data[0x58];
};

class CBitmapButtonView
{
public:
    virtual void* GetVPanel() = 0; // +0x00

    u8 pad08[0x460];
    BitmapImageSlot_t m_Images[4]; // +0x468
    bool m_bImageLoaded[4];        // +0x5c8
};

struct CCenterPrintView
{
    void* vftable;
    IClientModeVGuiPanel* m_pLabel; // +0x08
};

struct CDebugOverlayPanelView
{
    void* vftable;
    IClientModeVGuiPanel* m_pPanel; // +0x08
};

struct CFPSView
{
    void* vftable;
    void* m_pPanel; // +0x08
};

class IMemAllocView
{
public:
    virtual void vf00() = 0;
    virtual void* Alloc(size_t nSize) = 0; // +0x08
    virtual void vf10() = 0;
    virtual void vf18() = 0;
    virtual void vf20() = 0;
    virtual void Free(void* pMem) = 0; // +0x28
};

class IViewportClientSystemTarget
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void SetVisible(bool bState) = 0; // +0x40
};

struct CLoadingDiscView
{
    void* vftable;
    IClientModeVGuiPanel* m_pLoadingPanel; // +0x08
    IClientModeVGuiPanel* m_pPausedPanel;  // +0x10
    void* m_pParent;                       // +0x18
};

struct CViewRenderState
{
    u8 pad00[0x1b0];
    int m_nActiveView;        // +0x1b0
    u8 pad1b4[0x1a8f0c];
    u8 m_ViewData[0x310];     // +0x1a90c0
    void* m_pRenderTargets[2];// +0x1a93d0
    int m_nScreenX;           // +0x1a93e0
    int m_nScreenY;           // +0x1a93e4
    u8 pad1a93e8[0x20];
    int m_nViewportW;         // +0x1a9408
    int m_nViewportH;         // +0x1a940c
};

struct CBaseHudChatEntryView
{
    u8 pad00[0x768];
    int m_nFrameCount;     // +0x768
    u8 pad76c[0x04];
    void* m_pChatParent;   // +0x770
    bool m_bFocusEnabled;  // +0x778
};

struct CGlobalVarsView
{
    u8 pad00[0x08];
    int framecount;
};

struct CHudCloseCaptionView
{
    u8 pad00[0x338];
    u32 m_hFontNormal;     // +0x338
    u32 m_hFontItalic;     // +0x33c
    u32 m_hFontBold;       // +0x340
    u32 m_hFontBoldItalic; // +0x344
};

struct CViewEffectsView
{
    u8 pad00[0x40c];
    int m_nFadeR;         // +0x40c
    int m_nFadeG;         // +0x410
    int m_nFadeB;         // +0x414
    int m_nFadeA;         // +0x418
    bool m_bFadeModulate; // +0x41c
};

extern "C" {
extern void* g_ClientModeSharedVftable;
extern void* g_BitmapImageVftable;
extern void* g_VGuiImageVftable;
extern IEngineClientView* g_pEngineClientView;
extern int g_nHudVGuiContextView;
extern IVGuiContextMgrView* g_pVGuiContextMgrView;
extern IVGuiSurfaceView* g_pVGuiSurfaceView;
extern int g_nColorCorrectionActiveIndex;
extern ColorCorrectionEntry_t* g_pColorCorrectionList;
extern int g_nColorCorrectionCount;
extern CScreenSpaceEffectRegView* g_pScreenSpaceEffectsHeadView;
extern char g_szLocaliseBuffer[1024];
extern IMemAllocView* g_pMemAllocView;
extern IViewportClientSystemTarget* g_pViewportTarget;
extern CGlobalVarsView* g_pGlobalVarsView;

void ColorCorrectionEntry_Destroy(ColorCorrectionEntry_t* pEntry);
void* Panel_GetBaseAnimMap();
void* Panel_FindOrAddAnimMap(void* pBase, const char* pszClassName);
void* KeyValues_FindKeyView(void* pKV, const char* pszKeyName, bool bCreate);
void BitmapImage_DoPaint(BitmapImageView* self, void* pPanel, float flYaw, float flAlphaModulate);
IMemAllocView* CreateGlobalMemAllocView();
void* CFPSPanel_Construct(void* pMem, void* pParent);
void CViewEffects_PerformFade(CViewEffectsView* self);
void CViewRender_ApplyViewData(CViewRenderState* self, void* pViewData);
void CBaseHudChatEntry_OnFocusChanged(void* pChatParent);
void CBaseHudChatEntry_BaseThink(CBaseHudChatEntryView* self, int nArg, int nFrameCount);
void Panel_BaseApplySchemeSettings(void* self);
void CCenterStringLabel_InitScheme(void* self);
void CFPSPanel_InitScheme(void* self);
}

// @decomp va=0x1405ccc60 symbol=ClientModeShared_ScalarDeletingDtor status=cleaned name=ClientModeShared::`scalar deleting destructor' subsys=client_entities
extern "C" DECOMP_NOINLINE void* ClientModeShared_ScalarDeletingDtor(ClientModeSharedRaw* self, u32 flags)
{
    self->vftable = &g_ClientModeSharedVftable;
    if (flags & 1)
    {
        operator_delete_sized(self, 0x38);
    }
    return self;
}

// @decomp va=0x1405cd9b0 symbol=ClientModeShared_LevelShutdown status=cleaned name=ClientModeShared::LevelShutdown subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientModeShared_LevelShutdown(void* self)
{
    (void)self;
    int i = g_nColorCorrectionCount - 1;
    g_nColorCorrectionActiveIndex = -1;
    for (; i >= 0; --i)
    {
        ColorCorrectionEntry_Destroy(&g_pColorCorrectionList[i]);
    }
    int ctx = g_nHudVGuiContextView;
    g_nColorCorrectionCount = 0;
    if (ctx != -1)
    {
        g_pVGuiContextMgrView->DestroyContext(ctx);
        g_nHudVGuiContextView = -1;
    }
}

// @decomp va=0x1405ce270 symbol=ClientModeFullscreen_GetAnimMap status=cleaned name=ClientModeFullscreen::GetAnimMap subsys=client_entities
extern "C" DECOMP_NOINLINE void* ClientModeFullscreen_GetAnimMap(void* self)
{
    (void)self;
    return Panel_FindOrAddAnimMap(Panel_GetBaseAnimMap(), "ClientModeFullscreen");
}

// @decomp va=0x1405ce4d0 symbol=ClientModeFullscreen_ScalarDeletingDtor status=cleaned name=ClientModeFullscreen::`scalar deleting destructor' subsys=client_entities
extern "C" DECOMP_NOINLINE void* ClientModeFullscreen_ScalarDeletingDtor(ClientModeSharedRaw* self, u32 flags)
{
    self->vftable = &g_ClientModeSharedVftable;
    if (flags & 1)
    {
        operator_delete_sized(self, 0x40);
    }
    return self;
}

// @decomp va=0x1405d46a0 symbol=CViewRender_ApplyCurrentView status=cleaned name=CViewRender::vfunc_7 subsys=client_entities
extern "C" DECOMP_NOINLINE void CViewRender_ApplyCurrentView(CViewRenderState* self)
{
    if (self->m_nActiveView)
    {
        CViewRender_ApplyViewData(self, self->m_ViewData);
    }
}

// @decomp va=0x1405d46c0 symbol=CViewRender_GetScreenOrigin status=cleaned name=CViewRender::vfunc_15 subsys=client_entities
extern "C" DECOMP_NOINLINE void CViewRender_GetScreenOrigin(CViewRenderState* self, int* pOutX, int* pOutY)
{
    *pOutX = self->m_nScreenX;
    *pOutY = self->m_nScreenY;
}

// @decomp va=0x1405d46f0 symbol=CViewRender_HasRenderTarget status=cleaned name=CViewRender::vfunc_17 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CViewRender_HasRenderTarget(CViewRenderState* self, s8 nSlot)
{
    return self->m_pRenderTargets[nSlot] != nullptr;
}

// @decomp va=0x1406f26a0 symbol=CBaseHudChatEntry_OnSetFocus status=cleaned name=CBaseHudChatEntry::vfunc_13 subsys=client_entities
extern "C" DECOMP_NOINLINE void CBaseHudChatEntry_OnSetFocus(CBaseHudChatEntryView* self, bool bFocused)
{
    if (self->m_bFocusEnabled && bFocused)
    {
        CBaseHudChatEntry_OnFocusChanged(self->m_pChatParent);
    }
}

// @decomp va=0x1406f2990 symbol=CBaseHudChatEntry_OnThink status=cleaned name=CBaseHudChatEntry::vfunc_130 subsys=client_entities
extern "C" DECOMP_NOINLINE void CBaseHudChatEntry_OnThink(CBaseHudChatEntryView* self, int nArg)
{
    int nFrameCount = g_pGlobalVarsView->framecount;
    if (self->m_nFrameCount != nFrameCount)
    {
        CBaseHudChatEntry_BaseThink(self, nArg, nFrameCount);
    }
}

// @decomp va=0x14072c420 symbol=CPanelMetaClassMgrImp_DestroyPanelMetaClass status=cleaned name=CPanelMetaClassMgrImp::DestroyPanelMetaClass subsys=client_entities
extern "C" DECOMP_NOINLINE void CPanelMetaClassMgrImp_DestroyPanelMetaClass(void* self, IClientModeVGuiPanel* pPanel)
{
    (void)self;
    if (pPanel)
    {
        pPanel->Destroy(1);
    }
}

// @decomp va=0x140744bf0 symbol=CScreenSpaceEffectManager_SetScreenSpaceEffectParams status=cleaned name=CScreenSpaceEffectManager::SetScreenSpaceEffectParams subsys=client_entities
extern "C" DECOMP_NOINLINE void CScreenSpaceEffectManager_SetScreenSpaceEffectParams(void* self, IScreenSpaceEffectView* pEffect, void* pParams)
{
    (void)self;
    if (pEffect)
    {
        pEffect->SetParameters(pParams);
    }
}

// @decomp va=0x140744c40 symbol=CScreenSpaceEffectManager_EnableScreenSpaceEffect status=cleaned name=CScreenSpaceEffectManager::EnableScreenSpaceEffect subsys=client_entities
extern "C" DECOMP_NOINLINE void CScreenSpaceEffectManager_EnableScreenSpaceEffect(void* self, IScreenSpaceEffectView* pEffect)
{
    (void)self;
    if (pEffect)
    {
        pEffect->Enable(true);
    }
}

// @decomp va=0x140744c90 symbol=CScreenSpaceEffectManager_DisableScreenSpaceEffect status=cleaned name=CScreenSpaceEffectManager::DisableScreenSpaceEffect subsys=client_entities
extern "C" DECOMP_NOINLINE void CScreenSpaceEffectManager_DisableScreenSpaceEffect(void* self, IScreenSpaceEffectView* pEffect)
{
    (void)self;
    if (pEffect)
    {
        pEffect->Enable(false);
    }
}

// @decomp va=0x140744cf0 symbol=CScreenSpaceEffectManager_RenderEffects status=cleaned name=CScreenSpaceEffectManager::RenderEffects subsys=client_entities
extern "C" DECOMP_NOINLINE void CScreenSpaceEffectManager_RenderEffects(void* self, int x, int y, int w, int h)
{
    (void)self;
    for (CScreenSpaceEffectRegView* pReg = g_pScreenSpaceEffectsHeadView; pReg != nullptr; pReg = pReg->m_pNext)
    {
        IScreenSpaceEffectView* pEffect = pReg->m_pEffect;
        if (pEffect)
        {
            pEffect->Render(x, y, w, h);
        }
    }
}

// @decomp va=0x140744dc0 symbol=CExampleEffect_SetParameters status=cleaned name=CExampleEffect::SetParameters subsys=client_entities
extern "C" DECOMP_NOINLINE void CExampleEffect_SetParameters(void* self, void* pParams)
{
    (void)self;
    KeyValues_FindKeyView(pParams, "example_param", false);
}

// @decomp va=0x1407477a0 symbol=CHudTextMessage_BufferedLocaliseTextString status=cleaned name=CHudTextMessage::BufferedLocaliseTextString subsys=client_entities
extern "C" DECOMP_NOINLINE char* CHudTextMessage_BufferedLocaliseTextString(CHudTextMessageView* self, const char* msg)
{
    return self->LocaliseTextString(msg, g_szLocaliseBuffer, 1024);
}

// @decomp va=0x1407477c0 symbol=CHudTextMessage_LookupString status=cleaned name=CHudTextMessage::LookupString subsys=client_entities
extern "C" DECOMP_NOINLINE const char* CHudTextMessage_LookupString(void* self, const char* msg_name, int* msg_dest)
{
    (void)self;
    if (!msg_name)
    {
        return "";
    }
    if (*msg_name == '#')
    {
        client_textmessage_t* clmsg = g_pEngineClientView->TextMessageGet(msg_name + 1);
        if (clmsg)
        {
            const char* pMsg = clmsg->pMessage;
            if (pMsg)
            {
                if (msg_dest && clmsg->effect < 0)
                {
                    *msg_dest = -clmsg->effect;
                    pMsg = clmsg->pMessage;
                }
                return pMsg;
            }
        }
    }
    return msg_name;
}

// @decomp va=0x1407482b0 symbol=BitmapImage_VectorDeletingDtor status=cleaned name=BitmapImage::`vector deleting destructor' subsys=client_entities
extern "C" DECOMP_NOINLINE void* BitmapImage_VectorDeletingDtor(BitmapImageRaw* self, u32 flags)
{
    self->vftable = &g_BitmapImageVftable;
    if (g_pVGuiSurfaceView && self->m_nTextureId != -1)
    {
        g_pVGuiSurfaceView->DestroyTextureID(self->m_nTextureId);
        self->m_nTextureId = -1;
    }
    self->vftable = &g_VGuiImageVftable;
    if (flags & 1)
    {
        operator_delete_sized(self, 0x58);
    }
    return self;
}

// @decomp va=0x1407483c0 symbol=BitmapImage_Init status=cleaned name=BitmapImage::Init subsys=client_entities
extern "C" DECOMP_NOINLINE bool BitmapImage_Init(BitmapImageView* self, void* pParent, const char* pFileName)
{
    self->m_pPanel = pParent;
    if (self->m_nTextureId == -1)
    {
        self->m_nTextureId = g_pVGuiSurfaceView->CreateNewTextureID(false);
    }
    g_pVGuiSurfaceView->DrawSetTextureFile(self->m_nTextureId, pFileName, 1, true);
    self->GetSize(self->m_nWide, self->m_nTall);
    return true;
}

// @decomp va=0x1407488e0 symbol=BitmapImage_Paint status=cleaned name=BitmapImage::Paint subsys=client_entities
extern "C" DECOMP_NOINLINE void BitmapImage_Paint(BitmapImageView* self)
{
    BitmapImage_DoPaint(self, self->m_pPanel, 0.0f, 1.0f);
}

// @decomp va=0x140748920 symbol=BitmapImage_GetSize status=cleaned name=BitmapImage::GetSize subsys=client_entities
extern "C" DECOMP_NOINLINE void BitmapImage_GetSize(BitmapImageView* self, int& wide, int& tall)
{
    g_pVGuiSurfaceView->DrawGetTextureSize(self->m_nTextureId, wide, tall);
}

// @decomp va=0x140748c90 symbol=CCenterStringLabel_GetAnimMap status=cleaned name=CCenterStringLabel::vfunc_35 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CCenterStringLabel_GetAnimMap(void* self)
{
    (void)self;
    return Panel_FindOrAddAnimMap(Panel_GetBaseAnimMap(), "CCenterStringLabel");
}

// @decomp va=0x140749060 symbol=CCenterStringLabel_ApplySchemeSettings status=cleaned name=CCenterStringLabel::vfunc_213 subsys=client_entities
extern "C" DECOMP_NOINLINE void CCenterStringLabel_ApplySchemeSettings(void* self)
{
    Panel_BaseApplySchemeSettings(self);
    CCenterStringLabel_InitScheme(self);
}

// @decomp va=0x140749420 symbol=CCenterPrint_PrintA status=cleaned name=CCenterPrint::Print subsys=client_entities
extern "C" DECOMP_NOINLINE void CCenterPrint_PrintA(CCenterPrintView* self, const char* text)
{
    if (self->m_pLabel)
    {
        self->m_pLabel->ColorPrintA(255, 255, 255, 255, text);
    }
}

// @decomp va=0x140749460 symbol=CCenterPrint_PrintW status=cleaned name=CCenterPrint::Print subsys=client_entities
extern "C" DECOMP_NOINLINE void CCenterPrint_PrintW(CCenterPrintView* self, const wchar_t* text)
{
    if (self->m_pLabel)
    {
        self->m_pLabel->ColorPrintW(255, 255, 255, 255, text);
    }
}

// @decomp va=0x1407494e0 symbol=CCenterPrint_Clear status=cleaned name=CCenterPrint::Clear subsys=client_entities
extern "C" DECOMP_NOINLINE void CCenterPrint_Clear(CCenterPrintView* self)
{
    if (self->m_pLabel)
    {
        self->m_pLabel->Clear();
    }
}

// @decomp va=0x140749580 symbol=CCenterPrint_Destroy status=cleaned name=CCenterPrint::Destroy subsys=client_entities
extern "C" DECOMP_NOINLINE void CCenterPrint_Destroy(CCenterPrintView* self)
{
    if (self->m_pLabel)
    {
        self->m_pLabel->SetParent(nullptr);
        if (self->m_pLabel)
        {
            self->m_pLabel->Destroy(1);
        }
        self->m_pLabel = nullptr;
    }
}

// @decomp va=0x140749910 symbol=CDebugOverlayPanel_Destroy status=cleaned name=CDebugOverlayPanel::Destroy subsys=client_entities
extern "C" DECOMP_NOINLINE void CDebugOverlayPanel_Destroy(CDebugOverlayPanelView* self)
{
    if (self->m_pPanel)
    {
        self->m_pPanel->SetParent(nullptr);
        if (self->m_pPanel)
        {
            self->m_pPanel->Destroy(1);
        }
    }
}

// @decomp va=0x1407499c0 symbol=CFPSPanel_GetAnimMap status=cleaned name=CFPSPanel::vfunc_35 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CFPSPanel_GetAnimMap(void* self)
{
    (void)self;
    return Panel_FindOrAddAnimMap(Panel_GetBaseAnimMap(), "CFPSPanel");
}

// @decomp va=0x140749de0 symbol=CFPSPanel_ApplySchemeSettings status=cleaned name=CFPSPanel::vfunc_213 subsys=client_entities
extern "C" DECOMP_NOINLINE void CFPSPanel_ApplySchemeSettings(void* self)
{
    Panel_BaseApplySchemeSettings(self);
    CFPSPanel_InitScheme(self);
}

// @decomp va=0x14074bf40 symbol=CFPS_Create status=cleaned name=CFPS::Create subsys=client_entities
extern "C" DECOMP_NOINLINE void CFPS_Create(CFPSView* self, void* pParent)
{
    IMemAllocView* pAlloc = g_pMemAllocView;
    if (!pAlloc)
    {
        pAlloc = CreateGlobalMemAllocView();
        g_pMemAllocView = pAlloc;
    }
    void* pMem = pAlloc->Alloc(0x468);
    if (pMem)
    {
        self->m_pPanel = CFPSPanel_Construct(pMem, pParent);
    }
    else
    {
        self->m_pPanel = nullptr;
    }
}

// @decomp va=0x14074bfc0 symbol=CViewportClientSystem_Init status=cleaned name=CViewportClientSystem::Init subsys=client_entities
extern "C" DECOMP_NOINLINE bool CViewportClientSystem_Init(void* self)
{
    (void)self;
    g_pViewportTarget->SetVisible(false);
    return true;
}

// @decomp va=0x14075dc90 symbol=CViewRender_GetViewportSize status=cleaned name=CViewRender::vfunc_23 subsys=client_entities
extern "C" DECOMP_NOINLINE void CViewRender_GetViewportSize(CViewRenderState* self, int* pOutW, int* pOutH)
{
    *pOutW = self->m_nViewportW;
    *pOutH = self->m_nViewportH;
}

// @decomp va=0x140770c20 symbol=CViewEffects_GetFadeParams status=cleaned name=CViewEffects::GetFadeParams subsys=client_entities
extern "C" DECOMP_NOINLINE void CViewEffects_GetFadeParams(CViewEffectsView* self, u8* r, u8* g, u8* b, u8* a, bool* modulate)
{
    CViewEffects_PerformFade(self);
    *r = static_cast<u8>(self->m_nFadeR);
    *g = static_cast<u8>(self->m_nFadeG);
    *b = static_cast<u8>(self->m_nFadeB);
    *a = static_cast<u8>(self->m_nFadeA);
    *modulate = self->m_bFadeModulate;
}
