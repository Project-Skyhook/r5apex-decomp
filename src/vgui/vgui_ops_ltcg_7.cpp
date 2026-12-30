// @decomp-ltcg
// VGUI system, surface, registry, and BuildGroup matched functions (< 400 B).
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <intrin.h>
#include "tier0/platform.h"

extern "C" {
    extern void* g_pIInput2_14d40b350;
    extern void* g_pIInput_14d40b3b8;
    extern void* g_pILocalize_14d40b388;
    extern void* g_pIPanel_14d40b358;
    extern void* g_pISurface_14d40b3b0;
    extern void* g_pIVGui_14d40b3c0;
    extern void* g_pMemAlloc_14d40b538;
    void* GetMemAlloc_140462930();
}

// ===========================================================================
// From ag_s4e_vgui_14.cpp
// ===========================================================================
#define g_pIPanel_14d40b358 (*(IPanel**)(&::g_pIPanel_14d40b358))
#define g_pISurface_14d40b3b0 (*(ISurfaceFont**)(&::g_pISurface_14d40b3b0))
namespace AgW5_0 {

typedef void* HKEY_RAW;

struct IPanelVtbl {
    void* pad0[3];
    void (*GetPos)(void* self, u64 panel, s32* x, s32* y);          // +0x18
};
struct IPanel { IPanelVtbl* vtbl; };

struct ISurfaceFontVtbl {
    void* pad0[92];
    s32 (*GetCharacterWidth)(void* self, u32 font, u16 ch);         // +0x2e0
};
struct ISurfaceFont { ISurfaceFontVtbl* vtbl; };

struct ConVarRaw {
    u8 pad0[0x58];
    const char* strVal;      // +0x58
};

struct MatTextureInnerVtbl {
    void* pad0[8];
    s32 (*GetMappingWidth)(void* self);                             // +0x40
};
struct MatTextureInner { MatTextureInnerVtbl* vtbl; };
struct MatTextureRef {
    void* pad0;
    MatTextureInner* inner;  // +0x08
};
struct MatTexEntry {
    MatTextureRef* ref;      // +0x00
    u8 pad08[0x10];
    s32 mode;                // +0x18
    u8 pad1c[8];
    s32 width;               // +0x24
    u8 pad28[0x08];
}; // size 0x30

struct GlyphRange {
    s32 low;                 // +0x00
    s32 high;                // +0x04
    void* font;              // +0x08
}; // size 0x10

struct GlyphFontVtbl {
    void* pad0[5];
    void (*GetCharABCWidths)(void* self, s32 ch, s32* a, s32* b, s32* c); // +0x28
};
struct GlyphFont { GlyphFontVtbl* vtbl; };

struct GlyphGroup {
    GlyphRange* ranges;      // +0x00
    u8 pad08[0x10];
    s32 rangeCount;          // +0x18
    s32 pad1c;
    s32 defaultWidth;        // +0x20
    u8 pad24[0x0c];
}; // size 0x30

struct SearchPathVtbl {
    void* pad0[7];
    const char* (*GetPath)(void* self);                             // +0x38
};
struct SearchPath { SearchPathVtbl* vtbl; };

struct SearchPathList {
    u8 pad0[0x08];
    SearchPath** paths;      // +0x08
    u8 pad10[0x10];
    s32 count;               // +0x20
};

struct ImageFormatDesc {
    u8 pad0[0x08];
    u8 formatType;           // +0x08
    u8 pad09[6];
    u8 flags;                // +0x0f
}; // size 0x10

struct RectInt {
    s32 x;
    s32 y;
    s32 w;
    s32 h;
};

struct ImgCopySrc {
    u8 pad0[0x08];
    u8* pixels;              // +0x08
    s16 w;                   // +0x10
    s16 h;                   // +0x12
    s32 format;              // +0x14
};

struct ImgPitchDesc {
    u8 pad0[0x08];
    s32 pitch;               // +0x08
};

struct FontEntryRaw {
    u16 nameSym;             // +0x10
    u16 tall;                // +0x12
    u16 weight;              // +0x14
    u16 flags;               // +0x16
    u8 pad18[2];
    u16 blur;                // +0x1a
};

extern "C" {

    bool CSystem_SplitRegistryKey_140512070(const char* fullKey, char* outKey, char* outVal);
    extern MatTexEntry* g_MatTexTable_1641e62c0;
    extern u32 g_MatFlags_141f0c338;
    extern ConVarRaw* g_pMatLang_141f0c348;
    extern const char g_szDefaultLang_141326338[];
    extern const char g_szEmpty_141324120[];
    extern const char g_szHKLM_1413954f8[];
    extern const char g_szHKCU_1413954e0[];
    extern void* g_pFontSymTable_14d40e7d0;
    extern ImageFormatDesc g_ImageFormatInfo_141716900[];

    extern s32 (*__imp_RegOpenKeyExA_141296068)(HKEY_RAW hKey, const char* lpSubKey, u32 ulOptions, u32 samDesired, HKEY_RAW* phkResult);
    extern s32 (*__imp_RegQueryValueExA_141296060)(HKEY_RAW hKey, const char* lpValueName, u32* lpReserved, u32* lpType, u8* lpData, u32* lpcbData);
    extern s32 (*__imp_RegCreateKeyExA_141296058)(HKEY_RAW hKey, const char* lpSubKey, u32 Reserved, char* lpClass, u32 dwOptions, u32 samDesired, void* lpSecAttr, HKEY_RAW* phkResult, u32* lpdwDisp);
    extern s32 (*__imp_RegSetValueExA_141296050)(HKEY_RAW hKey, const char* lpValueName, u32 Reserved, u32 dwType, const u8* lpData, u32 cbData);
    extern s32 (*__imp_RegCloseKey_141296048)(HKEY_RAW hKey);
    extern u16 (*__imp_LangLookup_14d410ab8)(void* unused, const char* lang);
    extern float (*__imp_GetCharScale_14d410aa8)(u16 ch, u16 prev, u16 lang);

    s32 _strnicmp_1411bc620(const char* a, const char* b, size_t n);
    void* memmove_14119e100(void* dst, const void* src, size_t n);
    char* strncpy_1411bd6d0(char* dst, const char* src, size_t n);
    char* strncat_1411c1a80(char* dst, const char* src, size_t n);
    s32 iswspace_1411bbdec(u16 ch);
    void SpinLock_Slow_1404631f0(volatile s32* lock);
    s32 ImageFmt_Size_1401bfcd0(s32 w, s32 h, s32 d, s32 count, s32 fmt, s32 a6);
    void ImageFmt_Convert_1401b7510(u8* dst, s32 dstFmt, const u8* src, s32 srcFmt, s32 w, s32 h, s32 a7, s32 a8);
    void FontTable_Lock_14047fdc0();
    const char* SymTable_String_14033d690(void* tbl, const u16* sym);
    s32 V_stricmp_140466d30(const char* a, const char* b);
}

// ---------------------------------------------------------------------------
// 0x140512070 (247 B) CSystem_SplitRegistryKey
// ---------------------------------------------------------------------------


// ---------------------------------------------------------------------------
// 0x140512170 (326 B) CSystem_SetRegistryString
// ---------------------------------------------------------------------------
// @decomp va=0x140512170 symbol=CSystem_SetRegistryString status=cleaned name=CSystem::SetRegistryString subsys=vgui_and_input
bool CSystem_SetRegistryString(void* self, const char* key, const char* value) {
    (void)self;
    HKEY_RAW root = (HKEY_RAW)(uintptr_t)0xFFFFFFFF80000001ULL;
    const char* subKey = key;
    if (_strnicmp_1411bc620(subKey, g_szHKLM_1413954f8, 18) == 0) {
        root = (HKEY_RAW)(uintptr_t)0xFFFFFFFF80000002ULL;
        subKey += 19;
    } else if (_strnicmp_1411bc620(subKey, g_szHKCU_1413954e0, 17) == 0) {
        subKey += 18;
    }
    if (!subKey)
        return false;

    char path[256];
    char name[256];
    if (!CSystem_SplitRegistryKey_140512070(subKey, path, name))
        return false;

    HKEY_RAW hKey;
    u32 sam = value ? 0x20006u : 0xF003Fu;
    if (__imp_RegCreateKeyExA_141296058(root, path, 0, nullptr, 0, sam, nullptr, &hKey, nullptr) != 0)
        return false;

    u32 len = (u32)strlen(value) + 1;
    if (__imp_RegSetValueExA_141296050(hKey, name, 0, 1, (const u8*)value, len) == 0) {
        __imp_RegCloseKey_141296048(hKey);
        return true;
    }
    __imp_RegCloseKey_141296048(hKey);
    return false;
}

// ---------------------------------------------------------------------------
// 0x1405122c0 (302 B) CSystem_GetRegistryString
// ---------------------------------------------------------------------------


// ---------------------------------------------------------------------------
// 0x1405123f0 (308 B) CSystem_SetRegistryInteger
// ---------------------------------------------------------------------------
// @decomp va=0x1405123f0 symbol=CSystem_SetRegistryInteger status=cleaned name=CSystem::SetRegistryInteger subsys=vgui_and_input
bool CSystem_SetRegistryInteger(void* self, const char* key, s32 value) {
    (void)self;
    HKEY_RAW root = (HKEY_RAW)(uintptr_t)0xFFFFFFFF80000001ULL;
    const char* subKey = key;
    if (_strnicmp_1411bc620(subKey, g_szHKLM_1413954f8, 18) == 0) {
        root = (HKEY_RAW)(uintptr_t)0xFFFFFFFF80000002ULL;
        subKey += 19;
    } else if (_strnicmp_1411bc620(subKey, g_szHKCU_1413954e0, 17) == 0) {
        subKey += 18;
    }
    if (!subKey)
        return false;

    char path[256];
    char name[256];
    if (!CSystem_SplitRegistryKey_140512070(subKey, path, name))
        return false;

    HKEY_RAW hKey;
    if (__imp_RegCreateKeyExA_141296058(root, path, 0, nullptr, 0, 0x20006u, nullptr, &hKey, nullptr) != 0)
        return false;

    if (__imp_RegSetValueExA_141296050(hKey, name, 0, 4, (const u8*)&value, 4) == 0) {
        __imp_RegCloseKey_141296048(hKey);
        return true;
    }
    __imp_RegCloseKey_141296048(hKey);
    return false;
}

// ---------------------------------------------------------------------------
// 0x140543ab0 (165 B) CMatSystemSurface_vfunc_99
// ---------------------------------------------------------------------------
// @decomp va=0x140543ab0 symbol=CMatSystemSurface_vfunc_99 status=cleaned name=CMatSystemSurface::vfunc_99 subsys=vgui_and_input
float CMatSystemSurface_vfunc_99(void* self, s32 texId, u16 ch, u16 prev) {
    (void)self;
    MatTexEntry* entry = &g_MatTexTable_1641e62c0[texId];
    s32 width;
    if (entry->mode == 0)
        width = entry->width;
    else
        width = entry->ref->inner->vtbl->GetMappingWidth(entry->ref->inner);

    const char* lang;
    if (g_MatFlags_141f0c338 & 0x1000) {
        lang = g_szDefaultLang_141326338;
    } else {
        lang = g_pMatLang_141f0c348->strVal;
        if (!lang)
            lang = g_szEmpty_141324120;
    }

    s32 langId = __imp_LangLookup_14d410ab8((void*)lang, lang);
    return __imp_GetCharScale_14d410aa8(ch, prev, (u16)langId) * (float)width;
}

// ---------------------------------------------------------------------------
// 0x140480ae0 (258 B) sub_140480ae0
// ---------------------------------------------------------------------------
struct StrPairTable {
    u8 pad0[0x28];
    const char** tableA;     // +0x28 (stride 16)
    u8 pad30[0x48];
    const char** tableB;     // +0x78 (stride 16)
    u8 pad80[0x20];
    volatile s32 lock;       // +0xa0
};

struct StrPairId {
    u16 a;
    u16 b;
};



// ---------------------------------------------------------------------------
// 0x140523100 (326 B) sub_140523100
// ---------------------------------------------------------------------------


// ---------------------------------------------------------------------------
// 0x140532e90 (217 B) sub_140532e90
// ---------------------------------------------------------------------------
struct GlyphGroupList {
    GlyphGroup* groups;      // +0x00
};



// ---------------------------------------------------------------------------
// 0x140538d70 (328 B) sub_140538d70
// ---------------------------------------------------------------------------


// ---------------------------------------------------------------------------
// 0x1405351e0 (349 B) CFont_IsEqualTo
// ---------------------------------------------------------------------------
static __forceinline s32 ConvertFontFlags(s32 flags, s32 weight) {
    s32 out = (flags & 1) ? 2 : 0;
    if (flags & 2)      out |= 4;
    if (weight >= 500)  out |= 8;
    if (flags & 0x10)   out |= 0x10;
    if (flags & 0x200)  out |= 0x20;
    if (flags & 0x2000) out |= 0x40;
    return out;
}



// ---------------------------------------------------------------------------
// 0x1404db340 (297 B) RichTextCommon_vfunc_288
// ---------------------------------------------------------------------------
struct RichTextPosVtbl {
    void* pad0[290];
    void (*LineBreak)(void* self, s32* x, s32* y);                  // +0x910
    void* pad291[4];
    s32 (*FindLineStart)(void* self, s32* lineIdx, s32 pos);        // +0x938
};
struct RichTextPos {
    RichTextPosVtbl* vtbl;
    u8 pad08[0x288];
    u16* text;               // +0x290
    u8 pad298[0x10];
    s32 textLen;             // +0x2a8
    u8 pad2ac[4];
    s32* lineBreaks;         // +0x2b0
    u8 pad2b8[0x54];
    s32 field_30c;           // +0x30c
    s32 pad310;
    u32 font;                // +0x314
    u8 pad318[0x68];
    s32 marginX;             // +0x380
    s32 marginY;             // +0x384
};



// ---------------------------------------------------------------------------
// 0x140507480 (311 B) sub_140507480
// ---------------------------------------------------------------------------
struct TreeHitViewVtbl {
    void* pad0[283];
    s32 (*GetItemHeight)(void* self, s32 idx);                      // +0x8d8
};
struct TreeHitView {
    TreeHitViewVtbl* vtbl;
};
struct TreeHitNodeVtbl {
    u64 (*GetVPanel)(void* self);                                   // +0x00
};
struct TreeHitNode {
    TreeHitNodeVtbl* vtbl;
    u8 pad08[0x274];
    s32 itemIndex;           // +0x27c
    u8 pad280[0x10];
    TreeHitNode** children;  // +0x290
    u8 pad298[0x10];
    s32 childCount;          // +0x2a8
    u8 pad2ac[4];
    u8 bExpanded;            // +0x2b0
    u8 pad2b1[0x2f];
    TreeHitView* treeView;   // +0x2e0
};


} // namespace AgW5_0
#undef g_pIPanel_14d40b358
#undef g_pISurface_14d40b3b0

// ===========================================================================
// From ag_s4e_vgui_9.cpp
// ===========================================================================
#define g_pMemAlloc_14d40b538 (*(IAllocator**)(&::g_pMemAlloc_14d40b538))
// VGUI MenuBar navigation, Menu clear, surface flags, tooltip, and layout helpers (297-298B).


namespace AgS4eVgui9
{

struct IAllocator
{
    void** vtable;
    void* Alloc08(size_t sz)
    {
        typedef void* (*Fn)(IAllocator*, size_t);
        return (*(Fn*)((u8*)vtable + 0x08))(this, sz);
    }
};

struct ILocalize
{
    void** vtable;
    void ConvertANSIToUnicode68(const char* src, wchar_t* dst, s32 bytes)
    {
        typedef void (*Fn)(ILocalize*, const char*, wchar_t*, s32);
        (*(Fn*)((u8*)vtable + 0x68))(this, src, dst, bytes);
    }
    s32 FindIndex78(const char* token)
    {
        typedef s32 (*Fn)(ILocalize*, const char*);
        return (*(Fn*)((u8*)vtable + 0x78))(this, token);
    }
    const wchar_t* GetValueByIndexA8(s32 idx)
    {
        typedef const wchar_t* (*Fn)(ILocalize*, s32);
        return (*(Fn*)((u8*)vtable + 0xA8))(this, idx);
    }
};

struct IVGuiPanelMgr
{
    void** vtable;
    s32 GetChildCount108(void* vp)
    {
        typedef s32 (*Fn)(IVGuiPanelMgr*, void*);
        return (*(Fn*)((u8*)vtable + 0x108))(this, vp);
    }
    void* GetChild110(void* vp, s32 idx)
    {
        typedef void* (*Fn)(IVGuiPanelMgr*, void*, s32);
        return (*(Fn*)((u8*)vtable + 0x110))(this, vp, idx);
    }
    void* PanelFromVPanel270(void* vp, void* tag)
    {
        typedef void* (*Fn)(IVGuiPanelMgr*, void*, void*);
        return (*(Fn*)((u8*)vtable + 0x270))(this, vp, tag);
    }
};

struct ISurface
{
    void** vtable;
    void SetTooltipText1F0(void* vp, const wchar_t* text)
    {
        typedef void (*Fn)(ISurface*, void*, const wchar_t*);
        (*(Fn*)((u8*)vtable + 0x1F0))(this, vp, text);
    }
    void Invalidate218(s32 flags)
    {
        typedef void (*Fn)(ISurface*, s32);
        (*(Fn*)((u8*)vtable + 0x218))(this, flags);
    }
    void Finish288()
    {
        typedef void (*Fn)(ISurface*);
        (*(Fn*)((u8*)vtable + 0x288))(this);
    }
};

struct VGuiPanel
{
    void** vtable;
    void* GetVPanel()
    {
        typedef void* (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x00))(this);
    }
    void Invalidate28()
    {
        typedef void (*Fn)(VGuiPanel*);
        (*(Fn*)((u8*)vtable + 0x28))(this);
    }
    bool IsVisible130()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x130))(this);
    }
    VGuiPanel* GetParent168()
    {
        typedef VGuiPanel* (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x168))(this);
    }
    bool GetFlag1B8()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x1B8))(this);
    }
    bool GetFlag1C0()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x1C0))(this);
    }
    void InvalidateLayout240(bool now, bool force)
    {
        typedef void (*Fn)(VGuiPanel*, bool, bool);
        (*(Fn*)((u8*)vtable + 0x240))(this, now, force);
    }
    void MarkForDeletion2B0()
    {
        typedef void (*Fn)(VGuiPanel*);
        (*(Fn*)((u8*)vtable + 0x2B0))(this);
    }
    void PerformLayout458()
    {
        typedef void (*Fn)(VGuiPanel*);
        (*(Fn*)((u8*)vtable + 0x458))(this);
    }
    bool IsMenuOpen8D8()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x8D8))(this);
    }
    void* GetMessageMap120()
    {
        typedef void* (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x120))(this);
    }
    u8  pad_008[0x90];
    u32 m_nFlags98; // +0x98
};

struct MenuBarObj
{
    u8          pad_000[0x280];
    VGuiPanel** m_pButtons; // +0x280
    u8          pad_288[0x10];
    s32         m_nCount;   // +0x298
};

struct MenuLinkNode
{
    VGuiPanel* m_pItem; // +0x00
    s32        m_nPrev; // +0x08
    s32        m_nNext; // +0x0C
}; // size 0x10

struct MenuObj : public VGuiPanel
{
    u8            pad_09C[0x1FC];
    MenuLinkNode* m_pNodes;     // +0x298
    u8            pad_2A0[0x10];
    s32           m_nHead;      // +0x2B0
    s32           m_nTail;      // +0x2B4
    s32           m_nFree;      // +0x2B8
    s32           m_nCount;     // +0x2BC
    u8            pad_2C0[0x04];
    s32           m_nMax;       // +0x2C4
    u8            pad_2C8[0x20];
    s32           m_nCurItem;   // +0x2E8
    u8            pad_2EC[0x1C];
    s32           m_nSelItem;   // +0x308
    u8            pad_30C[0x1C];
    s32           m_nNumVis;    // +0x328
    u8            pad_32C[0x04];
    VGuiPanel**   m_pExtra;     // +0x330
    u8            pad_338[0x10];
    s32           m_nExtraCnt;  // +0x348
};

struct MsgEntry
{
    const char* m_pName;
    u8          pad_08[0x38];
}; // size 0x40

struct MsgMap
{
    MsgEntry* m_pEntries; // +0x00
    u8        pad_08[0x10];
    s32       m_nCount;   // +0x18
    u8        pad_1C[0x0C];
    MsgMap*   m_pBase;    // +0x28
};

struct TooltipOwner : public VGuiPanel
{
    u8    pad_09C[0x25C];
    void* m_pTextImg2F8; // +0x2F8
};

struct IWinListMgr
{
    void** vtable;
    s32 GetCount340()
    {
        typedef s32 (*Fn)(IWinListMgr*);
        return (*(Fn*)((u8*)vtable + 0x340))(this);
    }
    VGuiPanel* GetPanel348(s32 idx)
    {
        typedef VGuiPanel* (*Fn)(IWinListMgr*, s32);
        return (*(Fn*)((u8*)vtable + 0x348))(this, idx);
    }
};

struct Win32Surface : public ISurface
{
    u8 pad_008[0x158];
    u8 m_bFlag160; // +0x160
    u8 m_bFlag161; // +0x161
};

extern "C" {

    extern ILocalize*     g_pLocalize_14d40b388;
    extern IVGuiPanelMgr* g_pVGui_14d40b358;
    extern ISurface*      g_pSurface_14d40b3b0;
    extern IWinListMgr*   g_pWinList_14d410958;
    extern u8             g_PanelTag_167f4faf0;
    extern char           g_szEmpty_141324120[];

    extern IAllocator*    GetMemAlloc_140462930();
    extern void           MenuButton_Click_1404bbbc0(VGuiPanel* btn);
    extern void           Panel_LayoutDone_1404c9a80(VGuiPanel* self);
    extern void*          TextImg_Ctor_1404fe4c0(void* mem, const char* empty);
    extern void           TextImg_SetText_1404fee10(void* img, const char* text, s32 a, s32 b);
    extern s32            V_stricmp_140466d30(const char* a, const char* b);
}











// @decomp va=0x140518130 symbol=CWin32Surface_vfunc_119 status=cleaned name=CWin32Surface::vfunc_119 subsys=vgui_and_input
void CWin32Surface_vfunc_119(Win32Surface* self)
{
    self->m_bFlag160 = 0;
    self->m_bFlag161 = 0;
    for (s32 i = 0; i < g_pWinList_14d410958->GetCount340(); ++i)
    {
        VGuiPanel* p = g_pWinList_14d410958->GetPanel348(i);
        bool vis = p->IsVisible130();
        for (VGuiPanel* cur = p->GetParent168(); cur; cur = cur->GetParent168())
        {
            if (!vis || !cur->IsVisible130())
            {
                vis = false;
                break;
            }
        }
        if (vis)
        {
            self->m_bFlag161 |= p->GetFlag1C0();
            self->m_bFlag160 |= p->GetFlag1B8();
        }
    }
    if (self->m_bFlag161)
    {
        self->Invalidate218(2);
        self->Finish288();
    }
}

} // namespace AgS4eVgui9
#undef g_pMemAlloc_14d40b538

// ===========================================================================
// From ag_s4e_vgui_3.cpp
// ===========================================================================
#define g_pMemAlloc_14d40b538 (*(IAllocator**)(&::g_pMemAlloc_14d40b538))
// VGUI controls, KeyValues helpers, destructors, constructors, and child lookup.


namespace AgS4eVgui3
{

struct IAllocator
{
    void** vtable;
    void* Alloc08(size_t sz)
    {
        typedef void* (*Fn)(IAllocator*, size_t);
        return (*(Fn*)((u8*)vtable + 0x08))(this, sz);
    }
};

struct IKeyValuesSystem
{
    void** vtable;
    void* AllocKeyValuesMemory(s32 size)
    {
        typedef void* (*Fn)(IKeyValuesSystem*, s32);
        return (*(Fn*)((u8*)vtable + 0x08))(this, size);
    }
    void FreeKeyValuesMemory(void* ptr)
    {
        typedef void (*Fn)(IKeyValuesSystem*, void*);
        (*(Fn*)((u8*)vtable + 0x10))(this, ptr);
    }
    s32 GetSymbolForStringCaseSensitive(s32& caseInsensitive, const char* name, bool bCreate)
    {
        typedef s32 (*Fn)(IKeyValuesSystem*, s32&, const char*, bool);
        return (*(Fn*)((u8*)vtable + 0x50))(this, caseInsensitive, name, bCreate);
    }
};

struct KeyValues
{
    u32 m_iKeyName;
    u32 pad_04;
    u64 m_u08;
    u64 m_u10;
    u64 m_u18;
    u8  pad_20[0x08];
    s32 m_iDataType;
    u32 pad_2C;
    u64 m_u30;
    u64 m_u38;
    u64 m_u40;
    u8  pad_48[0x08];
}; // size 0x50

struct KVEntry
{
    u8  pad_00[0x18];
    s32 m_nInt;  // +0x18
    u8  pad_1C[0x0C];
    u8  m_nType; // +0x28
};

struct VGuiPanel
{
    void** vtable;
    void* GetVPanel()
    {
        typedef void* (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x00))(this);
    }
    const char* GetNameC0()
    {
        typedef const char* (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0xC0))(this);
    }
    void Delete128(s32 flags)
    {
        typedef void (*Fn)(VGuiPanel*, s32);
        (*(Fn*)((u8*)vtable + 0x128))(this, flags);
    }
    bool IsEnabled138()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x138))(this);
    }
    void PostMessage1C0(void* kv)
    {
        typedef void (*Fn)(VGuiPanel*, void*);
        (*(Fn*)((u8*)vtable + 0x1C0))(this, kv);
    }
    void OnNotify5D8()
    {
        typedef void (*Fn)(VGuiPanel*);
        (*(Fn*)((u8*)vtable + 0x5D8))(this);
    }
    void OnChild5E0()
    {
        typedef void (*Fn)(VGuiPanel*);
        (*(Fn*)((u8*)vtable + 0x5E0))(this);
    }
    void* GetItemKV818(s32 itemId)
    {
        typedef void* (*Fn)(VGuiPanel*, s32);
        return (*(Fn*)((u8*)vtable + 0x818))(this, itemId);
    }
    void UnhighlightA10()
    {
        typedef void (*Fn)(VGuiPanel*);
        (*(Fn*)((u8*)vtable + 0xA10))(this);
    }
};

struct IVGuiPanelMgr
{
    void** vtable;
    s32 GetChildCount108(void* vp)
    {
        typedef s32 (*Fn)(IVGuiPanelMgr*, void*);
        return (*(Fn*)((u8*)vtable + 0x108))(this, vp);
    }
    void* GetChild110(void* vp, s32 idx)
    {
        typedef void* (*Fn)(IVGuiPanelMgr*, void*, s32);
        return (*(Fn*)((u8*)vtable + 0x110))(this, vp, idx);
    }
    VGuiPanel* PanelFromVPanel270(void* vp, void* tag)
    {
        typedef VGuiPanel* (*Fn)(IVGuiPanelMgr*, void*, void*);
        return (*(Fn*)((u8*)vtable + 0x270))(this, vp, tag);
    }
};

struct IPanelHandleMgr
{
    void** vtable;
    void* GetHandle90(void* vp)
    {
        typedef void* (*Fn)(IPanelHandleMgr*, void*);
        return (*(Fn*)((u8*)vtable + 0x90))(this, vp);
    }
    void* Resolve98(u64 handle)
    {
        typedef void* (*Fn)(IPanelHandleMgr*, u64);
        return (*(Fn*)((u8*)vtable + 0x98))(this, handle);
    }
};

struct IMatSysCfg
{
    void** vtable;
    void SetModeA8(void* p)
    {
        typedef void (*Fn)(IMatSysCfg*, void*);
        (*(Fn*)((u8*)vtable + 0xA8))(this, p);
    }
};

struct IHookMgr
{
    void** vtable;
    void Register50(void* p)
    {
        typedef void (*Fn)(IHookMgr*, void*);
        (*(Fn*)((u8*)vtable + 0x50))(this, p);
    }
};

struct UtlVecInt
{
    s32*   m_pData;   // +0x00
    s64    m_nAlloc;  // +0x08
    u8     pad_10[0x08];
    s32    m_nCount;  // +0x18
};

struct UtlVecPtr
{
    void** m_pData;   // +0x00
    u8     pad_08[0x10];
    s32    m_nCount;  // +0x18
};

struct MenuObj
{
    u8        pad_00[0x2BC];
    s32       m_nNextId; // +0x2BC
    u8        pad_2C0[0x50];
    UtlVecInt m_Ids;     // +0x310
    u8        pad_328[0x08];
    UtlVecPtr m_Items;   // +0x330
};

struct MenuItemEntry
{
    VGuiPanel* m_pItem; // +0x00
    s32        m_nA;    // +0x08
    s32        m_nB;    // +0x0C
}; // size 0x10

struct MenuHighlightObj
{
    void**         vtable;
    u8             pad_008[0x290];
    MenuItemEntry* m_pItems;   // +0x298
    s32            m_nCap;     // +0x2A0
    u8             pad_2A4[0x20];
    s32            m_nMax;     // +0x2C4
    u8             pad_2C8[0x90];
    s32            m_nCurrent; // +0x358
};

struct RichTextObj
{
    void**     vtable;
    u8         pad_008[0x278];
    VGuiPanel* m_pScrollBar; // +0x280
    u8         pad_288[0x88];
    s32        m_nMaxChars;  // +0x310
    u8         pad_314[0x84];
    void*      m_pText;      // +0x398
};

struct QueryBoxObj
{
    void**     vtable;
    u8         pad_008[0x3F8];
    VGuiPanel* m_pLabel; // +0x400
    void*      m_pKV1;   // +0x408
    void*      m_pKV2;   // +0x410
};

struct FontNameSlot
{
    char m_szName[0x160];
};

struct ListColEntry
{
    VGuiPanel* m_pHeader; // +0x00
    u8         pad_08[0x70];
}; // size 0x78

struct ListPanelObj
{
    void**        vtable;
    u8            pad_008[0x280];
    ListColEntry* m_pCols;    // +0x288
    u8            pad_290[0x40];
    u8*           m_pColMap;  // +0x2D0
    u8            pad_2D8[0x10];
    s32           m_nColCnt;  // +0x2E8
    u8            pad_2EC[0x10C];
    UtlVecPtr*    m_pImages;  // +0x3F8
};

struct ChildListObj
{
    u8     pad_00[0xA0];
    void** m_pChildren; // +0xA0
    u8     pad_A8[0x10];
    s32    m_nCount;    // +0xB8
};

struct PanelHandleListObj
{
    u8   pad_00[0x58];
    u64* m_pHandles; // +0x58
    u8   pad_60[0x10];
    s32  m_nCount;   // +0x70
};

struct DialogVarsObj
{
    u8         pad_00[0x2B8];
    KeyValues* m_pDialogVars; // +0x2B8
};

struct LinkedElem
{
    u8  pad_00[0x48];
    u16 m_nPrev; // +0x48
    u16 m_nNext; // +0x4A
    u8  pad_4C[0x04];
}; // size 0x50

struct LinkedPool
{
    LinkedElem* m_pElems;     // +0x00
    u8          pad_08[0x10];
    u16         m_nHead;      // +0x18
    u16         m_nTail;      // +0x1A
    u16         m_nFirstFree; // +0x1C
    u16         m_nCount;     // +0x1E
    u8          pad_20[0x02];
    u16         m_nUsed;      // +0x22
};

struct SubContainer
{
    void** vtable;
    u64    m_VecA[4];
    u64    m_VecB[4];
};

struct TwoSubObj
{
    SubContainer m_A; // +0x00
    SubContainer m_B; // +0x50
    u64          m_nA0; // +0xA0
};

extern "C" {

    extern IKeyValuesSystem g_KVAlloc_141f105c0;
    extern void*            g_vtQueryBox_141384f70[];
    extern void*            g_vtSubContainer_14136bc98[];
    extern IPanelHandleMgr* g_pHandleMgr_14d40b3c0;
    extern IVGuiPanelMgr*   g_pVGui_14d40b358;
    extern u8               g_PanelTag_167f4faf0;

    extern void*            g_pMatInitA_14d40b300;
    extern u8               g_MatDefaultA_141f0ec60;
    extern s32              g_nMatRefCnt_14d40b2d4;
    extern void*            g_pMatInitB_14d40b390;
    extern void*            g_pMatInitC_14d40b320;
    extern IMatSysCfg*      g_pMatSysCfg_14d40b378;
    extern u8               g_MatDrag_1641e58d0;
    extern void*            g_pMatDragPtr_14d4109e8;
    extern IHookMgr         g_HookMgr_141741310;
    extern u8               g_HookCb_14d4109f0;
    extern u64              g_MatMode_14c1df2f0;

    extern s32              g_nFontCount_14d4109cc;
    extern FontNameSlot     g_FontNames_1641e6360[];

    extern IAllocator*      GetMemAlloc_140462930();
    extern void             UtlVec_Grow_1401e9c50(UtlVecInt* vec);
    extern void             UtlVec_PushPtr_1401e97e0(UtlVecPtr* vec, void** item);
    extern void*            MenuItem_Ctor_14050bf30(void* mem, MenuObj* parent);
    extern void             LinkedElem_Destroy_140539630(LinkedElem* e);
    extern void*            KV_CtorInt_140472fb0(void* mem, const char* name, const char* key, s32 val);
    extern bool             MatSys_Connect_14049db10(const char* name);
    extern void             RichText_GetSettings_1404cbd80(RichTextObj* self, void* kv);
    extern KVEntry*         KV_FindKey_1404744e0(void* kv, const char* key, bool create);
    extern void             KV_SetWStr_140474fd0(KVEntry* e, const void* wstr);
    extern void             KeyValues_Clear_140473210(void* kv);
    extern void             Frame_Dtor_1404be130(QueryBoxObj* self);
    extern void             MemFree_14117fcf0(void* ptr, s32 size);
    extern void             SubVec_Alloc_140222470(void* vec, s32 count);
    extern void             SubContainer_Init_14047c140(SubContainer* sub);
    extern s32              KV_GetInt_1404748f0(void* kv, const char* key, s32 def);
    extern s32              V_stricmp_140466d30(const char* a, const char* b);
}

static __forceinline KeyValues* KeyValues_Ctor(KeyValues* msg, const char* name)
{
    msg->m_iKeyName &= 0xFF000000u;
    reinterpret_cast<u8*>(msg)[3] = 0;
    s32 caseInsensitive = -1;
    msg->m_iDataType = 0;
    msg->m_u38 = 0;
    msg->m_u30 = 0;
    msg->m_u40 = 0;
    msg->m_u08 = 0;
    msg->m_u10 = 0;
    msg->m_u18 = 0;
    s32 sym = g_KVAlloc_141f105c0.GetSymbolForStringCaseSensitive(caseInsensitive, name, true);
    msg->m_iKeyName = (msg->m_iKeyName & 0xFF000000u) | (static_cast<u32>(caseInsensitive) & 0xFFFFFFu);
    reinterpret_cast<u8*>(msg)[3] = static_cast<u8>(sym);
    reinterpret_cast<u16*>(msg)[0x2A / 2] = static_cast<u16>(sym >> 8);
    return msg;
}







// @decomp va=0x14053d700 symbol=CMatSystemSurface_vfunc_1 status=cleaned name=CMatSystemSurface::vfunc_1 subsys=vgui_and_input
bool CMatSystemSurface_vfunc_1()
{
    if (!g_pMatInitA_14d40b300)
        g_pMatInitA_14d40b300 = &g_MatDefaultA_141f0ec60;
    ++g_nMatRefCnt_14d40b2d4;
    if (!g_pMatInitB_14d40b390)
        return false;
    if (!g_pMatInitC_14d40b320)
        return false;
    if (!g_pVGui_14d40b358)
        return false;
    g_pMatDragPtr_14d4109e8 = &g_MatDrag_1641e58d0;
    if (!g_pHandleMgr_14d40b3c0)
        return false;
    if (!MatSys_Connect_14049db10("MATSURFACE"))
        return false;
    g_HookMgr_141741310.Register50(&g_HookCb_14d4109f0);
    g_MatMode_14c1df2f0 = 4;
    g_pMatSysCfg_14d40b378->SetModeA8(&g_MatMode_14c1df2f0);
    return true;
}















// @decomp va=0x14048f9e0 symbol=sub_14048f9e0 status=cleaned name=sub_14048f9e0 subsys=vgui_and_input
VGuiPanel* sub_14048f9e0(PanelHandleListObj* self, const char* name)
{
    for (s32 i = 0; i < self->m_nCount; ++i)
    {
        u64 h = self->m_pHandles[i];
        if (h == 0xFFFFFFFFFFFFFFFFULL)
            continue;
        void* vp = g_pHandleMgr_14d40b3c0->Resolve98(h);
        if (!vp)
            continue;
        VGuiPanel* p = g_pVGui_14d40b358->PanelFromVPanel270(vp, &g_PanelTag_167f4faf0);
        if (!p)
            continue;
        if (V_stricmp_140466d30(p->GetNameC0(), name) == 0)
            return p;
    }
    return nullptr;
}





} // namespace AgS4eVgui3
#undef g_pMemAlloc_14d40b538

// ===========================================================================
// From ag_s4e_vgui_2.cpp
// ===========================================================================
#define g_pMemAlloc_14d40b538 (*(IAllocator**)(&::g_pMemAlloc_14d40b538))
// VGUI controls, destructors, Win32 message pump, tree lookup, and helpers.


namespace AgS4eVgui2
{

struct IAllocator
{
    void** vtable;
    void Free28(void* ptr)
    {
        typedef void (*Fn)(IAllocator*, void*);
        (*(Fn*)((u8*)vtable + 0x28))(this, ptr);
    }
};

struct IKVAlloc
{
    void** vtable;
    void* Alloc08(size_t sz)
    {
        typedef void* (*Fn)(IKVAlloc*, size_t);
        return (*(Fn*)((u8*)vtable + 0x08))(this, sz);
    }
    void Free10(void* ptr)
    {
        typedef void (*Fn)(IKVAlloc*, void*);
        (*(Fn*)((u8*)vtable + 0x10))(this, ptr);
    }
};

struct Deletable
{
    void** vtable;
    void Delete(s32 flags)
    {
        typedef void (*Fn)(Deletable*, s32);
        (*(Fn*)((u8*)vtable + 0x00))(this, flags);
    }
};

struct VGuiPanel
{
    void** vtable;
    void Invalidate28()
    {
        typedef void (*Fn)(VGuiPanel*);
        (*(Fn*)((u8*)vtable + 0x28))(this);
    }
    bool IsVisible130()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x130))(this);
    }
    s32 GetChildCount150()
    {
        typedef s32 (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x150))(this);
    }
    VGuiPanel* GetChild158(s32 idx)
    {
        typedef VGuiPanel* (*Fn)(VGuiPanel*, s32);
        return (*(Fn*)((u8*)vtable + 0x158))(this, idx);
    }
    void Invalidate240(s32 a, s32 b)
    {
        typedef void (*Fn)(VGuiPanel*, s32, s32);
        (*(Fn*)((u8*)vtable + 0x240))(this, a, b);
    }
    void OnKeyCode380(s32 code)
    {
        typedef void (*Fn)(VGuiPanel*, s32);
        (*(Fn*)((u8*)vtable + 0x380))(this, code);
    }
    void SetInt800(u16 v)
    {
        typedef void (*Fn)(VGuiPanel*, u16);
        (*(Fn*)((u8*)vtable + 0x800))(this, v);
    }
    void SetMenuItem848(s32 id, const char* txt, void* kv, void* userData)
    {
        typedef void (*Fn)(VGuiPanel*, s32, const char*, void*, void*);
        (*(Fn*)((u8*)vtable + 0x848))(this, id, txt, kv, userData);
    }
    bool HasMenuItem858(s32 id)
    {
        typedef bool (*Fn)(VGuiPanel*, s32);
        return (*(Fn*)((u8*)vtable + 0x858))(this, id);
    }
    u16 SetTextW880(const void* wtext)
    {
        typedef u16 (*Fn)(VGuiPanel*, const void*);
        return (*(Fn*)((u8*)vtable + 0x880))(this, wtext);
    }
    u16 SetTextA888(const char* text)
    {
        typedef u16 (*Fn)(VGuiPanel*, const char*);
        return (*(Fn*)((u8*)vtable + 0x888))(this, text);
    }
    void SetArmed8C8(bool b)
    {
        typedef void (*Fn)(VGuiPanel*, bool);
        (*(Fn*)((u8*)vtable + 0x8C8))(this, b);
    }
    void DoClick938()
    {
        typedef void (*Fn)(VGuiPanel*);
        (*(Fn*)((u8*)vtable + 0x938))(this);
    }
    void SetSortCol9D8(void* kv)
    {
        typedef void (*Fn)(VGuiPanel*, void*);
        (*(Fn*)((u8*)vtable + 0x9D8))(this, kv);
    }
    void ClearSortCol9E0(s32 v)
    {
        typedef void (*Fn)(VGuiPanel*, s32);
        (*(Fn*)((u8*)vtable + 0x9E0))(this, v);
    }
    u8         pad_008[0x38];
    Deletable* m_pSub40; // +0x40
    u8         pad_048[0xC0];
    u8         m_nFlags108; // +0x108
    u8         pad_109[0x217];
    u16        m_nFlags320; // +0x320
    u8         pad_322[0x0E];
    s32        m_nMode330;  // +0x330
};

struct ILocalize
{
    void** vtable;
    const void* Find58(const char* token)
    {
        typedef const void* (*Fn)(ILocalize*, const char*);
        return (*(Fn*)((u8*)vtable + 0x58))(this, token);
    }
};

struct IAppSystem
{
    void** vtable;
    void OnQuit48()
    {
        typedef void (*Fn)(IAppSystem*);
        (*(Fn*)((u8*)vtable + 0x48))(this);
    }
    bool IsQuitF8()
    {
        typedef bool (*Fn)(IAppSystem*);
        return (*(Fn*)((u8*)vtable + 0xF8))(this);
    }
};

struct IVisitor
{
    void** vtable;
    void Visit18()
    {
        typedef void (*Fn)(IVisitor*);
        (*(Fn*)((u8*)vtable + 0x18))(this);
    }
};

struct RBTreeLinks
{
    u16 m_nLeft;
    u16 m_nRight;
};

struct RBTree
{
    typedef bool (*LessFn)(const void*, const void*);
    LessFn m_LessFunc; // +0x00
    u8*    m_pMem;     // +0x08 (node stride 0x10, key at +0x08)
    u8     pad_10[0x10];
    u16    m_nRoot;    // +0x20
};

struct DtorObjA
{
    void**     vtable;
    u8         pad_008[0x278];
    Deletable* m_pSub280; // +0x280
    void**     m_pSubVt;  // +0x288
    u8         pad_290[0x28];
    void*      m_pKV;     // +0x2B8
    void*      m_pBuf;    // +0x2C0
};

struct DtorObjB
{
    void** vtable;
    u8     pad_008[0x280];
    void*  m_pBufA; // +0x288
    void*  m_pBufB; // +0x290
    void*  m_pBufC; // +0x298
};

struct LabelImageObj : public VGuiPanel
{
    void* m_p288; // wait base is wrong, use raw
};

struct RawLabelObj
{
    void** vtable;
    u8     pad_008[0x280];
    void*  m_pImage; // +0x288
    u8     pad_290[0x69];
    u8     m_nF9;    // +0x2F9
    u8     m_nFA;    // +0x2FA
    u8     m_nFB;    // +0x2FB
    u8     m_nFC;    // +0x2FC
};

struct Win32Msg
{
    u8 raw[0x30];
};

struct FontTableEntry
{
    void* m_pRanges; // +0x00
    u8    pad_08[0x10];
    s32   m_nCount;  // +0x18
    u8    pad_1C[0x04];
    u64   m_nDef20;  // +0x20
    s32   m_nFlags;  // +0x28
    u8    pad_2C[0x04];
}; // size 0x30

struct LinkedNode
{
    s32 m_nNext; // +0x00
    s32 m_nPrev; // +0x04
    u8  pad_08[0x18];
}; // size 0x20

struct BuildNavCombo
{
    void**     vtable;
    u8         pad_008[0x768];
    VGuiPanel* m_pMenu; // +0x770
};

struct ListColEntry
{
    VGuiPanel* m_pHeader; // +0x00
    u8         pad_08[0x70];
}; // size 0x78

struct ListPanelObj
{
    u8            pad_00[0x288];
    ListColEntry* m_pCols;   // +0x288
    u8            pad_290[0x40];
    u8*           m_pColMap; // +0x2D0
};

extern "C" {

    extern void*           g_vtDtorA_141375858[];
    extern void*           g_vtSubA_141376200[];
    extern void*           g_vtDtorB_14137a100[];
    extern IKVAlloc        g_KVAlloc_141f105c0;
    extern ILocalize*      g_pLocalize_14d40b388;
    extern IAppSystem      g_AppSys_1641e5740;
    extern FontTableEntry* g_pFontTable_1641e62c0;
    extern u8              g_szTokenBuf_16a28ac50[];

    extern LinkedNode*     g_pListNodes_141f0b0d8;
    extern s32             g_nListCount_141f0b0e0;
    extern s32             g_nListHead_141f0b0f0;
    extern s32             g_nListSize_141f0b0f4;
    extern s32             g_nListFree_141f0b0f8;
    extern s32             g_nListMax_141f0b0fc;

    extern s32 (__stdcall *__imp_PeekMessage_141296d08)(Win32Msg* msg, void* h, u32 mn, u32 mx, u32 rem);
    extern s32 (__stdcall *__imp_GetMessage_141296b60)(Win32Msg* msg, void* h, u32 mn, u32 mx);
    extern s32 (__stdcall *__imp_TranslateMessage_141296b10)(Win32Msg* msg);
    extern s32 (__stdcall *__imp_DispatchMessage_141296c98)(Win32Msg* msg);

    extern RBTreeLinks*    RBTree_GetLinks_140481d30(RBTree* self, u16 idx);
    extern void            DtorA_Cleanup_1404c8f60(DtorObjA* self, s32 flags);
    extern IAllocator*     GetMemAlloc_140462930();
    extern void            KeyValues_Clear_140473210(void* kv);
    extern void            Panel_BaseDtor_1404c3050(void* self);
    extern void            LabelImage_SetText_1404fee10(void* img, const char* txt, void* a, void* b);
    extern void*           FontTable_AddGlyphs_140532b60(void* tab, const char* name, s32 tall, s32 weight, s32 blur, s32 scanlines, s32 flags);
    extern void            FontEntry_Init_140531600(FontTableEntry* entry, void* font, s32 flags, s32 max);
    extern s32*            ListNode_Get_14053c220(void* unused, s32 idx);
    extern s32             isspace_1411bac6c(s32 c);
    extern void*           KV_CtorStr_140472dc0(void* mem, const char* name, const char* key, const char* val);
    extern void*           KV_CtorInt_140472fb0(void* mem, const char* name, const char* key, s32 val);
    extern s32             KeyCode_Translate_1402298b0(s32 code);
    extern void            Button_OnKeyReleased_1404c7880(VGuiPanel* self, s32 code);
}













// @decomp va=0x140517ff0 symbol=sub_140517ff0 status=cleaned name=sub_140517ff0 subsys=vgui_and_input
void sub_140517ff0(IVisitor* visitor, VGuiPanel* panel, bool includeHidden)
{
    for (s32 i = 0; i < panel->GetChildCount150(); ++i)
    {
        VGuiPanel* child = panel->GetChild158(i);
        if (includeHidden || child->IsVisible130())
            sub_140517ff0(visitor, child, includeHidden);
    }
    ((IVisitor*)panel->m_pSub40)->Visit18();
}



// @decomp va=0x140493930 symbol=sub_140493930 status=cleaned name=sub_140493930 subsys=vgui_and_input
u8* sub_140493930(const char** ppData)
{
    const char* data = *ppData;
    g_szTokenBuf_16a28ac50[0] = 0;
    while (!isspace_1411bac6c(*data))
    {
        if (*data == '\0')
            break;
        ++data;
    }
    s32 len = 0;
    while (isspace_1411bac6c(data[len]))
    {
        g_szTokenBuf_16a28ac50[len] = (u8)data[len];
        ++len;
    }
    g_szTokenBuf_16a28ac50[len] = 0;
    *ppData = data + len;
    return g_szTokenBuf_16a28ac50;
}







} // namespace AgS4eVgui2
#undef g_pMemAlloc_14d40b538

// ===========================================================================
// From ag_s4e_vgui_16.cpp
// ===========================================================================
#define g_pIPanel_14d40b358 (*(IPanel**)(&::g_pIPanel_14d40b358))
#define g_pISurface_14d40b3b0 (*(ISurface**)(&::g_pISurface_14d40b3b0))
#define g_pIInput_14d40b3b8 (*(IInput**)(&::g_pIInput_14d40b3b8))
#define g_pIInput2_14d40b350 (*(IInput**)(&::g_pIInput2_14d40b350))
#define g_pIVGui_14d40b3c0 (*(IVGui**)(&::g_pIVGui_14d40b3c0))
namespace AgW5_4 {

struct IPanelVtbl {
    void* pad0[12];
    void (*GetSize)(void* self, u64 panel, s32* w, s32* h);         // +0x60
    void* pad13[20];
    s32 (*GetChildCount)(void* self, u64 panel);                    // +0x108
    u64 (*GetChild)(void* self, u64 panel, s32 idx);                // +0x110
    void* pad35[43];
    void* (*Client)(void* self, u64 panel, void* tag);              // +0x270
};
struct IPanel { IPanelVtbl* vtbl; };

struct ISurfaceVtbl {
    void* pad0[14];
    void (*DrawSetColor)(void* self, s32 r, s32 g, s32 b, s32 a);   // +0x70
    void* pad15[54];
    void (*UnlockCursor)(void* self, void* cur);                    // +0x228
};
struct ISurface { ISurfaceVtbl* vtbl; };

struct IInputVtbl {
    void* pad0[4];
    u64 (*GetMouseFocus)(void* self);                               // +0x20
    void* pad5[3];
    void (*GetCursorPos)(void* self, s32* x, s32* y);               // +0x40
    void (*SetAppModalSurface)(void* self, void* p);                // +0x48
};
struct IInput { IInputVtbl* vtbl; };

struct IVGuiVtbl {
    void* pad0[19];
    u64 (*HandleToPanel)(void* self, s64 handle);                   // +0x98
    void* pad20[3];
    void (*PostMessage)(void* self, u64 target, void* msg, u64 from, float delay); // +0xb8
};
struct IVGui { IVGuiVtbl* vtbl; };

struct ICmdLineVtbl {
    void* pad0[4];
    const char* (*CheckParm)(void* self, const char* psz, const char** ppsz); // +0x20
};
struct ICmdLine { ICmdLineVtbl* vtbl; };

struct IKeyValuesMgrVtbl {
    void* pad0[2];
    void (*FreeKeyValues)(void* self, void* kv);                    // +0x10
};
struct IKeyValuesMgr { IKeyValuesMgrVtbl* vtbl; };

struct ISystemInternalVtbl {
    void* pad0[109];
    void (*vfunc_109)(void* self);                                  // +0x368
};
struct ISystemInternal { ISystemInternalVtbl* vtbl; };

struct VGuiPanelListVtbl {
    void* pad0[77];
    void (*UnregisterPanel)(void* self, void* panel);               // +0x268
};
struct VGuiPanelList { VGuiPanelListVtbl* vtbl; };

struct PanelVtbl {
    u64 (*GetVPanel)(void* self);                                   // +0x00
    void* pad1[3];
    s64 (*GetPanelHandle)(void* self);                              // +0x20
    void (*SetParentHandle)(void* self, s64 h);                     // +0x28
    void* pad6[4];
    void* (*GetCurrentControl)(void* self);                         // +0x50
    void* pad11[4];
    void (*SetDragDrop)(void* self, bool b);                        // +0x78
    void* pad16[3];
    void (*OnMouseCaptureLost)(void* self, s32 x, s32 y, void* p);  // +0x98
    void* pad20[1];
    void (*vfunc_21)(void* self, s32 code, void* p);                // +0xa8
    s32 (*GetControlType)(void* self);                              // +0xb0
    void* pad23[1];
    const char* (*GetName)(void* self);                             // +0xc0
    void* pad25[14];
    bool (*IsVisible)(void* self);                                  // +0x138
    void* pad40[6];
    void* (*GetParent)(void* self);                                 // +0x170
    void* pad47[16];
    bool (*IsEnabled)(void* self);                                  // +0x1f8
    void* pad64[7];
    bool (*CanAcceptDrop)(void* self, void* p);                     // +0x238
    void* pad72[115];
    void (*OnMouseReleased)(void* self);                            // +0x5d8
    void* pad188[17];
    void* (*GetFocusTarget)(void* self);                            // +0x668
    void* pad206[38];
    void* (*GetBuildGroup)(void* self);                             // +0x7a0
};
struct PanelObj { PanelVtbl* vtbl; };

struct FreeablePanelVtbl {
    void (*Delete)(void* self, s32 flags);                          // +0x00
    void* pad1[3];
    s32 (*GetHandle)(void* self);                                   // +0x20
    void (*SetParent)(void* self, s64 parent);                      // +0x28
};
struct FreeablePanel { FreeablePanelVtbl* vtbl; };

// COM interfaces for CSystem shortcut helpers
struct IUnknownVtbl {
    s32 (*QueryInterface)(void* self, const void* riid, void** ppv); // +0x00
    u32 (*AddRef)(void* self);                                       // +0x08
    u32 (*Release)(void* self);                                      // +0x10
};
struct IShellLinkAVtbl {
    s32 (*QueryInterface)(void* self, const void* riid, void** ppv); // +0x00
    u32 (*AddRef)(void* self);                                       // +0x08
    u32 (*Release)(void* self);                                      // +0x10
    s32 (*GetPath)(void* self, char* pszFile, s32 cch, void* pfd, u32 fFlags); // +0x18
    void* pad4[4];
    s32 (*GetWorkingDirectory)(void* self, char* pszDir, s32 cch);   // +0x40
    s32 (*SetWorkingDirectory)(void* self, const char* pszDir);      // +0x48
    s32 (*GetArguments)(void* self, char* pszArgs, s32 cch);         // +0x50
    s32 (*SetArguments)(void* self, const char* pszArgs);            // +0x58
    void* pad12[8];
    s32 (*SetPath)(void* self, const char* pszFile);                 // +0xa0
};
struct IShellLinkA { IShellLinkAVtbl* vtbl; };

struct IPersistFileVtbl {
    s32 (*QueryInterface)(void* self, const void* riid, void** ppv); // +0x00
    u32 (*AddRef)(void* self);                                       // +0x08
    u32 (*Release)(void* self);                                      // +0x10
    void* pad3[2];
    s32 (*Load)(void* self, const u16* pszFileName, u32 dwMode);     // +0x28
    s32 (*Save)(void* self, const u16* pszFileName, s32 fRemember);  // +0x30
};
struct IPersistFile { IPersistFileVtbl* vtbl; };

struct IImageVtbl {
    void (*Paint)(void* self);                                       // +0x00
    void (*SetPos)(void* self, s32 x, s32 y);                        // +0x08
    void* pad2[1];
    void (*GetSize)(void* self, s32* w, s32* h);                     // +0x18
    void (*SetSize)(void* self, s32 w, s32 h);                       // +0x20
    void (*SetColor)(void* self, u32 col);                           // +0x28
};
struct IImage { IImageVtbl* vtbl; };

struct IMaterialVarVtbl {
    void* pad0[14];
    void (*SetIntValue)(void* self, s32 val);                        // +0x70
};
struct IMaterialVar { IMaterialVarVtbl* vtbl; };

struct IMaterialVtbl {
    void* pad0[12];
    void (*IncrementReferenceCount)(void* self);                     // +0x60
    void* pad13[86];
    u16 (*FindVarFast)(void* self, const char* name, u32* token, u32 flags); // +0x318
    void* pad100[6];
    IMaterialVar* (*GetVarByIndex)(void* self, u16 idx);             // +0x350
};
struct IMaterial { IMaterialVtbl* vtbl; };

struct TexDictVtbl {
    void* pad0[3];
    bool (*IsValidId)(void* self, s32 id);                           // +0x18
};
struct TexDictEntry {
    float s0;                // +0x00
    float t0;                // +0x04
    float s1;                // +0x08
    float t1;                // +0x0c
    IMaterial* mat;          // +0x10
    IMaterialVar* var;       // +0x18
    u8 pad20[0x04];
    s32 w;                   // +0x24
    s32 h;                   // +0x28
    u8 pad2c[0x0c];
    u32 flags;               // +0x38
    u32 pad3c;
    void* field40;           // +0x40
    u8 pad48[0x08];
}; // size 0x50
struct TexDict {
    TexDictVtbl* vtbl;
    TexDictEntry* entries;   // +0x08
};

struct CursorEntry {
    s32 id;                  // +0x00
    s32 pad04;
    void* hIcon1;            // +0x08
    void* hIcon2;            // +0x10
    u8 pad18[0x28];
    const char* name;        // +0x40
}; // size 0x48

struct SurfaceWindow {
    void* hwnd;              // +0x00
    void* hdc;               // +0x08
    void* hrgnTemp;          // +0x10
    void* hOldObj;           // +0x18
    u8 pad20[0x10];
    void* hrgn;              // +0x30
    s32 w;                   // +0x38
    s32 h;                   // +0x3c
};

struct SurfaceWinInfoVtbl {
    void* pad0[2];
    SurfaceWindow* (*GetWindow)(void* self);                         // +0x10
    void* pad3[15];
    void (*GetSize)(void* self, s32* w, s32* h);                     // +0x90
};
struct SurfaceWinInfo { SurfaceWinInfoVtbl* vtbl; };

extern "C" {

    extern ICmdLine g_CmdLine_141f07600;
    extern u8 g_bCmdLineInit_167208b0d;
    extern u8 g_bDragging_14d410873;
    extern void* g_hDragCursor_14d4108c0;
    extern u8 g_bSomeFlag_14d4108bc;
    extern u8 g_PanelTag_167f4faf0;
    extern const char g_szClientDLL_141381fa8[];
    extern const char g_szTools_14132dac0[];
    extern const char g_szVguiSlash_141395420[];
    extern const char g_szBaseTexture_141358268[];
    extern IKeyValuesMgr g_KeyValuesMgr_141f105c0;
    extern ISystemInternal* g_pSysInternal_14d410958;
    extern VGuiPanelList g_VGuiPanelList_1641e58d0;
    extern u8 g_TypeDesc_Panel_1428825b0;
    extern u8 g_TypeDesc_Editable_1428825d8;
    extern const u8 CLSID_ShellLink_1412ecd40[];
    extern const u8 IID_IShellLinkA_1412a5700[];
    extern const u8 IID_IPersistFile_1412ecd20[];

    extern s32 (*__imp_CoCreateInstance_1412972f0)(const void* rclsid, void* pUnkOuter, u32 dwClsContext, const void* riid, void** ppv);
    extern s32 (*__imp_MultiByteToWideChar_141296900)(u32 cp, u32 flags, const char* src, s32 cbSrc, u16* dst, s32 cchDst);
    extern s32 (*__imp_DestroyCursor_141296260)(void* h);
    extern void* (*__imp_GetDC_141296c78)(void* hwnd);
    extern void* (*__imp_CreateRectRgn_141296228)(void* hdc, s32 w, s32 h);
    extern s32 (*__imp_DeleteObject_141296248)(void* h);
    extern void* (*__imp_SelectObject_141296230)(void* hdc, void* h);
    extern void* (*__imp_CreateCompatibleBitmap_141296238)(void* hdc);
    extern s32 (*__imp_ReleaseDC_141296ab8)(void* hwnd, void* hdc);

    void _strlwr_1411c1878(char* s);
    s32 V_stricmp_140466d30(const char* a, const char* b);
    void KeyValues_Delete_140473210(void* kv);
    void* __RTDynamicCast_14119fa5c(void* inptr, long vfDelta, void* srcType, void* targetType, s32 isRef);
    void* Panel_Cast1_1404d3a90(void* p);
    void* Panel_Cast2_1404d3930(void* p);
    void* Panel_Cast3_1404d3e40(void* p, s32 a2);
    void* Panel_Cast4_1404d3bf0(void* p, s32 a2);
    CursorEntry* Win32Surf_FindCursor_140513550(void* self, s32 id);
    CursorEntry* Win32Surf_AllocCursor_140513650(void* self, s32 id);
    bool Win32Surf_LoadCursor_140516620(void* self, CursorEntry* entry, const char* name);
    const char* V_stristr_14047c870(const char* s, const char* sub);
    void TexDict_ResetEntry_140539630(TexDictEntry* entry);
    void UtlVecInt_Grow_1401e9c50(void* vec);
    s32 ListCol_GetWidth_1404c8c90(void* header);
}

// ---------------------------------------------------------------------------
// 0x1404ff3c0 (243 B) sub_1404ff3c0
// ---------------------------------------------------------------------------
static __forceinline s32 HexWCharToNibble(u16 ch) {
    if ((u16)(ch - '0') <= 9)
        return ch - '0';
    if ((u16)(ch - 'A') <= 5)
        return ch - 'A' + 10;
    if ((u16)(ch - 'a') <= 5)
        return ch - 'a' + 10;
    return -1;
}



// ---------------------------------------------------------------------------
// 0x140512c90 (330 B) CSystem_GetShortcutTarget
// ---------------------------------------------------------------------------


// ---------------------------------------------------------------------------
// 0x140512de0 (344 B) CSystem_ModifyShortcutTarget
// ---------------------------------------------------------------------------


// ---------------------------------------------------------------------------
// 0x140516020 (245 B) CWin32Surface_vfunc_40
// ---------------------------------------------------------------------------
struct Win32SurfCursor {
    u8 pad0[0x170];
    CursorEntry* curCursor;  // +0x170
};



// ---------------------------------------------------------------------------
// 0x140517920 (286 B) CWin32Surface_vfunc_107
// ---------------------------------------------------------------------------


// ---------------------------------------------------------------------------
// 0x1404841c0 (303 B) AnimatingImagePanel_vfunc_134
// ---------------------------------------------------------------------------
struct AnimImagePanelVtbl {
    u64 (*GetVPanel)(void* self);                                   // +0x00
};
struct AnimImagePanel {
    AnimImagePanelVtbl* vtbl;
    u8 pad08[0x274];
    s32 curFrame;            // +0x27c
    u8 pad280[0x08];
    IImage** frames;         // +0x288
    u8 pad290[0x10];
    s32 frameCount;          // +0x2a0
    u8 pad2a4[0x0e];
    u8 bScaleImage;          // +0x2b2
};



// ---------------------------------------------------------------------------
// 0x14053a210 (288 B) CTextureDictionary_vfunc_6
// ---------------------------------------------------------------------------


// ---------------------------------------------------------------------------
// 0x14048e3f0 (302 B) BuildGroup_vfunc_22
// ---------------------------------------------------------------------------
struct BuildGroupObjVtbl {
    void* pad0[10];
    void* (*GetCurrentControl)(void* self);                         // +0x50
    void* pad11[8];
    void (*OnMouseCaptureLost)(void* self, s32 x, s32 y, void* p);  // +0x98
    void* pad20[1];
    void (*vfunc_21)(void* self, s32 code, void* p);                // +0xa8
};
struct BuildGroupObj {
    BuildGroupObjVtbl* vtbl;
    u8 pad08[0x24];
    u8 bActive;              // +0x2c
    u8 pad2d[0x5b];
    s64 targetHandle;        // +0x88
};

// @decomp va=0x14048e3f0 symbol=BuildGroup_vfunc_22 status=cleaned name=vgui::BuildGroup::vfunc_22 subsys=vgui_and_input
bool BuildGroup_vfunc_22(BuildGroupObj* self, s32 code, PanelObj* panel) {
    if (self->targetHandle != -1) {
        u64 vp = g_pIVGui_14d40b3c0->vtbl->HandleToPanel(g_pIVGui_14d40b3c0, self->targetHandle);
        if (vp && g_pIPanel_14d40b358->vtbl->Client(g_pIPanel_14d40b358, vp, &g_PanelTag_167f4faf0)) {
            if (self->bActive && panel != self->vtbl->GetCurrentControl(self)) {
                s32 x, y;
                g_pIInput_14d40b3b8->vtbl->GetCursorPos(g_pIInput_14d40b3b8, &x, &y);
                self->vtbl->OnMouseCaptureLost(self, x, y, panel);
            }
            return true;
        }
    }

    if (panel->vtbl->GetParent(panel)) {
        PanelObj* ep = (PanelObj*)__RTDynamicCast_14119fa5c(panel->vtbl->GetParent(panel), 0, &g_TypeDesc_Panel_1428825b0, &g_TypeDesc_Editable_1428825d8, 0);
        if (ep) {
            BuildGroupObj* bg = (BuildGroupObj*)ep->vtbl->GetBuildGroup(ep);
            if (bg && bg != self) {
                bg->vtbl->vfunc_21(bg, code, panel);
            }
        }
    }
    return false;
}

// ---------------------------------------------------------------------------
// 0x1404a1d70 (303 B) FocusNavGroup_vfunc_1
// ---------------------------------------------------------------------------
struct FocusNavGroup {
    u8 pad0[0x20];
    PanelObj* curPanel;      // +0x20
};



// ---------------------------------------------------------------------------
// 0x1404cdb60 (310 B) shared_vfunc_4cdb60
// ---------------------------------------------------------------------------


// ---------------------------------------------------------------------------
// 0x1404c7150 (243 B) shared_vfunc_4c7150
// ---------------------------------------------------------------------------


// ---------------------------------------------------------------------------
// 0x140528690 (327 B) CVGui_FreePanel
// ---------------------------------------------------------------------------
struct PanelHandleSlot {
    s32 serial;              // +0x00
    s32 pad04;
    void* ptr;               // +0x08
}; // size 0x10

struct CVGuiVtbl {
    void* pad0[22];
    void (*RemovePanel)(void* self, FreeablePanel* p);              // +0xb0
};
struct CVGui {
    CVGuiVtbl* vtbl;
    s32 activeCount;         // +0x08
    s32 pad0c;
    PanelHandleSlot* slots;  // +0x10
    u8 pad18[0x10];
    u32 maxSlots;            // +0x28
    u32 pad2c;
    s32* freeList;           // +0x30
    s64 freeAlloc;           // +0x38
    s64 freeGrow;            // +0x40
    s32 freeCount;           // +0x48
};



// ---------------------------------------------------------------------------
// 0x1404b4530 (326 B) ListPanel_vfunc_295
// ---------------------------------------------------------------------------
struct ListPanelBoundsVtbl {
    void* pad0[308];
    float (*GetVisibleRowCount)(void* self);                        // +0x9a0
    s32 (*GetFirstVisibleRow)(void* self);                          // +0x9a8
};
struct ListPanelBounds {
    ListPanelBoundsVtbl* vtbl;
    u8 pad08[0x280];
    u8* columns;             // +0x288 (stride 0x78)
    u8 pad290[0x40];
    u8* colOrder;            // +0x2d0
    u8 pad2d8[0x10];
    s32 colCount;            // +0x2e8
    u8 pad2ec[0x5c];
    s32 rowCount;            // +0x348
    u8 pad34c[0x40];
    s32 rowHeight;           // +0x38c
    u8 pad390[0x44];
    s32 padX;                // +0x3d4
    s32 padY;                // +0x3d8
};


} // namespace AgW5_4
#undef g_pIPanel_14d40b358
#undef g_pISurface_14d40b3b0
#undef g_pIInput_14d40b3b8
#undef g_pIInput2_14d40b350
#undef g_pIVGui_14d40b3c0

// ===========================================================================
// From ag_s4e_vgui_kv3.cpp
// ===========================================================================
#define g_pMemAlloc_14d40b538 (*(IAllocator**)(&::g_pMemAlloc_14d40b538))
// VGUI ApplySettings, GetSettings, sort comparators, and KeyValues message handlers (288-385B).


namespace AgS4eVguiKv3
{

struct IKeyValuesSystem
{
    void** vtable;
    void* AllocKeyValuesMemory(s32 size)
    {
        typedef void* (*Fn)(IKeyValuesSystem*, s32);
        return (*(Fn*)((u8*)vtable + 0x08))(this, size);
    }
    s32 GetSymbolForStringCaseSensitive(s32& caseInsensitive, const char* name, bool bCreate)
    {
        typedef s32 (*Fn)(IKeyValuesSystem*, s32&, const char*, bool);
        return (*(Fn*)((u8*)vtable + 0x50))(this, caseInsensitive, name, bCreate);
    }
};

struct KeyValues
{
    u32 m_iKeyName;
    u32 pad_04;
    u64 m_u08;
    u64 m_u10;
    u64 m_u18;
    u8  pad_20[0x08];
    s32 m_iDataType;
    u32 pad_2C;
    u64 m_u30;
    u64 m_u38;
    u64 m_u40;
    u8  pad_48[0x08];
}; // size 0x50

struct KVNodeRaw
{
    u8             pad_00[0x08];
    const char*    m_pStr;   // +0x08
    const wchar_t* m_pWStr;  // +0x10
    s64            m_nVal;   // +0x18
    u8             pad_20[0x08];
    s8             m_nType;  // +0x28
};

struct IAllocator
{
    void** vtable;
    void* Alloc08(size_t sz)
    {
        typedef void* (*Fn)(IAllocator*, size_t);
        return (*(Fn*)((u8*)vtable + 0x08))(this, sz);
    }
    void Free28(void* p)
    {
        typedef void (*Fn)(IAllocator*, void*);
        (*(Fn*)((u8*)vtable + 0x28))(this, p);
    }
};

struct ILocalize
{
    void** vtable;
    const wchar_t* Find58(const char* token)
    {
        typedef const wchar_t* (*Fn)(ILocalize*, const char*);
        return (*(Fn*)((u8*)vtable + 0x58))(this, token);
    }
    void ConvertUnicodeToANSI70(const wchar_t* src, char* dst, s32 size)
    {
        typedef void (*Fn)(ILocalize*, const wchar_t*, char*, s32);
        (*(Fn*)((u8*)vtable + 0x70))(this, src, dst, size);
    }
    s32 FindIndex78(const char* token)
    {
        typedef s32 (*Fn)(ILocalize*, const char*);
        return (*(Fn*)((u8*)vtable + 0x78))(this, token);
    }
    const wchar_t* GetValueByIndexA8(s32 idx)
    {
        typedef const wchar_t* (*Fn)(ILocalize*, s32);
        return (*(Fn*)((u8*)vtable + 0xA8))(this, idx);
    }
};

struct IScheme
{
    void** vtable;
    s32 Scale78(s32 axis, s32 val)
    {
        typedef s32 (*Fn)(IScheme*, s32, s32);
        return (*(Fn*)((u8*)vtable + 0x78))(this, axis, val);
    }
};

struct IVGuiPanelMgr
{
    void** vtable;
    void GetSize60(void* vp, s32* w, s32* h)
    {
        typedef void (*Fn)(IVGuiPanelMgr*, void*, s32*, s32*);
        (*(Fn*)((u8*)vtable + 0x60))(this, vp, w, h);
    }
    void* PanelFromVPanel270(void* vp, void* tag)
    {
        typedef void* (*Fn)(IVGuiPanelMgr*, void*, void*);
        return (*(Fn*)((u8*)vtable + 0x270))(this, vp, tag);
    }
};

struct IPanelHandleMgr
{
    void** vtable;
    void* Resolve98(u64 handle)
    {
        typedef void* (*Fn)(IPanelHandleMgr*, u64);
        return (*(Fn*)((u8*)vtable + 0x98))(this, handle);
    }
    void PostMessageB8(void* target, KeyValues* kv, void* from, float delay)
    {
        typedef void (*Fn)(IPanelHandleMgr*, void*, KeyValues*, void*, float);
        (*(Fn*)((u8*)vtable + 0xB8))(this, target, kv, from, delay);
    }
};

struct VGuiPanel
{
    void** vtable;
    void* GetVPanel()
    {
        typedef void* (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x00))(this);
    }
    const char* GetNameC0()
    {
        typedef const char* (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0xC0))(this);
    }
    s32 GetSchemeD0()
    {
        typedef s32 (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0xD0))(this);
    }
    bool IsProportionalD8()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0xD8))(this);
    }
    VGuiPanel* GetParent170()
    {
        typedef VGuiPanel* (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x170))(this);
    }
    void* GetParentVP178()
    {
        typedef void* (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x178))(this);
    }
    void PostMessage1C0(KeyValues* kv)
    {
        typedef void (*Fn)(VGuiPanel*, KeyValues*);
        (*(Fn*)((u8*)vtable + 0x1C0))(this, kv);
    }
    void Invalidate240(s32 a, s32 b)
    {
        typedef void (*Fn)(VGuiPanel*, s32, s32);
        (*(Fn*)((u8*)vtable + 0x240))(this, a, b);
    }
    void GetSettings300(KVNodeRaw* kv)
    {
        typedef void (*Fn)(VGuiPanel*, KVNodeRaw*);
        (*(Fn*)((u8*)vtable + 0x300))(this, kv);
    }
    void* GetItemKV818(s32 itemId)
    {
        typedef void* (*Fn)(VGuiPanel*, s32);
        return (*(Fn*)((u8*)vtable + 0x818))(this, itemId);
    }
    s32 GetSelectedCount8E0()
    {
        typedef s32 (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x8E0))(this);
    }
    bool IsSelected8F8()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x8F8))(this);
    }
    void SelectItem928(s32 itemId, s32 col)
    {
        typedef void (*Fn)(VGuiPanel*, s32, s32);
        (*(Fn*)((u8*)vtable + 0x928))(this, itemId, col);
    }
    s32 GetTabPositionA20()
    {
        typedef s32 (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0xA20))(this);
    }
};

struct RadioBtnObj : public VGuiPanel
{
    u8    pad_008[0x318];
    u16   m_nFlags320;    // +0x320
    u8    pad_322[0x06];
    void* m_pCommand328;  // +0x328
    u8    pad_330[0x46];
    u8    m_bSelected376; // +0x376
    u8    pad_377[0x111];
    s32   m_nSubTab488;   // +0x488
};

struct ListColEntry
{
    VGuiPanel* m_pHeader; // +0x00
    u8         pad_08[0x21];
    u8         m_bHidden; // +0x29
    u8         pad_2A[0x4E];
}; // size 0x78

struct ListItemSlot
{
    u8  pad_00[0x08];
    s32 m_nA;
    s32 m_nB;
}; // size 0x10

struct ListPanelObj : public VGuiPanel
{
    u8            pad_008[0x280];
    ListColEntry* m_pCols;         // +0x288
    u8            pad_290[0x40];
    u8*           m_pColMap;       // +0x2D0
    u8            pad_2D8[0x10];
    s32           m_nColCnt;       // +0x2E8
    u8            pad_2EC[0x08];
    s32           m_nLastBarWidth; // +0x2F4
    ListItemSlot* m_pItems;        // +0x2F8
    s32           m_nItemCap;      // +0x300
    u8            pad_304[0x20];
    s32           m_nItemMax;      // +0x324
    u8            pad_328[0x08];
    s32*          m_pSortOrder;    // +0x330
    u8            pad_338[0x10];
    s32           m_nSortCount;    // +0x348
    u8            pad_34C[0x34];
    s32           m_nCurCol;       // +0x380
    u8            pad_384[0x0C];
    s32*          m_pSelected;     // +0x390
    u8            pad_398[0x10];
    s32           m_nSelCount;     // +0x3A8
    u8            pad_3AC[0x04];
    s32           m_nActive;       // +0x3B0
};

struct BuildGroupObj
{
    u8         pad_00[0x58];
    u64*       m_pHandles;   // +0x58
    u8         pad_60[0x10];
    s32        m_nCount;     // +0x70
    u8         pad_74[0x8C];
    VGuiPanel* m_pExclude[4];// +0x100
    u8         m_bExclude;   // +0x120
};

struct URLLabelObj : public VGuiPanel
{
    u8    pad_008[0x318];
    char* m_pURL320;    // +0x320
    s32   m_nURLLen328; // +0x328
};

struct PanelListPanelObj : public VGuiPanel
{
    u8 pad_008[0x2F8];
    u8 m_bShowScroll300;   // +0x300
    u8 m_bAllowWheel301;   // +0x301
    u8 m_bSetChildW302;    // +0x302
};

struct SectionedListObj : public VGuiPanel
{
    u8  pad_008[0x274];
    s32 m_nLinePadding27C;  // +0x27C
    u8  pad_280[0xDC];
    s32 m_nLineSpacing35C;  // +0x35C
    u8  pad_360[0x20];
    u8  m_bSingleClick380;  // +0x380
    u8  pad_381[0x03];
    f32 m_flFontHeight384;  // +0x384
};

struct MenuParentObj
{
    u8  pad_00[0x35C];
    s32 m_nMode35C; // +0x35C
};

struct MenuItemObj : public VGuiPanel
{
    u8         pad_008[0x468];
    VGuiPanel* m_pSub470;    // +0x470
    u8         m_bCheck478;  // +0x478
    u8         m_bChecked479;// +0x479
};

struct ListSortItem
{
    void* m_pKV;
};

extern "C" {

    extern IKeyValuesSystem g_KVAlloc_141f105c0;
    extern ILocalize*       g_pLocalize_14d40b388;
    extern IScheme*         g_pScheme_14d40b3a8;
    extern IVGuiPanelMgr*   g_pVGui_14d40b358;
    extern IPanelHandleMgr* g_pHandleMgr_14d40b3c0;
    extern u8               g_PanelTag_167f4faf0;
    extern char             g_szEmpty_141324120[];
    extern wchar_t          g_wszEmpty_141357d40[];
    extern const char*      g_pSortKey_14d410868;
    extern u8               g_bSortAsc_14d410870;

    extern IAllocator*      GetMemAlloc_140462930();
    extern void             Button_GetSettings_1404acf90(VGuiPanel* self, void* kv);
    extern void             BasePanel_ApplySettings_1404ca510(VGuiPanel* self, void* kv);
    extern void             Label_ApplySettings_1404ad440(VGuiPanel* self, void* kv);
    extern void             URLLabel_SetURL_14050b980(URLLabelObj* self, const char* url);
    extern KVNodeRaw*       KV_FindKey_1404744e0(void* kv, const char* key, bool create);
    extern const char*      KV_GetString_140474ae0(void* kv, const char* key, const char* def);
    extern const wchar_t*   KV_GetWString_140474c80(void* kv, const char* key, const wchar_t* def);
    extern s32              KV_GetInt_1404748f0(void* kv, const char* key, s32 def);
    extern u64              KV_GetUint64_140474960(void* kv, const char* key);
    extern f32              KV_GetFloat_140474a20(void* kv, const char* key, f32 def);
    extern void             KV_SetStringVal_140474fd0(KVNodeRaw* node, const char* val);
    extern void*            KV_CtorInt_140472fb0(void* mem, const char* name, const char* key, s32 val);
    extern s32              V_stricmp_140466d30(const char* a, const char* b);
    extern s32              ListSort_TieBreak_1404a0900(void* self, ListSortItem* a, ListSortItem* b);
    extern void             MenuItem_Close_140498f70(MenuItemObj* self);
    extern void             MenuItem_OpenSub_1404bd4a0(MenuItemObj* self);
    extern void             BasePanel_OnKeyCodePressed_1404c72b0(VGuiPanel* self, s32 code);
    extern s32              V_snprintf_1401b5a10(char* dst, s32 maxLen, const char* fmt, ...);
}

static __forceinline KeyValues* KeyValues_Ctor(KeyValues* msg, const char* name)
{
    msg->m_iKeyName &= 0xFF000000u;
    reinterpret_cast<u8*>(msg)[3] = 0;
    s32 caseInsensitive = -1;
    msg->m_iDataType = 0;
    msg->m_u38 = 0;
    msg->m_u30 = 0;
    msg->m_u40 = 0;
    msg->m_u08 = 0;
    msg->m_u10 = 0;
    msg->m_u18 = 0;
    s32 sym = g_KVAlloc_141f105c0.GetSymbolForStringCaseSensitive(caseInsensitive, name, true);
    msg->m_iKeyName = (msg->m_iKeyName & 0xFF000000u) | (static_cast<u32>(caseInsensitive) & 0xFFFFFFu);
    reinterpret_cast<u8*>(msg)[3] = static_cast<u8>(sym);
    reinterpret_cast<u16*>(msg)[0x2A / 2] = static_cast<u16>(sym >> 8);
    return msg;
}

static __forceinline s32 KV_ReadInt(void* kv, const char* key, s32 def)
{
    KVNodeRaw* n = KV_FindKey_1404744e0(kv, key, false);
    if (!n)
        return def;
    switch (n->m_nType)
    {
    case 1: return atoi(n->m_pStr);
    case 3: return (s32)*(f32*)&n->m_nVal;
    case 5: return _wtoi(n->m_pWStr);
    case 7: return 0;
    default: return (s32)n->m_nVal;
    }
}

static __forceinline void KV_SetInt(void* kv, const char* key, s32 val)
{
    KVNodeRaw* n = KV_FindKey_1404744e0(kv, key, true);
    if (n)
    {
        *(s32*)&n->m_nVal = val;
        n->m_nType = 2;
    }
}







// @decomp va=0x14048faa0 symbol=BuildGroup_vfunc_7 status=cleaned name=vgui::BuildGroup::vfunc_7 subsys=vgui_and_input
void BuildGroup_vfunc_7(BuildGroupObj* self, void* kv)
{
    for (s32 i = 0; i < self->m_nCount; ++i)
    {
        u64 h = self->m_pHandles[i];
        if (h == 0xFFFFFFFFFFFFFFFFULL)
            continue;
        void* vp = g_pHandleMgr_14d40b3c0->Resolve98(h);
        if (!vp)
            continue;
        VGuiPanel* p = (VGuiPanel*)g_pVGui_14d40b358->PanelFromVPanel270(vp, &g_PanelTag_167f4faf0);
        if (!p)
            continue;
        if (self->m_bExclude)
        {
            bool skip = false;
            for (int j = 0; j < 4; ++j)
            {
                if (p == self->m_pExclude[j])
                {
                    skip = true;
                    break;
                }
            }
            if (skip)
                continue;
        }
        if (V_stricmp_140466d30(p->GetNameC0(), "BuildDialog") == 0)
            continue;
        if (!p->GetNameC0() || !p->GetNameC0()[0])
            continue;
        KVNodeRaw* sub = KV_FindKey_1404744e0(kv, p->GetNameC0(), true);
        p->GetSettings300(sub);
    }
}

















} // namespace AgS4eVguiKv3
#undef g_pMemAlloc_14d40b538

// ===========================================================================
// From ag_s4e_vgui_10.cpp
// ===========================================================================
#define g_pIPanel_14d40b358 (*(IPanel**)(&::g_pIPanel_14d40b358))
#define g_pILocalize_14d40b388 (*(ILocalize**)(&::g_pILocalize_14d40b388))
#define g_pISurface_14d40b3b0 (*(ISurface**)(&::g_pISurface_14d40b3b0))
#define g_pIInput_14d40b3b8 (*(IInput**)(&::g_pIInput_14d40b3b8))
#define g_pMemAlloc_14d40b538 (*(MemAlloc**)(&::g_pMemAlloc_14d40b538))
#define GetMemAlloc_140462930() ((MemAlloc*)(::GetMemAlloc_140462930()))
namespace AgW5_6 {

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int32_t s32;
typedef int64_t s64;

struct MemAllocVtbl {
    void* pad0;
    void* (*Alloc)(void* self, size_t size);
    void* pad2[3];
    void (*Free)(void* self, void* ptr);
};

struct MemAlloc {
    MemAllocVtbl* vtbl;
};

struct IPanelVtbl {
    void* pad0[3];
    void (*GetPos)(void* self, u64 panel, s32* x, s32* y);          // +0x18
    void* pad4[8];
    void (*GetSize)(void* self, u64 panel, s32* w, s32* h);         // +0x60
    void* pad13[6];
    void (*GetAbsPos)(void* self, u64 panel, s32* x, s32* y);       // +0x98
};

struct IPanel {
    IPanelVtbl* vtbl;
};

struct ISurfaceVtbl {
    void* pad0[53];
    void (*GetScreenSize)(void* self, s32* w, s32* h);              // +0x1a8
};

struct ISurface {
    ISurfaceVtbl* vtbl;
};

struct IInputVtbl {
    void* pad0[2];
    void (*SetMouseCapture)(void* self, u64 panel);                 // +0x10
    void* pad3[5];
    void (*GetCursorPos)(void* self, s32* x, s32* y);               // +0x40
    void* pad9[9];
    bool (*IsKeyDown)(void* self, s32 code);                        // +0x90
};

struct IInput {
    IInputVtbl* vtbl;
};

struct ILocalizeVtbl {
    void* pad0[11];
    const u16* (*Find)(void* self, const char* name);               // +0x58
};

struct ILocalize {
    ILocalizeVtbl* vtbl;
};

struct HandleEntry {
    s32 serial;
    void* ptr;
};

extern "C" {

    extern HandleEntry* g_HandleTable_1641e4f28;
    extern u32 g_HandleTableSize_1641e4f40;

    void Panel_OnAddChild_14048e710(void* parent, void* child);
    void Panel_OnRemoveChild_14048e780(void* parent, void* child);
    void TextImg_SetText_1404fee10(void* img, const char* text, s32 a3, s32 a4);
    void MenuItem_ApplyKV_1404bd910(void* item, void* kv);
    void ListPanel_FreeItem_1404b1430(void* self, void* item);
    void ListPanel_FreeCol_1404b6360(void* col);
    void CUtlVector_GrowVector_1401e9c50(void* vec);
    void* memmove_14119e100(void* dst, const void* src, size_t n);
    void NavCombo_OnSelChanged_14049c8c0(void* self, s32 sel);
    void NavCombo_BaseKey_1404f6560(void* self, s32 keyCode);
}

static __forceinline MemAlloc* GetMemAlloc() {
    if (!g_pMemAlloc_14d40b538)
        g_pMemAlloc_14d40b538 = GetMemAlloc_140462930();
    return g_pMemAlloc_14d40b538;
}

static __forceinline void* ResolveHandle(u32 h) {
    if (h != 0xFFFFFFFFu) {
        u32 idx = h & 0xFFFFFu;
        if (idx < g_HandleTableSize_1641e4f40) {
            HandleEntry* e = &g_HandleTable_1641e4f28[idx];
            if ((u32)(e->serial & 0x7FFFFFFFu) == (h >> 20) && e->serial >= 0)
                return e->ptr;
        }
    }
    return nullptr;
}

// ---------------------------------------------------------------------------
// 0x140480f00 (210 B) sub_140480f00
// ---------------------------------------------------------------------------
struct MultiListNode {
    u8 pad[0x10];
    u16 prev;
    u16 next;
    u8 pad2[4];
};

struct MultiListHead {
    u16 head;
    u16 tail;
    u16 count;
    u16 pad[2];
};

struct MultiList {
    MultiListNode* nodes;    // +0x00
    u8 pad08[0x10];
    MultiListHead* heads;    // +0x18
    u8 pad20[0x28];
    u16* elemList;           // +0x48
    u8 pad50[0x04];
    s32 maxElems;            // +0x54
};



// ---------------------------------------------------------------------------
// 0x140481700 (242 B) sub_140481700
// ---------------------------------------------------------------------------


// ---------------------------------------------------------------------------
// 0x1404c8f60 (348 B) shared_vfunc_4c8f60
// ---------------------------------------------------------------------------
struct HandlePanel {
    void* vtbl;
    u32 handle;              // +0x08
    u8 pad0c[0xdc];
    u32 parentHandle;        // +0xe8
};



// ---------------------------------------------------------------------------
// 0x1404875a0 (215 B) sub_1404875a0
// ---------------------------------------------------------------------------
struct BoundsPanel {
    u8 pad0[0x310];
    u64 targetPanel;         // +0x310
    s32 x;                   // +0x318
    s32 y;                   // +0x31c
    s32 w;                   // +0x320
    s32 h;                   // +0x324
};

// @decomp va=0x1404875a0 symbol=sub_1404875a0 status=cleaned name=sub_1404875a0 subsys=vgui_and_input
bool sub_1404875a0(BoundsPanel* self) {
    if (!g_pIPanel_14d40b358)
        return false;

    s32 x = 0, y = 0, w, h;
    if (self->targetPanel) {
        g_pIPanel_14d40b358->vtbl->GetSize(g_pIPanel_14d40b358, self->targetPanel, &w, &h);
        g_pIPanel_14d40b358->vtbl->GetPos(g_pIPanel_14d40b358, self->targetPanel, &x, &y);
    } else {
        g_pISurface_14d40b3b0->vtbl->GetScreenSize(g_pISurface_14d40b3b0, &w, &h);
    }

    bool changed = (self->x != x || self->y != y || self->w != w || self->h != h);
    self->x = x;
    self->y = y;
    self->w = w;
    self->h = h;
    return changed;
}

// ---------------------------------------------------------------------------
// 0x14050b980 (215 B) URLLabel_SetURL_14050b980
// ---------------------------------------------------------------------------
struct URLLabel {
    u8 pad0[0x320];
    char* url;               // +0x320
    s32 urlLen;              // +0x328
};



// ---------------------------------------------------------------------------
// 0x1404b1850 (306 B) ListPanel_vfunc_270
// ---------------------------------------------------------------------------
struct ListItemNode {
    void* elem;
    s32 prev;
    s32 next;
};

struct ListPanelClearVtbl {
    void* pad0[72];
    void (*Repaint)(void* self, bool b, s32 a3);                   // +0x240
    void* pad73[213];
    void (*vfunc_286)(void* self);                                  // +0x8f0
};

struct ListPanelClear {
    ListPanelClearVtbl* vtbl;
    u8 pad08[0x280];
    u8* columns;             // +0x288
    u8 pad290[0x20];
    u8* colOrder;            // +0x2b0
    u8 pad2b8[0x10];
    s32 colCount;            // +0x2c8
    u8 pad2cc[0x2c];
    ListItemNode* items;     // +0x2f8
    u8 pad300[0x10];
    s32 head;                // +0x310
    s32 tail;                // +0x314
    s32 freeHead;            // +0x318
    s32 count;               // +0x31c
    s32 pad320;
    s32 totalCount;          // +0x324
    u8 pad328[0x20];
    s32 selCount;            // +0x348
};



// ---------------------------------------------------------------------------
// 0x140511540 (318 B) Menu_vfunc_266
// ---------------------------------------------------------------------------
struct CUtlVectorInt {
    s32* mem;                // +0x00
    s64 allocCount;          // +0x08
    u64 pad10;
    s32 size;                // +0x18
};

struct MenuReorder {
    u8 pad0[0x2f0];
    CUtlVectorInt order;     // +0x2f0
};



// ---------------------------------------------------------------------------
// 0x14050d940 (300 B) Menu_vfunc_265
// ---------------------------------------------------------------------------
struct MenuItemVtbl {
    void* pad0[5];
    void (*InvalidateLayout)(void* self);                           // +0x28
    void* pad6[66];
    void (*Repaint)(void* self, bool b, s32 a3);                   // +0x240
    void* pad73[183];
    void (*SetHotkey)(void* self, u16 ch);                          // +0x800
    void* pad257[15];
    u16 (*GetHotkeyW)(void* self, const u16* wtext);                // +0x880
    u16 (*GetHotkeyA)(void* self, const char* text);                // +0x888
    void* pad274[41];
    void (*SetUserData)(void* self, void* data);                    // +0x9d8
};

struct MenuItemObj {
    MenuItemVtbl* vtbl;
    u8 pad08[0x280];
    void* textImg;           // +0x288
    u8 pad290[0x69];
    u8 b2f9;                 // +0x2f9
    u8 b2fa;                 // +0x2fa
    u8 b2fb;                 // +0x2fb
    u8 b2fc;                 // +0x2fc
};

struct MenuModify {
    u8 pad0[0x298];
    ListItemNode* items;     // +0x298
    u32 allocCount;          // +0x2a0
    u8 pad2a4[0x20];
    s32 maxUsed;             // +0x2c4
    u8 pad2c8[0x88];
    u8 flags;                // +0x350
};



// ---------------------------------------------------------------------------
// 0x1404ddc10 (313 B) RichTextCommon_vfunc_110
// ---------------------------------------------------------------------------
struct RichTextMouseVtbl {
    u64 (*GetVPanel)(void* self);                                   // +0x00
    void* pad1[4];
    void (*InvalidateLayout)(void* self);                           // +0x28
    void* pad6[9];
    void (*vfunc_15)(void* self, s32 a);                            // +0x78
    void* pad16[237];
    void (*vfunc_253)(void* self);                                  // +0x7e8
    void* pad254[35];
    s32 (*vfunc_289)(void* self, s32 x, s32 y);                     // +0x908
    void* pad290[3];
    void (*vfunc_293)(void* self);                                  // +0x928
    void* pad294[4];
    void (*vfunc_298)(void* self);                                  // +0x950
};

struct RichTextMouse {
    RichTextMouseVtbl* vtbl;
    u8 pad08[0x281];
    u8 b289;                 // +0x289
    u8 b28a;                 // +0x28a
    u8 pad28b[0x71];
    s32 cursorPos;           // +0x2fc
    u8 b300;                 // +0x300
    u8 pad301[3];
    s32 selStart;            // +0x304
    s32 selEnd;              // +0x308
};



// ---------------------------------------------------------------------------
// 0x1404e5c90 (306 B) ScrollBarSlider_vfunc_107
// ---------------------------------------------------------------------------
struct ScrollBarSliderVtbl {
    void* pad0[72];
    void (*Repaint)(void* self, bool b, s32 a3);                   // +0x240
    void* pad73[8];
    void (*GetSize)(void* self, s32* w, s32* h);                    // +0x288
    void* pad82[157];
    void (*SetValue)(void* self, s32 val);                          // +0x778
    void* pad240[13];
    void (*vfunc_253)(void* self);                                  // +0x7e8
    void (*vfunc_254)(void* self);                                  // +0x7f0
};

struct ScrollBarSlider {
    ScrollBarSliderVtbl* vtbl;
    u8 pad08[0x273];
    u8 bVertical;            // +0x27b
    u8 bDragging;            // +0x27c
    u8 pad27d[3];
    s32 nobPos0;             // +0x280
    s32 nobPos1;             // +0x284
    s32 dragStartNob0;       // +0x288
    s32 dragStartNob1;       // +0x28c
    s32 dragStartX;          // +0x290
    s32 dragStartY;          // +0x294
    s32 pad298;
    s32 rangeMax;            // +0x29c
    s32 pad2a0;
    s32 rangeWindow;         // +0x2a4
};



// ---------------------------------------------------------------------------
// 0x14049c700 (310 B) CBuildModeNavCombo_vfunc_129
// ---------------------------------------------------------------------------
struct ComboMenuVtbl {
    void* pad0[129];
    void (*OnKeyCodePressed)(void* self, s32 code);                 // +0x408
    void* pad130[137];
    bool (*vfunc_267)(void* self, s32 sel);                         // +0x858
    void* pad268[11];
    void (*vfunc_279)(void* self, s32 sel);                         // +0x8b8
};

struct ComboMenuObj {
    ComboMenuVtbl* vtbl;
    u8 pad08[0x350];
    s32 curSel;              // +0x358
};

struct NavComboVtbl {
    void* pad0[350];
    void (*vfunc_350)(void* self);                                  // +0xaf0
};

struct NavComboObj {
    NavComboVtbl* vtbl;
    u8 pad08[0x768];
    ComboMenuObj* menu;      // +0x770
};


} // namespace AgW5_6
#undef g_pIPanel_14d40b358
#undef g_pILocalize_14d40b388
#undef g_pISurface_14d40b3b0
#undef g_pIInput_14d40b3b8
#undef g_pMemAlloc_14d40b538
#undef GetMemAlloc_140462930

// ===========================================================================
// From ag_s4e_vgui_24.cpp
// ===========================================================================
namespace AgW5_7 {

struct SymOut487790 {
    u16 sym;
};

struct Event487790 {
    u16 w00;                 // +0x00
    u16 sym;                 // +0x02
    float f04;               // +0x04
    u64 q08;                 // +0x08
    u64 q10;                 // +0x10
    float f18;               // +0x18
    float f1c;               // +0x1c
    float f20;               // +0x20
    u32 d24;                 // +0x24
    u32 d28;                 // +0x28
};

extern "C" {

    extern u8 g_SymTable_141F0A400;

    SymOut487790* Sym_Lookup_140480280(void* tbl, u16* outSym);
    void Event_Clear_140487c80(void* self, void* target, u16 sym, u16 mask);
    void Event_Fire_140488060(void* self, void* target, s32 flags, Event487790* ev);
}

// ---------------------------------------------------------------------------
// 0x140487790 (212 B) sub_140487790
// ---------------------------------------------------------------------------
// @decomp va=0x140487790 symbol=sub_140487790 status=cleaned name=sub_140487790 subsys=vgui_and_input
void sub_140487790(void* self, void* target, const char* name, float f04, float f1c, float f20, u32 d14, float f18) {
    (void)name;
    u16 tmp;
    u16 sym = Sym_Lookup_140480280(&g_SymTable_141F0A400, &tmp)->sym;
    Event_Clear_140487c80(self, target, sym, 0xFFFF);

    Event487790 ev;
    *(u64*)&ev.w00 = 0;
    ev.q08 = 0;
    ev.q10 = 0;
    *(u64*)&ev.f18 = 0;
    *(u64*)&ev.f20 = 0;
    ev.d28 = 0;

    ev.w00 = 0;
    ev.sym = sym;
    ev.f04 = f04;
    *(u32*)((u8*)&ev + 0x14) = d14;
    ev.f18 = f18;
    ev.f1c = f1c;
    ev.f20 = f20;
    Event_Fire_140488060(self, target, 0, &ev);
}
} // namespace AgW5_7

// ===========================================================================
// From ag_s4e_vgui_12.cpp
// ===========================================================================
#define g_pMemAlloc_14d40b538 (*(MemAlloc**)(&::g_pMemAlloc_14d40b538))
#define GetMemAlloc_140462930() ((MemAlloc*)(::GetMemAlloc_140462930()))
namespace AgW5_12 {

struct MemAllocVtbl {
    void* pad0;
    void* (*Alloc)(void* self, size_t size);                        // +0x08
    void* pad2;
    void* (*Realloc)(void* self, void* ptr, size_t size);           // +0x18
};
struct MemAlloc { MemAllocVtbl* vtbl; };

struct CUtlVecPtr {
    void** mem;              // +0x00
    s64 allocCount;          // +0x08
    s64 growSize;            // +0x10
    s32 size;                // +0x18
};

struct CUtlVecInt {
    s32* mem;                // +0x00
    s64 allocCount;          // +0x08
    s64 growSize;            // +0x10
    s32 size;                // +0x18
};

struct ListItemNode {
    void* elem;
    s32 prev;
    s32 next;
};

struct ListPanelSortVtbl {
    void* pad0[264];
    void* (*GetItem)(void* self, s32 id);                           // +0x840
};

struct ListPanelSort {
    ListPanelSortVtbl* vtbl;
    u8 pad08[0x280];
    u8* columns;             // +0x288
    u8 pad290[0x20];
    u8* colOrder;            // +0x2b0
    u8 pad2b8[0x10];
    s32 colCount;            // +0x2c8
    u8 pad2cc[0x04];
    u8* sortOrder;           // +0x2d0
    u8 pad2d8[0x20];
    ListItemNode* items;     // +0x2f8
    u8 pad300[0x10];
    s32 head;                // +0x310
};

struct ListPanelDataItem {
    u8 pad0[0x30];
    CUtlVecInt colWidths;    // +0x30 (mem +0x30, alloc +0x38, grow +0x40, size +0x48)
};

struct ListPanelDataRef {
    ListPanelDataItem* item;
    s32 col;
};

typedef s32 (*ListSortFn)(void* self, void* a, void* b);

extern "C" {

    extern ListPanelSort* g_pSortPanel_14d410850;
    extern ListSortFn g_pSortFn2_14d410858;
    extern ListSortFn g_pSortFn1_14d410860;
    extern u8 g_bSortAsc2_14171bc8d;
    extern u8 g_bSortAsc1_14171bc8e;
    extern u8 g_bSortType_14d410870;
    extern const char g_szVguiPrefix_14136d7c0[];

    s32 ListPanel_DefaultSort_1404aeae0(void* self, void* a, void* b);
    void ListPanel_FreeCol_1404b6360(void* col);
    s32 ListPanel_InsertCol_1404b6270(void* col, ListPanelDataRef* ref);
    void CUtlVector_GrowVector_1401e9c50(void* vec);
    void CUtlVecPtr_AddToTail_14029f440(void* vec);
    void* memmove_14119e100(void* dst, const void* src, size_t n);
    void ListLinked_Unlink_1404b6fd0(void* list, s32 idx);
    s32 InputList_AllocRaw_14052e410(void* list);
    void InputList_Unlink_14052e370(void* list, s32 idx);
    void InputCtx_Init_14051bad0(void* ctx);
    s32* RBTree_GetLinks_1404d5370(void* tree, s32 node);
    s32* RBTree_GetLinks_1404d5400(void* tree, s32 node);
    s32* RBTree_GetLinks_14048aa40(void* tree, s32 node);
    s32 V_strnicmp(const char* a, const char* b, size_t n);
}

static __forceinline MemAlloc* GetMemAlloc() {
    if (!g_pMemAlloc_14d40b538)
        g_pMemAlloc_14d40b538 = GetMemAlloc_140462930();
    return g_pMemAlloc_14d40b538;
}

static __forceinline void GrowVecPtrInline(CUtlVecPtr* vec) {
    s64 newAlloc = vec->size + 1;
    if (newAlloc > vec->allocCount) {
        if (vec->growSize >= 0) {
            s64 alloc = vec->allocCount;
            if (vec->growSize) {
                alloc = ((newAlloc - 1) / vec->growSize + 1) * vec->growSize;
            } else {
                if (!alloc)
                    alloc = 4;
                while (alloc < newAlloc)
                    alloc *= 2;
            }
            if (alloc < newAlloc) {
                if (alloc == 0 && newAlloc < 0)
                    alloc = -1;
                else {
                    while (alloc < newAlloc)
                        alloc = (alloc + newAlloc) / 2;
                }
            }
            MemAlloc* memAlloc = g_pMemAlloc_14d40b538;
            vec->allocCount = alloc;
            if (vec->mem) {
                if (!memAlloc) {
                    memAlloc = GetMemAlloc_140462930();
                    g_pMemAlloc_14d40b538 = memAlloc;
                }
                vec->mem = (void**)memAlloc->vtbl->Realloc(memAlloc, vec->mem, (size_t)vec->allocCount * 8);
            } else {
                size_t bytes = (size_t)alloc * 8;
                if (!memAlloc) {
                    memAlloc = GetMemAlloc_140462930();
                    g_pMemAlloc_14d40b538 = memAlloc;
                }
                vec->mem = (void**)memAlloc->vtbl->Alloc(memAlloc, bytes);
            }
        }
    }
}

static __forceinline s32 V_strnicmp_inline(const char* s1, const char* s2, size_t n) {
    while (n--) {
        s32 c1 = *s1++;
        s32 c2 = *s2++;
        if (c1 != c2) {
            s32 l1 = ((u32)(c1 - 'a') <= 25) ? (c1 - 0x20) : c1;
            s32 l2 = ((u32)(c2 - 'a') <= 25) ? (c2 - 0x20) : c2;
            if (l1 != l2)
                return (l1 < l2) ? -1 : 1;
            c1 = l1;
        }
        if (c1 == 0)
            break;
    }
    return 0;
}

// ---------------------------------------------------------------------------
// 0x1404aea30 (165 B) sub_1404aea30
// ---------------------------------------------------------------------------
// @decomp va=0x1404aea30 symbol=sub_1404aea30 status=cleaned name=sub_1404aea30 subsys=vgui_and_input
s32 sub_1404aea30(const s32* a, const s32* b) {
    s32 idA = *a;
    s32 idB = *b;
    void* itemA = g_pSortPanel_14d410850->vtbl->GetItem(g_pSortPanel_14d410850, idA);
    void* itemB = g_pSortPanel_14d410850->vtbl->GetItem(g_pSortPanel_14d410850, idB);

    s32 res = g_pSortFn1_14d410860(g_pSortPanel_14d410850, itemA, itemB);
    if (res == 0) {
        res = g_pSortFn2_14d410858(g_pSortPanel_14d410850, itemA, itemB);
        if (!g_bSortAsc2_14171bc8d)
            res = -res;
        if (res != 0)
            return res;
        return (itemA > itemB) ? 1 : -1;
    }
    if (!g_bSortAsc1_14171bc8e)
        res = -res;
    return res;
}

// ---------------------------------------------------------------------------
// 0x1404b0190 (369 B) sub_1404b0190
// ---------------------------------------------------------------------------


// ---------------------------------------------------------------------------
// 0x1404d40b0 (209 B) sub_1404d40b0
// ---------------------------------------------------------------------------
struct RBTreeNodeStr {
    u8 pad0[0x10];
    const char* key;         // +0x10
    void* val;               // +0x18
}; // size 0x20

struct RBTreeStr {
    bool (*less)(const char** a, const char** b); // +0x00
    RBTreeNodeStr* mem;      // +0x08
    u8 pad10[0x10];
    s32 root;                // +0x20
};



// ---------------------------------------------------------------------------
// 0x1404d4400 (307 B) sub_1404d4400
// ---------------------------------------------------------------------------


// ---------------------------------------------------------------------------
// 0x1404899b0 (319 B) sub_1404899b0
// ---------------------------------------------------------------------------
struct RBTreeWrap {
    u8 pad0[0x30];
    RBTreeStr tree;          // +0x30
};



// ---------------------------------------------------------------------------
// 0x1404ea400 (289 B) SectionedListPanel_vfunc_250
// ---------------------------------------------------------------------------
struct SecItemVtbl {
    void* pad0[86];
    void (*MarkForDeletion)(void* self);                            // +0x2b0
};
struct SecItem { SecItemVtbl* vtbl; };

struct SecListLink {
    ListItemNode* mem;       // +0x00
    u32 allocCount;          // +0x08
    u8 pad0c[0x14];
    s32 freeHead;            // +0x20
    u8 pad24[0x08];
    s32 maxUsed;             // +0x2c
};

struct SecListPanelVtbl {
    void* pad0[72];
    void (*Repaint)(void* self, bool b, s32 a3);                    // +0x240
};

struct SecListPanel {
    SecListPanelVtbl* vtbl;
    u8 pad08[0x2b0];
    SecListLink items;       // +0x2b8
    u8 pad2e8[0x40];
    CUtlVecPtr sorted;       // +0x328
    u8 pad348[0x29];
    u8 bDirty;               // +0x371
};



// ---------------------------------------------------------------------------
// 0x1405058f0 (289 B) sub_1405058f0
// ---------------------------------------------------------------------------
struct TreeSortItem;
struct TreeSortView {
    u8 pad0[0x2e0];
    bool (*sortFunc)(void* a, void* b); // +0x2e0
};

struct TreeSortItem {
    u8 pad0[0x288];
    void* key;               // +0x288
    TreeSortItem** children; // +0x290
    s64 allocCount;          // +0x298
    s64 growSize;            // +0x2a0
    s32 childCount;          // +0x2a8
    u8 pad2ac[0x34];
    TreeSortView* treeView;  // +0x2e0
};



// ---------------------------------------------------------------------------
// 0x140507180 (267 B) sub_140507180
// ---------------------------------------------------------------------------
struct TreeRangeNode {
    u8 pad0[0x27c];
    s32 itemIndex;           // +0x27c
    u8 pad280[0x10];
    TreeRangeNode** children;// +0x290
    u8 pad298[0x10];
    s32 childCount;          // +0x2a8
    u8 pad2ac[4];
    u8 bExpanded;            // +0x2b0
};



// ---------------------------------------------------------------------------
// 0x1404b8c20 (354 B) ListViewPanel_vfunc_250
// ---------------------------------------------------------------------------
struct ListViewItem {
    u8 pad0[0x338];
    void* key;               // +0x338
};

struct ListViewPanelObj {
    u8 pad0[0x288];
    ListItemNode* items;     // +0x288
    u8 pad290[0x10];
    s32 head;                // +0x2a0
    u8 pad2a4[0x1c];
    CUtlVecInt sorted;       // +0x2c0
    bool (*sortFunc)(void* a, void* b); // +0x2e0
};



// ---------------------------------------------------------------------------
// 0x14051bbb0 (253 B) CInputWin32_vfunc_90
// ---------------------------------------------------------------------------
struct InputCtx {
    u8 pad0[0x570];
    u64 q570;
    u64 q578;
    u64 q580;
    u32 d588;
    u32 pad58c;
    u64 q590;
    u64 q598;
    u64 q5a0;
    u64 q5a8;
    u64 q5b0;
    u64 q5b8;
    u8 pad5c0[0x10];
    u8 b5d0;
    u8 pad5d1[7];
    s32 prev;                // +0x5d8
    s32 next;                // +0x5dc
}; // size 0x5e0

struct InputCtxList {
    InputCtx* mem;           // +0x00
    u8 pad08[0x10];
    s32 head;                // +0x18
    s32 tail;                // +0x1c
    s32 pad20;
    s32 count;               // +0x24
};

struct InputWin32Obj {
    u8 pad0[0x948];
    InputCtxList list;       // +0x948
};



// ---------------------------------------------------------------------------
// 0x1404d1be0 (372 B) shared_vfunc_4d1be0
// ---------------------------------------------------------------------------
struct InnerVec4d1 {
    u8 pad0[0x18];
    void** mem;              // +0x18
    u8 pad20[0x10];
    s32 count;               // +0x30
};
struct Obj4d1 {
    u8 pad0[0x30];
    InnerVec4d1* inner;      // +0x30
};



// ---------------------------------------------------------------------------
// 0x140508890 (376 B) CVGuiTree_vfunc_263
// ---------------------------------------------------------------------------
struct TreeSelItem {
    u8 pad0[0x288];
    void* data;              // +0x288
};
struct VGuiTreeObj {
    u8 pad0[0x2f0];
    TreeSelItem** selected;  // +0x2f0
    u8 pad2f8[0x10];
    s32 selectedCount;       // +0x308
};


} // namespace AgW5_12
#undef g_pMemAlloc_14d40b538
#undef GetMemAlloc_140462930

