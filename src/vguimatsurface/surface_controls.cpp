// ============================================================================
// VGUI MatSystemSurface and Win32Surface controls
// ============================================================================

#include <stdint.h>
#include <stddef.h>
#include <wchar.h>

#define V_CAT2(a, b) a##b
#define V_CAT(a, b) V_CAT2(a, b)
#define VP1(id)  virtual void V_CAT(_vp_, id)() = 0;
#define VP2(id)  VP1(id##_0) VP1(id##_1)
#define VP4(id)  VP2(id##_a) VP2(id##_b)
#define VP8(id)  VP4(id##_a) VP4(id##_b)
#define VP16(id) VP8(id##_a) VP8(id##_b)
#define VP32(id) VP16(id##_a) VP16(id##_b)
#define VP64(id) VP32(id##_a) VP32(id##_b)

typedef void* VPANEL;
typedef void* HWND;
typedef void* HDC;
typedef void* HGLRC;
typedef int BOOL;
typedef uint32_t DWORD;

struct Color {
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;
};

struct RECT {
    int left;
    int top;
    int right;
    int bottom;
};

struct POINT {
    int x;
    int y;
};

struct MSG {
    HWND hwnd;
    uint32_t message;
    uint64_t wParam;
    int64_t lParam;
    uint32_t time;
    POINT pt;
};

struct IntRect {
    int x0;
    int y0;
    int x1;
    int y1;
};

struct Vertex_t {
    float x;
    float y;
    float u;
    float v;
};

struct IMemAlloc {
    VP1(ma0)
    virtual void* Alloc(size_t size) = 0;                      // 0x08
    VP1(ma2)
    virtual void* Realloc(void* pMem, size_t size) = 0;        // 0x18
    VP1(ma4)
    virtual void Free(void* pMem) = 0;                         // 0x28
};

struct IWin32Plat {
    HWND hwnd;           // +0x00
    HDC hdc;             // +0x08
    HDC hdcScreen;       // +0x10
    void* hOldBmp;       // +0x18
    uint8_t _pad20[0x08];
    void* m_pImeContext; // +0x28
    void* hBitmap;       // +0x30
    int32_t m_nBitmapW;  // +0x38
    int32_t m_nBitmapH;  // +0x3c
    struct IPlatRender* m_pRender; // +0x40
    uint8_t _pad48[9];
    uint8_t m_bNoActivate; // +0x51
};

struct IPlatRender {
    VP8(pr0)
    VP1(pr8)
    virtual void RenderFunc48() = 0;                           // 0x48
};

struct IVPanelWin {
    VP2(vp0)
    virtual IWin32Plat* Plat() = 0;                            // 0x10 (slot 2)
    VP16(vp3)
    virtual void GetSize(int& w, int& h) = 0;                  // 0x90 (slot 18)
    VP16(vp19)
    VP2(vp35)
    VP1(vp37)
    virtual bool IsVisible() = 0;                              // 0x130 (slot 38)
    VP4(vp39)
    VP2(vp43)
    virtual IVPanelWin* GetParent() = 0;                       // 0x168 (slot 45)
    VP8(vp46)
    VP1(vp54)
    virtual bool IsKeyBoardInputEnabled() = 0;                 // 0x1b8 (slot 55)
    virtual bool IsMouseInputEnabled() = 0;                    // 0x1c0 (slot 56)
};

struct IVGuiPopupList {
    VP64(pl0)
    VP32(pl64)
    VP8(pl96)
    virtual int GetPopupCount() = 0;                           // 0x340 (slot 104)
    virtual IVPanelWin* GetPopup(int index) = 0;               // 0x348 (slot 105)
};

struct ITextureDict {
    VP2(td0)
    VP1(td2)
    virtual bool IsValidId(int id) = 0;                        // 0x18
    virtual void BindTextureToFile(int id, const char* filename) = 0; // 0x20
    virtual void BindTextureToMaterial(int id, void* mat) = 0; // 0x28
    VP1(td6)
    virtual struct IMaterial* GetTextureMaterial(int id) = 0;  // 0x38
};

struct IMaterial {
    virtual const char* GetName() = 0;                         // 0x00
};

struct IMatRenderContext {
    VP1(rc0)
    virtual int Release() = 0;                                 // 0x08
    VP16(rc2)
    VP1(rc18)
    virtual void Bind(IMaterial* mat, void* proxyData) = 0;    // 0x98 (slot 19)
};

struct IMaterialSystem {
    VP64(ms0)
    VP32(ms64)
    VP16(ms96)
    VP8(ms112)
    VP4(ms120)
    VP2(ms124)
    virtual IMatRenderContext* GetRenderContext() = 0;         // 0x3f0 (slot 126)
};

struct IFileSystem {
    VP32(fs0)
    VP4(fs32)
    VP2(fs36)
    virtual const char* RelativePathToFullPath(const char* pFileName, const char* pPathID, char* pLocalPath, int localPathBufferSize) = 0; // 0x130 (slot 38)
    VP8(fs39)
    VP1(fs47)
    virtual void FixSlashes(char* str) = 0;                    // 0x180 (slot 48)
};

struct IInputSurface {
    VP8(is0)
    VP2(is8)
    virtual void SetAppModalSurface(VPANEL panel, bool state) = 0; // 0x50
};

struct IInputInternal {
    VP64(ii0)
    VP32(ii64)
    VP2(ii96)
    VP1(ii98)
    virtual void InternalCursorMoved() = 0;                    // 0x318 (slot 99)
};

struct ILocalizeSurf {
    VP8(ls0)
    VP4(ls8)
    VP1(ls12)
    virtual void ConvertANSIToUnicode(const char* ansi, wchar_t* unicode, int unicodeBufferSizeInBytes) = 0; // 0x68 (slot 13)
};

struct ICmdLine {
    VP8(cl0)
    VP2(cl8)
    VP1(cl10)
    virtual int FindParm(const char* psz) = 0;                 // 0x58 (slot 11)
};

struct IFontImpl {
    VP4(fi0)
    virtual bool IsUnderlined() = 0;                           // 0x20 (slot 4)
    virtual void GetCharABCwidths(int ch, int& a, int& b, int& c) = 0; // 0x28 (slot 5)
    VP1(fi6)
    virtual int GetHeight() = 0;                               // 0x38 (slot 7)
    virtual int GetAscent() = 0;                               // 0x40 (slot 8)
    VP2(fi9)
    virtual int GetFlags() = 0;                                // 0x58 (slot 11)

    uint8_t _pad08[8];
    uint16_t m_szNameSym;                                      // +0x10
};

struct FontRangeEntry {
    int m_nLowRange;      // +0x00
    int m_nHighRange;     // +0x04
    IFontImpl* m_pFont;   // +0x08
};

struct FontAmalgam {
    FontRangeEntry* m_pRanges; // +0x00
    uint64_t _pad08;           // +0x08
    uint64_t _pad10;           // +0x10
    int m_nRangeCount;         // +0x18
    int _pad1c;                // +0x1c
    int m_iMaxWidth;           // +0x20
    int m_iMaxHeight;          // +0x24
    int m_iTall;               // +0x28
    int _pad2c;                // +0x2c
};                             // sizeof == 0x30

struct FontManager {
    FontAmalgam* m_pFonts;     // +0x00
    uint8_t _pad08[0x10];
    int m_nFontCount;          // +0x18
};

struct Win32TextureEntry {
    uint8_t _pad00[0x40];
    const char* m_pFileName;   // +0x40
};

struct Win32SizeNode {
    uint8_t _pad00[0x0c];
    int w;                     // +0x0c
    int h;                     // +0x10
};

struct Win32SizeKey {
    int id;                    // +0x00
    int w;                     // +0x04
    int h;                     // +0x08
};

struct PaintState_t {
    VPANEL vpanel;             // +0x00
    int iTranslateX;           // +0x08
    int iTranslateY;           // +0x0c
    int iScissorLeft;          // +0x10
    int iScissorTop;           // +0x14
    int iScissorRight;         // +0x18
    int iScissorBottom;        // +0x1c
};                             // sizeof == 0x20

struct CWin32Surface {
    VP8(ws0)
    VP4(ws8)
    VP2(ws12)
    virtual void DrawSetColorRGBA(int r, int g, int b, int a) = 0; // 0x70 (slot 14)
    VP1(ws15)
    virtual void DrawFilledRect(int x0, int y0, int x1, int y1) = 0; // 0x80 (slot 16)
    VP8(ws17)
    virtual void DrawSetTextColorRGBA(int r, int g, int b, int a) = 0; // 0xc8 (slot 25)
    VP4(ws26)
    virtual void DrawPrintText(const wchar_t* text, int textLen, int drawType) = 0; // 0xf0 (slot 30)
    VP4(ws31)
    virtual void DrawUnicodeChar(wchar_t wch, int drawType) = 0; // 0x118 (slot 35)
    VP16(ws36)
    VP8(ws52)
    VP4(ws60)
    virtual void CreatePopup(VPANEL panel, bool minimised, bool showTaskbarIcon, bool disabled, bool mouseInput, bool kbInput) = 0; // 0x200 (slot 64)
    VP16(ws65)
    VP8(ws81)
    VP4(ws89)
    virtual void GetScreenSize(int& wide, int& tall) = 0;      // 0x2e8 (slot 93)
    VP8(ws94)
    VP2(ws102)
    virtual int GetPopupCount() = 0;                           // 0x340 (slot 104)
    virtual IVPanelWin* GetPopup(int index) = 0;               // 0x348 (slot 105)
    VP32(ws106)
    VP8(ws138)
    VP1(ws146)
    virtual void DrawTexturedSubRect(int x0, int y0, int x1, int y1, float s0, float t0, float s1, float t1) = 0; // 0x498 (slot 147)
    VP32(ws148)
    VP8(ws180)
    VP1(ws188)
    virtual void InitEmbeddedPanel() = 0;                      // 0x5e8 (slot 189)

    uint8_t _pad08[0x40];
    VPANEL m_pEmbeddedPanel;   // +0x48
    uint8_t _pad50[8];
    IVPanelWin* m_pCurrentPanel; // +0x58
    uint8_t _pad60[8];
    VPANEL* m_pPopups;         // +0x68
    uint8_t _pad70[0xb4];
    uint8_t m_bUnicode;        // +0x124
    uint8_t _pad125[0xab];
    uint8_t m_SizeMap[8];      // +0x1d0
    Win32SizeNode* m_SizeMapElements; // +0x1d8
};

struct CMatSystemSurface {
    VP16(ms0)
    virtual void DrawFilledRect(int x0, int y0, int x1, int y1) = 0; // 0x80 (slot 16)

    uint8_t _pad08[0x10];
    int m_nTranslateX;         // +0x18
    int m_nTranslateY;         // +0x1c
    float m_flAlphaMultiplier; // +0x20
    uint8_t _pad24[0x14];
    Color m_DrawColor;         // +0x38
    uint8_t _pad3c[0x14];
    IMaterial* m_pWhite;       // +0x50
    uint8_t _pad58[0x98];
    PaintState_t* m_pPaintStack; // +0xf0
    uint8_t _padf8[0x10];
    int m_nPaintStackCount;    // +0x108
    uint8_t _pad10c[0x0c];
    VPANEL m_pEmbeddedPanel;   // +0x118
    int _pad120;
    int m_iBoundTexture;       // +0x124
    uint8_t _pad128[0x10000];
    int m_nBatchedCharVerts;   // +0x10128
    uint8_t _pad1012c[0x14];
    uint8_t m_Flags;           // +0x10140
};

struct ConVarRef {
    uint8_t _pad00[0x58];
    const char* m_pszString;   // +0x58
};

struct IAppSystemInit {
    VP8(as0)
    VP2(as8)
    virtual void RegisterFunc50(void* p) = 0;                  // 0x50
};

struct ICVarSys {
    VP16(cv0)
    VP4(cv16)
    VP1(cv20)
    virtual void RegisterConCommandBase(void* p) = 0;          // 0xa8
};

struct CMatCustomFontEntry {
    char m_szName[0x160];
};

// External globals
extern IMemAlloc* g_pMemAlloc;
extern FontManager g_FontManager;
extern uint8_t g_TextureDictBuf[64];
extern IMaterialSystem* g_pMaterialSystem;
extern IFileSystem* g_pFileSystem;
extern IInputSurface* g_pInputSurface;
extern IInputInternal* g_pInputInternal;
extern ILocalizeSurf* g_pLocalize;
extern uint8_t g_CmdLineBuf[64];
extern uint8_t g_bCmdLineInit;
extern void* g_pFontSymbolTable;
extern uint8_t g_Win32AppBuf[64];
extern uint8_t g_bWin32SurfaceInitialized;
extern char g_Win32CritSec[64];
extern char g_szSurfaceLanguage[64];
extern int g_nCustomFonts;
extern CMatCustomFontEntry g_CustomFonts[64];
extern CMatCustomFontEntry g_CustomFontObjs[64];
extern int g_nScissorLeft;
extern int g_nScissorTop;
extern int g_nScissorRight;
extern int g_nScissorBottom;
extern void* g_pMatSysConfig;
extern void* g_pVGuiEngine;
extern void* g_pVGuiInput;
extern void* g_pVGuiPanel;
extern void* g_pVGuiGlobal;
extern void* g_pVGuiInputGlobal;
extern uint8_t g_MatSysInputObj[64];
extern int g_nSurfaceConnectCount;
extern uint8_t g_MatSysConfigDefault[64];
extern uint8_t g_AppSysGlobalBuf[64];
extern uint8_t g_MatSysCallbackObj[64];
extern ICVarSys* g_pCVar;
extern uint64_t g_nMatSysCallbackFlag;
extern uint32_t g_cvarFontFlags;
extern ConVarRef* g_pCvarFontRef;
extern struct IFontHeightDefault* g_pDefaultFontHeight;
struct IFontHeightDefault {
    uint8_t _pad00[0x6c];
    int m_nHeight;
};

static __forceinline ITextureDict* TextureDict() { return (ITextureDict*)g_TextureDictBuf; }
static __forceinline ICmdLine* CommandLine() { return g_bCmdLineInit ? (ICmdLine*)g_CmdLineBuf : nullptr; }

// External Win32 imports (IAT calls)
extern "C" {
__declspec(dllimport) uint32_t __stdcall SetBkColor(HDC, uint32_t);
__declspec(dllimport) uint32_t __stdcall GetBkColor(HDC);
__declspec(dllimport) uint32_t __stdcall SetTextColor(HDC, uint32_t);
__declspec(dllimport) BOOL __stdcall ExtTextOutW(HDC, int, int, uint32_t, const RECT*, const wchar_t*, uint32_t, const int*);
__declspec(dllimport) BOOL __stdcall Polygon(HDC, const POINT*, int);
__declspec(dllimport) BOOL __stdcall EnableWindow(HWND, BOOL);
__declspec(dllimport) BOOL __stdcall ShowWindow(HWND, int);
__declspec(dllimport) BOOL __stdcall BringWindowToTop(HWND);
__declspec(dllimport) BOOL __stdcall SetWindowPos(HWND, HWND, int, int, int, int, uint32_t);
__declspec(dllimport) BOOL __stdcall FlashWindow(HWND, BOOL);
__declspec(dllimport) BOOL __stdcall SetWindowTextW(HWND, const wchar_t*);
__declspec(dllimport) BOOL __stdcall SetWindowTextA(HWND, const char*);
__declspec(dllimport) int __stdcall WideCharToMultiByte(uint32_t, uint32_t, const wchar_t*, int, char*, int, const char*, BOOL*);
__declspec(dllimport) int32_t __stdcall GetWindowLongA(HWND, int);
__declspec(dllimport) int32_t __stdcall SetWindowLongA(HWND, int, int32_t);
__declspec(dllimport) HWND __stdcall GetActiveWindow();
__declspec(dllimport) HWND __stdcall WindowFromPoint(POINT);
__declspec(dllimport) BOOL __stdcall SystemParametersInfoA(uint32_t, uint32_t, void*, uint32_t);
__declspec(dllimport) BOOL __stdcall EnumDisplayMonitors(HDC, const RECT*, void*, int64_t);
__declspec(dllimport) BOOL __stdcall PlaySoundA(const char*, void*, uint32_t);
__declspec(dllimport) BOOL __stdcall ImmAssociateContextEx(void*, int, int, int);
}
extern uint16_t (*g_pfnGetLangID)(const char*, const char*);
extern float (*g_pfnGetKernScale)(uint16_t, uint16_t, uint16_t);
extern void MatSystemSurface_DrawFilledRectDirect(CMatSystemSurface* self, int x0, int y0, int x1, int y1);

// External C++ helper functions
extern IMemAlloc* CreateGlobalMemAlloc();
extern int FontManager_CreateFont(FontManager* fm);
extern void FontManager_GetCharABCwide(FontManager* fm, int font, int ch, int& a, int& b, int& c);
extern void FontManager_GetTextSize(FontManager* fm, int font, const wchar_t* text, int& wide, int& tall);
extern void FontManager_GetKernedCharWidth(FontManager* fm, int font, wchar_t ch, wchar_t chBefore, wchar_t chAfter, float& wide, float& abcA);
extern IFontImpl* FontManager_CreateFontImpl(FontManager* fm, const char* name, int tall, int weight, int blur, int scanlines, int flags);
extern IFontImpl* FontManager_CreateBitmapFontImpl(FontManager* fm, const char* name, float scalex, float scaley, int flags);
extern void FontAmalgam_AddFont(FontAmalgam* amalgam, IFontImpl* font, int low, int high);
extern void Win32Surface_DrawSetTextColorInternal(CWin32Surface* self, Color col);
extern Win32TextureEntry* Win32Surface_FindTexture(CWin32Surface* self, int id);
extern uint16_t Win32SizeMap_Find(void* map, const Win32SizeKey* key);
extern void Win32Surface_EnumMonitorCallback();
extern void FontSymbol_Init();
extern const char* FontSymbol_String(void* tbl, const uint16_t* sym);
extern const char* EbisuSDK_GetLanguage();
extern "C" void MatSystemSurface_DrawSetTexture(CMatSystemSurface* self, int id);
extern void MatSystemSurface_DrawFlushText(CMatSystemSurface* self);
extern bool MatSystemSurface_HandleInputEventInternal(CMatSystemSurface* self, void* event);
extern void MatSystemSurface_DrawTexturedPolygonInternal(CMatSystemSurface* self, const Vertex_t* v0, const Vertex_t* v1);
extern int CustomFont_Find(const char* name);
extern int CustomFont_Alloc(const char* name);
extern bool CustomFont_Load(CMatCustomFontEntry* entry);
extern bool MatSystemSurface_ConnectTier1(const char* name);
extern char* strncpy_ext(char* dst, const char* src, size_t n);
extern void* memmove_ext(void* dst, const void* src, size_t n);

extern "C" {

// @decomp va=0x140517400 symbol=Win32Surface_GetPopup status=cleaned name=CWin32Surface::vfunc_105 subsys=vgui_and_input
VPANEL Win32Surface_GetPopup(CWin32Surface* self, int index) {
    return self->m_pPopups[index];
}

// @decomp va=0x140518580 symbol=Win32Surface_CreateFont status=cleaned name=CWin32Surface::vfunc_85 subsys=vgui_and_input
int Win32Surface_CreateFont(CWin32Surface* self) {
    return FontManager_CreateFont(&g_FontManager);
}

// @decomp va=0x140518790 symbol=Win32Surface_GetCharABCwide status=cleaned name=CWin32Surface::vfunc_92 subsys=vgui_and_input
void Win32Surface_GetCharABCwide(CWin32Surface* self, int font, int ch, int& a, int& b, int& c) {
    FontManager_GetCharABCwide(&g_FontManager, font, ch, a, b, c);
}

// @decomp va=0x1405187a0 symbol=Win32Surface_GetTextSize status=cleaned name=CWin32Surface::vfunc_93 subsys=vgui_and_input
void Win32Surface_GetTextSize(CWin32Surface* self, int font, const wchar_t* text, int& wide, int& tall) {
    FontManager_GetTextSize(&g_FontManager, font, text, wide, tall);
}

// @decomp va=0x140542070 symbol=MatSystemSurface_GetTextureMaterial status=cleaned name=CMatSystemSurface::vfunc_41 subsys=vgui_and_input
IMaterial* MatSystemSurface_GetTextureMaterial(CMatSystemSurface* self, int id) {
    return TextureDict()->GetTextureMaterial(id);
}

// @decomp va=0x140543620 symbol=MatSystemSurface_GetTextSize status=cleaned name=CMatSystemSurface::vfunc_93 subsys=vgui_and_input
void MatSystemSurface_GetTextSize(CMatSystemSurface* self, int font, const wchar_t* text, int& wide, int& tall) {
    if (!font) {
        wide = 0;
        tall = 0;
        return;
    }
    FontManager_GetTextSize(&g_FontManager, font, text, wide, tall);
}

// @decomp va=0x14053f5d0 symbol=MatSystemSurface_DrawSetColor status=cleaned name=CMatSystemSurface::vfunc_13 subsys=vgui_and_input
void MatSystemSurface_DrawSetColor(CMatSystemSurface* self, Color col) {
    self->m_DrawColor.r = col.r;
    self->m_DrawColor.g = col.g;
    self->m_DrawColor.b = col.b;
    self->m_DrawColor.a = (uint8_t)(int)((float)col.a * self->m_flAlphaMultiplier);
}

// @decomp va=0x140541ff0 symbol=MatSystemSurface_DrawSetTextureFile status=cleaned name=CMatSystemSurface::vfunc_40 subsys=vgui_and_input
void MatSystemSurface_DrawSetTextureFile(CMatSystemSurface* self, int id, const char* filename, int hardwareFilter, bool forceReload) {
    TextureDict()->BindTextureToFile(id, filename);
    MatSystemSurface_DrawSetTexture(self, id);
}

// @decomp va=0x140542030 symbol=MatSystemSurface_DrawSetTextureMaterial status=cleaned name=CMatSystemSurface::vfunc_205 subsys=vgui_and_input
void MatSystemSurface_DrawSetTextureMaterial(CMatSystemSurface* self, int id, void* material) {
    TextureDict()->BindTextureToMaterial(id, material);
    MatSystemSurface_DrawSetTexture(self, id);
}

// @decomp va=0x1405155a0 symbol=Win32Surface_DrawGetColor status=cleaned name=CWin32Surface::vfunc_15 subsys=vgui_and_input
Color* Win32Surface_DrawGetColor(CWin32Surface* self, Color* out) {
    uint32_t c = GetBkColor(self->m_pCurrentPanel->Plat()->hdc);
    out->r = (uint8_t)c;
    out->g = (uint8_t)((uint16_t)c >> 8);
    out->b = (uint8_t)(c >> 16);
    out->a = 255;
    return out;
}

// @decomp va=0x14053e650 symbol=MatSystemSurface_HandleInputEvent status=cleaned name=CMatSystemSurface::vfunc_206 subsys=vgui_and_input
bool MatSystemSurface_HandleInputEvent(CMatSystemSurface* self, void* event) {
    if ((int8_t)self->m_Flags >= 0)
        return false;
    if (!(self->m_Flags & 4)) {
        g_pInputInternal->InternalCursorMoved();
    }
    return MatSystemSurface_HandleInputEventInternal(self, event);
}

// @decomp va=0x140515690 symbol=Win32Surface_DrawFilledRect status=cleaned name=CWin32Surface::vfunc_16 subsys=vgui_and_input
void Win32Surface_DrawFilledRect(CWin32Surface* self, int x0, int y0, int x1, int y1) {
    RECT rc;
    rc.left = x0;
    rc.top = y0;
    rc.right = x1;
    rc.bottom = y1;
    ExtTextOutW(self->m_pCurrentPanel->Plat()->hdc, 0, 0, 2, &rc, nullptr, 0, nullptr);
}

extern void MatSystemSurface_DrawSetTexture(CMatSystemSurface* self, int id);

// @decomp va=0x140518930 symbol=Win32Surface_GetFontName status=cleaned name=CWin32Surface::vfunc_157 subsys=vgui_and_input
const char* Win32Surface_GetFontName(CWin32Surface* self, int font) {
    FontAmalgam* amalgam = &g_FontManager.m_pFonts[font];
    if (amalgam->m_nRangeCount != 0) {
        IFontImpl* f = amalgam->m_pRanges[0].m_pFont;
        if (f && f->IsUnderlined()) {
            uint16_t sym = amalgam->m_pRanges[0].m_pFont->m_szNameSym;
            FontSymbol_Init();
            return FontSymbol_String(g_pFontSymbolTable, &sym);
        }
    }
    return "";
}

// @decomp va=0x140543db0 symbol=MatSystemSurface_AddCustomFontFile status=cleaned name=CMatSystemSurface::vfunc_87 subsys=vgui_and_input
bool MatSystemSurface_AddCustomFontFile(CMatSystemSurface* self, const char* fontFileName) {
    strncpy_ext(g_CustomFonts[g_nCustomFonts].m_szName, fontFileName, 260);
    if (CustomFont_Find(fontFileName) == -1) {
        int idx = CustomFont_Alloc(fontFileName);
        if (idx != -1) {
            if (!CustomFont_Load(&g_CustomFontObjs[idx]))
                return true;
            ++g_nCustomFonts;
            return true;
        }
    }
    return true;
}

// @decomp va=0x140541a80 symbol=MatSystemSurface_DrawOutlinedRect status=cleaned name=CMatSystemSurface::vfunc_19 subsys=vgui_and_input
void MatSystemSurface_DrawOutlinedRect(CMatSystemSurface* self, int x0, int y0, int x1, int y1) {
    if (self->m_DrawColor.a == 0)
        return;
    MatSystemSurface_DrawFilledRectDirect(self, x0, y0, x1, y0 + 1);
    MatSystemSurface_DrawFilledRectDirect(self, x0, y1 - 1, x1, y1);
    MatSystemSurface_DrawFilledRectDirect(self, x0, y0 + 1, x0 + 1, y1 - 1);
    MatSystemSurface_DrawFilledRectDirect(self, x1 - 1, y0 + 1, x1, y1 - 1);
}

extern __declspec(dllimport) BOOL __stdcall DeleteObject(void* ho);
extern __declspec(dllimport) HDC __stdcall GetDC(HWND hWnd);
extern __declspec(dllimport) void* __stdcall CreateCompatibleBitmap(HDC hdc, int cx, int cy);
extern __declspec(dllimport) void* __stdcall SelectObject(HDC hdc, void* h);
extern __declspec(dllimport) void* __stdcall CreateBitmapIndirectOrDc(HDC hdc);
extern __declspec(dllimport) int __stdcall ReleaseDC(HWND hWnd, HDC hDC);
extern IVGuiPopupList* g_pPopupVGui;
extern void MatSystemSurface_DrawFilledRect(CMatSystemSurface* self, int x0, int y0, int x1, int y1);
extern void MatSystemSurface_DrawFilledRectFadeInternal(CMatSystemSurface* self, int x0, int y0, int x1, int y1, uint32_t alpha0, uint32_t alpha1, bool bHorizontal);

struct CWin32SurfaceV2 {
    VP64(ws0)
    VP2(ws64)
    VP1(ws66)
    virtual void SetCursor(int cursor) = 0;                    // 0x218 (slot 67)
    VP8(ws68)
    VP4(ws76)
    VP1(ws80)
    virtual void UnlockCursor() = 0;                           // 0x288 (slot 81)

    uint8_t _pad008[0x158];
    bool m_bAllowKeyboard;                                     // +0x160
    bool m_bAllowMouse;                                        // +0x161
};

struct CMatSystemSurfaceFade {
    uint8_t _pad00[0x20];
    float m_flAlphaMultiplier;                                 // +0x20
    uint8_t _pad24[0x14];
    Color m_DrawColor;                                         // +0x38 (a at +0x3b)
};

} // extern "C"
