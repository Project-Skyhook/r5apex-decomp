// @decomp-ltcg
// VGUI shared virtual and helper matched functions (< 400 B).
#include <stdint.h>
#include <string.h>
#include <intrin.h>
#include "tier0/platform.h"

extern "C" {
    extern void* g_pIInput_14d40b3b8;
    extern void* g_pILocalize_14d40b388;
    extern void* g_pIPanel_14d40b358;
    extern void* g_pISurface_14d40b3b0;
    extern void* g_pIVGuiMgr_14d40b3c0;
    extern void* g_pIVGui_14d40b3c0;
    extern void* g_pMemAlloc_14d40b538;
    void* GetMemAlloc_140462930();
}

// ===========================================================================
// From ag_s4e_vgui_1.cpp
// ===========================================================================
// VGUI surface, input, list panel, slider, combo, and layout helpers.


namespace AgS4eVgui1
{

struct VGuiDC
{
    u8    pad_00[0x08];
    void* m_hDC; // +0x08
};

struct VGuiPlatform
{
    void** vtable;
    VGuiDC* GetDC()
    {
        typedef VGuiDC* (*Fn)(VGuiPlatform*);
        return (*(Fn*)((u8*)vtable + 0x10))(this);
    }
};

struct Win32Surface
{
    u8            pad_00[0x58];
    VGuiPlatform* m_pPlatform; // +0x58
    u8            pad_60[0xF8];
    void*         m_hBrush;    // +0x158
};

struct Win32Window
{
    void** vtable;
    void** GetPlatform()
    {
        typedef void** (*Fn)(Win32Window*);
        return (*(Fn*)((u8*)vtable + 0x10))(this);
    }
    bool IsValid130()
    {
        typedef bool (*Fn)(Win32Window*);
        return (*(Fn*)((u8*)vtable + 0x130))(this);
    }
    Win32Window* GetParent168()
    {
        typedef Win32Window* (*Fn)(Win32Window*);
        return (*(Fn*)((u8*)vtable + 0x168))(this);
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
    void Release(s32 flags)
    {
        typedef void (*Fn)(VGuiPanel*, s32);
        (*(Fn*)((u8*)vtable + 0x08))(this, flags);
    }
    void Invalidate28()
    {
        typedef void (*Fn)(VGuiPanel*);
        (*(Fn*)((u8*)vtable + 0x28))(this);
    }
    const char* GetNameC0()
    {
        typedef const char* (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0xC0))(this);
    }
    void* GetParent178()
    {
        typedef void* (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x178))(this);
    }
    void SetInt210(s32 v)
    {
        typedef void (*Fn)(VGuiPanel*, s32);
        (*(Fn*)((u8*)vtable + 0x210))(this, v);
    }
    void Invalidate240(s32 a, s32 b)
    {
        typedef void (*Fn)(VGuiPanel*, s32, s32);
        (*(Fn*)((u8*)vtable + 0x240))(this, a, b);
    }
    void SetBool268(bool b)
    {
        typedef void (*Fn)(VGuiPanel*, bool);
        (*(Fn*)((u8*)vtable + 0x268))(this, b);
    }
    void SetStr338(const char* s)
    {
        typedef void (*Fn)(VGuiPanel*, const char*);
        (*(Fn*)((u8*)vtable + 0x338))(this, s);
    }
    void Func458()
    {
        typedef void (*Fn)(VGuiPanel*);
        (*(Fn*)((u8*)vtable + 0x458))(this);
    }
    void SetMenuPos778(VGuiPanel* owner, s32 x, s32 y, bool flag)
    {
        typedef void (*Fn)(VGuiPanel*, VGuiPanel*, s32, s32, bool);
        (*(Fn*)((u8*)vtable + 0x778))(this, owner, x, y, flag);
    }
    void GetBounds828(s32* x, s32* y, s32* w, s32* h)
    {
        typedef void (*Fn)(VGuiPanel*, s32*, s32*, s32*, s32*);
        (*(Fn*)((u8*)vtable + 0x828))(this, x, y, w, h);
    }
    void GetRangePos830(s32 idx, f32* out)
    {
        typedef void (*Fn)(VGuiPanel*, s32, f32*);
        (*(Fn*)((u8*)vtable + 0x830))(this, idx, out);
    }
    void SetWide888(s32 w)
    {
        typedef void (*Fn)(VGuiPanel*, s32);
        (*(Fn*)((u8*)vtable + 0x888))(this, w);
    }
    void SetBool8C8(bool b)
    {
        typedef void (*Fn)(VGuiPanel*, bool);
        (*(Fn*)((u8*)vtable + 0x8C8))(this, b);
    }
    void OnFlag8E8()
    {
        typedef void (*Fn)(VGuiPanel*);
        (*(Fn*)((u8*)vtable + 0x8E8))(this);
    }
    void OnAct908()
    {
        typedef void (*Fn)(VGuiPanel*);
        (*(Fn*)((u8*)vtable + 0x908))(this);
    }
    bool IsAct920()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x920))(this);
    }
    void OnInit960()
    {
        typedef void (*Fn)(VGuiPanel*);
        (*(Fn*)((u8*)vtable + 0x960))(this);
    }
    void SetState9A8(s32 state, bool b)
    {
        typedef void (*Fn)(VGuiPanel*, s32, bool);
        (*(Fn*)((u8*)vtable + 0x9A8))(this, state, b);
    }
    u8   pad_008[0x318];
    u16  m_nFlags320; // +0x320
    u8   pad_322[0x2E];
    u8   m_nFlags350; // +0x350
};

struct ColorRGBA
{
    u8 r, g, b, a;
};

struct PanelVec
{
    VGuiPanel** m_pData;  // +0x00
    u8          pad_08[0x10];
    s32         m_nCount; // +0x18
};

struct PanelGroup
{
    u8       pad_00[0x08];
    PanelVec m_Vec; // +0x08
};

struct SubBufInfo
{
    u8  pad_00[0x40];
    s32 m_nSize; // +0x40
};

struct StreamOwner
{
    u8          pad_00[0x78];
    SubBufInfo* m_pInfo; // +0x78
};

struct OutMetrics3
{
    s32 m_nX;
    s32 m_nWidth;
    s32 m_nBlocks;
};

struct ListColLabel
{
    void** vtable;
    void SetFont08(void* f)
    {
        typedef void (*Fn)(ListColLabel*, void*);
        (*(Fn*)((u8*)vtable + 0x08))(this, f);
    }
    u8  pad_08[0x2C];
    s32 m_n34;   // +0x34
    u8  m_n38;   // +0x38
};

struct ListColEntry
{
    void* m_pObj; // +0x00
    u8    pad_08[0x70];
}; // size 0x78

struct ListPanelObj
{
    u8            pad_00[0x288];
    ListColEntry* m_pCols;   // +0x288
    u8            pad_290[0x40];
    u8*           m_pColMap; // +0x2D0
};

struct SectionEntry
{
    VGuiPanel* m_pPanel; // +0x00
    s32        m_nA;     // +0x08
    s32        m_nB;     // +0x0C
}; // size 0x10

struct SectionedListObj
{
    u8            pad_00[0x2B8];
    SectionEntry* m_pSections; // +0x2B8
    s32           m_nCap;      // +0x2C0
    u8            pad_2C4[0x20];
    s32           m_nMax;      // +0x2E4
};

struct FontRange
{
    s32        m_nLow;  // +0x00
    s32        m_nHigh; // +0x04
    VGuiPanel* m_pObj;  // +0x08
}; // size 0x10

struct FontTableEntry
{
    FontRange* m_pRanges; // +0x00
    u8         pad_08[0x10];
    s32        m_nCount;  // +0x18
    u8         pad_1C[0x04];
    s32        m_nDefB;   // +0x20
    u8         pad_24[0x0C];
}; // size 0x30

struct InputCtxSlot
{
    void* m_pFocus; // +0x00
    u8    pad_08[0x5D8];
}; // size 0x5E0

struct InputWin32Obj
{
    u8            pad_00[0x368];
    InputCtxSlot  m_DefaultCtx; // +0x368
    InputCtxSlot* m_pCtxArray;  // +0x948
};

struct MatSurfaceObj
{
    u8    pad_00[0x50];
    void* m_pFallback; // +0x50
    u8    pad_58[0xCC];
    s32   m_nHandle;   // +0x124
};

struct MatMgr
{
    void** vtable;
    void* GetObj38(s32 h)
    {
        typedef void* (*Fn)(MatMgr*, s32);
        return (*(Fn*)((u8*)vtable + 0x38))(this, h);
    }
};

struct MatCtx
{
    void** vtable;
    void Release08()
    {
        typedef void (*Fn)(MatCtx*);
        (*(Fn*)((u8*)vtable + 0x08))(this);
    }
    void SetTarget98(void* p, s32 flags)
    {
        typedef void (*Fn)(MatCtx*, void*, s32);
        (*(Fn*)((u8*)vtable + 0x98))(this, p, flags);
    }
};

struct MatSystem
{
    void** vtable;
    MatCtx* GetRenderCtx3F0()
    {
        typedef MatCtx* (*Fn)(MatSystem*);
        return (*(Fn*)((u8*)vtable + 0x3F0))(this);
    }
};

struct SliderObj : public VGuiPanel
{
    s32 m_nMin;      // +0x27C (wait check base!)
};

struct SliderFull
{
    void** vtable;
    void Invalidate28()
    {
        typedef void (*Fn)(SliderFull*);
        (*(Fn*)((u8*)vtable + 0x28))(this);
    }
    void GetBounds828(s32* x, s32* y, s32* w, s32* h)
    {
        typedef void (*Fn)(SliderFull*, s32*, s32*, s32*, s32*);
        (*(Fn*)((u8*)vtable + 0x828))(this, x, y, w, h);
    }
    void GetRangePos830(s32 idx, f32* out)
    {
        typedef void (*Fn)(SliderFull*, s32, f32*);
        (*(Fn*)((u8*)vtable + 0x830))(this, idx, out);
    }
    u8  pad_008[0x274];
    s32 m_nMinPos;   // +0x27C
    s32 m_nMaxPos;   // +0x280
    u8  pad_284[0x10];
    s32 m_nRangeV[2];// +0x294
    s32 m_nRangeH[2];// +0x29C
    s32 m_nValue;    // +0x2A4
    u8  pad_2A8[0x18];
    f32 m_flKnobW;   // +0x2C0
    u8  pad_2C4[0x2C];
    u8  m_nFlags2F0; // +0x2F0
};

struct FontOwnerObj : public VGuiPanel
{
    u8         pad_351[0x23];
    u16        m_hStr; // +0x374
};

struct FontOwnerFull : public VGuiPanel
{
    u8  pad_351[0x23];
    u16 m_hStr; // +0x374
};

struct FontOwnerRaw
{
    void** vtable;
    void OnInit960()
    {
        typedef void (*Fn)(FontOwnerRaw*);
        (*(Fn*)((u8*)vtable + 0x960))(this);
    }
    u8         pad_008[0x148];
    VGuiPanel* m_pChildren[2]; // +0x150
    u8         pad_160[0x214];
    u16        m_hStr;         // +0x374
};

struct StrSymEntry
{
    u8  pad_00[0x08];
    u16 m_nPool; // +0x08
    u16 m_nOff;  // +0x0A
}; // size 0x0C

struct IVGuiPanelMgr
{
    void** vtable;
    void GetSize60(void* vp, s32* w, s32* h)
    {
        typedef void (*Fn)(IVGuiPanelMgr*, void*, s32*, s32*);
        (*(Fn*)((u8*)vtable + 0x60))(this, vp, w, h);
    }
    void PostMessage1F0(void* target, void* kv, void* from)
    {
        typedef void (*Fn)(IVGuiPanelMgr*, void*, void*, void*);
        (*(Fn*)((u8*)vtable + 0x1F0))(this, target, kv, from);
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

struct IKVAlloc
{
    void** vtable;
    void Free10(void* p)
    {
        typedef void (*Fn)(IKVAlloc*, void*);
        (*(Fn*)((u8*)vtable + 0x10))(this, p);
    }
};

struct ComboObj
{
    void** vtable;
    void* GetVPanel()
    {
        typedef void* (*Fn)(ComboObj*);
        return (*(Fn*)((u8*)vtable + 0x00))(this);
    }
    u8         pad_008[0x768];
    VGuiPanel* m_pMenu; // +0x770
    u8         pad_778[0x0C];
    s32        m_nOffX; // +0x784
    s32        m_nOffY; // +0x788
};

struct Rect4
{
    s32 x0, y0, x1, y1;
};

struct ColorVal
{
    u8 r, g, b, a;
};

extern "C" {

    extern s32 (__stdcall *__imp_SetTextColor_141296250)(void* hdc, u32 color);
    extern void* (__stdcall *__imp_CreateSolidBrush_141296198)(s32 a, s32 b, u32 color);
    extern void* (__stdcall *__imp_SelectObject_141296230)(void* hdc, void* obj);
    extern s32 (__stdcall *__imp_DeleteObject_141296260)(void* obj);
    extern void (__stdcall *__imp_PostMsg_141296ac8)(void* hwnd, s32 msg, s32 w);

    extern FontTableEntry* g_pFontTable_1641e62c0;
    extern MatMgr          g_MatMgr_141f0b080;
    extern MatSystem*      g_pMatSys_14d40b320;
    extern StrSymEntry*    g_pStrTable_1641e4fb8;
    extern u8**            g_ppStrPool_1641e4ff0;
    extern VGuiPanel*      g_pSurface_14d40b3b0;
    extern IScheme*        g_pScheme_14d40b3a8;
    extern IVGuiPanelMgr*  g_pVGui_14d40b358;
    extern IKVAlloc        g_KVAlloc_141f105c0;

    extern PanelGroup*   GetPanelGroup_1404bf040(const char* name, s32 id);
    extern void          VecPush_1401e97e0(PanelVec* vec, VGuiPanel** item);
    extern s32           StreamStart_140002a50(StreamOwner* self, void* p2, s32 flags);
    extern s32           StreamOpen_140001300(SubBufInfo* info, void** outHandle);
    extern void          StreamQuery_1400013f0(void* handle, s32 op, Rect4* out);
    extern void          StreamClose_1400012c0(void* handle);
    extern ListColLabel* GetColLabel_1404cdf60(void* col);
    extern void          InputCtxChanged_14051bad0(InputWin32Obj* self, InputCtxSlot* slot);
    extern void          MatSurfFinish_14053f670(MatSurfaceObj* self, void* a, void* b);
    extern s32           atoi_1411add80(const char* s);
    extern void          KeyValues_Clear_140473210(void* kv);
    extern void          MenuUpdate_14050e610(VGuiPanel* menu);
}

























// @decomp va=0x1404ce7b0 symbol=sub_1404ce7b0 status=cleaned name=sub_1404ce7b0 subsys=vgui_and_input
s32 sub_1404ce7b0(s32 defaultVal, const char* str, s32 parentSize, bool proportional, s32 screenAxis)
{
    bool fromRight = false;
    bool fromCenter = false;
    if (str)
    {
        if (*str == 'r' || *str == 'R')
        {
            fromRight = true;
            ++str;
        }
        else if (*str == 'c' || *str == 'C')
        {
            fromCenter = true;
            ++str;
        }
        s32 val = atoi_1411add80(str);
        if (proportional)
            val = g_pScheme_14d40b3a8->Scale78(screenAxis, val);
        if (fromRight)
            return parentSize - val;
        if (fromCenter)
            return parentSize / 2 + val;
        return val;
    }
    return defaultVal;
}









} // namespace AgS4eVgui1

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

























// @decomp va=0x1404c9400 symbol=shared_vfunc_4c9400 status=cleaned name=shared_vfunc_4c9400 subsys=vgui_and_input
void shared_vfunc_4c9400(VGuiPanel* self, const char* cmd)
{
    KeyValues* raw = reinterpret_cast<KeyValues*>(g_KVAlloc_141f105c0.AllocKeyValuesMemory(0x50));
    KeyValues* kv = raw ? KeyValues_Ctor(raw, cmd) : nullptr;
    self->PostMessage1C0(kv);
}



} // namespace AgS4eVgui3
#undef g_pMemAlloc_14d40b538

// ===========================================================================
// From ag_s4e_vgui_5.cpp
// ===========================================================================
// VGUI controls: ListPanel, RichTextCommon, SectionedListPanel, Button,
// MatSystemSurface polyline, and panel tree helpers.


namespace AgS4eVgui5
{

struct IVGuiPanelMgr
{
    void** vtable;
    void GetPos18(void* vp, s32* x, s32* y)
    {
        typedef void (*Fn)(IVGuiPanelMgr*, void*, s32*, s32*);
        (*(Fn*)((u8*)vtable + 0x18))(this, vp, x, y);
    }
    void GetAbsPos98(void* vp, s32* x, s32* y)
    {
        typedef void (*Fn)(IVGuiPanelMgr*, void*, s32*, s32*);
        (*(Fn*)((u8*)vtable + 0x98))(this, vp, x, y);
    }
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

struct IInput
{
    void** vtable;
    void SetMouseCapture10(void* vp)
    {
        typedef void (*Fn)(IInput*, void*);
        (*(Fn*)((u8*)vtable + 0x10))(this, vp);
    }
    void* GetMouseCapture30()
    {
        typedef void* (*Fn)(IInput*);
        return (*(Fn*)((u8*)vtable + 0x30))(this);
    }
};

struct ISurface
{
    void** vtable;
    void GetScreenSize1A8(s32* w, s32* h)
    {
        typedef void (*Fn)(ISurface*, s32*, s32*);
        (*(Fn*)((u8*)vtable + 0x1A8))(this, w, h);
    }
    void GetWorkspace1B0(s32* w, s32* h)
    {
        typedef void (*Fn)(ISurface*, s32*, s32*);
        (*(Fn*)((u8*)vtable + 0x1B0))(this, w, h);
    }
    s32 GetFontTall2C0(s32 font)
    {
        typedef s32 (*Fn)(ISurface*, s32);
        return (*(Fn*)((u8*)vtable + 0x2C0))(this, font);
    }
};

struct ICmdLine
{
    void** vtable;
    s32 CheckParm58(const char* s)
    {
        typedef s32 (*Fn)(ICmdLine*, const char*);
        return (*(Fn*)((u8*)vtable + 0x58))(this, s);
    }
};

struct ISizeQuery
{
    void** vtable;
    void GetSize10(s32* w, s32* h)
    {
        typedef void (*Fn)(ISizeQuery*, s32*, s32*);
        (*(Fn*)((u8*)vtable + 0x10))(this, w, h);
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
    void SetVisible78(bool b)
    {
        typedef void (*Fn)(VGuiPanel*, bool);
        (*(Fn*)((u8*)vtable + 0x78))(this, b);
    }
    bool IsEnabled1F8()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x1F8))(this);
    }
    void SetMode220(s32 mode)
    {
        typedef void (*Fn)(VGuiPanel*, s32);
        (*(Fn*)((u8*)vtable + 0x220))(this, mode);
    }
    void Invalidate240(s32 a, s32 b)
    {
        typedef void (*Fn)(VGuiPanel*, s32, s32);
        (*(Fn*)((u8*)vtable + 0x240))(this, a, b);
    }
    void SetTextW778(const wchar_t* wtext)
    {
        typedef void (*Fn)(VGuiPanel*, const wchar_t*);
        (*(Fn*)((u8*)vtable + 0x778))(this, wtext);
    }
    void GetText790(char* buf, s32 len)
    {
        typedef void (*Fn)(VGuiPanel*, char*, s32);
        (*(Fn*)((u8*)vtable + 0x790))(this, buf, len);
    }
    void Func7F0()
    {
        typedef void (*Fn)(VGuiPanel*);
        (*(Fn*)((u8*)vtable + 0x7F0))(this);
    }
    void Func828()
    {
        typedef void (*Fn)(VGuiPanel*);
        (*(Fn*)((u8*)vtable + 0x828))(this);
    }
    const wchar_t* Lookup8D8(const char* token, wchar_t* buf, s32 len)
    {
        typedef const wchar_t* (*Fn)(VGuiPanel*, const char*, wchar_t*, s32);
        return (*(Fn*)((u8*)vtable + 0x8D8))(this, token, buf, len);
    }
    void SetDirty8E8(bool b)
    {
        typedef void (*Fn)(VGuiPanel*, bool);
        (*(Fn*)((u8*)vtable + 0x8E8))(this, b);
    }
    void SetArmed8F0(bool b)
    {
        typedef void (*Fn)(VGuiPanel*, bool);
        (*(Fn*)((u8*)vtable + 0x8F0))(this, b);
    }
    bool IsSelected8F8()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x8F8))(this);
    }
    bool IsDepressed930()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x930))(this);
    }
    void GetCell930(s32 x, s32 y, s32* row, s32* col)
    {
        typedef void (*Fn)(VGuiPanel*, s32, s32, s32*, s32*);
        (*(Fn*)((u8*)vtable + 0x930))(this, x, y, row, col);
    }
    void DoClick938()
    {
        typedef void (*Fn)(VGuiPanel*);
        (*(Fn*)((u8*)vtable + 0x938))(this);
    }
    bool HitTest950(s32 code)
    {
        typedef bool (*Fn)(VGuiPanel*, s32);
        return (*(Fn*)((u8*)vtable + 0x950))(this, code);
    }
    u8  pad_008[0xF8];
    u8  m_nFlags100; // +0x100
};

struct ListPanelDrag : public VGuiPanel
{
    u8   pad_101[0x22F];
    s32* m_pRowIds;    // +0x330
    u8   pad_338[0x10];
    s32  m_nRowCount;  // +0x348
    u8   pad_34C[0x68];
    s32  m_nDragRow;   // +0x3B4
    s32  m_nDragX;     // +0x3B8
    s32  m_nDragY;     // +0x3BC
    u8   m_bDragging;  // +0x3C0
};

struct TextEntryObj : public VGuiPanel
{
    u8    pad_101[0x66B];
    u8    m_bFlag76C; // +0x76C
    u8    pad_76D[0x03];
    u8    m_Str770[0x30]; // +0x770
    void* m_pSub7A0;  // +0x7A0
};

struct RichTextObj
{
    u8  pad_00[0x30C];
    s32 m_n30C;      // +0x30C
    u8  pad_310[0x04];
    s32 m_nFont;     // +0x314
    u8  pad_318[0x08];
    s32 m_nScale;    // +0x320
    s32 m_nMinLine;  // +0x324
    u8  pad_328[0x58];
    s32 m_n380;      // +0x380
    s32 m_nLinePad;  // +0x384
};

struct ButtonObj : public VGuiPanel
{
    u8  pad_101[0x21F];
    u16 m_nFlags320; // +0x320
    u8  pad_322[0x0E];
    s32 m_nMode330;  // +0x330
};

struct SectionHeaderMgr
{
    void** vtable;
    s32 GetColCount810(s32 sec)
    {
        typedef s32 (*Fn)(SectionHeaderMgr*, s32);
        return (*(Fn*)((u8*)vtable + 0x810))(this, sec);
    }
    s32 GetColWidth830(s32 sec, s32 col)
    {
        typedef s32 (*Fn)(SectionHeaderMgr*, s32, s32);
        return (*(Fn*)((u8*)vtable + 0x830))(this, sec, col);
    }
    u8  pad_008[0x274];
    s32 m_nPad; // +0x27C
};

struct SectionPanelObj
{
    void**            vtable;
    ISizeQuery* GetColItem838(s32 col)
    {
        typedef ISizeQuery* (*Fn)(SectionPanelObj*, s32);
        return (*(Fn*)((u8*)vtable + 0x838))(this, col);
    }
    u8                pad_008[0x318];
    SectionHeaderMgr* m_pParent; // +0x320
    u8                pad_328[0x04];
    s32               m_nSecId;  // +0x32C
};

struct MatSurfaceObj
{
    u8    pad_00[0x50];
    void* m_pFallback; // +0x50
    u8    pad_58[0xCC];
    s32   m_nHandle;   // +0x124
};

struct MatMgr
{
    void** vtable;
    void* GetObj38(s32 h)
    {
        typedef void* (*Fn)(MatMgr*, s32);
        return (*(Fn*)((u8*)vtable + 0x38))(this, h);
    }
};

struct MatCtx
{
    void** vtable;
    void Release08()
    {
        typedef void (*Fn)(MatCtx*);
        (*(Fn*)((u8*)vtable + 0x08))(this);
    }
    void SetTarget98(void* p, s32 flags)
    {
        typedef void (*Fn)(MatCtx*, void*, s32);
        (*(Fn*)((u8*)vtable + 0x98))(this, p, flags);
    }
};

struct MatSystem
{
    void** vtable;
    MatCtx* GetRenderCtx3F0()
    {
        typedef MatCtx* (*Fn)(MatSystem*);
        return (*(Fn*)((u8*)vtable + 0x3F0))(this);
    }
};

struct Vertex16
{
    u8 raw[0x10];
};

struct StrSymEntry
{
    u8  pad_00[0x08];
    u16 m_nPool; // +0x08
    u16 m_nOff;  // +0x0A
}; // size 0x0C

struct ViewportSymList
{
    u8   pad_00[0x280];
    u8   m_Sub[0x70];  // +0x280
    u16* m_pSyms;      // +0x2F0
    u8   pad_2F8[0x10];
    s32  m_nCount;     // +0x308
};

struct InputCtx
{
    u8  pad_00[0x6C];
    s32 m_nActive; // +0x6C
};

extern "C" {

    extern IVGuiPanelMgr* g_pVGui_14d40b358;
    extern IInput*        g_pInput_14d40b3b8;
    extern ISurface*      g_pSurface_14d40b3b0;
    extern u8             g_PanelTag_167f4faf0;
    extern ICmdLine       g_CmdLine_141f07600;
    extern u8             g_bCmdLineInit_167208b0d;
    extern InputCtx*      g_pInputCtx_141f0a918;
    extern MatMgr         g_MatMgr_141f0b080;
    extern MatSystem*     g_pMatSys_14d40b320;
    extern char           g_szEmpty_141324120[];
    extern StrSymEntry*   g_pStrTable_141f0a408;
    extern u8**           g_ppStrPool_141f0a440;

    extern s32 (__stdcall *__imp_MultiByteToWideChar_141296900)(u32 cp, u32 flags, const char* src, s32 srcLen, wchar_t* dst, s32 dstLen);

    extern void ListPanel_OnMouseMove_1404c6fd0(ListPanelDrag* self, s32 x, s32 y);
    extern void UtlStr_Set_14047fa30(void* dst, const char* src, size_t len);
    extern void TextEntry_Post_1404fc680(TextEntryObj* self, s32 flags);
    extern void MatSurf_DrawLine_14053f670(MatSurfaceObj* self, Vertex16* a, Vertex16* b);
    extern void Viewport_Clear_140489ff0(void* sub);
    extern bool Viewport_UpdateSize_1404875a0(ViewportSymList* self);
    extern void Viewport_Load_140484fb0(ViewportSymList* self, const char* name);
}













// @decomp va=0x1404e7ef0 symbol=sub_1404e7ef0 status=cleaned name=sub_1404e7ef0 subsys=vgui_and_input
void sub_1404e7ef0(SectionPanelObj* self, s32 targetCol, s32* outX, s32* outW)
{
    *outX = 0;
    *outW = 0;
    s32 pad = self->m_pParent->m_nPad;
    s32 count = self->m_pParent->GetColCount810(self->m_nSecId);
    for (s32 i = 0; i < count; ++i)
    {
        s32 cw = self->m_pParent->GetColWidth830(self->m_nSecId, i);
        ISizeQuery* item = self->GetColItem838(i);
        if (!item)
            continue;
        s32 w, h;
        item->GetSize10(&w, &h);
        if (cw >= 0)
            w = cw;
        if (i == targetCol)
        {
            *outW = w;
            return;
        }
        *outX += w + pad;
    }
}





} // namespace AgS4eVgui5

// ===========================================================================
// From ag_s4e_vgui_8.cpp
// ===========================================================================
#define g_pMemAlloc_14d40b538 (*(IAllocator**)(&::g_pMemAlloc_14d40b538))
// VGUI input dispatch, layout grid snapping, file load, and KeyValues helpers (248-286B batch).


namespace AgS4eVgui8
{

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
    const char* GetStringForSymbol20(s32 sym)
    {
        typedef const char* (*Fn)(IKeyValuesSystem*, s32);
        return (*(Fn*)((u8*)vtable + 0x20))(this, sym);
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

struct IBaseFileSystem
{
    void** vtable;
    void* Open10(const char* name, const char* mode, const char* pathID)
    {
        typedef void* (*Fn)(IBaseFileSystem*, const char*, const char*, const char*);
        return (*(Fn*)((u8*)vtable + 0x10))(this, name, mode, pathID);
    }
    void Close18(void* fh)
    {
        typedef void (*Fn)(IBaseFileSystem*, void*);
        (*(Fn*)((u8*)vtable + 0x18))(this, fh);
    }
    size_t Size38(void* fh)
    {
        typedef size_t (*Fn)(IBaseFileSystem*, void*);
        return (*(Fn*)((u8*)vtable + 0x38))(this, fh);
    }
};

struct IFileSystem
{
    void** vtable;
    size_t ReadEx1E0(void* dst, size_t size, size_t count, void* fh)
    {
        typedef size_t (*Fn)(IFileSystem*, void*, size_t, size_t, void*);
        return (*(Fn*)((u8*)vtable + 0x1E0))(this, dst, size, count, fh);
    }
};

struct IInput
{
    void** vtable;
    void* GetMouseCaptureA8()
    {
        typedef void* (*Fn)(IInput*);
        return (*(Fn*)((u8*)vtable + 0xA8))(this);
    }
    void ReleaseAppModalSurfaceB0(void* vp)
    {
        typedef void (*Fn)(IInput*, void*);
        (*(Fn*)((u8*)vtable + 0xB0))(this, vp);
    }
    void SetAppModalSurfaceB8()
    {
        typedef void (*Fn)(IInput*);
        (*(Fn*)((u8*)vtable + 0xB8))(this);
    }
};

struct IVGuiPanelMgr
{
    void** vtable;
    void SetPos10(void* vp, s32 x, s32 y)
    {
        typedef void (*Fn)(IVGuiPanelMgr*, void*, s32, s32);
        (*(Fn*)((u8*)vtable + 0x10))(this, vp, x, y);
    }
    void GetPos18(void* vp, s32* x, s32* y)
    {
        typedef void (*Fn)(IVGuiPanelMgr*, void*, s32*, s32*);
        (*(Fn*)((u8*)vtable + 0x18))(this, vp, x, y);
    }
    void SetSize58(void* vp, s32 w, s32 h)
    {
        typedef void (*Fn)(IVGuiPanelMgr*, void*, s32, s32);
        (*(Fn*)((u8*)vtable + 0x58))(this, vp, w, h);
    }
    void GetSize60(void* vp, s32* w, s32* h)
    {
        typedef void (*Fn)(IVGuiPanelMgr*, void*, s32*, s32*);
        (*(Fn*)((u8*)vtable + 0x60))(this, vp, w, h);
    }
    bool HasParent150(void* vp, void* parent)
    {
        typedef bool (*Fn)(IVGuiPanelMgr*, void*, void*);
        return (*(Fn*)((u8*)vtable + 0x150))(this, vp, parent);
    }
    void RequestFocus230(void* vp, KeyValues* kv)
    {
        typedef void (*Fn)(IVGuiPanelMgr*, void*, KeyValues*);
        (*(Fn*)((u8*)vtable + 0x230))(this, vp, kv);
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
};

struct VGuiPanel
{
    void** vtable;
    void* GetVPanel()
    {
        typedef void* (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x00))(this);
    }
    void* GetMessageMap118()
    {
        typedef void* (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x118))(this);
    }
    void SetVisible130(bool b)
    {
        typedef void (*Fn)(VGuiPanel*, bool);
        (*(Fn*)((u8*)vtable + 0x130))(this, b);
    }
    void PostMessageTime158(VGuiPanel* target, KeyValues* kv, float delay)
    {
        typedef void (*Fn)(VGuiPanel*, VGuiPanel*, KeyValues*, float);
        (*(Fn*)((u8*)vtable + 0x158))(this, target, kv, delay);
    }
    VGuiPanel* GetParent170()
    {
        typedef VGuiPanel* (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x170))(this);
    }
    void* GetParentVPanel178()
    {
        typedef void* (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x178))(this);
    }
    void Invalidate240(s32 a, s32 b)
    {
        typedef void (*Fn)(VGuiPanel*, s32, s32);
        (*(Fn*)((u8*)vtable + 0x240))(this, a, b);
    }
    bool IsKeyBoardInputEnabled298()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x298))(this);
    }
    bool IsProportional2A0()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x2A0))(this);
    }
    void MarkForDeletion2B0()
    {
        typedef void (*Fn)(VGuiPanel*);
        (*(Fn*)((u8*)vtable + 0x2B0))(this);
    }
    void OnKeyCodePressed378(s32 code)
    {
        typedef void (*Fn)(VGuiPanel*, s32);
        (*(Fn*)((u8*)vtable + 0x378))(this, code);
    }
    void OnMousePressed3D0(s32 code, s32 mods)
    {
        typedef void (*Fn)(VGuiPanel*, s32, s32);
        (*(Fn*)((u8*)vtable + 0x3D0))(this, code, mods);
    }
    bool OnMousePressed3D8(s32 code, s32 mods)
    {
        typedef bool (*Fn)(VGuiPanel*, s32, s32);
        return (*(Fn*)((u8*)vtable + 0x3D8))(this, code, mods);
    }
    void OnKeyTyped410(u16 ch)
    {
        typedef void (*Fn)(VGuiPanel*, u16);
        (*(Fn*)((u8*)vtable + 0x410))(this, ch);
    }
    void OnKeyCodeReleased418(s32 code)
    {
        typedef void (*Fn)(VGuiPanel*, s32);
        (*(Fn*)((u8*)vtable + 0x418))(this, code);
    }
    bool IsVisible480()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x480))(this);
    }
    bool IsEnabled488()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x488))(this);
    }
};

struct PanelTarget : public VGuiPanel
{
    u8    pad_008[0x50];
    s32   m_nTick58;     // +0x58
    u8    pad_5C[0x3C];
    u32   m_nFlags98;    // +0x98
    u8    pad_9C[0x4C];
    u32   m_hFocusE8;    // +0xE8
    u8    pad_EC[0x44];
    u8    m_Chain130[1]; // +0x130
};

struct IChainTarget
{
    void** vtable;
    bool OnKeyCodePressedA0(s32 code, VGuiPanel* from)
    {
        typedef bool (*Fn)(IChainTarget*, s32, VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0xA0))(this, code, from);
    }
    bool OnKeyCodeReleasedB0(s32 code, VGuiPanel* from)
    {
        typedef bool (*Fn)(IChainTarget*, s32, VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0xB0))(this, code, from);
    }
    bool OnKeyTypedC0(u16 ch, VGuiPanel* from)
    {
        typedef bool (*Fn)(IChainTarget*, u16, VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0xC0))(this, ch, from);
    }
};

struct IEngineTime
{
    void** vtable;
    double GetTime28()
    {
        typedef double (*Fn)(IEngineTime*);
        return (*(Fn*)((u8*)vtable + 0x28))(this);
    }
    s32 GetTick30()
    {
        typedef s32 (*Fn)(IEngineTime*);
        return (*(Fn*)((u8*)vtable + 0x30))(this);
    }
};

struct HandleSlot
{
    s32          m_nSerial; // +0x00
    u32          pad_04;
    IChainTarget* m_pObj;   // +0x08
}; // size 0x10

struct MsgEntry
{
    u8     pad_00[0x10];
    void   (*m_pFn)(void*); // +0x10
    s32    m_nOffset;       // +0x18
    u8     pad_1C[0x1C];
    u8     m_bChain;        // +0x38
};

struct MsgDispatch
{
    u8    pad_00[0x10];
    void* m_pObj10; // +0x10
};

struct IDispatchVtbl
{
    void** vtable;
    void Invoke00(VGuiPanel* from, KeyValues* kv, MsgDispatch* entry)
    {
        typedef void (*Fn)(IDispatchVtbl*, VGuiPanel*, KeyValues*, MsgDispatch*);
        (*(Fn*)((u8*)vtable + 0x00))(this, from, kv, entry);
    }
};

struct FrameCloseObj : public VGuiPanel
{
    u8    pad_008[0x388];
    void* m_pModal390; // +0x390
};

struct BuildGroupGrid
{
    u8  pad_00[0x10];
    s32 m_nGridX; // +0x10
    s32 m_nGridY; // +0x14
};

struct SectionItem
{
    u8         pad_00[0x08];
    VGuiPanel* m_pHeader; // +0x08
    u8         pad_10[0x28];
}; // size 0x38

struct SectionVec
{
    SectionItem* m_pData;  // +0x00
    u8           pad_08[0x08];
    s64          m_nGrow;  // +0x10
    s32          m_nCount; // +0x18
};

struct SectionedListObj : public VGuiPanel
{
    u8         pad_008[0x290];
    SectionVec m_Sections;   // +0x298
    u8         pad_2B0[0x90]; // actually SectionVec.m_nCount is +0x2B0!
};

struct SectionedListRaw
{
    void**     vtable;
    void Invalidate240(s32 a, s32 b)
    {
        typedef void (*Fn)(SectionedListRaw*, s32, s32);
        (*(Fn*)((u8*)vtable + 0x240))(this, a, b);
    }
    u8           pad_008[0x290];
    SectionItem* m_pData;    // +0x298
    s64          m_nAlloc;   // +0x2A0
    s64          m_nGrow;    // +0x2A8
    s32          m_nCount;   // +0x2B0
    u8           pad_2B4[0x8C];
    s32          m_n340;     // +0x340
};

struct FadeEntry
{
    u8  pad_00[0x03];
    u8  m_bActive;   // +0x03
    u8  pad_04[0x04];
    f32 m_flEnd;     // +0x08
    f32 m_flTarget;  // +0x0C
    f32 m_flDur;     // +0x10
    s32 m_nStartVal; // +0x14
    s32 m_nCurFrame; // +0x18
}; // size 0x1C

struct RichTextFadeObj
{
    u8         pad_00[0x2A8];
    s32        m_nCurFrame; // +0x2A8
    u8         pad_2AC[0x24];
    FadeEntry* m_pEntries;  // +0x2D0
    u8         pad_2D8[0x10];
    s32        m_nCurIdx;   // +0x2E8
};

struct HandleItem
{
    u64 m_hPanel; // +0x00
    u16 m_nA;     // +0x08
    u16 m_nB;     // +0x0A
    u8  pad_0C[0x3C];
}; // size 0x48

struct HandleListObj
{
    u8          pad_00[0x2A0];
    HandleItem* m_pItems; // +0x2A0
    u8          pad_2A8[0x10];
    s32         m_nCount; // +0x2B8
};

struct StrHolderObj
{
    u8    pad_00[0x110];
    char* m_pStr110;   // +0x110
    u8    m_bFlag118;  // +0x118
    u8    m_bFlag119;  // +0x119
    u8    pad_11A[0x06];
    u64   m_nCached;   // +0x120
};

extern "C" {

    extern IKeyValuesSystem g_KVAlloc_141f105c0;
    extern IInput*          g_pInput_14d40b3b8;
    extern IVGuiPanelMgr*   g_pVGui_14d40b358;
    extern IEngineTime*     g_pTime_14d40b370;
    extern IPanelHandleMgr* g_pHandleMgr_14d40b3c0;
    extern IBaseFileSystem* g_pFS_14d40b390;
    extern HandleSlot*      g_pHandleTable_1641e4f28;
    extern u32              g_nHandleCap_1641e4f40;
    extern u8               g_PanelTag_167f4faf0;
    extern char             g_szEmpty_141324120[];

    extern IAllocator*      GetMemAlloc_140462930();
    extern MsgDispatch*     FindMsgHandler_1404cf550(void* map, const char* name);
    extern IDispatchVtbl*   GetDispatch_1404cf2e0(void* obj);
    extern bool             IsPanelAlive_1404c5740(void* vp);
    extern VGuiPanel*       GetChainPanel_1404cdea0(void* chain);
    extern MsgEntry*        FindMouseBinding_1404c6040(VGuiPanel* self, s32 code, s32 mods);
    extern void*            KV_CtorInt_140472fb0(void* mem, const char* name, const char* key, s32 val);
    extern void             Panel_PostMsgFree_1404c4fb0(VGuiPanel* self, KeyValues* kv);
    extern void             SectionVec_Clear_1404ec190(void* vec);
    extern void             SectionedList_Reset_1404e8720(SectionedListRaw* self);
    extern void             RichTextFade_Push_1404e1af0(void* vec, const FadeEntry* entry);
    extern bool             Viewport_ParseBuf_1404853b0(void* self, char* buf);
    extern void             StrHolder_Rebuild_1404c9710(StrHolderObj* self);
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

static __forceinline IChainTarget* ResolveHandle(u32 h)
{
    if (h != 0xFFFFFFFFu)
    {
        u32 idx = h & 0xFFFFFu;
        if (idx < g_nHandleCap_1641e4f40)
        {
            HandleSlot* slot = &g_pHandleTable_1641e4f28[idx];
            if ((u32)(slot->m_nSerial & 0x7FFFFFFFu) == (h >> 20) && slot->m_nSerial >= 0)
                return slot->m_pObj;
        }
    }
    return nullptr;
}

// @decomp va=0x1404a5030 symbol=shared_vfunc_4a5030 status=cleaned name=shared_vfunc_4a5030 subsys=vgui_and_input
void shared_vfunc_4a5030(FrameCloseObj* self)
{
    g_pInput_14d40b3b8->SetAppModalSurfaceB8();
    if (self->m_pModal390)
    {
        g_pInput_14d40b3b8->ReleaseAppModalSurfaceB0(self->m_pModal390);
        self->m_pModal390 = nullptr;
    }
    KeyValues* raw = (KeyValues*)g_KVAlloc_141f105c0.AllocKeyValuesMemory(0x50);
    KeyValues* kv = raw ? KeyValues_Ctor(raw, "Close") : nullptr;
    self->PostMessageTime158(self, kv, 0.0f);
}







// @decomp va=0x1404c5950 symbol=shared_vfunc_4c5950 status=cleaned name=shared_vfunc_4c5950 subsys=vgui_and_input
void shared_vfunc_4c5950(PanelTarget* self, s32 code)
{
    self->m_nTick58 = g_pTime_14d40b370->GetTick30();
    if (!IsPanelAlive_1404c5740(self->GetVPanel()))
        return;
    if (self->IsProportional2A0() || !self->IsVisible480())
        return;
    if (self->IsKeyBoardInputEnabled298())
    {
        IChainTarget* obj = ResolveHandle(self->m_hFocusE8);
        if (obj->OnKeyCodePressedA0(code, self))
            return;
    }
    VGuiPanel* target = GetChainPanel_1404cdea0(self->m_Chain130);
    if (target)
        target->OnKeyCodePressed378(code);
    else
        self->OnKeyCodePressed378(code);
}

// @decomp va=0x1404c66e0 symbol=shared_vfunc_4c66e0 status=cleaned name=shared_vfunc_4c66e0 subsys=vgui_and_input
void shared_vfunc_4c66e0(PanelTarget* self, s32 code)
{
    if (!IsPanelAlive_1404c5740(self->GetVPanel()))
        return;
    if (self->IsEnabled488())
    {
        if (self->IsKeyBoardInputEnabled298())
        {
            IChainTarget* obj = ResolveHandle(self->m_hFocusE8);
            if (obj->OnKeyCodeReleasedB0(code, self))
                return;
        }
        self->OnKeyCodeReleased418(code);
    }
    else
    {
        void* raw = g_KVAlloc_141f105c0.AllocKeyValuesMemory(0x50);
        KeyValues* kv = raw ? (KeyValues*)KV_CtorInt_140472fb0(raw, "KeyCodeReleased", "code", code) : nullptr;
        Panel_PostMsgFree_1404c4fb0(self, kv);
    }
}

// @decomp va=0x1404c65d0 symbol=shared_vfunc_4c65d0 status=cleaned name=shared_vfunc_4c65d0 subsys=vgui_and_input
void shared_vfunc_4c65d0(PanelTarget* self, s32 ch)
{
    if (!IsPanelAlive_1404c5740(self->GetVPanel()))
        return;
    if (self->IsEnabled488())
    {
        if (self->IsKeyBoardInputEnabled298())
        {
            IChainTarget* obj = ResolveHandle(self->m_hFocusE8);
            if (obj->OnKeyTypedC0((u16)ch, self))
                return;
        }
        self->OnKeyTyped410((u16)ch);
    }
    else
    {
        void* raw = g_KVAlloc_141f105c0.AllocKeyValuesMemory(0x50);
        KeyValues* kv = raw ? (KeyValues*)KV_CtorInt_140472fb0(raw, "KeyTyped", "unichar", ch) : nullptr;
        Panel_PostMsgFree_1404c4fb0(self, kv);
    }
}











} // namespace AgS4eVgui8
#undef g_pMemAlloc_14d40b538

// ===========================================================================
// From ag_s4e_vgui_11.cpp
// ===========================================================================
#define g_pIPanel_14d40b358 (*(IPanel**)(&::g_pIPanel_14d40b358))
#define g_pIInput_14d40b3b8 (*(IInput**)(&::g_pIInput_14d40b3b8))
namespace AgW5_4 {

struct HandleEntry {
    s32 serial;
    void* ptr;
};

struct IInputVtbl {
    void* pad0[2];
    void (*SetMouseCapture)(void* self, u64 panel);                 // +0x10
    void* pad3[5];
    void (*GetCursorPos)(void* self, s32* x, s32* y);               // +0x40
};
struct IInput { IInputVtbl* vtbl; };

struct IPanelVtbl {
    void* pad0[19];
    void (*GetAbsPos)(void* self, u64 panel, s32* x, s32* y);       // +0x98
};
struct IPanel { IPanelVtbl* vtbl; };

struct ISysVtbl {
    void* pad0[6];
    s32 (*GetTimeMillis)(void* self);                               // +0x30
};
struct ISys { ISysVtbl* vtbl; };

struct KVAllocVtbl {
    void* pad0[1];
    void* (*Alloc)(void* self, s32 size);                           // +0x08
    void* pad2[8];
    s32 (*GetSymbol)(void* self, s32* out, const char* name, bool b); // +0x50
};
struct KVAlloc { KVAllocVtbl* vtbl; };

struct SurfaceMsgVtbl {
    void* pad0[23];
    void (*PostMessage)(void* self, u64 target, void* msg, void* from, float delay); // +0xb8
};
struct SurfaceMsg { SurfaceMsgVtbl* vtbl; };

struct KeyValuesRaw {
    u32 keyName;             // +0x00
    void* sub;               // +0x08
    void* peer;              // +0x10
    void* chain;             // +0x18
    u64 pad20;
    s32 data;                // +0x28 (low word +0x2a = high byte of sym)
    void* pad30;
    void* pad38;
    void* pad40;
    u64 pad48;
};

extern "C" {

    extern HandleEntry* g_HandleTable_1641e4f28;
    extern u32 g_HandleTableSize_1641e4f40;
    extern ISys* g_pISys_14d40b370;
    extern KVAlloc* g_pKVSystem_141f105c0;
    extern SurfaceMsg* g_pIVGui_1641e5740;
    extern const char g_szOnMovedPopupToFront_1413954b8[];

    void Panel_ResetHover_14050fa80();
    bool Panel_CheckVisible_1404c5740(u64 vpanel);
    s32  Input_GetButtonCode_1402298b0();
    void CUtlVecPtr_Remove_14038d5c0(void* vec, s32 idx);
    void CUtlVecPtr_AddToTail_14029f440(void* vec);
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

static __forceinline bool HandleValid(u32 h) {
    if (h != 0xFFFFFFFFu) {
        u32 idx = h & 0xFFFFFu;
        if (idx < g_HandleTableSize_1641e4f40) {
            HandleEntry* e = &g_HandleTable_1641e4f28[idx];
            if ((u32)(e->serial & 0x7FFFFFFFu) == (h >> 20) && e->serial >= 0)
                return true;
        }
    }
    return false;
}

// ---------------------------------------------------------------------------
// 0x1404c90c0 (219 B) shared_vfunc_4c90c0
// ---------------------------------------------------------------------------
struct Panel4c90Vtbl {
    void* pad0[2];
    bool (*vfunc_2)(void* self);                                    // +0x10
    void* pad3[43];
    void* (*GetParent)(void* self);                                 // +0x170
    void* pad47[36];
    bool (*IsPopup)(void* self);                                    // +0x298
};

struct Panel4c90 {
    Panel4c90Vtbl* vtbl;
    u8 pad08[0xe0];
    u32 parentHandle;        // +0xe8
};



// ---------------------------------------------------------------------------
// 0x1404c57d0 (369 B) shared_vfunc_4c57d0
// ---------------------------------------------------------------------------
struct Panel4c57Vtbl {
    u64 (*GetVPanel)(void* self);                                   // +0x00
    void* pad1[11];
    bool (*vfunc_12)(void* self, s32 code, void* child);            // +0x60
    void* pad13[2];
    void (*vfunc_15)(void* self, s32 a);                            // +0x78
    void* pad16[47];
    bool (*IsEnabled)(void* self);                                  // +0x1f8
    void* pad80[19];
    bool (*IsPopup)(void* self);                                    // +0x298
    bool (*vfunc_84)(void* self);                                   // +0x2a0
    void* pad85[25];
    void (*vfunc_110)(void* self, s32 code);                        // +0x370
    void* pad111[6];
    bool (*vfunc_117)(void* self);                                  // +0x3a8
    void* pad118[26];
    bool (*vfunc_144)(void* self);                                  // +0x480
    bool (*vfunc_145)(void* self);                                  // +0x488
    void* pad146[63];
    void (*vfunc_209)(void* self);                                  // +0x688
    void* pad210[9];
    void (*OnMouseDoublePressed)(void* self, s32 code);             // +0x6d8
};

struct Panel4c57 {
    Panel4c57Vtbl* vtbl;
    u8 pad08[0x50];
    s32 lastPressTime;       // +0x58
    u8 pad5c[0x8c];
    u32 parentHandle;        // +0xe8
};

// @decomp va=0x1404c57d0 symbol=shared_vfunc_4c57d0 status=cleaned name=shared_vfunc_4c57d0 subsys=vgui_and_input
void shared_vfunc_4c57d0(Panel4c57* self, s32 code) {
    s32 now = g_pISys_14d40b370->vtbl->GetTimeMillis(g_pISys_14d40b370);
    if (self->vtbl->vfunc_117(self) && (now - self->lastPressTime) < 300) {
        self->vtbl->OnMouseDoublePressed(self, code);
        return;
    }

    Panel_ResetHover_14050fa80();
    if (!Panel_CheckVisible_1404c5740(self->vtbl->GetVPanel(self)))
        return;
    if (self->vtbl->vfunc_84(self))
        return;
    if (!self->vtbl->IsEnabled(self))
        return;

    if (self->vtbl->vfunc_145(self))
        self->vtbl->vfunc_15(self, 0);

    if (!self->vtbl->vfunc_144(self)) {
        self->vtbl->vfunc_209(self);
        return;
    }

    if (self->vtbl->IsPopup(self)) {
        Panel4c57* p = (Panel4c57*)ResolveHandle(self->parentHandle);
        if (p->vtbl->vfunc_12(p, code, self))
            return;
    }

    self->vtbl->vfunc_110(self, code);
    self->vtbl->vfunc_209(self);
}

// ---------------------------------------------------------------------------
// 0x140521e40 (276 B) sub_140521e40
// ---------------------------------------------------------------------------


// ---------------------------------------------------------------------------
// 0x140506180 (283 B) sub_140506180
// ---------------------------------------------------------------------------
struct TreeNodeLink {
    void* elem;
    s32 prev;
    s32 next;
};

struct TreeViewVtbl {
    void* pad0[252];
    void (*SelectItem)(void* self, s32 idx, bool a3, bool a4, bool a5); // +0x7e0
};

struct TreeViewObj {
    TreeViewVtbl* vtbl;
    u8 pad08[0x278];
    TreeNodeLink* items;     // +0x280
    u32 allocCount;          // +0x288
    u8 pad28c[0x20];
    s32 maxUsed;             // +0x2ac
};

struct TreeNodeObj {
    u8 pad0[0x27c];
    s32 itemIndex;           // +0x27c
    s32 parentIndex;         // +0x280
    u8 pad284[0x0c];
    TreeNodeObj** children;  // +0x290
    u8 pad298[0x10];
    s32 childCount;          // +0x2a8
    u8 pad2ac[0x34];
    TreeViewObj* treeView;   // +0x2e0
};

static __forceinline TreeNodeObj* TreeView_GetItem(TreeViewObj* tv, s32 idx) {
    if ((u32)idx < tv->allocCount && idx <= tv->maxUsed) {
        TreeNodeLink* n = &tv->items[idx];
        if (n->prev != idx || n->next == idx)
            return (TreeNodeObj*)n->elem;
    }
    return nullptr;
}



// ---------------------------------------------------------------------------
// 0x1404e5dd0 (317 B) ScrollBarSlider_vfunc_110
// ---------------------------------------------------------------------------
struct ScrollSliderMouseVtbl {
    u64 (*GetVPanel)(void* self);                                   // +0x00
    void* pad1[239];
    void (*SetValue)(void* self, s32 val);                          // +0x778
    s32 (*GetValue)(void* self);                                    // +0x780
};

struct ScrollSliderMouse {
    ScrollSliderMouseVtbl* vtbl;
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
    u8 pad298[0x0c];
    s32 rangeWindow;         // +0x2a4
};



// ---------------------------------------------------------------------------
// 0x140516f20 (316 B) CWin32Surface_vfunc_110
// ---------------------------------------------------------------------------
struct CUtlVecU64 {
    u64* mem;
    s64 allocCount;
    u64 pad10;
    s32 size;
};

struct Win32SurfPopup {
    u8 pad0[0x68];
    CUtlVecU64 popups;       // +0x68
};

static __forceinline KeyValuesRaw* KV_AllocMsg(const char* name) {
    KeyValuesRaw* kv = (KeyValuesRaw*)g_pKVSystem_141f105c0->vtbl->Alloc(g_pKVSystem_141f105c0, 0x50);
    if (kv) {
        kv->keyName &= 0xFF000000u;
        ((u8*)&kv->keyName)[3] = 0;
        kv->data = 0;
        kv->pad38 = nullptr;
        kv->pad30 = nullptr;
        kv->pad40 = nullptr;
        kv->sub = nullptr;
        kv->peer = nullptr;
        kv->chain = nullptr;
        s32 sym = -1;
        s32 hi = g_pKVSystem_141f105c0->vtbl->GetSymbol(g_pKVSystem_141f105c0, &sym, name, true);
        kv->keyName = (kv->keyName & 0xFF000000u) | ((u32)sym & 0xFFFFFFu);
        ((u8*)&kv->keyName)[3] = (u8)hi;
        ((u16*)&kv->data)[1] = (u16)(hi >> 8);
    }
    return kv;
}


} // namespace AgW5_4
#undef g_pIPanel_14d40b358
#undef g_pIInput_14d40b3b8

// ===========================================================================
// From ag_s4e_vgui_15.cpp
// ===========================================================================
#define g_pMemAlloc_14d40b538 (*(MemAlloc**)(&::g_pMemAlloc_14d40b538))
#define g_pIPanel_14d40b358 (*(IPanel**)(&::g_pIPanel_14d40b358))
#define g_pIInput_14d40b3b8 (*(IInput**)(&::g_pIInput_14d40b3b8))
#define g_pISurface_14d40b3b0 (*(ISurfaceDraw**)(&::g_pISurface_14d40b3b0))
#define g_pIVGuiMgr_14d40b3c0 (*(IVGuiMgr**)(&::g_pIVGuiMgr_14d40b3c0))
#define GetMemAlloc_140462930() ((MemAlloc*)(::GetMemAlloc_140462930()))
namespace AgW5_6 {

struct MemAllocVtbl {
    void* pad0;
    void* (*Alloc)(void* self, size_t size);                        // +0x08
    void* pad2;
    void* (*Realloc)(void* self, void* ptr, size_t size);           // +0x18
};
struct MemAlloc { MemAllocVtbl* vtbl; };

struct IPanelVtbl {
    void* pad0[12];
    void (*GetSize)(void* self, u64 panel, s32* w, s32* h);         // +0x60
    void* pad13[6];
    void (*GetAbsPos)(void* self, u64 panel, s32* x, s32* y);       // +0x98
    void* pad20[15];
    void* (*GetChildren)(void* self, u64 panel);                    // +0x118
    void* pad36[9];
    bool (*IsVisible)(void* self, u64 panel);                       // +0x168
    void* pad46[20];
    void* (*IsWithinTraverse)(void* self, u64 panel, s32 x, s32 y, bool popup); // +0x210
    void* pad67[11];
    void* (*Client)(void* self, u64 panel, void* tag);              // +0x270
};
struct IPanel { IPanelVtbl* vtbl; };

struct IInputVtbl {
    void* pad0[72];
    bool (*IsKeyDown)(void* self);                                  // +0x240
};
struct IInput { IInputVtbl* vtbl; };

struct ISurfaceDrawVtbl {
    void* pad0[13];
    void (*DrawSetColor)(void* self, s32 col);                      // +0x68
    void* pad14[6];
    void (*DrawFilledRect)(void* self, s32 x0, s32 y0, s32 x1, s32 y1); // +0xa0
    void* pad21[82];
    void (*PlaySound)(void* self, const char* name);                // +0x338
};
struct ISurfaceDraw { ISurfaceDrawVtbl* vtbl; };

struct IVGuiMgrVtbl {
    void* pad0[19];
    u64 (*HandleToPanel)(void* self, s64 handle);                   // +0x98
};
struct IVGuiMgr { IVGuiMgrVtbl* vtbl; };

struct CUtlVecPtr {
    void** mem;              // +0x00
    s64 allocCount;          // +0x08
    s64 growSize;            // +0x10
    s32 size;                // +0x18
};

struct PanelBaseVtbl {
    u64 (*GetVPanel)(void* self);                                   // +0x00
    void* pad1[4];
    void (*InvalidateLayout)(void* self);                           // +0x28
    void* pad6[1];
    void* (*vfunc_7)(void* self, s32 x, s32 y, bool b);             // +0x38
    void* pad8[29];
    void (*SetVisible)(void* self, bool b);                         // +0x128
    void* pad38[8];
    void* (*GetParent)(void* self);                                 // +0x170
    void* pad47[2];
    void (*SetParent)(void* self, void* parent);                    // +0x188
    void* pad50[4];
    void (*AddActionSignalTarget)(void* self, void* target);        // +0x1b0
    void* pad55[17];
    void (*Repaint)(void* self, bool b, s32 a3);                    // +0x240
    void* pad73[56];
    void (*OnKeyCodePressed)(void* self, s32 code);                 // +0x408
};

struct PanelBase {
    PanelBaseVtbl* vtbl;
};

struct GlyphRange {
    s32 low;
    s32 high;
    void* font;
};

struct GlyphGroup {
    GlyphRange* ranges;
    u8 pad08[0x10];
    s32 rangeCount;
    u8 pad1c[0x14];
}; // size 0x30

struct MatTexEntryRef {
    void* pad0;
    void* hwnd;              // +0x08
};

struct MatTexOuterVtbl {
    void* pad0[2];
    MatTexEntryRef* (*GetInfo)(void* self);                         // +0x10
};
struct MatTexOuter { MatTexOuterVtbl* vtbl; };

extern "C" {

    extern u8 g_PanelTag_167f4faf0;
    extern GlyphGroup* g_GlyphTable_1641e62c0;
    extern const char g_szClickSound_14138b9a8[];

    extern s32 (*__imp_PostMessageW_1412961e0)(void* hwnd, u32 msg, u64 wparam, s64 lparam);
    extern s32 (*__imp_PostMessageA_141296180)(void* hwnd, u32 msg, u64 wparam, s64 lparam);
    extern s32 (*__imp_WideCharToMultiByte_141296718)(u32 cp, u32 flags, const u16* w, s32 wc, char* mb, s32 mbc, const char* def, s32* used);

    bool Panel_CheckVisible_1404c5740(u64 vpanel);
    void CUtlVecPtr_AddToTail_14029f440(void* vec);
    void* memmove_14119e100(void* dst, const void* src, size_t n);
    void ItemBtn_OnClick_1404eb0a0(void* list, void* btn);
    s32  ItemBtn_GetIndex_1404e7bc0(void* btn);
    void* RBTree_GetGlobal_1404cf280();
    s32* RBTree_GetLinks_1404d52e0(void* tree, s32 node);
    s32  Panel_CollectHits_1404c7a40(void* self, s32 x, s32 y, bool b, void* outArr);
}

// ---------------------------------------------------------------------------
// 0x1404b4680 (345 B) ListPanel_vfunc_294
// ---------------------------------------------------------------------------
struct ListPanelCellVtbl {
    u64 (*GetVPanel)(void* self);                                   // +0x00
    void* pad1[308];
    s32 (*GetFirstVisibleRow)(void* self);                          // +0x9a8
};
struct ListPanelCell {
    ListPanelCellVtbl* vtbl;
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



// ---------------------------------------------------------------------------
// 0x1404e7ac0 (245 B) CItemButton_vfunc_110
// ---------------------------------------------------------------------------
struct SecListOwner {
    PanelBaseVtbl* vtbl;
    u8 pad08[0x36b];
    u8 b373;                 // +0x373
    u8 pad374[0x0c];
    u8 b380;                 // +0x380
};

struct ItemButton {
    u8 pad0[0x320];
    SecListOwner* list;      // +0x320
    u8 pad328[0x08];
    s32 colIdx;              // +0x330
    u8 pad334[0x57];
    u8 b38b;                 // +0x38b
    u8 pad38c[4];
    u8 mask390;              // +0x390
};



// ---------------------------------------------------------------------------
// 0x1404e7dd0 (286 B) CItemButton_vfunc_111
// ---------------------------------------------------------------------------


// ---------------------------------------------------------------------------
// 0x1404d0e70 (272 B) shared_vfunc_4d0e70
// ---------------------------------------------------------------------------
struct ThresholdCfg {
    u8 pad0[4];
    s32 dist;                // +0x04
};

struct DragPanel {
    PanelBaseVtbl* vtbl;
    u8 pad08[0x28];
    ThresholdCfg* cfg;       // +0x30
    u8 pad38[0x60];
    u32 flags;               // +0x98
};



// ---------------------------------------------------------------------------
// 0x1404d2760 (244 B) sub_1404d2760
// ---------------------------------------------------------------------------


// ---------------------------------------------------------------------------
// 0x14048f390 (361 B) sub_14048f390
// ---------------------------------------------------------------------------
struct BuildChild {
    PanelBaseVtbl* vtbl;
    u8 pad08[0xf0];
    u8 flags_f8;             // +0xf8
};

struct BuildGroupPrune {
    u8 pad0[0x50];
    PanelBase* curPanel;     // +0x50
    s64* panels;             // +0x58
    u8 pad60[0x10];
    s32 count;               // +0x70
    u8 pad74[0x1c];
    PanelBase* parentPanel;  // +0x90
};



// ---------------------------------------------------------------------------
// 0x1404cf2e0 (193 B) sub_1404cf2e0
// ---------------------------------------------------------------------------
struct RBTreeGlobalNode {
    u8 pad0[0x10];
    const void* key;         // +0x10
    void* val;               // +0x18
};

struct RBTreeGlobal {
    bool (*less)(const void** a, const void** b); // +0x00
    RBTreeGlobalNode* mem;   // +0x08
    u8 pad10[0x10];
    s32 root;                // +0x20
};

static __forceinline s32 RBTree_Find_1404cf2e0(RBTreeGlobal* tree, const void* key) {
    s32 node = tree->root;
    while (node != -1) {
        if (tree->less(&key, &tree->mem[node].key)) {
            node = RBTree_GetLinks_1404d52e0(tree, node)[0];
        } else if (tree->less(&tree->mem[node].key, &key)) {
            node = RBTree_GetLinks_1404d52e0(tree, node)[1];
        } else {
            return node;
        }
    }
    return -1;
}



// ---------------------------------------------------------------------------
// 0x14050b0d0 (349 B) CTreeViewListControl_vfunc_138
// ---------------------------------------------------------------------------
struct TreeColDesc {
    u8 pad0[0x04];
    s32 width;               // +0x04
    u8 pad08[0x04];
    s32 right;               // +0x0c
    u8 pad10[0x04];
}; // size 0x14

struct TreeListCtrlVtbl {
    void* pad0[247];
    void (*GetCellBounds)(void* self, s32 a2, s32 row, s32* x, s32* w, s32* y, s32* h); // +0x7b8
    void* pad248[3];
    void (*DrawBg)(void* self);                                     // +0x7d8
};

struct TreeListCtrl {
    TreeListCtrlVtbl* vtbl;
    u8 pad08[0x280];
    TreeColDesc* cols;       // +0x288
    u8 pad290[0x10];
    s32 colCount;            // +0x2a0
    u8 pad2a4[0x24];
    s32 rowCount;            // +0x2c8
    s32 pad2cc;
    s32 gridColor;           // +0x2d0
};



// ---------------------------------------------------------------------------
// 0x1404bac00 (361 B) MenuBar_vfunc_239
// ---------------------------------------------------------------------------
struct MenuBarAdd {
    u8 pad0[0x280];
    CUtlVecPtr buttons;      // +0x280
};



// ---------------------------------------------------------------------------
// 0x1404c7bf0 (282 B) shared_vfunc_4c7bf0
// ---------------------------------------------------------------------------
struct HitEntry {
    PanelBase* panel;        // +0x00
    s32 area;                // +0x08
    s32 zpos;                // +0x0c
}; // size 0x10

// @decomp va=0x1404c7bf0 symbol=shared_vfunc_4c7bf0 status=cleaned name=shared_vfunc_4c7bf0 subsys=vgui_and_input
u64 shared_vfunc_4c7bf0(PanelBase* self, s32 x, s32 y, bool traversePopups) {
    if (!g_pIInput_14d40b3b8->vtbl->IsKeyDown(g_pIInput_14d40b3b8)) {
        return (u64)self->vtbl->vfunc_7(self, x, y, traversePopups);
    }

    HitEntry hits[60];
    s32 count = Panel_CollectHits_1404c7a40(self, x, y, false, hits);
    if (count == 0)
        return 0;

    s32 best = count - 1;
    for (s32 i = count - 2; i >= 0; i--) {
        if (hits[i].zpos > hits[best].zpos) {
            best = i;
        } else if (hits[i].zpos == hits[best].zpos) {
            if (hits[best].panel == hits[i].panel->vtbl->GetParent(hits[i].panel)) {
                best = i;
            } else if (hits[i].panel != hits[best].panel->vtbl->GetParent(hits[best].panel) && hits[i].area > hits[best].area) {
                best = i;
            }
        }
    }

    if (best < 0)
        return 0;
    return hits[best].panel->vtbl->GetVPanel(hits[best].panel);
}

// ---------------------------------------------------------------------------
// 0x140515b60 (381 B) CWin32Surface_vfunc_35
// ---------------------------------------------------------------------------
struct Win32SurfChar {
    u8 pad0[0x58];
    MatTexOuter* target;     // +0x58
    u8 pad60[0xc4];
    u8 bUnicode;             // +0x124
    u8 pad125[0x23];
    s32 curFontIdx;          // +0x148
    u32 pad14c;
    void* curFont;           // +0x150
};


} // namespace AgW5_6
#undef g_pMemAlloc_14d40b538
#undef g_pIPanel_14d40b358
#undef g_pIInput_14d40b3b8
#undef g_pISurface_14d40b3b0
#undef g_pIVGuiMgr_14d40b3c0
#undef GetMemAlloc_140462930

// ===========================================================================
// From ag_s4e_vgui_19.cpp
// ===========================================================================
#define g_pIPanel_14d40b358 (*(IPanel**)(&::g_pIPanel_14d40b358))
#define g_pISurface_14d40b3b0 (*(ISurface**)(&::g_pISurface_14d40b3b0))
#define g_pIInput_14d40b3b8 (*(IInput**)(&::g_pIInput_14d40b3b8))
#define g_pIVGui_14d40b3c0 (*(IVGui**)(&::g_pIVGui_14d40b3c0))
#define g_pILocalize_14d40b388 (*(ILocalize**)(&::g_pILocalize_14d40b388))
#define g_pMemAlloc_14d40b538 (*(IMemAlloc**)(&::g_pMemAlloc_14d40b538))
#define GetMemAlloc_140462930() ((IMemAlloc*)(::GetMemAlloc_140462930()))
namespace AgW5_7 {

struct IPanelVtbl {
    void* pad0[2];
    void (*SetPos)(void* self, u64 panel, s32 x, s32 y);            // +0x10
    void* pad3[9];
    void (*GetSize)(void* self, u64 panel, s32* w, s32* h);         // +0x60
    void* pad13[6];
    void (*GetAbsPos)(void* self, u64 panel, s32* x, s32* y);       // +0x98
    void* pad20[11];
    bool (*IsVisible)(void* self, u64 panel);                       // +0xf8
    void* pad32[1];
    s32 (*GetChildCount)(void* self, u64 panel);                    // +0x108
    u64 (*GetChild)(void* self, u64 panel, s32 idx);                // +0x110
    void* pad35[8];
    bool (*IsPopup)(void* self, u64 panel);                         // +0x158
    void* pad44[34];
    void* (*Client)(void* self, u64 panel, void* tag);              // +0x270
};
struct IPanel { IPanelVtbl* vtbl; };

struct ISurfaceVtbl {
    void* pad0[37];
    void (*DrawFlushText)(void* self);                              // +0x128
    void* pad38[50];
    s32 (*GetFontTall)(void* self, u32 font);                       // +0x2c0
};
struct ISurface { ISurfaceVtbl* vtbl; };

struct IInputVtbl {
    void* pad0[8];
    void (*GetCursorPos)(void* self, s32* x, s32* y);               // +0x40
    void* pad9[2];
    bool (*WasMousePressed)(void* self, s32 code);                  // +0x58
    void* pad11[1];
    bool (*WasMouseDoublePressed)(void* self, s32 code);            // +0x68
    void* pad13[2];
    bool (*IsMouseDown)(void* self, s32 code);                      // +0x80
};
struct IInput { IInputVtbl* vtbl; };

struct IVGuiVtbl {
    void* pad0[19];
    u64 (*HandleToPanel)(void* self, s64 handle);                   // +0x98
};
struct IVGui { IVGuiVtbl* vtbl; };

struct ILocalizeVtbl {
    void* pad0[13];
    void (*ConvertANSIToUnicode)(void* self, const char* ansi, u16* unicode, s32 unicodeBufferSizeInBytes); // +0x68
    void* pad14[1];
    s32 (*FindIndex)(void* self, const char* tokenName);            // +0x78
    void* pad16[5];
    u16* (*GetValueByIndex)(void* self, s32 index);                 // +0xa8
};
struct ILocalize { ILocalizeVtbl* vtbl; };

struct ISchemeVtbl {
    void* pad0[5];
    s32* (*GetColor)(void* self, s32* out, const char* name, s32 def); // +0x28
};
struct IScheme { ISchemeVtbl* vtbl; };

struct IMemAllocVtbl {
    void* pad0[5];
    void (*Free)(void* self, void* ptr);                            // +0x28
};
struct IMemAlloc { IMemAllocVtbl* vtbl; };

struct IImageVtbl {
    void (*Paint)(void* self);                                      // +0x00
    void (*SetPos)(void* self, s32 x, s32 y);                       // +0x08
    void (*GetContentSize)(void* self, s32* w, s32* h);             // +0x10
    void (*GetSize)(void* self, s32* w, s32* h);                    // +0x18
    void (*SetSize)(void* self, s32 w, s32 h);                      // +0x20
    void (*SetColor)(void* self, s32 col);                          // +0x28
    void (*Delete)(void* self, s32 flags);                          // +0x30
};
struct IImage { IImageVtbl* vtbl; };

struct PanelVtbl {
    u64 (*GetVPanel)(void* self);                                   // +0x00
    void* pad1[4];
    void (*InvalidateLayout)(void* self);                           // +0x28
    void* pad6[6];
    void (*MousePressedBG)(void* self, s32 code, void* p);          // +0x60
    void (*MouseReleasedBG)(void* self, s32 code, void* p);         // +0x68
    void* pad14[10];
    const char* (*GetName)(void* self);                             // +0xc0
    void* pad25[14];
    bool (*IsVisible)(void* self);                                  // +0x138
    void* pad40[9];
    void (*SetParent)(void* self, void* p);                         // +0x188
    void* pad50[2];
    void (*SetBuildModeEditable)(void* self, bool b);               // +0x1a0
    void* pad53[1];
    void (*AddActionSignalTarget)(void* self, void* p);             // +0x1b0
    void* pad55[7];
    void (*SetEnabled)(void* self, bool b);                         // +0x1f0
    bool (*IsEnabled)(void* self);                                  // +0x1f8
    void* pad64[2];
    void (*SetBgColor)(void* self, s32 col);                        // +0x210
    void (*SetFgColor)(void* self, s32 col);                        // +0x218
    void* pad68[4];
    void (*Repaint)(void* self, bool b, s32 a3);                    // +0x240
    void* pad73[8];
    void (*SetParentBG)(void* self, void* bg);                      // +0x290
    void* pad83[10];
    s32* (*GetSchemeColor)(void* self, s32* out, const char* name, void* scheme); // +0x2e8
    void* pad94[149];
    void (*SetScrollVal)(void* self, s32 val);                      // +0x778
    s32 (*GetScrollVal)(void* self);                                // +0x780
    void* pad241[4];
    void* (*CreateControl)(void* self);                             // +0x7a8
    void* pad246[1];
    s32* (*GetColor1)(void* self, s32* out);                        // +0x7b8
    s32* (*GetColor2)(void* self, s32* out);                        // +0x7c0
    void* pad249[4];
    void (*ResetSelection)(void* self);                             // +0x7e8
    void* pad254[25];
    bool (*IsSelected)(void* self);                                 // +0x8d0
    void* pad283[4];
    bool (*GetSelectionRange)(void* self, s32* a, s32* b);          // +0x8f8
    void (*GetCharPos)(void* self, s32 idx, s32* x, s32* y);        // +0x900
    void* pad290[21];
    s32* (*GetColor3)(void* self, s32* out);                        // +0x9b0
    void* pad311[10];
    void (*ActivateItem)(void* self);                               // +0xa08
};
struct PanelObj { PanelVtbl* vtbl; };

struct BuildGroupStr {
    u8 pad0[0x98];
    PanelObj* parentPanel;   // +0x98
};

struct BuildModeDlg {
    u8 pad0[0x3d0];
    BuildGroupStr* bg;       // +0x3d0
    u8 pad3d8[0x20];
    PanelObj* applyBtn;      // +0x3f8
};

struct MenuItemSlot {
    PanelObj* item;          // +0x00
    u8 pad08[0x04];
    s32 next;                // +0x0c
}; // size 0x10

struct MenuItemNode {
    u8 pad0[0x478];
    u8 bHasCheck;            // +0x478
    u8 pad479[0x0f];
    IImage* checkImg;        // +0x488
};

struct SymTableEntry {
    u8 pad0[0x08];
    u16 bucket;              // +0x08
    u16 offset;              // +0x0a
}; // size 0x0c

struct MenuObj {
    PanelVtbl* vtbl;
    u8 pad08[0x288];
    PanelObj* scrollBar;     // +0x290
    MenuItemSlot* items;     // +0x298
    u8 pad2a0[0x10];
    s32 headItem;            // +0x2b0
    u8 pad2b4[0x9c];
    u8 flags350;             // +0x350
    u8 pad351[0x0f];
    s32 checkColW;           // +0x360
    u8 pad364[0x08];
    s32 borderColor;         // +0x36c
};

struct IMeshVtbl {
    void* pad0[83];
    void* (*LockVertexBuffer)(void* self, s32 count, void* desc, s32 flags); // +0x298
    void* pad84[1];
    void (*UnlockVertexBuffer)(void* self, s32 count);              // +0x2a8
    void* (*LockIndexBuffer)(void* self, s32 count, void* desc);    // +0x2b0
    void* pad87[1];
    void (*UnlockIndexBuffer)(void* self, s32 count);               // +0x2c0
    void (*Draw)(void* self, void* vdesc, void* idesc);             // +0x2c8
};
struct IMesh { IMeshVtbl* vtbl; };

struct FontBatchObj {
    u8 pad0[0x08];
    IMesh* mesh;             // +0x08
    u8 pad10[0x08];
    s32 vertCount;           // +0x18
    s32 polyCount;           // +0x1c
    s32 triCount;            // +0x20
    u8 pad24[0x200];
    u8 polySizes[0xb4];      // +0x224
    void* verts;             // +0x2d8
};

struct TextImageDtor {
    void* vtbl;
    u8 pad08[0x280];
    IImage* img;             // +0x288
    void* mem290;            // +0x290
    s64 alloc298;            // +0x298
    s64 grow2a0;             // +0x2a0
    s32 size2a8;             // +0x2a8
    u8 pad2ac[0x2c];
    void* p2d8;              // +0x2d8
    void* p2e0;              // +0x2e0
    void* p2e8;              // +0x2e8
};

struct ListBoxScrollSlot {
    PanelObj* item;          // +0x00
    s32 a;                   // +0x08
    s32 b;                   // +0x0c
}; // size 0x10

struct ListBoxScroll {
    u8 pad0[0x28c];
    s32 visibleCount;        // +0x28c
    PanelObj* scrollBar;     // +0x290
    ListBoxScrollSlot* slots;// +0x298
    u32 maxSlots;            // +0x2a0
    u8 pad2a4[0x20];
    s32 lastSlot;            // +0x2c4
    u8 pad2c8[0x28];
    s32* order;              // +0x2f0
    u8 pad2f8[0x10];
    s32 orderCount;          // +0x308
    u8 pad30c[0x4c];
    s32 activeIdx;           // +0x358
};

extern "C" {

    extern u8 g_PanelTag_167f4faf0;
    extern const char g_szEmpty_141324120[];
    extern SymTableEntry* g_SymEntries_141f0a408;
    extern u8** g_SymBuckets_141f0a440;
    extern void* g_TextImgVtbl_14137b380;
    extern const char g_szMenuFg_14137fee0[];
    extern const char g_szMenuBg_14137fef0[];
    extern const char g_szMenuBorder_1413942f8[];

    void* memmove_14119e100(void* dst, const void* src, size_t n);
    s32 V_stricmp_140466d30(const char* a, const char* b);
    bool BuildDlg_ClipPanel_1404a2fb0(void* self, s32 x, s32 y, s32 w, s32 h, s32* outX, s32* outY);
    void ListBox_SelectBase_140510d30(void* self, s32 itemId);
    void Panel_DtorBase_1404c3050(void* self);
    void BuildGroup_MakeControlName_14048f930(void* bg, char* buf, size_t sz, void* ctrl);
    void CUtlBuffer_SetString_14047fa30(void* dst, const char* src, size_t len);
    void ToggleBtn_Paint_1404980f0(void* self);
    void Menu_ApplyBaseScheme_1404c98c0(void* self, void* scheme);
    void Menu_InvalidateLayout_14050e610(void* self);
    void Localize_SetText_1404fef80(void* self, const u16* text, s32 flags, u16** args, size_t numArgs);
}

// ---------------------------------------------------------------------------
// 0x1404a2e70 (320 B) sub_1404a2e70
// ---------------------------------------------------------------------------
struct FrameClipSelf {
    u8 pad0[0x278];
    PanelObj* frame;         // +0x278
};

// @decomp va=0x1404a2e70 symbol=sub_1404a2e70 status=cleaned name=sub_1404a2e70 subsys=vgui_and_input
void sub_1404a2e70(FrameClipSelf* self, u64 vp, s32* outX, s32* outY) {
    if (g_pIPanel_14d40b358->vtbl->IsVisible(g_pIPanel_14d40b358, vp) &&
        g_pIPanel_14d40b358->vtbl->IsPopup(g_pIPanel_14d40b358, vp)) {
        s32 x, y, w, h;
        g_pIPanel_14d40b358->vtbl->GetAbsPos(g_pIPanel_14d40b358, vp, &x, &y);
        g_pIPanel_14d40b358->vtbl->GetSize(g_pIPanel_14d40b358, vp, &w, &h);
        if (BuildDlg_ClipPanel_1404a2fb0(self, x, y, w, h, outX, outY))
            return;
    }

    for (s32 i = 0; i < g_pIPanel_14d40b358->vtbl->GetChildCount(g_pIPanel_14d40b358, vp); i++) {
        u64 child = g_pIPanel_14d40b358->vtbl->GetChild(g_pIPanel_14d40b358, vp, i);
        if (child != self->frame->vtbl->GetVPanel(self->frame)) {
            sub_1404a2e70(self, child, outX, outY);
        }
    }
}

// ---------------------------------------------------------------------------
// 0x1404dae40 (325 B) RichTextCommon_vfunc_104
// ---------------------------------------------------------------------------
struct RichTextMouse {
    PanelVtbl* vtbl;
    u8 pad08[0x30c];
    u32 font;                // +0x314
};



// ---------------------------------------------------------------------------
// 0x140510df0 (325 B) sub_140510df0
// ---------------------------------------------------------------------------


// ---------------------------------------------------------------------------
// 0x1404ab150 (360 B) sub_1404ab150
// ---------------------------------------------------------------------------
// @decomp va=0x1404ab150 symbol=sub_1404ab150 status=cleaned name=sub_1404ab150 subsys=vgui_and_input
#undef g_pMemAlloc_14d40b538
#undef GetMemAlloc_140462930
void sub_1404ab150(TextImageDtor* self) {
    self->vtbl = &g_TextImgVtbl_14137b380;
    if (self->img)
        self->img->vtbl->Delete(self->img, 1);

    void* p = self->p2d8;
    IMemAlloc* ma = (IMemAlloc*)::g_pMemAlloc_14d40b538;
    if (!ma) { ma = (IMemAlloc*)::GetMemAlloc_140462930(); ::g_pMemAlloc_14d40b538 = ma; }
    ma->vtbl->Free(ma, p);

    p = self->p2e0;
    ma = (IMemAlloc*)::g_pMemAlloc_14d40b538;
    if (!ma) { ma = (IMemAlloc*)::GetMemAlloc_140462930(); ::g_pMemAlloc_14d40b538 = ma; }
    ma->vtbl->Free(ma, p);

    p = self->p2e8;
    ma = (IMemAlloc*)::g_pMemAlloc_14d40b538;
    if (!ma) { ma = (IMemAlloc*)::GetMemAlloc_140462930(); ::g_pMemAlloc_14d40b538 = ma; }
    ma->vtbl->Free(ma, p);

    self->size2a8 = 0;
    if (self->grow2a0 >= 0) {
        if (self->mem290) {
            ma = (IMemAlloc*)::g_pMemAlloc_14d40b538;
            if (!ma) { ma = (IMemAlloc*)::GetMemAlloc_140462930(); ::g_pMemAlloc_14d40b538 = ma; }
            ma->vtbl->Free(ma, self->mem290);
            self->mem290 = nullptr;
        }
        self->alloc298 = 0;
    }
    if (self->grow2a0 >= 0) {
        if (self->mem290) {
            ma = (IMemAlloc*)::g_pMemAlloc_14d40b538;
            if (!ma) { ma = (IMemAlloc*)::GetMemAlloc_140462930(); ::g_pMemAlloc_14d40b538 = ma; }
            ma->vtbl->Free(ma, self->mem290);
            self->mem290 = nullptr;
        }
        self->alloc298 = 0;
    }
    Panel_DtorBase_1404c3050(self);
}

// ---------------------------------------------------------------------------
// 0x1404957d0 (361 B) sub_1404957d0
// ---------------------------------------------------------------------------
struct CreatedCtrl {
    PanelVtbl* vtbl;
    u8 pad08[0x68];
    u8 nameBuf[0x88];        // +0x70
    u8 flags_f8;             // +0xf8
};



// ---------------------------------------------------------------------------
// 0x1404bd980 (361 B) MenuItem_vfunc_135
// ---------------------------------------------------------------------------
struct MenuItemPaint {
    PanelVtbl* vtbl;
    u8 pad08[0x490];
    IImage* arrowImg;        // +0x498
};



// ---------------------------------------------------------------------------
// 0x140510150 (374 B) Menu_vfunc_94
// ---------------------------------------------------------------------------


// ---------------------------------------------------------------------------
// 0x140488240 (378 B) sub_140488240
// ---------------------------------------------------------------------------
struct KeyValTarget {
    u8 pad0[0x06];
    u16 sym;                 // +0x06
    u8 pad08[0x08];
    s64 targetHandle;        // +0x10
};



// ---------------------------------------------------------------------------
// 0x1404fee10 (354 B) sub_1404fee10
// ---------------------------------------------------------------------------
struct LocTextObj {
    u8 pad0[0x38];
    s32 locIndex;            // +0x38
};



// ---------------------------------------------------------------------------
// 0x14053fec0 (358 B) sub_14053fec0
// ---------------------------------------------------------------------------
struct MeshDescV {
    u64 fmt;                 // +0x00
    u64 stride;              // +0x08
    u64 unused;              // +0x10
};
struct MeshDescI {
    u64 q0;                  // +0x00
    u32 d8;                  // +0x08
};


} // namespace AgW5_7
#undef g_pIPanel_14d40b358
#undef g_pISurface_14d40b3b0
#undef g_pIInput_14d40b3b8
#undef g_pIVGui_14d40b3c0
#undef g_pILocalize_14d40b388
#undef g_pMemAlloc_14d40b538
#undef GetMemAlloc_140462930
