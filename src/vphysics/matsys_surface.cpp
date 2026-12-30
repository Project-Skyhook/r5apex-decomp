// VGUI Material System Surface and MemoryBitmap helpers (physics module range)

#include "tier0/platform.h"
#include <cstdarg>

// ---------------------------------------------------------------------------
// External runtime / engine interfaces & symbols
// ---------------------------------------------------------------------------

class IMatsysSurfaceVTable
{
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot30() = 0;
    virtual void Slot31() = 0;
    virtual void Slot32() = 0;
    virtual void Slot33() = 0;
    virtual void Slot34() = 0;
    virtual void Slot35() = 0;
    virtual void Slot36() = 0;
    virtual void Slot37() = 0;
    virtual void Slot38() = 0;
    virtual void Slot39() = 0;
    virtual void Slot40() = 0;
    virtual void Slot41() = 0;
    virtual void Slot42() = 0;
    virtual void Slot43() = 0;
    virtual void Slot44() = 0;
    virtual void Slot45() = 0;
    virtual void Slot46() = 0;
    virtual void Slot47() = 0;
    virtual void Slot48() = 0;
    virtual void Slot49() = 0;
    virtual void Slot50() = 0;
    virtual void Slot51() = 0;
    virtual void Slot52() = 0;
    virtual void Slot53() = 0;
    virtual void Slot54() = 0;
    virtual void Slot55() = 0;
    virtual void Slot56() = 0;
    virtual void GetScreenSize(s32& wide, s32& tall) = 0;
};

class IInputSystem
{
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void SetCursorVisible(void* hwnd, void* cursor) = 0;
    virtual void GetCursorPos(void* hwnd) = 0;
    virtual void SetCursorPos(void* hwnd, s32 x, s32 y) = 0;
};

class IEngineVGui
{
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot30() = 0;
    virtual void Slot31() = 0;
    virtual void Slot32() = 0;
    virtual void Slot33() = 0;
    virtual void Slot34() = 0;
    virtual void Slot35() = 0;
    virtual void GetModalSubTree(void) = 0;
};

class IVGuiInput
{
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void SetModalPanel(void* panel, bool bFlag) = 0;
    virtual void OnFocusEnable() = 0;
    virtual void OnFocusDisable() = 0;
    virtual void Slot33() = 0;
    virtual void Slot34() = 0;
    virtual void Slot35() = 0;
    virtual void Slot36() = 0;
    virtual void Slot37() = 0;
    virtual void Slot38() = 0;
    virtual void Slot39() = 0;
    virtual void UpdateFocus() = 0;
    virtual void Slot41() = 0;
    virtual void Slot42() = 0;
    virtual bool IsPanelActive(void* panel) = 0;
    virtual void Slot44() = 0;
    virtual void Slot45() = 0;
    virtual void Slot46() = 0;
    virtual void Slot47() = 0;
    virtual void Slot48() = 0;
    virtual void Slot49() = 0;
    virtual void Slot50() = 0;
    virtual void Slot51() = 0;
    virtual void Slot52() = 0;
    virtual void Slot53() = 0;
    virtual void Slot54() = 0;
    virtual void Slot55() = 0;
    virtual void Slot56() = 0;
    virtual void Slot57() = 0;
    virtual void Slot58() = 0;
    virtual void Slot59() = 0;
    virtual void Slot60() = 0;
    virtual void Slot61() = 0;
    virtual void Slot62() = 0;
    virtual void Slot63() = 0;
    virtual void Slot64() = 0;
    virtual void Slot65() = 0;
    virtual void Slot66() = 0;
    virtual void Slot67() = 0;
    virtual void Slot68() = 0;
    virtual void Slot69() = 0;
    virtual void Slot70() = 0;
    virtual void Slot71() = 0;
    virtual void Slot72() = 0;
    virtual void Slot73() = 0;
    virtual void Slot74() = 0;
    virtual void Slot75() = 0;
    virtual s64 GetAppModalSurface() = 0;
    virtual void SetPanelTopMost(void* panel, s32 bState) = 0;
};

class IFontManagerVTable
{
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void ClearFontState(s32 fontId) = 0;
};

class ITextureRef
{
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Reload() = 0;
};

class ITextureDictVTable
{
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Reset() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual ITextureRef* GetTexture(s32 id) = 0;
    virtual void GetTextureSize(s32 id, s32* wide, s32* tall) = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void SetTextureRGBA(s32 id, const u8* rgba, s32 wide, s32 tall, s32 format, s32 flags) = 0;
    virtual void Slot12() = 0;
    virtual void DeleteTextureByID(s32 id) = 0;
    virtual void Slot14() = 0;
    virtual void DrawSetTextureRGBA(s32 id, const u8* rgba, s32 wide, s32 tall) = 0;
};

struct PaintStackEntry
{
    u8 _pad00[0x10];
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
};

struct CMatSystemSurface
{
    void** vftable;
    u8 _pad08[0x18];
    f32 m_flAlphaMultiplier;
    u8 _pad24[0x8C];
    bool m_bIn3DPaintMode;
    u8 _padB1[0x03];
    s32 m_nPaintDepth;
    u8 _padB8[0x38];
    PaintStackEntry* m_pPaintStack;
    u8 _padF8[0x10];
    s32 m_nPaintStackCount;
    u8 _pad10C[0x08];
    s32 m_nCursorState;
    void* m_hWnd;
    bool m_bCursorLocked;
    u8 _pad121[0x03];
    s32 m_nCurrentFont;
    u8 _pad128[0x10018];
    u8 m_nSurfaceFlags_0 : 7;
    u8 m_bFocusEnabled : 1;
    u8 _pad10141[0x0F];
    void* m_pViewportStack[8];
    s32 m_nViewportStackCount;
    u32 _pad10194;
    void (__fastcall* m_pfnPlaySound)(const char* fileName);
    s32 m_nClipRect[4];
    u8 _pad101B0[0xD0];
    bool m_bForcedScreenSize;
    u8 _pad10281[0x03];
    s32 m_nForcedWide;
    s32 m_nForcedTall;
    bool m_bForcedOffset;
    u8 _pad1028D[0x03];
    s32 m_nForcedOffsetX;
    s32 m_nForcedOffsetY;
};

struct CMemoryBitmap
{
    void** vftable;
    u8 _pad08;
    bool m_bValid;
    u8 _pad0A[0x22];
    s32 m_nTextureId;
};

extern "C" {
    IMatsysSurfaceVTable* g_pMaterialSystem;
    IInputSystem* g_pInputSystem;
    extern IVGuiInput* g_FocusInputSystem_14D40B380;
    extern IVGuiInput* g_FocusPanel_14D40B358;
    IEngineVGui* g_pEngineVGui;
    IFontManagerVTable* g_pFontManager;
    extern u8 g_FontStorage_1641E62C0[];
    extern u8 g_TextureDictionary_141F0B080[];

    void Surface_Error(const char* msg);
    void CMatSystemSurface_SetRenderTarget(CMatSystemSurface* self, const char* rtName);
    void CMatSystemSurface_FreeFonts(CMatSystemSurface* self);
    void TextureDict_Shutdown(void* dict);
    void CMatSystemSurface_ApplyPanelFocus(CMatSystemSurface* self, void* panel);
    s32 CMatSystemSurface_DrawColoredTextV(CMatSystemSurface* self, u64 font, s32 x, s32 y, s32 r, s32 g, s32 b, s32 a, const char* fmt, va_list args);
}

// ---------------------------------------------------------------------------
// CMatSystemSurface methods
// ---------------------------------------------------------------------------

// @decomp va=0x140544a70 symbol=CMatSystemSurface_PopPaintDepth status=cleaned name=CMatSystemSurface::vfunc_50 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_PopPaintDepth(CMatSystemSurface* self)
{
    if (self->m_nPaintDepth > 0)
    {
        self->m_nPaintDepth--;
    }
}

// @decomp va=0x1405458c0 symbol=CMatSystemSurface_GetScreenSize status=cleaned name=CMatSystemSurface::vfunc_53 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_GetScreenSize(CMatSystemSurface* self, s32* wide, s32* tall)
{
    if (self->m_bForcedScreenSize)
    {
        *wide = self->m_nForcedWide;
        *tall = self->m_nForcedTall;
        return;
    }
    g_pMaterialSystem->GetScreenSize(*wide, *tall);
}

// @decomp va=0x1405459a0 symbol=CMatSystemSurface_ForceScreenSizeOverride status=cleaned name=CMatSystemSurface::vfunc_167 subsys=physics
extern "C" DECOMP_NOINLINE bool CMatSystemSurface_ForceScreenSizeOverride(CMatSystemSurface* self, bool bState, s32 wide, s32 tall)
{
    bool prev = self->m_bForcedScreenSize;
    self->m_bForcedScreenSize = bState;
    self->m_nForcedWide = wide;
    self->m_nForcedTall = tall;
    return prev;
}

// @decomp va=0x1405459c0 symbol=CMatSystemSurface_ForceScreenPosOffset status=cleaned name=CMatSystemSurface::vfunc_168 subsys=physics
extern "C" DECOMP_NOINLINE bool CMatSystemSurface_ForceScreenPosOffset(CMatSystemSurface* self, bool bState, s32 x, s32 y)
{
    bool prev = self->m_bForcedOffset;
    self->m_bForcedOffset = bState;
    self->m_nForcedOffsetX = x;
    self->m_nForcedOffsetY = y;
    return prev;
}

// @decomp va=0x1405459e0 symbol=CMatSystemSurface_OffsetAbsPos status=cleaned name=CMatSystemSurface::vfunc_169 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_OffsetAbsPos(CMatSystemSurface* self, s32* x, s32* y)
{
    if (self->m_bForcedOffset)
    {
        *x += self->m_nForcedOffsetX;
        *y += self->m_nForcedOffsetY;
    }
}

// @decomp va=0x140545bc0 symbol=CMatSystemSurface_Shutdown status=cleaned name=CMatSystemSurface::vfunc_20 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_Shutdown(CMatSystemSurface* self)
{
    CMatSystemSurface_FreeFonts(self);
    self->m_nCurrentFont = -1;
    TextureDict_Shutdown(g_FontStorage_1641E62C0);
    g_pFontManager->ClearFontState(-1);
}

// @decomp va=0x140545ca0 symbol=CMatSystemSurface_SetClipRect status=cleaned name=CMatSystemSurface::vfunc_132 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_SetClipRect(CMatSystemSurface* self, s32 x0, s32 y0, s32 x1, s32 y1)
{
    self->m_nClipRect[3] = y1;
    self->m_nClipRect[0] = x0;
    self->m_nClipRect[1] = y0;
    self->m_nClipRect[2] = x1;
}

// @decomp va=0x140545cc0 symbol=CMatSystemSurface_UpdatePanelFocus status=cleaned name=CMatSystemSurface::vfunc_55 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_UpdatePanelFocus(CMatSystemSurface* self, void* panel)
{
    g_FocusPanel_14D40B358->UpdateFocus();
    if (g_FocusPanel_14D40B358->IsPanelActive(panel))
    {
        CMatSystemSurface_ApplyPanelFocus(self, panel);
    }
}

// @decomp va=0x140545d10 symbol=CMatSystemSurface_SetPanelTopMost status=cleaned name=CMatSystemSurface::vfunc_58 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_SetPanelTopMost(CMatSystemSurface* self, void* panel, bool bState)
{
    (void)self;
    if (bState)
    {
        g_FocusPanel_14D40B358->SetPanelTopMost(panel, 1);
        g_FocusPanel_14D40B358->SetModalPanel(panel, false);
    }
    else
    {
        g_FocusPanel_14D40B358->SetPanelTopMost(panel, 0);
    }
}

// @decomp va=0x140545d60 symbol=CMatSystemSurface_IsWithin status=cleaned name=CMatSystemSurface::vfunc_60 subsys=physics
extern "C" DECOMP_NOINLINE bool CMatSystemSurface_IsWithin(CMatSystemSurface* self)
{
    (void)self;
    return g_FocusPanel_14D40B358->GetAppModalSurface() == 1;
}

// @decomp va=0x1405460a0 symbol=CMatSystemSurface_PlaySound status=cleaned name=CMatSystemSurface::vfunc_103 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_PlaySound(CMatSystemSurface* self, const char* fileName)
{
    if (self->m_pfnPlaySound)
    {
        self->m_pfnPlaySound(fileName);
    }
}

// @decomp va=0x1405461b0 symbol=CMatSystemSurface_GetCursorPos status=cleaned name=CMatSystemSurface::vfunc_115 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_GetCursorPos(CMatSystemSurface* self)
{
    g_pInputSystem->GetCursorPos(self->m_hWnd);
}

// @decomp va=0x1405468d0 symbol=CMatSystemSurface_PushViewport status=cleaned name=CMatSystemSurface::vfunc_114 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_PushViewport(CMatSystemSurface* self, void* vp)
{
    if (self->m_nViewportStackCount >= 8)
    {
        Surface_Error("Too many panels being set above blur effect. Consider adding a parent panel instead.\n");
        return;
    }
    self->m_pViewportStack[self->m_nViewportStackCount++] = vp;
}

// @decomp va=0x140547540 symbol=CMatSystemSurface_DrawColoredText status=cleaned name=CMatSystemSurface::DrawColoredText subsys=physics
extern "C" DECOMP_NOINLINE s32 CMatSystemSurface_DrawColoredText(CMatSystemSurface* self, u64 font, s32 x, s32 y, s32 r, s32 g, s32 b, s32 a, const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    s32 ret = CMatSystemSurface_DrawColoredTextV(self, font, x, y, r, g, b, a, fmt, args);
    va_end(args);
    return ret;
}

// @decomp va=0x140548510 symbol=CMatSystemSurface_SetFocusEnabled status=cleaned name=CMatSystemSurface::vfunc_149 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_SetFocusEnabled(CMatSystemSurface* self, bool bEnable)
{
    if (static_cast<bool>(self->m_bFocusEnabled) != bEnable)
    {
        if (bEnable)
        {
            g_FocusInputSystem_14D40B380->OnFocusEnable();
        }
        else
        {
            g_FocusInputSystem_14D40B380->OnFocusDisable();
        }
        self->m_bFocusEnabled = bEnable ? 1 : 0;
    }
}

// @decomp va=0x140548890 symbol=CMatSystemSurface_ResetTextureDict status=cleaned name=CMatSystemSurface::vfunc_47 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_ResetTextureDict(CMatSystemSurface* self)
{
    (void)self;
    reinterpret_cast<ITextureDictVTable*>(g_TextureDictionary_141F0B080)->Reset();
}

// @decomp va=0x140548e80 symbol=CMatSystemSurface_GetModalSubTree status=cleaned name=CMatSystemSurface::vfunc_122 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_GetModalSubTree(CMatSystemSurface* self)
{
    (void)self;
    g_pEngineVGui->GetModalSubTree();
}

// @decomp va=0x140548ea0 symbol=CMatSystemSurface_SetCursorPos status=cleaned name=CMatSystemSurface::vfunc_123 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_SetCursorPos(CMatSystemSurface* self, s32 x, s32 y)
{
    g_pInputSystem->SetCursorPos(self->m_hWnd, x, y);
}

// @decomp va=0x1405497a0 symbol=CMatSystemSurface_ResetRenderTarget status=cleaned name=CMatSystemSurface::vfunc_208 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_ResetRenderTarget(CMatSystemSurface* self)
{
    self->m_bIn3DPaintMode = false;
    CMatSystemSurface_SetRenderTarget(self, "_rt_FullFrameFB");
}

// @decomp va=0x14054cc20 symbol=MemoryBitmap_GetSize status=cleaned name=vgui::MemoryBitmap::vfunc_3 subsys=physics
extern "C" DECOMP_NOINLINE void MemoryBitmap_GetSize(CMemoryBitmap* self, s32* wide, s32* tall)
{
    *wide = 0;
    *tall = 0;
    if (self->m_bValid)
    {
        reinterpret_cast<ITextureDictVTable*>(g_TextureDictionary_141F0B080)->GetTextureSize(self->m_nTextureId, wide, tall);
    }
}
