#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine vgui2 / inputsystem: CVGui, CScheme, vgui::Bitmap
// ---------------------------------------------------------------------------

struct ISurfaceInput2
{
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
    virtual void vf540() = 0;
    virtual void ConvertPos(int& x, int& y) = 0; // +0x548
    virtual void vf550() = 0; virtual void vf558() = 0;
    virtual void vf560() = 0; virtual void vf568() = 0; virtual void vf570() = 0;
    virtual void DestroyTextureID(int id) = 0; // +0x578
};

struct IVGuiInputDispatchIn
{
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
    virtual void ActivateContext(int hContext) = 0; // +0x2e0
    virtual void vf2e8() = 0; virtual void vf2f0() = 0; virtual void vf2f8() = 0;
    virtual void vf300() = 0; virtual void vf308() = 0; virtual void vf310() = 0; virtual void vf318() = 0;
    virtual void DestroyContext(int hContext) = 0; // +0x320
};

struct IVPanelClientIn
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0;
    virtual bool IsKeyBoardInputEnabled(void* pArg) = 0; // +0x70
};

struct IVPanelWrapperIn
{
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
    virtual void vf2a0() = 0; virtual void vf2a8() = 0;
    virtual IVPanelClientIn* Client(void* pVPanel) = 0; // +0x2b0
};

struct InputContextIn
{
    bool m_bMousePressed[7];       // +0x000
    bool m_bMouseDoublePressed[7]; // +0x007
    bool m_bMouseDown[7];          // +0x00e
    bool m_bMouseReleased[7];      // +0x015
    u8 m_pad01c[0x08];             // +0x01c
    bool m_bKeyPressed[0x26c];     // +0x024
    bool m_bKeyRepeated[0x136];    // +0x290
    bool m_bKeyDown[0x193];        // +0x3c6
    bool m_bHasFocus;              // +0x559
    u8 m_pad55a[0x7e];             // +0x55a .. +0x5d7 (sizeof == 0x5d8)
};

struct InputContextNodeIn
{
    InputContextIn m_Elem;       // +0x000
    int m_Prev;                  // +0x5d8
    int m_Next;                  // +0x5dc (sizeof == 0x5e0)
};

struct CInputWin32State
{
    u8 m_pad00[0x10];
    u8* m_pKeyNames[0x6b];       // +0x10
    InputContextIn m_DefaultContext; // +0x368 (ends at +0x940)
    int m_nActiveContext;        // +0x940
    int m_pad944;
    InputContextNodeIn* m_pContexts; // +0x948
};

struct CVGuiContextEntryIn
{
    int m_nInputContext;
    int m_nPad;
};

struct CVGuiStateIn
{
    u8 m_pad00[0x88];
    CVGuiContextEntryIn* m_pContextEntries; // +0x88
    u8 m_pad90[0x2c];
    int m_nDefaultInputContext;             // +0xbc
};

struct VPanelRenderLayerIn
{
    u8 m_pad00[0x30];
    int m_nCount;                           // +0x30
    u8 m_pad34[0x7c];                       // sizeof == 0xb0
};

struct VPanelStateIn
{
    u8 m_pad00[0x28];
    VPanelStateIn* m_pParent;               // +0x28
    u8 m_pad30[0x34];
    s16 m_nClipRect[4];                     // +0x64
    u8 m_pad6c[0x10];
    s16 m_nAbsExtents[4];                   // +0x7c
    u8 m_nLayerIndex;                       // +0x84
    u8 m_pad85[0x23];
    VPanelStateIn* m_pPrevSibling;          // +0xa8
    VPanelStateIn* m_pNextSibling;          // +0xb0
    VPanelStateIn* m_pFirstChild;           // +0xb8
    u8 m_padc0[0x08];
    int m_nChildCount;                      // +0xc8
    bool m_bInHierarchy;                    // +0xcc
};

struct VGuiBitmapState
{
    void* m_vtable;        // +0x00
    int m_nTextureId;      // +0x08
    bool m_bUploaded;      // +0x0c
};

struct CSchemeState
{
    u8 m_pad00[0x58];
    void* m_pBaseColorsKV; // +0x58
    void* m_pColorsKV;     // +0x60
};

extern ISurfaceInput2* g_pVGuiSurfaceIn;
extern ISurfaceInput2* g_pVPanelSurfaceIn;
extern u8 g_VGuiInputDispatchBytesIn[];
extern VPanelRenderLayerIn g_VPanelRenderLayersIn[];
extern void* g_pVGuiMgrIn;
extern u8 g_DefaultVGuiMgrIn[];
extern int g_nVGuiConnectCount;
extern void* g_pFileSystemIn;
extern void* g_pLocalizeIn;
extern u8 g_MatSurfaceSingletonIn[];
extern void* g_pSurfacePtrIn;
extern u8 g_VGuiSystemSingletonIn[];
extern void* g_pVGuiSystemPtrIn;
extern u8 g_SchemeSurfaceSingletonIn[];
extern void* g_pSchemeSurfacePtrIn;

extern int V_sscanfIn(const char* str, const char* fmt, ...);
extern const char* KeyValues_GetStringIn(void* pKV, const char* key, const char* defVal);

extern "C" {

// @decomp va=0x140529a90 symbol=CVGui_Connect status=cleaned name=CVGui::Connect subsys=vgui_and_input
bool CVGui_Connect()
{
    void* pMgr = g_pVGuiMgrIn;
    if (!pMgr)
        pMgr = g_DefaultVGuiMgrIn;
    g_nVGuiConnectCount++;
    g_pVGuiMgrIn = pMgr;
    if (!g_pFileSystemIn || !g_pLocalizeIn)
        return false;
    g_pSurfacePtrIn = g_MatSurfaceSingletonIn;
    g_pVGuiSystemPtrIn = g_VGuiSystemSingletonIn;
    g_pSchemeSurfacePtrIn = g_SchemeSurfaceSingletonIn;
    return true;
}

// @decomp va=0x140527040 symbol=CScheme_LookupColorName status=cleaned name=CScheme_LookupColorName subsys=vgui_and_input
const char* CScheme_LookupColorName(CSchemeState* self, const char* pszColorName)
{
    int r, g, b, a = 0;
    if (V_sscanfIn(pszColorName, "%d %d %d %d", &r, &g, &b, &a) >= 3)
        return pszColorName;
    const char* pszFound = KeyValues_GetStringIn(self->m_pColorsKV, pszColorName, nullptr);
    if (pszFound)
        return pszFound;
    pszFound = KeyValues_GetStringIn(self->m_pBaseColorsKV, pszColorName, nullptr);
    if (pszFound)
        return CScheme_LookupColorName(self, pszFound);
    return pszColorName;
}

// @decomp va=0x14052a1d0 symbol=VGuiBitmap_Evict status=cleaned name=vgui::Bitmap::vfunc_7 subsys=vgui_and_input
bool VGuiBitmap_Evict(VGuiBitmapState* self)
{
    if (self->m_nTextureId != -1)
    {
        g_pVGuiSurfaceIn->DestroyTextureID(self->m_nTextureId);
        self->m_nTextureId = -1;
        self->m_bUploaded = false;
        return true;
    }
    return false;
}

} // extern "C"
