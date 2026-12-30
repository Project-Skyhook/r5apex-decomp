#include "tier0/platform.h"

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

struct IntRect
{
    int x0;
    int y0;
    int x1;
    int y1;
};

struct PointW32
{
    int x;
    int y;
};

struct RectW32
{
    int left;
    int top;
    int right;
    int bottom;
};

struct TextureInfoW32
{
    u8 m_pad00[0x40];
    const char* m_pszFilename;         // 0x40
};

struct SurfacePlat
{
    void* hwnd;                        // 0x00
    void* hdc;                         // 0x08
    u8 m_pad10[0x18];                  // 0x10..0x27
    void* hbm;                         // 0x28
};

class IFontImpl
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual void pad_04() = 0;
    virtual void pad_05() = 0;
    virtual void pad_06() = 0;
    virtual int GetHeight() = 0;                                               // 0x38
    virtual int GetAscent() = 0;                                               // 0x40
    virtual void pad_09() = 0;
    virtual void pad_10() = 0;
    virtual u32 GetFlags() = 0;                                                // 0x58
};

struct FontRangeEntry
{
    u64 m_pad00;
    IFontImpl* m_pFont;                // 0x08
};

struct FontTableEntry
{
    FontRangeEntry* m_pRanges;         // 0x00
    u8 m_pad08[0x10];                  // 0x08..0x17
    int m_nRangeCount;                 // 0x18
    u8 m_pad1C[0x08];                  // 0x1C..0x23
    int m_nFallbackHeight;             // 0x24
    u8 m_pad28[0x08];                  // 0x28..0x2F
};                                     // sizeof == 0x30

class IClientPanelW32
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual void PaintTraverse(bool forceRepaint, bool allowForce, bool b3) = 0; // 0x20
};

class IVPanelW32
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual SurfacePlat* Plat() = 0;                                           // 0x10
    virtual void pad_03() = 0;
    virtual void pad_04() = 0;
    virtual void pad_05() = 0;
    virtual bool IsPopup() = 0;                                                // 0x30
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
    virtual bool IsVisible() = 0;                                              // 0x130
    virtual void pad_39() = 0;
    virtual void pad_40() = 0;
    virtual void pad_41() = 0;
    virtual void pad_42() = 0;
    virtual void pad_43() = 0;
    virtual void pad_44() = 0;
    virtual IVPanelW32* GetParent() = 0;                                       // 0x168

    u8 m_pad008[0x38];
    IClientPanelW32* m_pClient;        // 0x40
};

class IFileSystemW32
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
    virtual const char* RelativePathToFullPath(const char* fileName, const char* pathID, char* localPath, int localPathBufferSize) = 0; // 0x130
    virtual void pad_39() = 0;
    virtual void pad_40() = 0;
    virtual void pad_41() = 0;
    virtual void pad_42() = 0;
    virtual void pad_43() = 0;
    virtual void pad_44() = 0;
    virtual void pad_45() = 0;
    virtual void pad_46() = 0;
    virtual void pad_47() = 0;
    virtual void GetLocalCopy(const char* fileName) = 0;                       // 0x180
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
    virtual void DrawSetColorRGBA(int r, int g, int b, int a) = 0;             // 0x70
    virtual void pad_15() = 0;
    virtual void DrawFilledRect(int x0, int y0, int x1, int y1) = 0;           // 0x80
    virtual void pad_17() = 0;
    virtual void pad_18() = 0;
    virtual void pad_19() = 0;
    virtual void pad_20() = 0;
    virtual void pad_21() = 0;
    virtual void pad_22() = 0;
    virtual void pad_23() = 0;
    virtual void pad_24() = 0;
    virtual void DrawSetTextColorRGBA(int r, int g, int b, int a) = 0;         // 0xC8
    virtual void pad_26() = 0;
    virtual void pad_27() = 0;
    virtual void pad_28() = 0;
    virtual void pad_29() = 0;
    virtual void DrawPrintText(const wchar_t* text, intp textLen) = 0;         // 0xF0
    virtual void pad_31() = 0;
    virtual void pad_32() = 0;
    virtual void pad_33() = 0;
    virtual void pad_34() = 0;
    virtual void DrawUnicodeChar(wchar_t wch) = 0;                             // 0x118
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
    virtual void pad_104() = 0;
    virtual void pad_105() = 0;
    virtual void pad_106() = 0;
    virtual void pad_107() = 0;
    virtual void pad_108() = 0;
    virtual void pad_109() = 0;
    virtual void pad_110() = 0;
    virtual void pad_111() = 0;
    virtual void pad_112() = 0;
    virtual void pad_113() = 0;
    virtual void pad_114() = 0;
    virtual void pad_115() = 0;
    virtual void pad_116() = 0;
    virtual void pad_117() = 0;
    virtual void pad_118() = 0;
    virtual void pad_119() = 0;
    virtual void pad_120() = 0;
    virtual void pad_121() = 0;
    virtual void pad_122() = 0;
    virtual void pad_123() = 0;
    virtual void pad_124() = 0;
    virtual void pad_125() = 0;
    virtual void pad_126() = 0;
    virtual void pad_127() = 0;
    virtual void pad_128() = 0;
    virtual void pad_129() = 0;
    virtual void pad_130() = 0;
    virtual void pad_131() = 0;
    virtual void pad_132() = 0;
    virtual void pad_133() = 0;
    virtual void pad_134() = 0;
    virtual void pad_135() = 0;
    virtual void pad_136() = 0;
    virtual void pad_137() = 0;
    virtual void pad_138() = 0;
    virtual void pad_139() = 0;
    virtual void pad_140() = 0;
    virtual void pad_141() = 0;
    virtual void pad_142() = 0;
    virtual void pad_143() = 0;
    virtual void pad_144() = 0;
    virtual void pad_145() = 0;
    virtual void pad_146() = 0;
    virtual void DrawSetTextureFileEx(int id, const char* filename, int hardwareFilter, bool forceReload, bool bMipmap) = 0; // 0x498
    virtual void pad_148() = 0;
    virtual void pad_149() = 0;
    virtual void pad_150() = 0;
    virtual void pad_151() = 0;
    virtual void pad_152() = 0;
    virtual void pad_153() = 0;
    virtual void pad_154() = 0;
    virtual void pad_155() = 0;
    virtual void pad_156() = 0;
    virtual void pad_157() = 0;
    virtual void pad_158() = 0;
    virtual void pad_159() = 0;
    virtual void pad_160() = 0;
    virtual void pad_161() = 0;
    virtual void pad_162() = 0;
    virtual void pad_163() = 0;
    virtual void pad_164() = 0;
    virtual void pad_165() = 0;
    virtual void pad_166() = 0;
    virtual void pad_167() = 0;
    virtual void pad_168() = 0;
    virtual void pad_169() = 0;
    virtual void pad_170() = 0;
    virtual void pad_171() = 0;
    virtual void pad_172() = 0;
    virtual void pad_173() = 0;
    virtual void pad_174() = 0;
    virtual void pad_175() = 0;
    virtual void pad_176() = 0;
    virtual void pad_177() = 0;
    virtual void pad_178() = 0;
    virtual void pad_179() = 0;
    virtual void pad_180() = 0;
    virtual void pad_181() = 0;
    virtual void pad_182() = 0;
    virtual void pad_183() = 0;
    virtual void pad_184() = 0;
    virtual void pad_185() = 0;
    virtual void pad_186() = 0;
    virtual void pad_187() = 0;
    virtual void pad_188() = 0;
    virtual void PushMakeCurrent(IVPanelW32* panel) = 0;                       // 0x5E8

    u8 m_pad008[0x40];                 // 0x008..0x047
    IVPanelW32* m_pEmbeddedPanel;      // 0x048
    u8 m_pad050[0x08];                 // 0x050..0x057
    IVPanelW32* m_pCurrentPanel;       // 0x058
    u8 m_pad060[0x104];                // 0x060..0x163
    int m_nTextPosX;                   // 0x164
    int m_nTextPosY;                   // 0x168
    u32 m_pad16C;                      // 0x16C
    TextureInfoW32* m_pCurrentTexture; // 0x170
    u8 m_pad178[0x3C];                 // 0x178..0x1B3
    bool m_bOverrideScreenSize;        // 0x1B4
    u8 m_pad1B5[3];                    // 0x1B5..0x1B7
    int m_nOverrideWide;               // 0x1B8
    int m_nOverrideTall;               // 0x1BC
    bool m_bHasScreenOffset;           // 0x1C0
    u8 m_pad1C1[3];                    // 0x1C1..0x1C3
    int m_nScreenOffsetX;              // 0x1C4
    int m_nScreenOffsetY;              // 0x1C8
};

extern "C"
{
extern int g_nNextTextureID;
extern FontTableEntry* g_pFontTable;
extern char g_szSurfaceLanguage[64];
extern IFileSystemW32* g_pFileSystemW32;

extern TextureInfoW32* CWin32Surface_FindTextureByID(CWin32Surface* self, int id);
extern void CWin32Surface_SetDrawTextColorInternal(CWin32Surface* self, Color col);
extern void CWin32Surface_AddPopupToList(CWin32Surface* self, IVPanelW32* panel);
extern void CWin32Surface_ConfigurePopupWindow(CWin32Surface* self, IVPanelW32* panel);
extern void CWin32Surface_ShowPopupWindow(CWin32Surface* self, IVPanelW32* panel);
extern char* strncpy_w32(char* dst, const char* src, size_t count);
extern int MonitorEnumProcW32(void* hMonitor, void* hdcMonitor, RectW32* lprcMonitor, intp dwData);

__declspec(dllimport) int __stdcall SetForegroundWindow(void* hwnd);
__declspec(dllimport) u32 __stdcall SetDCBrushColor(void* hdc, u32 color);
__declspec(dllimport) u32 __stdcall GetDCBrushColor(void* hdc);
__declspec(dllimport) u32 __stdcall SetTextColor(void* hdc, u32 color);
__declspec(dllimport) int __stdcall IsIconic(void* hwnd);
__declspec(dllimport) int __stdcall Polyline(void* hdc, const PointW32* apt, int cpt);
__declspec(dllimport) int __stdcall FlashWindow(void* hwnd, int bInvert);
__declspec(dllimport) int __stdcall SetDIBColorTable(void* hdc, u32 iStart, u32 cEntries, const void* prgbq);
__declspec(dllimport) int __stdcall ShowWindow(void* hwnd, int nCmdShow);
__declspec(dllimport) int __stdcall MoveToEx(void* hdc, int x, int y, PointW32* lppt);
__declspec(dllimport) int __stdcall PlaySoundA(const char* pszSound, void* hmod, u32 fdwSound);
__declspec(dllimport) int __stdcall GdiGradientFill(void* hdc, void* pVertex, u32 nVertex, void* pMesh, u32 nMesh, u32 ulMode);
__declspec(dllimport) int __stdcall SystemParametersInfoA(u32 uiAction, u32 uiParam, void* pvParam, u32 fWinIni);
__declspec(dllimport) int __stdcall SetForegroundWindow(void* hwnd);
__declspec(dllimport) void* __stdcall SetCapture(void* hwnd);
__declspec(dllimport) int __stdcall ReleaseCapture();
__declspec(dllimport) int __stdcall EnumDisplayMonitors(void* hdc, const RectW32* lprcClip, int (*lpfnEnum)(void*, void*, RectW32*, intp), intp dwData);
__declspec(dllimport) int __stdcall InvalidateRect(void* hwnd, const RectW32* lpRect, int bErase);
__declspec(dllimport) int __stdcall GetDeviceCaps(void* hdc, int index);
}

} // namespace vgui

// @decomp va=0x140515ad0 symbol=CWin32Surface_DrawPrintTextEx status=cleaned name=CWin32Surface::vfunc_31 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CWin32Surface_DrawPrintTextEx(vgui::CWin32Surface* self, int unused, const wchar_t* text, intp textLen)
{
    (void)unused;
    self->DrawPrintText(text, textLen);
}

// @decomp va=0x140515d00 symbol=CWin32Surface_CreateNewTextureID status=cleaned name=CWin32Surface::CreateNewTextureID subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int CWin32Surface_CreateNewTextureID(vgui::CWin32Surface* self)
{
    (void)self;
    int id = vgui::g_nNextTextureID;
    vgui::g_nNextTextureID = id + 1;
    return id;
}

// @decomp va=0x140515630 symbol=CWin32Surface_DrawGetTextPos status=cleaned name=CWin32Surface::DrawGetTextPos subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CWin32Surface_DrawGetTextPos(vgui::CWin32Surface* self, int& x, int& y)
{
    x = self->m_nTextPosX;
    y = self->m_nTextPosY;
}

// @decomp va=0x140515d10 symbol=CWin32Surface_IsTextureIDValid status=cleaned name=CWin32Surface::IsTextureIDValid subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool CWin32Surface_IsTextureIDValid(vgui::CWin32Surface* self, int id)
{
    return vgui::CWin32Surface_FindTextureByID(self, id) != nullptr;
}

// @decomp va=0x1405180f0 symbol=CWin32Surface_PaintTraversePopup status=cleaned name=CWin32Surface::vfunc_113 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CWin32Surface_PaintTraversePopup(vgui::CWin32Surface* self, vgui::IVPanelW32* panel)
{
    (void)self;
    panel->m_pClient->PaintTraverse(false, true, true);
}

// @decomp va=0x140515050 symbol=CWin32Surface_PopMakeCurrent status=cleaned name=CWin32Surface::PopMakeCurrent subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CWin32Surface_PopMakeCurrent(vgui::CWin32Surface* self, vgui::IVPanelW32* panel)
{
    if (panel == self->m_pCurrentPanel)
        self->PushMakeCurrent(self->m_pEmbeddedPanel);
}

// @decomp va=0x140517ab0 symbol=CWin32Surface_IsNotPopup status=cleaned name=CWin32Surface::vfunc_106 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool CWin32Surface_IsNotPopup(vgui::CWin32Surface* self, vgui::IVPanelW32* panel)
{
    (void)self;
    return !panel->IsPopup();
}

// @decomp va=0x1405130d0 symbol=CWin32Surface_ZeroThreeOutParams status=cleaned name=CWin32Surface::vfunc_183 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CWin32Surface_ZeroThreeOutParams(vgui::CWin32Surface* self, int a, int b, int c, int d, int& out1, int& out2, int& out3)
{
    (void)self; (void)a; (void)b; (void)c; (void)d;
    out1 = 0;
    out2 = 0;
    out3 = 0;
}

// @decomp va=0x1405189d0 symbol=CWin32Surface_IsFontValid status=cleaned name=CWin32Surface::IsFontValid subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool CWin32Surface_IsFontValid(vgui::CWin32Surface* self, int font)
{
    (void)self;
    return vgui::g_pFontTable[font].m_nRangeCount > 0;
}

// @decomp va=0x140515150 symbol=CWin32Surface_ApplyScreenOffset status=cleaned name=CWin32Surface::vfunc_169 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CWin32Surface_ApplyScreenOffset(vgui::CWin32Surface* self, int& x, int& y)
{
    if (self->m_bHasScreenOffset)
    {
        x += self->m_nScreenOffsetX;
        y += self->m_nScreenOffsetY;
    }
}

// @decomp va=0x140515d30 symbol=CWin32Surface_DrawSetTexture status=cleaned name=CWin32Surface::DrawSetTexture subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CWin32Surface_DrawSetTexture(vgui::CWin32Surface* self, int id)
{
    self->m_pCurrentTexture = vgui::CWin32Surface_FindTextureByID(self, id);
}

// @decomp va=0x140515110 symbol=CWin32Surface_SetOverrideScreenSize status=cleaned name=CWin32Surface::vfunc_167 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool CWin32Surface_SetOverrideScreenSize(vgui::CWin32Surface* self, bool enable, int wide, int tall)
{
    bool prev = self->m_bOverrideScreenSize;
    self->m_bOverrideScreenSize = enable;
    self->m_nOverrideWide = wide;
    self->m_nOverrideTall = tall;
    return prev;
}

// @decomp va=0x140515130 symbol=CWin32Surface_SetScreenOffset status=cleaned name=CWin32Surface::vfunc_168 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool CWin32Surface_SetScreenOffset(vgui::CWin32Surface* self, bool enable, int ox, int oy)
{
    bool prev = self->m_bHasScreenOffset;
    self->m_bHasScreenOffset = enable;
    self->m_nScreenOffsetX = ox;
    self->m_nScreenOffsetY = oy;
    return prev;
}

// @decomp va=0x1405192c0 symbol=CWin32Surface_SetLanguage status=cleaned name=CWin32Surface::SetLanguage subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CWin32Surface_SetLanguage(vgui::CWin32Surface* self, const char* lang)
{
    (void)self;
    vgui::strncpy_w32(vgui::g_szSurfaceLanguage, lang, 64);
    vgui::g_szSurfaceLanguage[63] = '\0';
}

// @decomp va=0x140516ee0 symbol=CWin32Surface_BringToFront status=cleaned name=CWin32Surface::BringToFront subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CWin32Surface_BringToFront(vgui::CWin32Surface* self, vgui::IVPanelW32* panel)
{
    (void)self;
    if (!panel)
        return;
    if (panel->Plat())
        vgui::SetForegroundWindow(panel->Plat()->hwnd);
}

// @decomp va=0x140517210 symbol=CWin32Surface_IsMinimized status=cleaned name=CWin32Surface::IsMinimized subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool CWin32Surface_IsMinimized(vgui::CWin32Surface* self, vgui::IVPanelW32* panel)
{
    (void)self;
    if (panel->Plat()->hwnd)
        return vgui::IsIconic(panel->Plat()->hwnd) != 0;
    return false;
}

// @decomp va=0x1405157f0 symbol=CWin32Surface_DrawLine status=cleaned name=CWin32Surface::DrawLine subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CWin32Surface_DrawLine(vgui::CWin32Surface* self, int x0, int y0, int x1, int y1)
{
    vgui::PointW32 pts[2];
    pts[0].x = x0;
    pts[0].y = y0;
    pts[1].x = x1;
    pts[1].y = y1;
    vgui::Polyline(self->m_pCurrentPanel->Plat()->hdc, pts, 2);
}

// @decomp va=0x140515b10 symbol=CWin32Surface_DrawUnicodeString status=cleaned name=CWin32Surface::vfunc_155 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CWin32Surface_DrawUnicodeString(vgui::CWin32Surface* self, const wchar_t* text)
{
    if (!text)
        return;
    wchar_t ch = *text++;
    while (ch != 0)
    {
        self->DrawUnicodeChar(ch);
        ch = *text++;
    }
}

// @decomp va=0x1405180a0 symbol=CWin32Surface_CreatePopup status=cleaned name=CWin32Surface::CreatePopup subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CWin32Surface_CreatePopup(vgui::CWin32Surface* self, vgui::IVPanelW32* panel)
{
    vgui::CWin32Surface_AddPopupToList(self, panel);
    if (panel->IsVisible())
    {
        vgui::CWin32Surface_ConfigurePopupWindow(self, panel);
        vgui::CWin32Surface_ShowPopupWindow(self, panel);
    }
}

// @decomp va=0x1405155e0 symbol=CWin32Surface_DrawSetTextPos status=cleaned name=CWin32Surface::DrawSetTextPos subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CWin32Surface_DrawSetTextPos(vgui::CWin32Surface* self, int x, int y)
{
    vgui::MoveToEx(self->m_pCurrentPanel->Plat()->hdc, x, y, nullptr);
    self->m_nTextPosX = x;
    self->m_nTextPosY = y;
}

// @decomp va=0x140517a40 symbol=CWin32Surface_SetCapturePanel status=cleaned name=CWin32Surface::vfunc_115 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CWin32Surface_SetCapturePanel(vgui::CWin32Surface* self, vgui::IVPanelW32* panel, bool capture)
{
    (void)self;
    while (panel && !panel->Plat())
        panel = panel->GetParent();
    if (capture)
        vgui::SetCapture(panel->Plat()->hwnd);
    else
        vgui::ReleaseCapture();
}

// @decomp va=0x140515070 symbol=CWin32Surface_GetScreenSize status=cleaned name=CWin32Surface::GetScreenSize subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CWin32Surface_GetScreenSize(vgui::CWin32Surface* self, int& wide, int& tall)
{
    if (self->m_bOverrideScreenSize)
    {
        wide = self->m_nOverrideWide;
        tall = self->m_nOverrideTall;
        return;
    }

    vgui::IVPanelW32* embedded = self->m_pEmbeddedPanel;
    if (embedded)
    {
        wide = vgui::GetDeviceCaps(embedded->Plat()->hdc, 8);
        tall = vgui::GetDeviceCaps(embedded->Plat()->hdc, 10);
    }
}
