#include "tier0/platform.h"
#include <cstdarg>

namespace vgui
{

typedef u32 HFont;
typedef u64 VPANEL;

struct Color
{
    u8 r;
    u8 g;
    u8 b;
    u8 a;
};

struct KeyValues
{
    u8 m_pad00[0x18];
    void* m_pValue;                    // 0x18
    u8 m_pad20[0x08];
    u8 m_iDataType;                    // 0x28
};

struct TextureInfo
{
    u8 m_pad00[0x28];
    int m_wide;                        // 0x28
    int m_tall;                        // 0x2C
};

class IKeyValuesSystemSurface
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void FreeKeyValuesMemory(void* pMem) = 0;                          // 0x10
};

class IVGuiDragDrop
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual void pad_04() = 0;
    virtual void pad_05() = 0;
    virtual void pad_06() = 0;
    virtual void pad_07() = 0;
    virtual void pad_08() = 0;
    virtual void pad_09() = 0;
    virtual bool IsRunning() = 0;                                              // 0x50
    virtual void pad_11() = 0;
    virtual void pad_12() = 0;
    virtual void pad_13() = 0;
    virtual void pad_14() = 0;
    virtual void pad_15() = 0;
    virtual void pad_16() = 0;
    virtual void pad_17() = 0;
    virtual void pad_18() = 0;
    virtual void pad_19() = 0;
    virtual void pad_20() = 0;
    virtual void pad_21() = 0;
    virtual void pad_22() = 0;
    virtual void PostMessage(void* target, KeyValues* params, void* from, float delaySeconds) = 0; // 0xB8
};

struct CSurfaceDragDropTarget
{
    void* vftable;
    u32 m_nRefCount;                   // 0x08
    u32 m_pad0C;
    KeyValues* m_pDragData;            // 0x10
};

class CWin32Surface
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual void pad_04() = 0;
    virtual void pad_05() = 0;
    virtual void pad_06() = 0;
    virtual void pad_07() = 0;
    virtual void pad_08() = 0;
    virtual void pad_09() = 0;
    virtual void pad_10() = 0;
    virtual void pad_11() = 0;
    virtual void pad_12() = 0;
    virtual void pad_13() = 0;
    virtual void pad_14() = 0;
    virtual void pad_15() = 0;
    virtual void pad_16() = 0;
    virtual void pad_17() = 0;
    virtual void pad_18() = 0;
    virtual void pad_19() = 0;
    virtual void pad_20() = 0;
    virtual void pad_21() = 0;
    virtual void pad_22() = 0;
    virtual void pad_23() = 0;
    virtual void pad_24() = 0;
    virtual void pad_25() = 0;
    virtual void pad_26() = 0;
    virtual void pad_27() = 0;
    virtual void pad_28() = 0;
    virtual void pad_29() = 0;
    virtual void pad_30() = 0;
    virtual void pad_31() = 0;
    virtual void pad_32() = 0;
    virtual void pad_33() = 0;
    virtual void pad_34() = 0;
    virtual void pad_35() = 0;
    virtual void pad_36() = 0;
    virtual void pad_37() = 0;
    virtual void pad_38() = 0;
    virtual void pad_39() = 0;
    virtual void pad_40() = 0;
    virtual void pad_41() = 0;
    virtual void pad_42() = 0;
    virtual void pad_43() = 0;
    virtual void pad_44() = 0;
    virtual void pad_45() = 0;
    virtual void pad_46() = 0;
    virtual void pad_47() = 0;
    virtual void pad_48() = 0;
    virtual void pad_49() = 0;
    virtual void pad_50() = 0;
    virtual void pad_51() = 0;
    virtual void pad_52() = 0;
    virtual void pad_53() = 0;
    virtual void pad_54() = 0;
    virtual void pad_55() = 0;
    virtual void pad_56() = 0;
    virtual void pad_57() = 0;
    virtual void pad_58() = 0;
    virtual void pad_59() = 0;
    virtual void pad_60() = 0;
    virtual void pad_61() = 0;
    virtual void pad_62() = 0;
    virtual void pad_63() = 0;
    virtual void pad_64() = 0;
    virtual void pad_65() = 0;
    virtual void pad_66() = 0;
    virtual void pad_67() = 0;
    virtual void pad_68() = 0;
    virtual void pad_69() = 0;
    virtual void pad_70() = 0;
    virtual void pad_71() = 0;
    virtual void pad_72() = 0;
    virtual void pad_73() = 0;
    virtual void pad_74() = 0;
    virtual void pad_75() = 0;
    virtual void pad_76() = 0;
    virtual void pad_77() = 0;
    virtual void pad_78() = 0;
    virtual void pad_79() = 0;
    virtual void pad_80() = 0;
    virtual void pad_81() = 0;
    virtual void pad_82() = 0;
    virtual void pad_83() = 0;
    virtual void pad_84() = 0;
    virtual void pad_85() = 0;
    virtual void pad_86() = 0;
    virtual void pad_87() = 0;
    virtual void pad_88() = 0;
    virtual void pad_89() = 0;
    virtual void pad_90() = 0;
    virtual void pad_91() = 0;
    virtual void pad_92() = 0;
    virtual void pad_93() = 0;
    virtual void GetTextSize(HFont font, const wchar_t* text, int& wide, int& tall) = 0; // 0x2F0
};

class CFont
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual void pad_04() = 0;
    virtual void GetCharABCWidths(int ch, int& a, int& b, int& c) = 0;         // 0x28

    u8 m_pad08[0x08];
    u16 m_szNameSym;                   // 0x10
};

class IFontManager
{
public:
    virtual HFont CreateFont() = 0;                                            // 0x00
    virtual void ClearAllFonts() = 0;                                          // 0x08
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual void pad_04() = 0;
    virtual void pad_05() = 0;
    virtual void pad_06() = 0;
    virtual void GetCharABCwide(HFont font, int ch, int& a, int& b, int& c) = 0; // 0x38
    virtual int GetCharacterWidth(HFont font, int ch) = 0;                     // 0x40
    virtual void pad_09() = 0;
    virtual void pad_10() = 0;
    virtual void pad_11() = 0;
    virtual int GetFontTall(HFont font) = 0;                                   // 0x60
};

class IClientPanelSurface
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual void pad_04() = 0;
    virtual void pad_05() = 0;
    virtual void pad_06() = 0;
    virtual void pad_07() = 0;
    virtual void pad_08() = 0;
    virtual void pad_09() = 0;
    virtual void pad_10() = 0;
    virtual void pad_11() = 0;
    virtual void pad_12() = 0;
    virtual void pad_13() = 0;
    virtual void pad_14() = 0;
    virtual void SetParent(VPANEL parent) = 0;                                 // 0x78
};

struct VPanelSurface
{
    u8 m_pad00[0x40];
    IClientPanelSurface* m_pClient;    // 0x40
};

class IInputSystemSurface
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual void pad_04() = 0;
    virtual void pad_05() = 0;
    virtual void pad_06() = 0;
    virtual void pad_07() = 0;
    virtual void pad_08() = 0;
    virtual void pad_09() = 0;
    virtual void pad_10() = 0;
    virtual void pad_11() = 0;
    virtual void pad_12() = 0;
    virtual void pad_13() = 0;
    virtual void pad_14() = 0;
    virtual void pad_15() = 0;
    virtual void pad_16() = 0;
    virtual void SetCursorPosition(void* callback) = 0;                        // 0x88
};

class IMaterialSystemSurface
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual void pad_04() = 0;
    virtual void pad_05() = 0;
    virtual void pad_06() = 0;
    virtual void pad_07() = 0;
    virtual void pad_08() = 0;
    virtual void pad_09() = 0;
    virtual void pad_10() = 0;
    virtual void pad_11() = 0;
    virtual void pad_12() = 0;
    virtual void pad_13() = 0;
    virtual void pad_14() = 0;
    virtual void pad_15() = 0;
    virtual void pad_16() = 0;
    virtual void pad_17() = 0;
    virtual void pad_18() = 0;
    virtual void pad_19() = 0;
    virtual void pad_20() = 0;
    virtual void pad_21() = 0;
    virtual void pad_22() = 0;
    virtual void pad_23() = 0;
    virtual void pad_24() = 0;
    virtual void pad_25() = 0;
    virtual void pad_26() = 0;
    virtual void pad_27() = 0;
    virtual void pad_28() = 0;
    virtual void pad_29() = 0;
    virtual void pad_30() = 0;
    virtual void pad_31() = 0;
    virtual void pad_32() = 0;
    virtual void pad_33() = 0;
    virtual void pad_34() = 0;
    virtual void pad_35() = 0;
    virtual void pad_36() = 0;
    virtual void pad_37() = 0;
    virtual void pad_38() = 0;
    virtual void pad_39() = 0;
    virtual void pad_40() = 0;
    virtual void pad_41() = 0;
    virtual void pad_42() = 0;
    virtual void pad_43() = 0;
    virtual void pad_44() = 0;
    virtual void pad_45() = 0;
    virtual void pad_46() = 0;
    virtual void pad_47() = 0;
    virtual void pad_48() = 0;
    virtual void pad_49() = 0;
    virtual void pad_50() = 0;
    virtual void pad_51() = 0;
    virtual void pad_52() = 0;
    virtual void pad_53() = 0;
    virtual void pad_54() = 0;
    virtual void pad_55() = 0;
    virtual void pad_56() = 0;
    virtual void pad_57() = 0;
    virtual void pad_58() = 0;
    virtual void pad_59() = 0;
    virtual void pad_60() = 0;
    virtual void pad_61() = 0;
    virtual void pad_62() = 0;
    virtual void pad_63() = 0;
    virtual void pad_64() = 0;
    virtual void pad_65() = 0;
    virtual void pad_66() = 0;
    virtual void pad_67() = 0;
    virtual void pad_68() = 0;
    virtual void pad_69() = 0;
    virtual void pad_70() = 0;
    virtual void pad_71() = 0;
    virtual void pad_72() = 0;
    virtual void pad_73() = 0;
    virtual void pad_74() = 0;
    virtual void pad_75() = 0;
    virtual void pad_76() = 0;
    virtual void pad_77() = 0;
    virtual void pad_78() = 0;
    virtual void pad_79() = 0;
    virtual void pad_80() = 0;
    virtual void pad_81() = 0;
    virtual void pad_82() = 0;
    virtual void pad_83() = 0;
    virtual void pad_84() = 0;
    virtual void pad_85() = 0;
    virtual void pad_86() = 0;
    virtual void pad_87() = 0;
    virtual void pad_88() = 0;
    virtual void pad_89() = 0;
    virtual void pad_90() = 0;
    virtual void pad_91() = 0;
    virtual void pad_92() = 0;
    virtual void pad_93() = 0;
    virtual void pad_94() = 0;
    virtual void pad_95() = 0;
    virtual void pad_96() = 0;
    virtual void pad_97() = 0;
    virtual void pad_98() = 0;
    virtual void pad_99() = 0;
    virtual void pad_100() = 0;
    virtual void pad_101() = 0;
    virtual void pad_102() = 0;
    virtual void pad_103() = 0;
    virtual void SetFullscreenViewport(int mode, int flags) = 0;               // 0x340 (slot 104)
};

struct CMatSystemSurface
{
    void* vftable;
    u8 m_pad008[0x18];
    float m_flAlphaMultiplier;         // 0x20
    u8 m_pad024[0x14];
    u8 m_DrawColor[4];                 // 0x38
    u8 m_pad03C[0x7C];
    bool m_bAllowHTMLJavaScript;       // 0xB8
    u8 m_pad0B9[0x07];
    VPanelSurface* m_pEmbeddedPanel;   // 0xC0
    u8 m_pad0C8[0x08];
    VPANEL* m_PopupList;               // 0xD0
    u8 m_pad0D8[0x10];
    int m_PopupCount;                  // 0xE8
    u8 m_pad0EC[0x10054];
    u8 m_SurfaceFlags;                 // 0x10140 (bit 2: cursor always visible)
};

} // namespace vgui

extern "C"
{
extern u8 g_VGuiDragDrop[];
extern u8 g_KeyValuesSystemSurface[];
extern u8 g_FontManager[];
extern u8 g_MatSystemSurfaceDeps[];
extern void* g_pMatSystemSurfaceInst;
extern vgui::IMaterialSystemSurface* g_pMatSysForSurface;
extern vgui::IInputSystemSurface* g_pInputSysForSurface;

extern void KeyValues_DestroySurface(vgui::KeyValues* kv);
extern vgui::KeyValues* KeyValues_FindKeySurface(vgui::KeyValues* kv, const char* keyName, bool bCreate);
extern vgui::TextureInfo* CWin32Surface_FindTexture(vgui::CWin32Surface* self, int id);
extern int CMatSystemSurface_DrawColoredTextInternal(void* self, vgui::HFont font, int x, int y, int r, int g, int b, int a, int unk, float unk2, const char* fmt, va_list args);
extern void CMatSystemSurface_CursorCallback();
}

// @decomp va=0x140513240 symbol=CSurfaceDragDropTarget_Drop status=cleaned name=CSurfaceDragDropTarget::Drop subsys=vgui_and_input
extern "C" DECOMP_NOINLINE s32 CSurfaceDragDropTarget_Drop(vgui::CSurfaceDragDropTarget* self, void* pDataObj, u32 grfKeyState, u64 pt, u32* pdwEffect)
{
    (void)pDataObj;
    (void)grfKeyState;
    (void)pt;
    *pdwEffect = 0;
    if (self->m_pDragData && reinterpret_cast<vgui::IVGuiDragDrop*>(g_VGuiDragDrop)->IsRunning())
    {
        vgui::KeyValues* acceptKey = KeyValues_FindKeySurface(self->m_pDragData, "AcceptPanel", false);
        if (acceptKey && acceptKey->m_iDataType == 4)
        {
            void* acceptPanel = acceptKey->m_pValue;
            if (acceptPanel && self->m_pDragData)
            {
                reinterpret_cast<vgui::IVGuiDragDrop*>(g_VGuiDragDrop)->PostMessage(acceptPanel, self->m_pDragData, nullptr, 0.0f);
                self->m_pDragData = nullptr;
            }
        }
        vgui::KeyValues* remaining = self->m_pDragData;
        if (remaining)
        {
            KeyValues_DestroySurface(remaining);
            reinterpret_cast<vgui::IKeyValuesSystemSurface*>(g_KeyValuesSystemSurface)->FreeKeyValuesMemory(remaining);
        }
        self->m_pDragData = nullptr;
    }
    return 0;
}

// @decomp va=0x140516350 symbol=CWin32Surface_DrawGetTextureSize status=cleaned name=CWin32Surface::DrawGetTextureSize subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CWin32Surface_DrawGetTextureSize(vgui::CWin32Surface* self, int id, int& wide, int& tall)
{
    vgui::TextureInfo* tex = CWin32Surface_FindTexture(self, id);
    if (tex)
    {
        wide = tex->m_wide;
        tall = tex->m_tall;
    }
}

// @decomp va=0x1405187b0 symbol=CWin32Surface_GetGlyphSpacingRui status=cleaned name=CWin32Surface::GetGlyphSpacingRui subsys=vgui_and_input
extern "C" DECOMP_NOINLINE float CWin32Surface_GetGlyphSpacingRui(vgui::CWin32Surface* self, vgui::HFont font, int unused, wchar_t ch)
{
    (void)unused;
    wchar_t text[2];
    text[0] = ch;
    text[1] = 0;
    int wide, tall;
    self->GetTextSize(font, text, wide, tall);
    return (float)wide;
}

// @decomp va=0x140535340 symbol=CFont_IsValid status=cleaned name=CFont::IsValid subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool CFont_IsValid(vgui::CFont* self)
{
    return self->m_szNameSym != 0xFFFF;
}

// @decomp va=0x140531530 symbol=CFont_GetKernedCharWidth status=cleaned name=CFont::GetKernedCharWidth subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CFont_GetKernedCharWidth(vgui::CFont* self, wchar_t ch, wchar_t chBefore, wchar_t chAfter, float& wide, float& abcA, float& abcC)
{
    (void)chBefore;
    (void)chAfter;
    int a, b, c;
    self->GetCharABCWidths(ch, a, b, c);
    wide = (float)(a + b + c);
    abcA = (float)a;
    abcC = (float)c;
}

// @decomp va=0x140547900 symbol=CMatSystemSurface_DrawColoredText_140547900 status=cleaned name=CMatSystemSurface__DrawColoredText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int CMatSystemSurface_DrawColoredText_140547900(void* self, vgui::HFont font, int x, int y, int r, int g, int b, int a, int unk, const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    int res = CMatSystemSurface_DrawColoredTextInternal(self, font, x, y, r, g, b, a, unk, 0.0f, fmt, args);
    va_end(args);
    return res;
}

// @decomp va=0x14053cb60 symbol=CMatSystemSurface_GetPopupCount status=cleaned name=CMatSystemSurface::GetPopupCount subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int CMatSystemSurface_GetPopupCount(vgui::CMatSystemSurface* self)
{
    return self->m_PopupCount;
}

// @decomp va=0x14053e620 symbol=CMatSystemSurface_SetAllowHTMLJavaScript status=cleaned name=CMatSystemSurface::SetAllowHTMLJavaScript subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CMatSystemSurface_SetAllowHTMLJavaScript(vgui::CMatSystemSurface* self, bool allow)
{
    self->m_bAllowHTMLJavaScript = allow;
}

// @decomp va=0x14053d880 symbol=CMatSystemSurface_GetDependencies status=cleaned name=CMatSystemSurface::GetDependencies subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* CMatSystemSurface_GetDependencies(vgui::CMatSystemSurface* self)
{
    (void)self;
    return g_MatSystemSurfaceDeps;
}

// @decomp va=0x14053e590 symbol=CMatSystemSurface_GetEmbeddedPanel status=cleaned name=CMatSystemSurface::GetEmbeddedPanel subsys=vgui_and_input
extern "C" DECOMP_NOINLINE vgui::VPanelSurface* CMatSystemSurface_GetEmbeddedPanel(vgui::CMatSystemSurface* self)
{
    return self->m_pEmbeddedPanel;
}

// @decomp va=0x14053e610 symbol=CMatSystemSurface_GetAllowHTMLJavaScript status=cleaned name=CMatSystemSurface::GetAllowHTMLJavaScript subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool CMatSystemSurface_GetAllowHTMLJavaScript(vgui::CMatSystemSurface* self)
{
    return self->m_bAllowHTMLJavaScript;
}

// @decomp va=0x14053d7c0 symbol=CMatSystemSurface_Disconnect status=cleaned name=CMatSystemSurface::Disconnect subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CMatSystemSurface_Disconnect(vgui::CMatSystemSurface* self)
{
    (void)self;
    g_pMatSystemSurfaceInst = nullptr;
}

// @decomp va=0x14053cb50 symbol=CMatSystemSurface_GetPopup status=cleaned name=CMatSystemSurface::GetPopup subsys=vgui_and_input
extern "C" DECOMP_NOINLINE vgui::VPANEL CMatSystemSurface_GetPopup(vgui::CMatSystemSurface* self, int index)
{
    return self->m_PopupList[index];
}

// @decomp va=0x14053e630 symbol=CMatSystemSurface_SetCursorAlwaysVisible status=cleaned name=CMatSystemSurface::SetCursorAlwaysVisible subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CMatSystemSurface_SetCursorAlwaysVisible(vgui::CMatSystemSurface* self, bool visible)
{
    self->m_SurfaceFlags = (u8)((self->m_SurfaceFlags & ~4) | ((u8)visible << 2));
}

// @decomp va=0x140541ee0 symbol=CMatSystemSurface_CreateFont status=cleaned name=CMatSystemSurface::CreateFont subsys=vgui_and_input
extern "C" DECOMP_NOINLINE vgui::HFont CMatSystemSurface_CreateFont(vgui::CMatSystemSurface* self)
{
    (void)self;
    return reinterpret_cast<vgui::IFontManager*>(g_FontManager)->CreateFont();
}

// @decomp va=0x140541f00 symbol=CMatSystemSurface_ClearTemporaryFontCache status=cleaned name=CMatSystemSurface::ClearTemporaryFontCache subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CMatSystemSurface_ClearTemporaryFontCache(vgui::CMatSystemSurface* self)
{
    (void)self;
    reinterpret_cast<vgui::IFontManager*>(g_FontManager)->ClearAllFonts();
}

// @decomp va=0x140541fd0 symbol=CMatSystemSurface_GetFontTall status=cleaned name=CMatSystemSurface::GetFontTall subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int CMatSystemSurface_GetFontTall(vgui::CMatSystemSurface* self, vgui::HFont font)
{
    (void)self;
    return reinterpret_cast<vgui::IFontManager*>(g_FontManager)->GetFontTall(font);
}

// @decomp va=0x140542100 symbol=CMatSystemSurface_GetCharacterWidth status=cleaned name=CMatSystemSurface::GetCharacterWidth subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int CMatSystemSurface_GetCharacterWidth(vgui::CMatSystemSurface* self, vgui::HFont font, int ch)
{
    (void)self;
    return reinterpret_cast<vgui::IFontManager*>(g_FontManager)->GetCharacterWidth(font, ch);
}

// @decomp va=0x14053e570 symbol=CMatSystemSurface_SetEmbeddedPanel status=cleaned name=CMatSystemSurface::SetEmbeddedPanel subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CMatSystemSurface_SetEmbeddedPanel(vgui::CMatSystemSurface* self, vgui::VPanelSurface* pEmbeddedPanel)
{
    self->m_pEmbeddedPanel = pEmbeddedPanel;
    pEmbeddedPanel->m_pClient->SetParent(0);
}

// @decomp va=0x140541f20 symbol=CMatSystemSurface_SetFullscreenViewport status=cleaned name=CMatSystemSurface::vfunc_26 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CMatSystemSurface_SetFullscreenViewport(vgui::CMatSystemSurface* self, int mode)
{
    (void)self;
    g_pMatSysForSurface->SetFullscreenViewport(mode, 0);
}

// @decomp va=0x14053f600 symbol=CMatSystemSurface_DrawGetColor status=cleaned name=CMatSystemSurface::DrawGetColor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE vgui::Color* CMatSystemSurface_DrawGetColor(vgui::CMatSystemSurface* self, vgui::Color* out)
{
    out->r = self->m_DrawColor[0];
    out->g = self->m_DrawColor[1];
    out->b = self->m_DrawColor[2];
    out->a = self->m_DrawColor[3];
    return out;
}

// @decomp va=0x14053f5a0 symbol=CMatSystemSurface_DrawSetColor status=cleaned name=CMatSystemSurface::DrawSetColor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CMatSystemSurface_DrawSetColor(vgui::CMatSystemSurface* self, int r, int g, int b, int a)
{
    self->m_DrawColor[0] = (u8)r;
    self->m_DrawColor[1] = (u8)g;
    self->m_DrawColor[2] = (u8)b;
    self->m_DrawColor[3] = (u8)(int)((float)a * self->m_flAlphaMultiplier);
}

// @decomp va=0x14053f220 symbol=CMatSystemSurface_RunFrame status=cleaned name=CMatSystemSurface::RunFrame subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CMatSystemSurface_RunFrame(vgui::CMatSystemSurface* self)
{
    if (!(self->m_SurfaceFlags & 4))
    {
        g_pInputSysForSurface->SetCursorPosition((void*)&CMatSystemSurface_CursorCallback);
    }
}
