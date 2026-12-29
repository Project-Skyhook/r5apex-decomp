// @decomp-ltcg
// VGUI surface and control methods: CWin32Surface bitmap/texture/polygon/window
// helpers, CMatSystemSurface::GetTextSize, and CvarToggleCheckButton::ApplySettings.

#include <string.h>
#include "tier0/platform.h"

namespace AgS4bSurfaceControls
{

struct IMemAlloc
{
    void** vtable;
    void* Alloc(size_t size)
    {
        typedef void* (*Fn)(IMemAlloc*, size_t);
        return (*(Fn*)((u8*)vtable + 0x08))(this, size);
    }
    void Free(void* ptr)
    {
        typedef void (*Fn)(IMemAlloc*, void*);
        (*(Fn*)((u8*)vtable + 0x28))(this, ptr);
    }
};

struct Win32Texture
{
    s32   m_iId;     // +0x00
    u32   pad_04;
    void* m_hBitmap; // +0x08
    void* m_hMask;   // +0x10
    u64   m_u18;     // +0x18
    u64   m_u20;     // +0x20
    s32   m_iWide;   // +0x28
    s32   m_iTall;   // +0x2C
    void* m_pBits;   // +0x30
    u64   m_u38;     // +0x38
    u64   m_u40;     // +0x40
}; // size 0x48

struct Win32SurfaceCtx
{
    void** vtable;
    struct DCObj
    {
        void* m_hWnd; // +0x00
        void* m_hDC;  // +0x08
    };
    DCObj* GetDC()
    {
        typedef DCObj* (*Fn)(Win32SurfaceCtx*);
        return (*(Fn*)((u8*)vtable + 0x10))(this);
    }
};

struct CWin32Surface
{
    void** vtable;
    void SetPosAndSize(void* hwnd, s32 a, bool b, bool c, bool d, bool e)
    {
        typedef void (*Fn)(CWin32Surface*, void*, s32, bool, bool, bool, bool);
        (*(Fn*)((u8*)vtable + 0x200))(this, hwnd, a, b, c, d, e);
    }
    void SetEmbeddedPanel(void* panel)
    {
        typedef void (*Fn)(CWin32Surface*, void*);
        (*(Fn*)((u8*)vtable + 0x5E8))(this, panel);
    }
    u8               pad_008[0x40];
    void*            m_hEmbeddedPanel; // +0x48
    u8               pad_050[0x08];
    Win32SurfaceCtx* m_pCtx;           // +0x58
    u8               pad_060[0x110];
    Win32Texture*    m_pCurrTex;       // +0x170
};

struct WindowPlat
{
    void* m_hWnd;        // +0x00
    u8    pad_08[0x49];
    u8    m_bNoActivate; // +0x51
};

struct VPanelPlat
{
    void** vtable;
    WindowPlat* Plat()
    {
        typedef WindowPlat* (*Fn)(VPanelPlat*);
        return (*(Fn*)((u8*)vtable + 0x10))(this);
    }
    VPanelPlat* GetParent()
    {
        typedef VPanelPlat* (*Fn)(VPanelPlat*);
        return (*(Fn*)((u8*)vtable + 0x168))(this);
    }
};

struct BITMAPINFOHEADER_40
{
    u32 biSize;
    s32 biWidth;
    s32 biHeight;
    u16 biPlanes;
    u16 biBitCount;
    u32 biCompression;
    u32 biSizeImage;
    s32 biXPelsPerMeter;
    s32 biYPelsPerMeter;
    u32 biClrUsed;
    u32 biClrImportant;
};

struct Point2D
{
    s32 x, y;
};

struct FontTableEntry
{
    void** m_pFontObj; // +0x00 -> +0x08 -> vtable+0x40
    u8     pad_08[0x10];
    s32    m_nFlag;    // +0x18
    u8     pad_1C[0x14];
}; // stride 0x30

struct ConVarRefData
{
    u8          pad_00[0x58];
    const char* m_pszString; // +0x58
};

struct ConVar
{
    u8  pad_00[0x6C];
    s32 m_nValue; // +0x6C
};

struct ConVarRef
{
    void*   m_pConVar;      // +0x00
    ConVar* m_pConVarState; // +0x08
};

struct CvarToggleCheckButton
{
    u8        pad_00[0x498];
    ConVarRef m_ConVar;      // +0x498
    bool      m_bStartValue; // +0x4A8
};

extern "C"
{
    extern IMemAlloc*      g_pMemAlloc;
    extern FontTableEntry* g_pFontTable;
    extern u32             g_LanguageFlags;
    extern ConVarRefData*  g_pLanguageVar;
    extern u8              g_bWindowReady;
    extern u8              g_LocaleLock[];
    extern char            g_szLocaleName[0x40];
    extern u8              g_CvarRefVTable[];

    extern s32   (*__imp_DeleteObject)(void* obj);
    extern void* (*__imp_CreateDIBSection)(void* hDC, const void* pbmi, u32 usage, void** ppvBits, void* hSection, u32 offset);
    extern s32   (*__imp_Polygon)(void* hDC, const Point2D* pts, s32 count);
    extern void  (*__imp_SetTimer)(void* hWnd, u64 idEvent, u32 elapse, void* timerFunc);
    extern void  (*__imp_EnterCriticalSection)(void*);
    extern void  (*__imp_LeaveCriticalSection)(void*);
    extern s32   (*__imp_BringWindowToTop)(void* hWnd);
    extern s32   (*__imp_SetWindowPos)(void* hWnd, s64 hWndInsertAfter, s32 X, s32 Y, s32 cx, s32 cy, u32 uFlags);
    extern u16   (*__imp_LookupFontId)(const char* unused, const char* name);
    extern void  (*__imp_MeasureText)(const char* text, u16 fontId, float scale, s32 flags, float* outW, float* outH);

    void          Warning_Msg(const char* fmt, ...);
    Win32Texture* Win32Surface_FindTexture(CWin32Surface* self, s32 id);
    Win32Texture* Win32Surface_AllocTexture(CWin32Surface* self, s32 id);
    void          MatSurface_FormatText(char* dst, const u16* src, s32 maxBytes);
    float         CRT_ceilf(float x);
    IMemAlloc*    GetMemAlloc_140462930();
    const char*   GetLocaleString_140465100();
    void          CRT_strncpy(char* dst, const char* src, size_t count);
    void          CheckButton_ApplySettings(CvarToggleCheckButton* self, void* resourceData);
    const char*   KeyValues_GetString(void* kv, const char* key, const char* defaultValue);
    void          ConVarRef_Init(ConVarRef* ref, const char* name);
    void          ToggleButton_SetSelected(CvarToggleCheckButton* self, bool state);
}

static __forceinline IMemAlloc* MemAlloc()
{
    IMemAlloc* m = g_pMemAlloc;
    if (!m)
    {
        m = GetMemAlloc_140462930();
        g_pMemAlloc = m;
    }
    return m;
}

static DECOMP_NOINLINE s32 V_stricmp(const char* left, const char* right)
{
    const u8* a = reinterpret_cast<const u8*>(left);
    const u8* b = reinterpret_cast<const u8*>(right);
    for (;;)
    {
        s32 x = *a++;
        s32 y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

static DECOMP_NOINLINE void* Win32Surface_CreateDIB(s32 wide, s32 tall, void* hDC, void* unusedR9, void** outBits)
{
    BITMAPINFOHEADER_40 bmi = {};
    bmi.biSize = sizeof(BITMAPINFOHEADER_40);
    bmi.biWidth = wide;
    bmi.biHeight = -tall;
    bmi.biPlanes = 1;
    bmi.biBitCount = 32;
    bmi.biCompression = 0;

    void* hBmp = __imp_CreateDIBSection(hDC, &bmi, 0, outBits, nullptr, 0);
    if (!hBmp)
        Warning_Msg("staticCreateBitmapHandle: can't create DIB");
    return hBmp;
}

// @decomp va=0x140515d80 symbol=Win32Surface_DrawSetTextureRGBA status=cleaned name=CWin32Surface::DrawSetTextureRGBA subsys=vgui_and_input
extern "C" void Win32Surface_DrawSetTextureRGBA(CWin32Surface* self, s32 id, const u8* rgba, s32 wide, s32 tall)
{
    Win32Texture* tex = Win32Surface_FindTexture(self, id);
    if (tex)
    {
        if (tex->m_hBitmap)
            __imp_DeleteObject(tex->m_hBitmap);
        if (tex->m_hMask)
            __imp_DeleteObject(tex->m_hMask);
    }
    else
    {
        tex = Win32Surface_AllocTexture(self, id);
        memset(tex, 0, sizeof(Win32Texture));
    }

    tex->m_iId = id;
    tex->m_u40 = 0;
    tex->m_iTall = tall;
    tex->m_u20 = 0;
    tex->m_pBits = nullptr;
    tex->m_iWide = wide;

    void* hDC = self->m_pCtx->GetDC()->m_hDC;
    tex->m_hBitmap = Win32Surface_CreateDIB(tex->m_iWide, tex->m_iTall, hDC, nullptr, &tex->m_pBits);
    memcpy(tex->m_pBits, rgba, static_cast<size_t>(wide * tall * 4));
    self->m_pCurrTex = tex;
}

// @decomp va=0x140543650 symbol=MatSystemSurface_GetTextSize status=cleaned name=CMatSystemSurface::GetTextSize subsys=vgui_and_input
extern "C" void MatSystemSurface_GetTextSize(void* self, s32 font, const u16* text, s32& wide, s32& tall)
{
    FontTableEntry* entry = &g_pFontTable[font];
    if (entry->m_nFlag != 0)
    {
        typedef void (*Fn)(void*);
        void* inner = reinterpret_cast<void**>(entry->m_pFontObj)[1];
        (*(Fn*)((u8*)(*(void***)inner) + 0x40))(inner);
    }

    char buf[0x400];
    MatSurface_FormatText(buf, text, 0x400);

    const char* langName;
    if (g_LanguageFlags & 0x1000u)
    {
        langName = "FCVAR_NEVER_AS_STRING";
    }
    else
    {
        const char* s = g_pLanguageVar->m_pszString;
        langName = s ? s : "";
    }

    u16 fontId = __imp_LookupFontId(langName, langName);
    float outW, outH;
    __imp_MeasureText(buf, fontId, static_cast<float>(tall), 0, &outW, &outH);
    wide = static_cast<s32>(CRT_ceilf(outW));
    tall = static_cast<s32>(CRT_ceilf(outH));
}

// @decomp va=0x140515830 symbol=Win32Surface_DrawPolygon status=cleaned name=CWin32Surface::vfunc_21 subsys=vgui_and_input
extern "C" void Win32Surface_DrawPolygon(CWin32Surface* self, const s32* xs, const s32* ys, s32 count)
{
    Point2D* pts = reinterpret_cast<Point2D*>(MemAlloc()->Alloc(static_cast<size_t>(count) * sizeof(Point2D)));
    if (!pts)
        return;

    for (s32 i = 0; i < count; i++)
    {
        pts[i].x = xs[i];
        pts[i].y = ys[i];
    }

    __imp_Polygon(self->m_pCtx->GetDC()->m_hDC, pts, count);
    MemAlloc()->Free(pts);
}

// @decomp va=0x140514d70 symbol=Win32Surface_SetEmbeddedPanel status=cleaned name=CWin32Surface::vfunc_10 subsys=vgui_and_input
extern "C" void Win32Surface_SetEmbeddedPanel(CWin32Surface* self, void* panel)
{
    self->m_hEmbeddedPanel = panel;
    g_bWindowReady = 1;
    self->SetEmbeddedPanel(panel);
    self->SetPosAndSize(panel, 0, true, false, true, true);
    __imp_SetTimer(self->m_pCtx->GetDC()->m_hWnd, 0, 50, nullptr);

    __imp_EnterCriticalSection(g_LocaleLock);
    const char* loc = GetLocaleString_140465100();
    __imp_LeaveCriticalSection(g_LocaleLock);

    char tmp[0x40];
    CRT_strncpy(tmp, loc, 0x40);
    tmp[0x3F] = '\0';
    CRT_strncpy(g_szLocaleName, tmp, 0x40);
    g_szLocaleName[0x3F] = '\0';
}

// @decomp va=0x140517060 symbol=Win32Surface_SetTopMost status=cleaned name=CWin32Surface::vfunc_55 subsys=vgui_and_input
extern "C" void Win32Surface_SetTopMost(void* self, VPanelPlat* vpanel, bool bTopMost)
{
    while (vpanel && !vpanel->Plat())
    {
        vpanel = vpanel->GetParent();
    }

    u32 uFlags = 0x03u;
    if (vpanel->Plat()->m_bNoActivate)
        uFlags = 0x13u;
    if (bTopMost)
    {
        __imp_BringWindowToTop(vpanel->Plat()->m_hWnd);
        __imp_SetWindowPos(vpanel->Plat()->m_hWnd, -1, 0, 0, 0, 0, uFlags);
    }
    else
    {
        __imp_SetWindowPos(vpanel->Plat()->m_hWnd, -2, 0, 0, 0, 0, uFlags);
    }
}

// @decomp va=0x14049dff0 symbol=CvarToggleCheckButton_ApplySettings status=cleaned name=CvarToggleCheckButton::vfunc_95 subsys=vgui_and_input
extern "C" void CvarToggleCheckButton_ApplySettings(CvarToggleCheckButton* self, void* resourceData)
{
    CheckButton_ApplySettings(self, resourceData);

    const char* cvarName = KeyValues_GetString(resourceData, "cvar_name", "");
    const char* cvarValue = KeyValues_GetString(resourceData, "cvar_value", "");

    if (V_stricmp(cvarName, "") == 0)
        return;

    self->m_bStartValue = (V_stricmp(cvarValue, "1") == 0);
    ConVarRef_Init(&self->m_ConVar, cvarName);
    if (self->m_ConVar.m_pConVar != g_CvarRefVTable)
    {
        ToggleButton_SetSelected(self, self->m_ConVar.m_pConVarState->m_nValue != 0);
    }
}

} // namespace AgS4bSurfaceControls
