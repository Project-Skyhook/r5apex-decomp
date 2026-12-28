#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine vguimatsurface: CMatSystemSurface and CTextureDictionary
// ---------------------------------------------------------------------------

struct MemAllocCallbacksMat
{
    void* m_pUser;
    void* m_pFnAlloc;
    void* m_pFnRealloc;
    void* m_pFnFree;
};

struct IVGuiInputMat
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
    virtual void vf300() = 0; virtual void vf308() = 0; virtual void vf310() = 0;
    virtual void UpdateInputEvent(void* pEvent) = 0; // +0x318
};

struct RectMat
{
    int x;
    int y;
    int width;
    int height;
};

struct ITextureMat
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0;
    virtual void DownloadSubRect(RectMat* pRect, int a, int b) = 0; // +0x88
};

struct IRegenMat
{
    virtual void Release(int nFlag) = 0; // +0x00
};

struct TextureDictElem
{
    int m_nWide;             // +0x00
    int m_nTall;             // +0x04
    float m_flS;             // +0x08
    float m_flT;             // +0x0c
    void* m_pMat;            // +0x10
    ITextureMat* m_pTex;     // +0x18
    u32 m_nCRC;              // +0x20
    int m_nTexWide;          // +0x24
    int m_nTexTall;          // +0x28
    int m_nSrcWide;          // +0x2c
    int m_nSrcTall;          // +0x30
    int m_nRefCount;         // +0x34
    u32 m_bDynamic : 1;      // +0x38 bit 0
    u32 m_bExternal : 1;     // +0x38 bit 1
    u32 m_pad3c;
    IRegenMat* m_pRegen;     // +0x40
    u16 m_Previous;          // +0x48
    u16 m_Next;              // +0x4a
    u32 m_pad4c;
}; // sizeof == 0x50 (80B)

struct CTextureList
{
    TextureDictElem* m_pMemory; // +0x00
    u16 m_nAllocationCount;     // +0x08
    u8 m_pad0a[0x0e];
    u16 m_Head;                 // +0x18
    u16 m_Tail;                 // +0x1a
    u16 m_FirstFree;            // +0x1c
    u16 m_ElementCount;         // +0x1e
    u16 m_NumAlloced;           // +0x20
    u16 m_LastAlloc;            // +0x22
};

struct ITextureDictionaryMat
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual bool IsValidId(int id) = 0; // +0x18
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0;
    virtual void DrawSetTextureRGBAEx(int id, const u8* rgba, int wide, void* fmt, int a, int b, int c) = 0; // +0x70
};

struct CTextureDictionaryState : public ITextureDictionaryMat
{
    CTextureList m_Textures; // +0x08
};

struct ILocalizeMat
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0;
    virtual int ConvertANSIToUnicode(const char* ansi, u16* unicode, int bufSize) = 0; // +0x68
};

struct ICVarMat
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0;
    virtual void RegisterConCommand(void* pCmd) = 0; // +0x50
};

struct IInputSysMat
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0;
    virtual void SetCursorVisibility(void* pCursor, bool bVisible) = 0; // +0x50
    virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0;
    virtual void vfa0() = 0;
    virtual void AddEventListener(void* pListener) = 0; // +0xa8
};

struct IRenderContextMat
{
    virtual void vf00() = 0;
    virtual void Release() = 0; // +0x08
    virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0;
    virtual void Bind(void* pMaterial, void* pProxyData) = 0; // +0x98
    virtual void vfa0() = 0; virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0;
    virtual void vfc0() = 0; virtual void vfc8() = 0; virtual void vfd0() = 0; virtual void vfd8() = 0;
    virtual void vfe0() = 0; virtual void vfe8() = 0; virtual void vff0() = 0; virtual void vff8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0;
    virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0;
    virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0;
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0;
    virtual void vf1a0() = 0; virtual void vf1a8() = 0; virtual void vf1b0() = 0; virtual void vf1b8() = 0;
    virtual void vf1c0() = 0;
    virtual void PopMatrix(int nMode) = 0; // +0x1c8
};

struct IMaterialSystemMat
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
    virtual void vf3e0() = 0; virtual void vf3e8() = 0;
    virtual IRenderContextMat* GetRenderContext() = 0; // +0x3f0
};

struct CMatSystemSurfaceState
{
    u8 m_pad00[0x50];
    void* m_pDefaultMaterial; // +0x50
    u8 m_pad58[0xc0];
    void* m_pEmbeddedPanel;   // +0x118
    int m_pad120;
    int m_nCurrentTextureId;  // +0x124
    u8 m_pad128[0x10140 - 0x128];
    u8 m_nSurfaceFlags;       // +0x10140 (bit 5)
};

struct MatSurfaceDrawConfig
{
    u32 m_Data[11]; // 44 bytes (0x2c)
};

extern MemAllocCallbacksMat g_FTMemCallbacks;
extern u8 g_bSurfaceEventFlags;
extern IVGuiInputMat* g_pVGuiInputMat;
extern u8 g_MatSystemSurfaceObj[];
extern ILocalizeMat* g_pLocalizeMat;
extern void* g_pGlobalVGuiMgr;
extern u8 g_DefaultVGuiMgr[];
extern int g_nConnectRefCount;
extern void* g_pFileSystemMat;
extern IMaterialSystemMat* g_pMaterialSystemPtr;
extern void* g_pVGuiPanelMat;
extern void* g_pVGuiSchemeMat;
extern u8 g_VGuiInputSingleton[];
extern void* g_pVGuiInputExt;
extern u8 g_CVarMatBytes[];
extern u8 g_MatSurfaceConCmd[];
extern IInputSysMat* g_pInputSysMat;
extern u64 g_MatInputListener;
extern MatSurfaceDrawConfig g_MatSurfaceDrawConfig;
extern u8 g_FontManagerMat[];
extern bool g_bInVGuiRender;
extern bool g_bVGuiMatrixPushed;

extern void FT_MemAllocCb();
extern void FT_MemFreeCb();
extern void FT_MemReallocCb();
extern bool MatSurface_HandleInputEvent(void* pSurf, void* pEvent);
extern void MatSurface_GetTextSizeW(void* pSelf, u16 hFont, const u16* pWStr, int nLen, bool bFlag, int* pW, int* pH);
extern void MatSurface_GetUnicodeCharRenderInfo(void* pSelf, u16 hFont, u16 ch, void* pA, void* pB, void* pC, void* pD, void* pE);
extern void FontManager_GetCharABCwide(void* pFontMgr, int hFont, int a, int b, u16 ch, int* pOutA, int* pOutB);
extern void MatSurface_DrawFlushText(CMatSystemSurfaceState* pSelf);
extern bool VGui_InitInterfacesMat(const char* pszModule);
extern void TextureRegen_CopySubRect(IRegenMat* pRegen, RectMat* pDstRect, const void* pSrc, RectMat* pSrcRect, int nFormat);

extern "C" {

// @decomp va=0x140533970 symbol=FT_InitMemoryCallbacks status=matched name=FT_InitMemoryCallbacks subsys=vgui_and_input
MemAllocCallbacksMat* FT_InitMemoryCallbacks()
{
    g_FTMemCallbacks.m_pUser = nullptr;
    g_FTMemCallbacks.m_pFnAlloc = (void*)&FT_MemAllocCb;
    g_FTMemCallbacks.m_pFnFree = (void*)&FT_MemFreeCb;
    g_FTMemCallbacks.m_pFnRealloc = (void*)&FT_MemReallocCb;
    return &g_FTMemCallbacks;
}

// @decomp va=0x14053e6b0 symbol=MatSurface_DispatchInputEvent status=matched name=MatSurface_DispatchInputEvent subsys=vgui_and_input
bool MatSurface_DispatchInputEvent(void* pEvent)
{
    u8 flags = g_bSurfaceEventFlags;
    if ((s8)flags >= 0)
        return false;
    if (!(flags & 4))
    {
        g_pVGuiInputMat->UpdateInputEvent(pEvent);
    }
    return MatSurface_HandleInputEvent(g_MatSystemSurfaceObj, pEvent);
}

// @decomp va=0x140543830 symbol=CMatSystemSurface_GetTextSizeANSI status=matched name=CMatSystemSurface::vfunc_96 subsys=vgui_and_input
void CMatSystemSurface_GetTextSizeANSI(void* self, u16 hFont, const char* pszText, int nLen, bool bFlag, int* pWide, int* pTall)
{
    u16 wbuf[2048];
    g_pLocalizeMat->ConvertANSIToUnicode(pszText, wbuf, 0x800);
    MatSurface_GetTextSizeW(self, hFont, wbuf, nLen, bFlag, pWide, pTall);
}

// @decomp va=0x14053a3f0 symbol=CTextureDictionary_GetTextureSize_14053A3F0 status=matched name=CTextureDictionary::vfunc_9 subsys=vgui_and_input
void CTextureDictionary_GetTextureSize_14053A3F0(CTextureDictionaryState* self, int id, int& wide, int& tall, float& s, float& t)
{
    if (!self->IsValidId(id))
    {
        tall = 0;
        wide = 0;
        t = 1.0f;
        s = 1.0f;
        return;
    }
    u16 idx = (u16)id;
    wide = self->m_Textures.m_pMemory[idx].m_nWide;
    tall = self->m_Textures.m_pMemory[idx].m_nTall;
    s = self->m_Textures.m_pMemory[idx].m_flS;
    t = self->m_Textures.m_pMemory[idx].m_flT;
}

// @decomp va=0x140539980 symbol=TextureDictElem_SetSubTextureRGBA status=matched name=TextureDictElem_SetSubTextureRGBA subsys=vgui_and_input
void TextureDictElem_SetSubTextureRGBA(TextureDictElem* self, int x, int y, const void* rgba, int wide, int tall, int nFormat)
{
    if (!self->m_pMat)
        return;
    ITextureMat* pTex = self->m_pTex;
    if (!pTex)
        return;
    if (!self->m_bDynamic)
        return;
    RectMat dstRect;
    dstRect.x = x;
    dstRect.y = y;
    int maxW = self->m_nTexWide - x;
    dstRect.width = (wide < maxW) ? wide : maxW;
    int maxH = self->m_nTexTall - y;
    dstRect.height = (tall < maxH) ? tall : maxH;
    RectMat srcRect;
    srcRect.x = 0;
    srcRect.y = 0;
    srcRect.width = wide;
    srcRect.height = tall;
    TextureRegen_CopySubRect(self->m_pRegen, &dstRect, rgba, &srcRect, nFormat);
    pTex->DownloadSubRect(&dstRect, 0, 0);
}

// @decomp va=0x14053fd00 symbol=MatSurface_SetDrawConfig status=matched name=MatSurface_SetDrawConfig subsys=vgui_and_input
void MatSurface_SetDrawConfig(const MatSurfaceDrawConfig* pConfig)
{
    g_MatSurfaceDrawConfig = *pConfig;
}

} // extern "C"
