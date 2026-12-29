// @decomp-ltcg
// VGUI control matched functions: ListPanel, SectionedListPanel, RichTextCommon, QueryBox, CItemButton, CBuildModeNavCombo (< 400 B).
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <intrin.h>
#include "tier0/platform.h"

extern "C" {
    extern void* g_pIInput_14d40b3b8;
    extern void* g_pILocalize_14d40b388;
    extern void* g_pIPanel_14d40b358;
    extern void* g_pISchemeMgr_14d40b3a8;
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













// @decomp va=0x1404ea250 symbol=SectionedListPanel_vfunc_254 status=cleaned name=vgui::SectionedListPanel::vfunc_254 subsys=vgui_and_input
void SectionedListPanel_vfunc_254(SectionedListObj* self, s32 id, s32 val)
{
    if ((u32)id < (u32)self->m_nCap && id <= self->m_nMax)
    {
        SectionEntry* sec = self->m_pSections;
        if (sec[id].m_nA != id || sec[id].m_nB == id)
        {
            self->m_pSections[id].m_pPanel->SetInt210(val);
            self->m_pSections[id].m_pPanel->SetBool268(true);
            self->m_pSections[id].m_pPanel->SetBool8C8(true);
            self->m_pSections[id].m_pPanel->Invalidate240(0, 0);
        }
    }
}





















} // namespace AgS4eVgui1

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



















// @decomp va=0x14049ba70 symbol=CBuildModeNavCombo_vfunc_337 status=cleaned name=CBuildModeNavCombo::vfunc_337 subsys=vgui_and_input
bool CBuildModeNavCombo_vfunc_337(BuildNavCombo* self, s32 itemId, const char* txt, void* userData)
{
    if (!self->m_pMenu->HasMenuItem858(itemId))
        return false;
    void* mem = g_KVAlloc_141f105c0.Alloc08(0x50);
    void* kv = mem ? KV_CtorStr_140472dc0(mem, "SetText", "text", txt) : nullptr;
    self->m_pMenu->SetMenuItem848(itemId, txt, kv, userData);
    ((VGuiPanel*)self)->Invalidate240(0, 0);
    return true;
}



// @decomp va=0x1404b0700 symbol=ListPanel_vfunc_254 status=cleaned name=vgui::ListPanel::vfunc_254 subsys=vgui_and_input
void ListPanel_vfunc_254(ListPanelObj* self, s32 col, bool ascending)
{
    if (ascending)
    {
        void* mem = g_KVAlloc_141f105c0.Alloc08(0x50);
        void* kv = mem ? KV_CtorInt_140472fb0(mem, "SetSortColumn", "column", col) : nullptr;
        self->m_pCols[self->m_pColMap[col]].m_pHeader->SetSortCol9D8(kv);
    }
    else
    {
        self->m_pCols[self->m_pColMap[col]].m_pHeader->ClearSortCol9E0(0);
    }
}

} // namespace AgS4eVgui2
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









// @decomp va=0x1404df590 symbol=RichTextCommon_vfunc_96 status=cleaned name=vgui::RichTextCommon::vfunc_96 subsys=vgui_and_input
void RichTextCommon_vfunc_96(RichTextObj* self, void* kv)
{
    RichText_GetSettings_1404cbd80(self, kv);
    s32 maxChars = self->m_nMaxChars;
    KVEntry* e1 = KV_FindKey_1404744e0(kv, "maxchars", true);
    if (e1)
    {
        e1->m_nInt = maxChars;
        e1->m_nType = 2;
    }
    bool sb = self->m_pScrollBar->IsEnabled138();
    KVEntry* e2 = KV_FindKey_1404744e0(kv, "scrollbar", true);
    if (e2)
    {
        e2->m_nType = 2;
        e2->m_nInt = sb ? 1 : 0;
    }
    void* txt = self->m_pText;
    if (txt)
    {
        KVEntry* e3 = KV_FindKey_1404744e0(kv, "text", true);
        if (e3)
            KV_SetWStr_140474fd0(e3, txt);
    }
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



// @decomp va=0x1404db0d0 symbol=RichTextCommon_SetText status=cleaned name=vgui__RichTextCommon__SetText subsys=vgui_and_input
void RichTextCommon_SetText(VGuiPanel* self, const char* text)
{
    if (!text || !text[0])
    {
        self->SetTextW778(nullptr);
        return;
    }
    wchar_t buf[0x1000];
    if (text[0] == '#')
    {
        self->SetTextW778(self->Lookup8D8(text, buf, 0x2000));
        return;
    }
    buf[0] = 0;
    __imp_MultiByteToWideChar_141296900(65001, 0, text, -1, buf, 0x1000);
    buf[0xFFF] = 0;
    self->SetTextW778(buf);
}















} // namespace AgS4eVgui5

// ===========================================================================
// From ag_s4e_vgui_7.cpp
// ===========================================================================
#define g_pMemAlloc_14d40b538 (*(IAllocator**)(&::g_pMemAlloc_14d40b538))
// VGUI panels, windows, menus, tree rotations, and KeyValues helpers (261-287B batch).


namespace AgS4eVgui7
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

struct VGuiPanel
{
    void** vtable;
    void* GetVPanel()
    {
        typedef void* (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x00))(this);
    }
    void* GetPlatform10()
    {
        typedef void* (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x10))(this);
    }
    void Invalidate28()
    {
        typedef void (*Fn)(VGuiPanel*);
        (*(Fn*)((u8*)vtable + 0x28))(this);
    }
    void SetColorB8(u32 c)
    {
        typedef void (*Fn)(VGuiPanel*, u32);
        (*(Fn*)((u8*)vtable + 0xB8))(this, c);
    }
    const char* GetNameC0()
    {
        typedef const char* (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0xC0))(this);
    }
    void SetFgColorD0(u32 c)
    {
        typedef void (*Fn)(VGuiPanel*, u32);
        (*(Fn*)((u8*)vtable + 0xD0))(this, c);
    }
    bool IsMinimizedD8()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0xD8))(this);
    }
    void DrawCharF0(s32 x, s32 y, s32 ch)
    {
        typedef void (*Fn)(VGuiPanel*, s32, s32, s32);
        (*(Fn*)((u8*)vtable + 0xF0))(this, x, y, ch);
    }
    void SetVisible130(bool v)
    {
        typedef void (*Fn)(VGuiPanel*, bool);
        (*(Fn*)((u8*)vtable + 0x130))(this, v);
    }
    u32 GetBgColor138()
    {
        typedef u32 (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x138))(this);
    }
    void PostMessageTime158(VGuiPanel* target, KeyValues* kv, float delay)
    {
        typedef void (*Fn)(VGuiPanel*, VGuiPanel*, KeyValues*, float);
        (*(Fn*)((u8*)vtable + 0x158))(this, target, kv, delay);
    }
    VGuiPanel* GetParent168()
    {
        typedef VGuiPanel* (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x168))(this);
    }
    void BringToFront170()
    {
        typedef void (*Fn)(VGuiPanel*);
        (*(Fn*)((u8*)vtable + 0x170))(this);
    }
    bool HasParent180(void* other)
    {
        typedef bool (*Fn)(VGuiPanel*, void*);
        return (*(Fn*)((u8*)vtable + 0x180))(this, other);
    }
    void PostMessage1C0(KeyValues* kv)
    {
        typedef void (*Fn)(VGuiPanel*, KeyValues*);
        (*(Fn*)((u8*)vtable + 0x1C0))(this, kv);
    }
    bool IsArmed1F8()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x1F8))(this);
    }
    void SetPos240(s32 x, s32 y)
    {
        typedef void (*Fn)(VGuiPanel*, s32, s32);
        (*(Fn*)((u8*)vtable + 0x240))(this, x, y);
    }
    void SetText778(const char* s)
    {
        typedef void (*Fn)(VGuiPanel*, const char*);
        (*(Fn*)((u8*)vtable + 0x778))(this, s);
    }
    void SetTextW790(const wchar_t* ws, KeyValues* kv, VGuiPanel* from, void* user)
    {
        typedef void (*Fn)(VGuiPanel*, const wchar_t*, KeyValues*, VGuiPanel*, void*);
        (*(Fn*)((u8*)vtable + 0x790))(this, ws, kv, from, user);
    }
    u32* GetColor7B8(u32* out)
    {
        typedef u32* (*Fn)(VGuiPanel*, u32*);
        return (*(Fn*)((u8*)vtable + 0x7B8))(this, out);
    }
    u32* GetColor7C0(u32* out)
    {
        typedef u32* (*Fn)(VGuiPanel*, u32*);
        return (*(Fn*)((u8*)vtable + 0x7C0))(this, out);
    }
    void SetSelected8E0(bool b)
    {
        typedef void (*Fn)(VGuiPanel*, bool);
        (*(Fn*)((u8*)vtable + 0x8E0))(this, b);
    }
    void SetArmed8F0(bool b)
    {
        typedef void (*Fn)(VGuiPanel*, bool);
        (*(Fn*)((u8*)vtable + 0x8F0))(this, b);
    }
    void OnUpdate960()
    {
        typedef void (*Fn)(VGuiPanel*);
        (*(Fn*)((u8*)vtable + 0x960))(this);
    }
    u32* GetColor9B0(u32* out)
    {
        typedef u32* (*Fn)(VGuiPanel*, u32*);
        return (*(Fn*)((u8*)vtable + 0x9B0))(this, out);
    }
};

struct IWindowMgr
{
    void** vtable;
    void* GetModalA8()
    {
        typedef void* (*Fn)(IWindowMgr*);
        return (*(Fn*)((u8*)vtable + 0xA8))(this);
    }
    void FlashPanel1C8(void* p)
    {
        typedef void (*Fn)(IWindowMgr*, void*);
        (*(Fn*)((u8*)vtable + 0x1C8))(this, p);
    }
};

struct IPlatformWin
{
    void** vtable;
    void SetActive78(bool b)
    {
        typedef void (*Fn)(IPlatformWin*, bool);
        (*(Fn*)((u8*)vtable + 0x78))(this, b);
    }
};

struct WndObj : public VGuiPanel
{
    u8            pad_008[0x38];
    IPlatformWin* m_pPlat40; // +0x40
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
    void GetSize60(void* vp, s32* w, s32* h)
    {
        typedef void (*Fn)(IVGuiPanelMgr*, void*, s32*, s32*);
        (*(Fn*)((u8*)vtable + 0x60))(this, vp, w, h);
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
    void PostMessage1F0(void* target, void* msg, void* from)
    {
        typedef void (*Fn)(IVGuiPanelMgr*, void*, void*, void*);
        (*(Fn*)((u8*)vtable + 0x1F0))(this, target, msg, from);
    }
};

struct ISurface
{
    void** vtable;
    void GetWorkspace1A8(s32* w, s32* h)
    {
        typedef void (*Fn)(ISurface*, s32*, s32*);
        (*(Fn*)((u8*)vtable + 0x1A8))(this, w, h);
    }
    void PlayFlash1E8(void* vp, bool b)
    {
        typedef void (*Fn)(ISurface*, void*, bool);
        (*(Fn*)((u8*)vtable + 0x1E8))(this, vp, b);
    }
};

struct ILocalize
{
    void** vtable;
    void ConvertANSIToUnicode70(const char* src, wchar_t* dst, s32 bytes)
    {
        typedef void (*Fn)(ILocalize*, const char*, wchar_t*, s32);
        (*(Fn*)((u8*)vtable + 0x70))(this, src, dst, bytes);
    }
};

struct MenuItemColorOwner : public VGuiPanel
{
    u8     pad_008[0xDC];
    u32    m_ColorE4;   // +0xE4
    u8     pad_0E8[0x391];
    u8     m_bCheck479; // +0x479
};

struct CheckImageObj : public VGuiPanel
{
    u8                  pad_008[0x3B8];
    MenuItemColorOwner* m_pOwner3C0; // +0x3C0
};

struct PanelBroadcastObj : public VGuiPanel
{
    u8    pad_008[0x2B0];
    void* m_pMsg2B8; // +0x2B8
};

struct TabGroupVec
{
    VGuiPanel** m_pData;
    u8          pad_08[0x10];
    s32         m_nCount;
    u8          pad_1C[0x04];
}; // size 0x20

struct PropertySheetObj
{
    u8          pad_000[0x380];
    TabGroupVec m_Groups[7]; // +0x380
    s32         m_nMask460;  // +0x460
};

struct ListColEntry
{
    VGuiPanel* m_pHeader;
    u8         pad_08[0x70];
}; // size 0x78

struct ListPanelObj
{
    u8            pad_000[0x288];
    ListColEntry* m_pCols;   // +0x288
    u8            pad_290[0x40];
    u8*           m_pColMap; // +0x2D0
    u8            pad_2D8[0x10];
    s32           m_nColCnt; // +0x2E8
};

struct RBNode
{
    s32 m_nLeft;   // +0x00
    s32 m_nRight;  // +0x04
    s32 m_nParent; // +0x08
    u8  pad_0C[0x14];
}; // size 0x20

struct RBTreeObj
{
    u8      pad_00[0x08];
    RBNode* m_pNodes; // +0x08
    u8      pad_10[0x10];
    s32     m_nRoot;  // +0x20
};

struct NavComboObj
{
    u8         pad_00[0x770];
    VGuiPanel* m_pEdit770; // +0x770
};

struct FlashFrameObj : public VGuiPanel
{
    u8 pad_008[0x394];
    u8 m_nFlash39C; // +0x39C
};

struct KVNodeRaw
{
    u8          pad_00[0x08];
    const char* m_pStr;     // +0x08
    const wchar_t* m_pWStr; // +0x10
    s32         m_nInt;     // +0x18
    u8          pad_1C[0x0C];
    s8          m_nType;    // +0x28
};

struct TreeItemObj : public VGuiPanel
{
    u8         pad_008[0x280];
    void*      m_pKV288;    // +0x288
    u8         pad_290[0x30];
    VGuiPanel* m_pLabel2C0; // +0x2C0
    u8         pad_2C8[0x24];
    u8         m_nFlags2EC; // +0x2EC
};

struct StrVecElem
{
    u8    pad_00[0x08];
    void* m_pData;   // +0x08
    s64   m_nAlloc;  // +0x10
    s64   m_nGrow;   // +0x18
    s32   m_nCount;  // +0x20
    u8    pad_24[0x04];
}; // size 0x28

struct StrVecObj
{
    StrVecElem* m_pData;  // +0x00
    u8          pad_08[0x10];
    s32         m_nCount; // +0x18
};

extern "C" {

    extern IKeyValuesSystem g_KVAlloc_141f105c0;
    extern IWindowMgr       g_WndMgr_1641e58d0;
    extern IWindowMgr       g_WndMgr2_1641e5540;
    extern IVGuiPanelMgr*   g_pVGui_14d40b358;
    extern ISurface*        g_pSurface_14d40b3b0;
    extern ILocalize*       g_pLocalize_14d40b388;
    extern char             g_szEmpty_141324120[];
    extern f32              g_flFlashDelay_1415bba58;

    extern IAllocator*      GetMemAlloc_140462930();
    extern void             KeyValues_Clear_140473210(void* kv);
    extern void*            KeyValues_MakeCopy_140475760(void* kv);
    extern const char*      KV_GetString_140474ae0(void* kv, const char* key, const char* def);
    extern KVNodeRaw*       KV_FindKey_1404744e0(void* kv, const char* key, bool create);
    extern void             KV_SetString_1404750f0(KeyValues* kv, const char* key, const char* val);
    extern s32              V_stricmp_140466d30(const char* a, const char* b);
    extern RBNode*          RB_GetNode_14053c220(RBTreeObj* tree, s32 idx);
    extern void             Frame_Think_1404c3ae0(VGuiPanel* self);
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





















// @decomp va=0x14049b950 symbol=CBuildModeNavCombo_vfunc_333 status=cleaned name=CBuildModeNavCombo::vfunc_333 subsys=vgui_and_input
void CBuildModeNavCombo_vfunc_333(NavComboObj* self, const char* text, void* userData)
{
    KeyValues* raw = (KeyValues*)g_KVAlloc_141f105c0.AllocKeyValuesMemory(0x50);
    KeyValues* kv = raw ? KeyValues_Ctor(raw, "SetText") : nullptr;
    KV_SetString_1404750f0(kv, "text", text);
    wchar_t wbuf[64];
    g_pLocalize_14d40b388->ConvertANSIToUnicode70(text, wbuf, 0x80);
    self->m_pEdit770->SetTextW790(wbuf, kv, (VGuiPanel*)self, userData);
}





} // namespace AgS4eVgui7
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
namespace AgW5_5 {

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

// @decomp va=0x14049c700 symbol=CBuildModeNavCombo_vfunc_129 status=cleaned name=CBuildModeNavCombo::vfunc_129 subsys=vgui_and_input
void CBuildModeNavCombo_vfunc_129(NavComboObj* self, s32 keyCode) {
    if (g_pIInput_14d40b3b8->vtbl->IsKeyDown(g_pIInput_14d40b3b8, 0x51) ||
        g_pIInput_14d40b3b8->vtbl->IsKeyDown(g_pIInput_14d40b3b8, 0x52)) {
        if (keyCode == 0x58 || keyCode == 0x5a)
            self->vtbl->vfunc_350(self);
        else
            NavCombo_BaseKey_1404f6560(self, keyCode);
        return;
    }

    switch (keyCode) {
    case 0x40: {
        s32 sel = self->menu->curSel;
        if (self->menu->vtbl->vfunc_267(self->menu, sel)) {
            self->menu->vtbl->vfunc_279(self->menu, sel);
        } else {
            NavCombo_BaseKey_1404f6560(self, 0x40);
        }
        break;
    }
    case 0x4a:
    case 0x4b:
    case 0x4c:
    case 0x4d:
    case 0x58:
    case 0x5a: {
        s32 oldSel = self->menu->curSel;
        self->menu->vtbl->OnKeyCodePressed(self->menu, keyCode);
        s32 newSel = self->menu->curSel;
        if (newSel != oldSel) {
            NavCombo_OnSelChanged_14049c8c0(self, newSel);
        }
        break;
    }
    default:
        NavCombo_BaseKey_1404f6560(self, keyCode);
        break;
    }
}
} // namespace AgW5_5
#undef g_pIPanel_14d40b358
#undef g_pILocalize_14d40b388
#undef g_pISurface_14d40b3b0
#undef g_pIInput_14d40b3b8
#undef g_pMemAlloc_14d40b538
#undef GetMemAlloc_140462930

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

// @decomp va=0x1404e7ac0 symbol=CItemButton_vfunc_110 status=cleaned name=vgui::CItemButton::vfunc_110 subsys=vgui_and_input
void CItemButton_vfunc_110(ItemButton* self, s32 mouseCode) {
    if (!self->list || !self->list->b373)
        return;

    if (mouseCode == 0x6c) {
        if (self->list->b380) {
            ItemBtn_OnClick_1404eb0a0(self->list, self);
            self->colIdx = ItemBtn_GetIndex_1404e7bc0(self);
            if (self->colIdx != -1) {
                self->list->vtbl->OnKeyCodePressed(self->list, 0x40);
                if (self->colIdx >= 0 && self->b38b && (((u32)self->mask390 & (1u << self->colIdx)) != 0)) {
                    g_pISurface_14d40b3b0->vtbl->PlaySound(g_pISurface_14d40b3b0, g_szClickSound_14138b9a8);
                }
            }
            self->colIdx = -1;
        }
    } else if (mouseCode == 0x6d) {
        if (self->list->b380) {
            ItemBtn_OnClick_1404eb0a0(self->list, self);
            self->colIdx = ItemBtn_GetIndex_1404e7bc0(self);
            if (self->colIdx != -1) {
                self->list->vtbl->OnKeyCodePressed(self->list, 0x6d);
                if (self->colIdx >= 0 && self->b38b && (((u32)self->mask390 & (1u << self->colIdx)) != 0)) {
                    g_pISurface_14d40b3b0->vtbl->PlaySound(g_pISurface_14d40b3b0, g_szClickSound_14138b9a8);
                }
            }
            self->colIdx = -1;
        }
    }

    ItemBtn_OnClick_1404eb0a0(self->list, self);
}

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
// From ag_s4e_vgui_17.cpp
// ===========================================================================
#define g_pIPanel_14d40b358 (*(IPanel**)(&::g_pIPanel_14d40b358))
#define g_pISurface_14d40b3b0 (*(ISurface**)(&::g_pISurface_14d40b3b0))
#define g_pIInput_14d40b3b8 (*(IInput**)(&::g_pIInput_14d40b3b8))
#define g_pIVGui_14d40b3c0 (*(IVGui**)(&::g_pIVGui_14d40b3c0))
#define g_pISchemeMgr_14d40b3a8 (*(ISchemeManager**)(&::g_pISchemeMgr_14d40b3a8))
namespace AgW5_7 {

struct IPanelVtbl {
    void* pad0[2];
    void (*SetPos)(void* self, u64 panel, s32 x, s32 y);            // +0x10
    void (*GetPos)(void* self, u64 panel, s32* x, s32* y);          // +0x18
    void* pad4[7];
    void (*SetSize)(void* self, u64 panel, s32 w, s32 h);           // +0x58
    void (*GetSize)(void* self, u64 panel, s32* w, s32* h);         // +0x60
    void* pad13[20];
    s32 (*GetChildCount)(void* self, u64 panel);                    // +0x108
    u64 (*GetChild)(void* self, u64 panel, s32 idx);                // +0x110
    void* pad35[7];
    bool (*HasParent)(void* self, u64 panel, u64 parent);           // +0x150
    void* pad43[35];
    void* (*Client)(void* self, u64 panel, void* tag);              // +0x270
};
struct IPanel { IPanelVtbl* vtbl; };

struct ISurfaceVtbl {
    void* pad0[24];
    void (*DrawSetTextColor)(void* self, s32 col);                  // +0xc0
    void* pad25[63];
    s32 (*GetFontTall)(void* self, u32 font);                       // +0x2c0
};
struct ISurface { ISurfaceVtbl* vtbl; };

struct IInputVtbl {
    void* pad0[21];
    u64 (*GetAppModalSurface)(void* self);                          // +0xa8
    void* pad22[1];
    void (*ReleaseAppModalSurface)(void* self);                     // +0xb8
};
struct IInput { IInputVtbl* vtbl; };

struct IVGuiVtbl {
    void* pad0[19];
    u64 (*HandleToPanel)(void* self, s64 handle);                   // +0x98
};
struct IVGui { IVGuiVtbl* vtbl; };

struct ISchemeManagerVtbl {
    void* pad0[7];
    void* (*GetImage)(void* self, const char* name, bool b);        // +0x38
};
struct ISchemeManager { ISchemeManagerVtbl* vtbl; };

struct ISchemeVtbl {
    void* pad0[1];
    const char* (*GetResourceString)(void* self, const char* name); // +0x08
};
struct IScheme { ISchemeVtbl* vtbl; };

struct IImageVtbl {
    void (*Paint)(void* self);                                      // +0x00
    void (*SetPos)(void* self, s32 x, s32 y);                       // +0x08
    void* pad2[1];
    void (*GetSize)(void* self, s32* w, s32* h);                    // +0x18
    void* pad4[1];
    void (*SetColor)(void* self, s32 col);                          // +0x28
};
struct IImage { IImageVtbl* vtbl; };

struct KeyMapEntry {
    u8 pad0[0x10];
    void (*func)(void* self); // +0x10
    s32 offset;               // +0x18
    u8 pad1c[0x1c];
    u8 bFallthrough;          // +0x38
};

struct PanelBaseVtbl {
    u64 (*GetVPanel)(void* self);                                   // +0x00
    void* pad1[4];
    void (*InvalidateLayout)(void* self);                           // +0x28
    void* pad6[9];
    void (*RequestFocus)(void* self, s32 dir);                      // +0x78
    void* pad16[22];
    void (*SetVisible)(void* self, bool b);                         // +0x130
    bool (*IsVisible)(void* self);                                  // +0x138
    void* pad40[6];
    void* (*GetParent)(void* self);                                 // +0x170
    void* pad47[2];
    void (*SetParent)(void* self, void* parent);                    // +0x188
    void* pad50[6];
    void (*PostActionSignal)(void* self, void* kv);                 // +0x1c0
    void* pad57[6];
    bool (*IsEnabled)(void* self);                                  // +0x1f8
    void* pad64[8];
    void (*Repaint)(void* self, bool b, s32 a3);                    // +0x240
    void* pad73[15];
    void* (*HasHotkey)(void* self, u16 ch);                         // +0x2c0
    void* pad89[4];
    s32* (*GetSchemeColor)(void* self, s32* out, const char* name, void* scheme); // +0x2e8
    void* pad94[28];
    bool (*OnKeyCodeTypedParent)(void* self, s32 code, s32 mods);   // +0x3d0
    bool (*IsKeyOverridden)(void* self, s32 code, s32 mods);        // +0x3d8
    void* pad124[21];
    bool (*HasKeyMap)(void* self);                                  // +0x488
    void* pad146[66];
    void (*OnChildRemoved)(void* self, u64 vp, void* p);            // +0x6a0
    void* pad213[26];
    void (*SetScrollVal)(void* self, s32 val);                      // +0x778
    s32 (*GetScrollVal)(void* self);                                // +0x780
    void (*GetContentSize)(void* self, s32* w, s32* h);             // +0x788
    void* pad242[1];
    void (*SetArmed)(void* self, bool b, bool b2);                  // +0x798
    void* pad244[11];
    u32 (*GetFont)(void* self);                                     // +0x7f8
    void* pad256[5];
    void (*GetSliderBounds)(void* self, s32* a, s32* b, s32* c, s32* d); // +0x828
    void* pad262[9];
    void (*UpdateItem)(void* self, s32 idx);                        // +0x878
    void* pad272[18];
    bool (*IsOSXStyle)(void* self);                                 // +0x910
    void* pad291[24];
    void (*CloseModal)(void* self);                                 // +0x9d8
};
struct PanelBase { PanelBaseVtbl* vtbl; };

struct FrameSysBtnSub {
    u8 pad0[0x78];
    u8 b78;                  // +0x78
};
struct FrameSysBtnChild {
    u8 pad0[0x34];
    s32 width;               // +0x34
    u8 pad38[0x18];
    u8 flags50;              // +0x50
};
struct FrameSysBtn {
    PanelBaseVtbl* vtbl;
    u8 pad08[0x28];
    FrameSysBtnSub* sub;     // +0x30
    u8 pad38[0x248];
    s32 field280;            // +0x280
    s32 pad284;
    FrameSysBtnChild* child; // +0x288
    u8 pad290[0x20];
    s32 marginX;             // +0x2b0
    s32 marginY;             // +0x2b4
    u8 pad2b8[0x1b0];
    u64 q468;                // +0x468
    u64 q470;                // +0x470
    u64 q478;                // +0x478
    u64 q480;                // +0x480
    void* p488;              // +0x488
    u8 b490;                 // +0x490
    u8 pad491[0x0f];
    void* imgEnabled;        // +0x4a0
    void* imgDisabled;       // +0x4a8
    s32 colEnabled;          // +0x4b0
    s32 colDisabled;         // +0x4b4
    u8 pad4b8[0x08];
    const char* strEnabled;  // +0x4c0
    u8 pad4c8[0x10];
    s64 lenEnabled;          // +0x4d8
    const char* strDisabled; // +0x4e0
    u8 pad4e8[0x10];
    s64 lenDisabled;         // +0x4f8
};

struct PanelListNode {
    void* panel;             // +0x00
    void* label;             // +0x08
    s32 next;                // +0x10
    s32 prev;                // +0x14
}; // size 0x18

struct PanelListLinked {
    PanelListNode* mem;      // +0x00
    u8 pad08[0x10];
    s32 head;                // +0x18
    s32 tail;                // +0x1c
    s32 pad20;
    s32 count;               // +0x24
};

struct PanelListVec {
    s32* mem;                // +0x00
    s64 alloc;               // +0x08
    s64 grow;                // +0x10
    s32 size;                // +0x18
};

struct PanelListPanel {
    PanelBaseVtbl* vtbl;
    u8 pad08[0x278];
    PanelListLinked list;    // +0x280
    u8 pad2a8[0x10];
    PanelListVec order;      // +0x2b8
    u8 pad2d8[0x08];
    void* container;         // +0x2e0
};

extern "C" {

    extern u8 g_PanelTag_167f4faf0;
    extern void* g_FrameSysBtnVtbl_141378c10;

    extern const char g_szCmdOk_141367740[];
    extern const char g_szCmdClose_14133faa8[];
    extern const char g_szCmdCancel_141327110[];
    extern const char g_szCmdA_141380aa4[];
    extern const char g_szCmdB_141380a80[];
    extern const char g_szColEn_141376550[];
    extern const char g_szColDis_141376530[];
    extern const char g_szResEn_141376518[];
    extern const char g_szResDis_1413764f8[];

    bool Panel_IsModalChild_1404c8360(void* p);
    s32 PanelList_AllocNode_1404d7790(void* list);
    void PanelList_ConstructNode_1404d7710(void* list, s32 idx);
    void UtlVecInt_Grow_1401e9c50(void* vec);
    KeyMapEntry* Panel_FindKeyMap_1404c6040(void* self, s32 code, s32 mods);
    s32 V_stricmp_140466d30(const char* a, const char* b);
    void* KeyValues_MakeCopy_140475760(void* kv);
    void ToggleBtn_Ctor_140496ff0(void* self, void* parent, void* name, void* text);
    void ToggleBtn_ApplyScheme_1404986d0(void* self, void* scheme);
    void FrameSysBtn_UpdateEnabled_1404a37a0(void* self, bool enabled);
}

// ---------------------------------------------------------------------------
// 0x14049fab0 (290 B) shared_vfunc_49fab0
// ---------------------------------------------------------------------------


// ---------------------------------------------------------------------------
// 0x1404bb1e0 (290 B) MenuBar_vfunc_139
// ---------------------------------------------------------------------------
struct MenuBarLayout {
    PanelBaseVtbl* vtbl;
    u8 pad08[0x278];
    PanelBase** buttons;     // +0x280
    u8 pad288[0x10];
    s32 count;               // +0x298
    s32 pad29c;
    s32 totalWidth;          // +0x2a0
};



// ---------------------------------------------------------------------------
// 0x1404eb980 (292 B) SectionedListPanel_vfunc_281
// ---------------------------------------------------------------------------
struct SecListEdit {
    PanelBaseVtbl* vtbl;
    u8 pad08[0x340];
    s64 editHandle;          // +0x348
    s32 editItemIdx;         // +0x350
};

static __forceinline PanelBase* HandleToPanelObj(s64 handle) {
    if (handle == -1)
        return nullptr;
    u64 vp = g_pIVGui_14d40b3c0->vtbl->HandleToPanel(g_pIVGui_14d40b3c0, handle);
    if (!vp)
        return nullptr;
    return (PanelBase*)g_pIPanel_14d40b358->vtbl->Client(g_pIPanel_14d40b358, vp, &g_PanelTag_167f4faf0);
}

static __forceinline PanelBase* HandleToPanelObj_Unchecked(s64 handle) {
    if (handle == -1)
        return nullptr;
    u64 vp = g_pIVGui_14d40b3c0->vtbl->HandleToPanel(g_pIVGui_14d40b3c0, handle);
    if (!vp)
        return nullptr;
    return (PanelBase*)g_pIPanel_14d40b358->vtbl->Client(g_pIPanel_14d40b358, vp, &g_PanelTag_167f4faf0);
}



// ---------------------------------------------------------------------------
// 0x1404acaf0 (293 B) shared_vfunc_4acaf0
// ---------------------------------------------------------------------------
struct FocusForwardObj {
    PanelBaseVtbl* vtbl;
    u8 pad08[0x2c8];
    s64 targetHandle;        // +0x2d0
};



// ---------------------------------------------------------------------------
// 0x1404d6b10 (293 B) PanelListPanel_vfunc_239
// ---------------------------------------------------------------------------


// ---------------------------------------------------------------------------
// 0x140503bc0 (293 B) TreeNodeText_vfunc_122
// ---------------------------------------------------------------------------
struct TreeNodeTextObj {
    PanelBaseVtbl* vtbl;
    u8 pad08[0x90];
    u32 flags;               // +0x98
    u8 pad9c[0x6d0];
    u8 b76c;                 // +0x76c
};



// ---------------------------------------------------------------------------
// 0x1404d8970 (294 B) QueryBox_vfunc_101
// ---------------------------------------------------------------------------
struct QueryBoxObj {
    PanelBaseVtbl* vtbl;
    u8 pad08[0x3d0];
    void* kvOk;              // +0x3d8
    void* kvCancel;          // +0x3e0
    u8 pad3e8[0x08];
    u8 flags3f0;             // +0x3f0
    u8 pad3f1[0x17];
    void* kvAlt1;            // +0x408
    void* kvAlt2;            // +0x410
};

// @decomp va=0x1404d8970 symbol=QueryBox_vfunc_101 status=cleaned name=vgui::QueryBox::vfunc_101 subsys=vgui_and_input
void QueryBox_vfunc_101(QueryBoxObj* self, const char* cmd) {
    if (V_stricmp_140466d30(cmd, g_szCmdOk_141367740) == 0) {
        QueryBox_vfunc_101(self, g_szCmdClose_14133faa8);
        if (self->kvAlt2)
            self->vtbl->PostActionSignal(self, KeyValues_MakeCopy_140475760(self->kvAlt2));
    } else if (V_stricmp_140466d30(cmd, g_szCmdCancel_141327110) == 0) {
        QueryBox_vfunc_101(self, g_szCmdClose_14133faa8);
        if (self->kvAlt1)
            self->vtbl->PostActionSignal(self, KeyValues_MakeCopy_140475760(self->kvAlt1));
    }

    if (g_pIInput_14d40b3b8->vtbl->GetAppModalSurface(g_pIInput_14d40b3b8) == self->vtbl->GetVPanel(self)) {
        g_pIInput_14d40b3b8->vtbl->ReleaseAppModalSurface(g_pIInput_14d40b3b8);
    }

    if (V_stricmp_140466d30(cmd, g_szCmdA_141380aa4) == 0) {
        if (self->kvOk)
            self->vtbl->PostActionSignal(self, KeyValues_MakeCopy_140475760(self->kvOk));
    } else if (V_stricmp_140466d30(cmd, g_szCmdB_141380a80) == 0) {
        if (self->kvCancel)
            self->vtbl->PostActionSignal(self, KeyValues_MakeCopy_140475760(self->kvCancel));
    }

    if (!(self->flags3f0 & 1))
        self->vtbl->CloseModal(self);
}

// ---------------------------------------------------------------------------
// 0x1404dbb90 (294 B) RichTextCommon_vfunc_294
// ---------------------------------------------------------------------------
struct RichTextEmbed {
    u8 pad0[0x314];
    u32 font;                // +0x314
    u8 pad318[0x40];
    PanelBase** panels;      // +0x358
    u8 pad360[0x10];
    s32 panelCount;          // +0x370
    s32 pad374;
    s32 activeIdx;           // +0x378
};



// ---------------------------------------------------------------------------
// 0x1404a3130 (300 B) sub_1404a3130
// ---------------------------------------------------------------------------


// ---------------------------------------------------------------------------
// 0x1404ed520 (300 B) Slider_vfunc_260
// ---------------------------------------------------------------------------
struct SliderLabels {
    PanelBaseVtbl* vtbl;
    u8 pad08[0x2c0];
    IImage* leftLabel;       // +0x2c8
    IImage* rightLabel;      // +0x2d0
    s32 enabledColor;        // +0x2d8
    s32 pad2dc;
    s32 disabledColor;       // +0x2e0
};



// ---------------------------------------------------------------------------
// 0x1404e90b0 (324 B) SectionedListPanel_vfunc_286
// ---------------------------------------------------------------------------
struct SecListHeaderWrap {
    u8 pad0[0x08];
    PanelBase* header;       // +0x08
};
struct SecListItemPair {
    PanelBase* item;         // +0x00
    u8 pad08[0x08];
};
struct SecListScroll {
    PanelBaseVtbl* vtbl;
    u8 pad08[0x290];
    SecListHeaderWrap* hdr;  // +0x298
    u8 pad2a0[0x10];
    s32 sectionCount;        // +0x2b0
    s32 pad2b4;
    SecListItemPair* items;  // +0x2b8
    u8 pad2c0[0x98];
    s32 contentHeight;       // +0x358
    s32 pad35c;
    PanelBase* scrollBar;    // +0x360
};



// ---------------------------------------------------------------------------
// 0x1404a3650 (328 B) FrameSystemButton_ApplySchemeSettings
// ---------------------------------------------------------------------------

} // namespace AgW5_7
#undef g_pIPanel_14d40b358
#undef g_pISurface_14d40b3b0
#undef g_pIInput_14d40b3b8
#undef g_pIVGui_14d40b3c0
#undef g_pISchemeMgr_14d40b3a8

// ===========================================================================
// From ag_s4e_vgui_18.cpp
// ===========================================================================
#define g_pIPanel_14d40b358 (*(IPanel**)(&::g_pIPanel_14d40b358))
#define g_pISurface_14d40b3b0 (*(ISurface**)(&::g_pISurface_14d40b3b0))
#define g_pIInput_14d40b3b8 (*(IInput**)(&::g_pIInput_14d40b3b8))
#define g_pIVGui_14d40b3c0 (*(IVGui**)(&::g_pIVGui_14d40b3c0))
#define g_pISchemeMgr_14d40b3a8 (*(ISchemeManager**)(&::g_pISchemeMgr_14d40b3a8))
#define g_pMemAlloc_14d40b538 (*(IMemAlloc**)(&::g_pMemAlloc_14d40b538))
#define GetMemAlloc_140462930() ((IMemAlloc*)(::GetMemAlloc_140462930()))
namespace AgW5_8 {

struct IPanelVtbl {
    void* pad0[11];
    void (*GetSize)(void* self, u64 panel, s32* w, s32* h);         // +0x58
    void (*GetSize2)(void* self, u64 panel, s32* w, s32* h);        // +0x60
    void* pad13[6];
    void (*GetAbsPos)(void* self, u64 panel, s32* x, s32* y);       // +0x98
    void* pad20[22];
    bool (*HasParent)(void* self, u64 panel, u64 parent);           // +0x150
    void* pad43[35];
    void* (*Client)(void* self, u64 panel, void* tag);              // +0x270
};
struct IPanel { IPanelVtbl* vtbl; };

struct ISurfaceVtbl {
    void* pad0[13];
    void (*DrawSetColor)(void* self, s32 col);                      // +0x68
    void* pad14[2];
    void (*DrawFilledRect)(void* self, s32 x0, s32 y0, s32 x1, s32 y1); // +0x80
    void* pad17[36];
    void (*GetScreenSize)(void* self, s32* w, s32* h);              // +0x1a8
};
struct ISurface { ISurfaceVtbl* vtbl; };

struct IInputVtbl {
    void* pad0[2];
    void (*SetMouseCapture)(void* self, u64 vp);                    // +0x10
    void* pad3[1];
    u64 (*GetMouseCapture)(void* self);                             // +0x20
    void* pad5[3];
    void (*GetCursorPos)(void* self, s32* x, s32* y);               // +0x40
    void* pad9[15];
    void (*GetCursorPos2)(void* self, s32* x, s32* y);              // +0xc0
};
struct IInput { IInputVtbl* vtbl; };

struct IVGuiVtbl {
    void* pad0[19];
    u64 (*HandleToPanel)(void* self, s64 handle);                   // +0x98
};
struct IVGui { IVGuiVtbl* vtbl; };

struct ISchemeVtbl {
    void* pad0[3];
    u32 (*GetFont)(void* self, const char* name, bool b);           // +0x18
};
struct IScheme { ISchemeVtbl* vtbl; };

struct ISchemeManagerVtbl {
    void* pad0[9];
    IScheme* (*GetIScheme)(void* self, u32 hScheme);                // +0x48
};
struct ISchemeManager { ISchemeManagerVtbl* vtbl; };

struct IMemAllocVtbl {
    void* pad0;
    void* (*Alloc)(void* self, size_t sz);                          // +0x08
};
struct IMemAlloc { IMemAllocVtbl* vtbl; };

struct IKeyValuesMgrVtbl {
    void* pad0;
    void* (*AllocKeyValuesMemory)(void* self, s32 sz);              // +0x08
    void* pad2[8];
    s32 (*GetSymbolForString)(void* self, s32* out, const char* s, bool bCreate); // +0x50
};
struct IKeyValuesMgr { IKeyValuesMgrVtbl* vtbl; };

struct IImageVtbl {
    void* pad0[2];
    void (*PaintRect)(void* self, s32 x0, s32 y0, s32 x1, s32 y1);  // +0x10
};
struct IImage { IImageVtbl* vtbl; };

struct ITextImageVtbl {
    void* pad0[2];
    void (*GetSize)(void* self, s32* w, s32* h);                    // +0x10
    void (*GetContentSize)(void* self, s32* w, s32* h);             // +0x18
    void (*SetSize)(void* self, s32 w, s32 h);                      // +0x20
    void (*SetPos)(void* self, s32 x, s32 y);                       // +0x28
};
struct ITextImage { ITextImageVtbl* vtbl; };

struct PanelVtbl {
    u64 (*GetVPanel)(void* self);                                   // +0x00
    void* pad1[4];
    void (*InvalidateLayout)(void* self);                           // +0x28
    void* pad6[9];
    void (*RequestFocus)(void* self, s32 dir);                      // +0x78
    void* pad16[10];
    u32 (*GetScheme)(void* self);                                   // +0xd0
    bool (*IsProportional)(void* self);                             // +0xd8
    void* pad28[10];
    void (*SetVisible)(void* self, bool b);                         // +0x130
    bool (*IsVisible)(void* self);                                  // +0x138
    bool (*IsVisible2)(void* self);                                 // +0x140
    void* pad41[5];
    void* (*GetParent)(void* self);                                 // +0x170
    void* pad47[2];
    void (*SetParent)(void* self, void* p);                         // +0x188
    void* pad50[4];
    void (*AddActionSignalTarget)(void* self, void* p);             // +0x1b0
    void* pad55[8];
    bool (*IsEnabled)(void* self);                                  // +0x1f8
    void* pad64[8];
    void (*Repaint)(void* self, bool b, s32 a3);                    // +0x240
    void* pad73[8];
    void (*GetClipRect)(void* self, s32* x, s32* y);                // +0x288
    void* pad82[28];
    void (*OnMousePressedParent)(void* self, s32 code);             // +0x370
    void* pad111[128];
    void (*SetChildFocus)(void* self, void* p);                     // +0x778
    void* pad240[2];
    void (*AddMenuItem)(void* self, const char* name, void* kv, void* target, void* userData); // +0x790
    void* pad243[4];
    s32* (*GetColorPtr)(void* self, s32* out);                      // +0x7b8
    void* pad248[1];
    s32 (*GetValueForX)(void* self, s32 x, bool b);                 // +0x7c8
    bool (*IsSliderVisible)(void* self);                            // +0x7d0
    bool (*IsHovered)(void* self);                                  // +0x7d8
    void (*SelectItem)(void* self, s32 idx, bool b1, bool b2, bool b3); // +0x7e0
    void* pad253[1];
    void (*SetFont)(void* self, u32 font);                          // +0x7f0
    u32 (*GetFont)(void* self);                                     // +0x7f8
    void* pad256[5];
    void (*GetSliderBounds)(void* self, s32* a, s32* b, s32* c, s32* d); // +0x828
    void* pad262[3];
    void (*SendSliderMoved)(void* self);                            // +0x848
    void* pad266[4];
    void (*SetItemVisible)(void* self, const char* name, bool b);   // +0x870
    void* pad271[3];
    void (*GetInset)(void* self, s32* l, s32* t, s32* r, s32* b);   // +0x890
    void* pad275[12];
    bool (*CanDoMenuAction)(void* self, s32* a, s32* b);            // +0x8f8
    void* pad288[7];
    void (*ExpandTreeNode)(void* self, s32 idx);                    // +0x938
    void* pad300[14];
    s32* (*GetColorPtr2)(void* self, s32* out);                     // +0x9b0
    void* pad311[12];
    s32 (*GetCheckState)(void* self);                               // +0xa18
};
struct PanelObj { PanelVtbl* vtbl; };

struct KeyValuesRaw {
    u32 color;               // +0x00
    u8 pad04[0x04];
    u64 q08;                 // +0x08
    u64 q10;                 // +0x10
    u64 q18;                 // +0x18
    u64 q20;                 // +0x20
    union {
        s32 i28;             // +0x28
        struct { u16 i28lo; u16 w2a; }; // +0x2a
    };
    u32 pad2c;               // +0x2c
    u64 q30;                 // +0x30
    u64 q38;                 // +0x38
    u64 q40;                 // +0x40
};

extern "C" {

    extern IKeyValuesMgr g_KeyValuesMgr_141f105c0;
    extern u8 g_PanelTag_167f4faf0;

    extern const char g_szMenuCopy_1413866ac[];
    extern const char g_szMenuSelectAll_1413866a4[];
    extern const char g_szMenuName_141386698[];
    extern const char g_szCmdDoCopy_141386568[];
    extern const char g_szDefaultFont_14133fc80[];
    extern const char g_szTreeExpand_1413575ec[];

    void ToggleBtn_Paint_1404980f0(void* self);
    void Menu_PositionAndShow_1404c37e0(void* menu, s32 x, s32 y, s32 w, s32 h);
    void Label_ResizeImage_1404ae230(void* self);
    void* Menu_Ctor_14050c1b0(void* mem, void* parent, const char* name);
    void TreeNode_SetImage_1404fee10(void* img, const char* name, s32 a3, s32 a4);
    void TreeNode_UpdateHeight_140505c90(void* self);
    void TreeNode_RemoveChild_140506180(void* parent, void* child);
}

// ---------------------------------------------------------------------------
// 0x1404bc0c0 (345 B) FrameSystemButton_vfunc_135
// ---------------------------------------------------------------------------
struct FrameSysBtnPaint {
    PanelVtbl* vtbl;
    u8 pad08[0x478];
    u8 flags480;             // +0x480
    u8 pad481[0x07];
    ITextImage* textImg;     // +0x488
};



// ---------------------------------------------------------------------------
// 0x1404de900 (345 B) RichTextCommon_vfunc_293
// ---------------------------------------------------------------------------
struct RichTextMenuObj {
    PanelVtbl* vtbl;
    u8 pad08[0x388];
    PanelObj* menu;          // +0x390
};



// ---------------------------------------------------------------------------
// 0x1404a2670 (350 B) CaptionGripPanel_vfunc_110
// ---------------------------------------------------------------------------
struct CaptionGrip {
    PanelVtbl* vtbl;
    u8 pad08[0x270];
    PanelObj* frame;         // +0x278
    u8 pad280[0x08];
    u8 bDragging;            // +0x288
    u8 pad289[0x03];
    s32 startX;              // +0x28c
    s32 startY;              // +0x290
    s32 startW;              // +0x294
    s32 startH;              // +0x298
    s32 cursorX;             // +0x29c
    s32 cursorY;             // +0x2a0
};



// ---------------------------------------------------------------------------
// 0x1404eda70 (350 B) Slider_vfunc_107
// ---------------------------------------------------------------------------
struct SliderDrag {
    PanelVtbl* vtbl;
    u8 pad08[0x273];
    u8 bDragging;            // +0x27b
    s32 nobStart;            // +0x27c
    s32 nobEnd;              // +0x280
    s32 dragStartNob0;       // +0x284
    s32 dragStartNob1;       // +0x288
    s32 dragStartX;          // +0x28c
};



// ---------------------------------------------------------------------------
// 0x1404a1ea0 (352 B) FocusNavGroup_vfunc_8
// ---------------------------------------------------------------------------
struct FocusNavGroup8Vtbl {
    void* pad0[7];
    void (*ResetDefault)(void* self, s32 a2);                       // +0x38
};
struct FocusNavGroup8 {
    FocusNavGroup8Vtbl* vtbl;
    u8 pad08[0x10];
    s64 defaultHandle;       // +0x18
};

static __forceinline PanelObj* GetFocusHandlePanel(s64 h) {
    if (h == -1 || !g_pIVGui_14d40b3c0)
        return nullptr;
    u64 vp = g_pIVGui_14d40b3c0->vtbl->HandleToPanel(g_pIVGui_14d40b3c0, h);
    if (!vp)
        return nullptr;
    return (PanelObj*)g_pIPanel_14d40b358->vtbl->Client(g_pIPanel_14d40b358, vp, &g_PanelTag_167f4faf0);
}



// ---------------------------------------------------------------------------
// 0x14050ecd0 (362 B) Menu_vfunc_135
// ---------------------------------------------------------------------------
struct MenuPaint {
    PanelVtbl* vtbl;
    u8 pad08[0x288];
    PanelObj* scrollBar;     // +0x290
    u8 pad298[0xd4];
    s32 borderColor;         // +0x36c
};



// ---------------------------------------------------------------------------
// 0x1404ae010 (370 B) Label_vfunc_139
// ---------------------------------------------------------------------------
struct LabelImgSlot {
    ITextImage* img;         // +0x00
    u8 pad08[0x08];
}; // size 0x10

struct LabelObj {
    PanelVtbl* vtbl;
    u8 pad08[0x280];
    ITextImage* textImage;   // +0x288
    LabelImgSlot* images;    // +0x290
    u8 pad298[0x10];
    s32 imageCount;          // +0x2a8
    u8 pad2ac[0x04];
    s32 marginX;             // +0x2b0
    u8 pad2b4[0x10];
    s32 textImgIdx;          // +0x2c4
    u8 pad2c8[0x2e];
    u8 bWrap;                // +0x2f6
    u8 bCenterWrap;          // +0x2f7
};



// ---------------------------------------------------------------------------
// 0x1404ab3a0 (372 B) shared_vfunc_4ab3a0
// ---------------------------------------------------------------------------
struct LabelSizeSlot {
    u8 pad0[0x08];
    s16 extraW;              // +0x08
    u8 pad0a[0x06];
}; // size 0x10

struct LabelSizeObj {
    PanelVtbl* vtbl;
    u8 pad08[0x280];
    ITextImage* textImage;   // +0x288
    LabelSizeSlot* slots;    // +0x290
    u8 pad298[0x10];
    s32 count;               // +0x2a8
    u8 pad2ac[0x04];
    s32 marginX;             // +0x2b0
    s32 marginY;             // +0x2b4
};



// ---------------------------------------------------------------------------
// 0x1404e5a40 (384 B) ScrollBarSlider_vfunc_135
// ---------------------------------------------------------------------------
struct ScrollSlider {
    PanelVtbl* vtbl;
    u8 pad08[0xd8];
    s32 defaultColor;        // +0xe0
    u8 pad_e4[0x197];
    u8 bVertical;            // +0x27b
    u8 bPressed;             // +0x27c
    u8 bMouseOver;           // +0x27d
    u8 pad27e[0x02];
    s32 nobPos0;             // +0x280
    s32 nobPos1;             // +0x284
    u8 pad288[0x24];
    s32 inset;               // +0x2ac
    IImage* images[3];       // +0x2b0
    s32 hoverColor;          // +0x2c8
    s32 pressedColor;        // +0x2cc
};



// ---------------------------------------------------------------------------
// 0x1404dd990 (366 B) RichTextCommon_vfunc_298
// ---------------------------------------------------------------------------
struct RichTextCreateMenu {
    PanelVtbl* vtbl;
    u8 pad08[0x388];
    PanelObj* menu;          // +0x390
};

struct PanelDestroyVtbl {
    void* pad0[37];
    void (*DeletePanel)(void* self, s32 flags);                     // +0x128
};
struct PanelDestroy { PanelDestroyVtbl* vtbl; };

// @decomp va=0x1404dd990 symbol=RichTextCommon_vfunc_298 status=cleaned name=vgui::RichTextCommon::vfunc_298 subsys=vgui_and_input
void RichTextCommon_vfunc_298(RichTextCreateMenu* self) {
    if (self->menu) {
        ((PanelDestroy*)self->menu)->vtbl->DeletePanel(self->menu, 1);
    }

    IMemAlloc* ma = g_pMemAlloc_14d40b538;
    if (!ma) {
        ma = GetMemAlloc_140462930();
        g_pMemAlloc_14d40b538 = ma;
    }
    void* mem = ma->vtbl->Alloc(ma, 0x598);
    self->menu = mem ? (PanelObj*)Menu_Ctor_14050c1b0(mem, self, g_szMenuName_141386698) : nullptr;

    KeyValuesRaw* kv = (KeyValuesRaw*)g_KeyValuesMgr_141f105c0.vtbl->AllocKeyValuesMemory(&g_KeyValuesMgr_141f105c0, 0x50);
    if (kv) {
        kv->color &= 0xFF000000u;
        ((u8*)kv)[3] = 0;
        kv->i28 = 0;
        kv->q38 = 0;
        kv->q30 = 0;
        kv->q40 = 0;
        kv->q08 = 0;
        kv->q10 = 0;
        kv->q18 = 0;
        s32 unused = -1;
        s32 sym = g_KeyValuesMgr_141f105c0.vtbl->GetSymbolForString(&g_KeyValuesMgr_141f105c0, &unused, g_szCmdDoCopy_141386568, true);
        kv->color = (kv->color & 0xFF000000u) | (u32)(unused & 0x00FFFFFF);
        ((u8*)kv)[3] = (u8)sym;
        kv->w2a = (u16)(sym >> 8);
    } else {
        kv = nullptr;
    }

    self->menu->vtbl->AddMenuItem(self->menu, g_szMenuSelectAll_1413866a4, kv, self, nullptr);
    self->menu->vtbl->SetVisible(self->menu, false);
    self->menu->vtbl->SetParent(self->menu, self);
    self->menu->vtbl->AddActionSignalTarget(self->menu, self);
}

// ---------------------------------------------------------------------------
// 0x140506480 (385 B) TreeNode_vfunc_240
// ---------------------------------------------------------------------------
struct TreeNodeSlot {
    void* ptr;               // +0x00
    s32 a;                   // +0x08
    s32 b;                   // +0x0c
}; // size 0x10

struct TreeViewContainer {
    PanelVtbl* vtbl;
    u8 pad08[0x278];
    TreeNodeSlot* nodes;     // +0x280
    u32 maxNodes;            // +0x288
    u8 pad28c[0x20];
    s32 lastValid;           // +0x2ac
};

struct TreeNodeExpand {
    PanelVtbl* vtbl;
    u8 pad08[0x274];
    s32 itemIndex;           // +0x27c
    s32 parentIndex;         // +0x280
    u8 pad284[0x0c];
    TreeNodeExpand** children; // +0x290
    u8 pad298[0x10];
    s32 childCount;          // +0x2a8
    u8 pad2ac[0x04];
    u8 bExpanded;            // +0x2b0
    u8 pad2b1[0x17];
    void* image;             // +0x2c8
    u8 pad2d0[0x10];
    TreeViewContainer* tree; // +0x2e0
    u8 pad2e8[0x04];
    u8 flags2ec;             // +0x2ec
};

static __forceinline void* TreeView_GetNode(TreeViewContainer* tv, s32 idx) {
    if ((u32)idx < tv->maxNodes && idx <= tv->lastValid) {
        TreeNodeSlot* slot = &tv->nodes[idx];
        if (slot->a != idx || slot->b == idx)
            return slot->ptr;
    }
    return nullptr;
}


} // namespace AgW5_8
#undef g_pIPanel_14d40b358
#undef g_pISurface_14d40b3b0
#undef g_pIInput_14d40b3b8
#undef g_pIVGui_14d40b3c0
#undef g_pISchemeMgr_14d40b3a8
#undef g_pMemAlloc_14d40b538
#undef GetMemAlloc_140462930

// ===========================================================================
// From ag_s4e_vgui_kv1.cpp
// ===========================================================================
#define g_pMemAlloc_14d40b538 (*(IAllocator**)(&::g_pMemAlloc_14d40b538))
// VGUI KeyValues message dispatchers, dtors, and system config helpers (288-347B batch).


namespace AgS4eVguiKv1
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
    u8  pad_00[0x18];
    s32 m_nInt;  // +0x18
    u8  pad_1C[0x0C];
    u8  m_nType; // +0x28
};

struct IAllocator
{
    void** vtable;
    void Free28(void* p)
    {
        typedef void (*Fn)(IAllocator*, void*);
        (*(Fn*)((u8*)vtable + 0x28))(this, p);
    }
};

struct IPanelHandleMgr
{
    void** vtable;
    s32 GetHandle90(void* vp)
    {
        typedef s32 (*Fn)(IPanelHandleMgr*, void*);
        return (*(Fn*)((u8*)vtable + 0x90))(this, vp);
    }
    void PostMessageB8(void* target, KeyValues* kv, void* from, float delay)
    {
        typedef void (*Fn)(IPanelHandleMgr*, void*, KeyValues*, void*, float);
        (*(Fn*)((u8*)vtable + 0xB8))(this, target, kv, from, delay);
    }
};

struct IVGuiPanelMgr
{
    void** vtable;
    bool IsVisibleF8(void* vp)
    {
        typedef bool (*Fn)(IVGuiPanelMgr*, void*);
        return (*(Fn*)((u8*)vtable + 0xF8))(this, vp);
    }
    bool IsEnabled278(void* vp)
    {
        typedef bool (*Fn)(IVGuiPanelMgr*, void*);
        return (*(Fn*)((u8*)vtable + 0x278))(this, vp);
    }
};

struct IInput
{
    void** vtable;
    void ReleaseAppModal10(void* vp)
    {
        typedef void (*Fn)(IInput*, void*);
        (*(Fn*)((u8*)vtable + 0x10))(this, vp);
    }
};

struct ILocalize
{
    void** vtable;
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
    bool IsVisible138()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x138))(this);
    }
    void PostMessageTime158(VGuiPanel* target, KeyValues* kv, float delay)
    {
        typedef void (*Fn)(VGuiPanel*, VGuiPanel*, KeyValues*, float);
        (*(Fn*)((u8*)vtable + 0x158))(this, target, kv, delay);
    }
    void PostMessageVP160(void* targetVP, KeyValues* kv, float delay)
    {
        typedef void (*Fn)(VGuiPanel*, void*, KeyValues*, float);
        (*(Fn*)((u8*)vtable + 0x160))(this, targetVP, kv, delay);
    }
    void* GetParent178()
    {
        typedef void* (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x178))(this);
    }
    void PostMessage1C0(KeyValues* kv)
    {
        typedef void (*Fn)(VGuiPanel*, KeyValues*);
        (*(Fn*)((u8*)vtable + 0x1C0))(this, kv);
    }
    bool IsArmed1F8()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x1F8))(this);
    }
    void Invalidate240(s32 a, s32 b)
    {
        typedef void (*Fn)(VGuiPanel*, s32, s32);
        (*(Fn*)((u8*)vtable + 0x240))(this, a, b);
    }
    VGuiPanel* CheckHotkey2C0(u16 ch)
    {
        typedef VGuiPanel* (*Fn)(VGuiPanel*, u16);
        return (*(Fn*)((u8*)vtable + 0x2C0))(this, ch);
    }
    void SetTextW780(const wchar_t* ws)
    {
        typedef void (*Fn)(VGuiPanel*, const wchar_t*);
        (*(Fn*)((u8*)vtable + 0x780))(this, ws);
    }
    void GetTextW788(wchar_t* ws, s32 len)
    {
        typedef void (*Fn)(VGuiPanel*, wchar_t*, s32);
        (*(Fn*)((u8*)vtable + 0x788))(this, ws, len);
    }
    VGuiPanel* GetDefault818()
    {
        typedef VGuiPanel* (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x818))(this);
    }
    void SetItemText840(s32 itemId, const char* text, KeyValues* kv, void* user)
    {
        typedef void (*Fn)(VGuiPanel*, s32, const char*, KeyValues*, void*);
        (*(Fn*)((u8*)vtable + 0x840))(this, itemId, text, kv, user);
    }
    bool IsValidItem858(s32 itemId)
    {
        typedef bool (*Fn)(VGuiPanel*, s32);
        return (*(Fn*)((u8*)vtable + 0x858))(this, itemId);
    }
    void SetArmed8F0(bool b)
    {
        typedef void (*Fn)(VGuiPanel*, bool);
        (*(Fn*)((u8*)vtable + 0x8F0))(this, b);
    }
    bool IsDepressed930()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x930))(this);
    }
    bool IsHotkey950(s32 code)
    {
        typedef bool (*Fn)(VGuiPanel*, s32);
        return (*(Fn*)((u8*)vtable + 0x950))(this, code);
    }
    void SetSortCol9D8(KeyValues* kv)
    {
        typedef void (*Fn)(VGuiPanel*, KeyValues*);
        (*(Fn*)((u8*)vtable + 0x9D8))(this, kv);
    }
    void OnTextChangedAE0()
    {
        typedef void (*Fn)(VGuiPanel*);
        (*(Fn*)((u8*)vtable + 0xAE0))(this);
    }
};

struct ISubFocus
{
    void** vtable;
    void* GetFocus18()
    {
        typedef void* (*Fn)(ISubFocus*);
        return (*(Fn*)((u8*)vtable + 0x18))(this);
    }
    void SetFocus58(void* p, bool b)
    {
        typedef void (*Fn)(ISubFocus*, void*, bool);
        (*(Fn*)((u8*)vtable + 0x58))(this, p, b);
    }
};

struct FocusOwnerObj : public VGuiPanel
{
    u8        pad_008[0x280];
    ISubFocus* m_pSub288; // +0x288 (actually embedded object!)
};

struct FocusOwnerEmbed : public VGuiPanel
{
    u8        pad_008[0x280];
    ISubFocus m_Sub288; // +0x288
};

struct MenuObj : public VGuiPanel
{
    u8  pad_008[0x354];
    s32 m_nMode35C; // +0x35C
};

struct NavComboObj : public VGuiPanel
{
    u8         pad_008[0x768];
    VGuiPanel* m_pList770; // +0x770
};

struct PtrVec20
{
    void** m_pData;
    s64    m_nAlloc;
    s64    m_nGrow;
    s32    m_nCount;
    u32    pad_1C;
}; // size 0x20

struct Dtor497Obj
{
    void**   vtable;
    u8       pad_008[0x320];
    void*    m_pKV328;      // +0x328
    u8       pad_330[0x50];
    PtrVec20 m_Vecs[7];     // +0x380..+0x460
};

struct ItemBtnObj : public VGuiPanel
{
    u8     pad_008[0x330];
    void*  m_pKV338;    // +0x338
    u8     pad_340[0x28];
    void*  m_pData368;  // +0x368
    s64    m_nAlloc370; // +0x370
    s64    m_nGrow378;  // +0x378
    s32    m_nCount380; // +0x380
};

struct SystemCfgObj
{
    u8         pad_00[0x38];
    KeyValues* m_pKV38;          // +0x38
    char       m_szFile[0x104];  // +0x40
    char       m_szPath[0x104];  // +0x144
};

struct ListColEntry
{
    VGuiPanel* m_pHeader;
    u8         pad_08[0x70];
}; // size 0x78

struct ListPanelObj
{
    u8            pad_000[0x288];
    ListColEntry* m_pCols;   // +0x288
    u8            pad_290[0x40];
    u8*           m_pColMap; // +0x2D0
    u8            pad_2D8[0x10];
    s32           m_nColCnt; // +0x2E8
};

struct Flags108Obj : public VGuiPanel
{
    u8 pad_008[0x100];
    u8 m_nFlags108; // +0x108
};

struct MenuBarObj : public VGuiPanel
{
    u8          pad_008[0x278];
    VGuiPanel** m_pButtons; // +0x280
    u8          pad_288[0x10];
    s32         m_nCount;   // +0x298
};

extern "C" {

    extern IKeyValuesSystem g_KVAlloc_141f105c0;
    extern IPanelHandleMgr* g_pHandleMgr_14d40b3c0;
    extern IVGuiPanelMgr*   g_pVGui_14d40b358;
    extern IInput*          g_pInput_14d40b3b8;
    extern ILocalize*       g_pLocalize_14d40b388;
    extern void*            g_pFS_14d40b390;
    extern void*            g_pActiveObj_14d4108c8;
    extern void*            g_vtDtor497_141370ea0[];
    extern void*            g_vtItemBtn_14138ce58[];

    extern IAllocator*      GetMemAlloc_140462930();
    extern void             KeyValues_Clear_140473210(void* kv);
    extern KVNodeRaw*       KV_FindKey_1404744e0(void* kv, const char* key, bool create);
    extern void             KV_SetString_1404750f0(KeyValues* kv, const char* key, const char* val);
    extern void*            KV_CtorWStr_140472e70(void* mem, const char* name, const char* key, const wchar_t* val);
    extern bool             KV_LoadFromFile_140473670(KeyValues* kv, void* fs, const char* file, const char* path, void* unk);
    extern void             BasePanel_Dtor_1404ab150(void* self);
    extern void             ItemBtn_SetHotkey_1404e6a50(ItemBtnObj* self, s32 key);
    extern void             MemFree_14117fcf0(void* p, s32 size);
    extern void             Panel_PostMsgFree_1404c4fb0(VGuiPanel* self, KeyValues* kv);
    extern void             BasePanel_OnKeyCodeTyped_1404c76a0(Flags108Obj* self, s32 code);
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



// @decomp va=0x14049bb30 symbol=CBuildModeNavCombo_vfunc_336 status=cleaned name=CBuildModeNavCombo::vfunc_336 subsys=vgui_and_input
bool CBuildModeNavCombo_vfunc_336(NavComboObj* self, s32 itemId, const char* text, void* userData)
{
    if (!self->m_pList770->IsValidItem858(itemId))
        return false;
    KeyValues* raw = (KeyValues*)g_KVAlloc_141f105c0.AllocKeyValuesMemory(0x50);
    KeyValues* kv = raw ? KeyValues_Ctor(raw, "SetText") : nullptr;
    KV_SetString_1404750f0(kv, "text", text);
    self->m_pList770->SetItemText840(itemId, text, kv, userData);
    self->Invalidate240(0, 0);
    return true;
}





















} // namespace AgS4eVguiKv1
#undef g_pMemAlloc_14d40b538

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



// @decomp va=0x1404b1e90 symbol=ListPanel_vfunc_272 status=cleaned name=vgui::ListPanel::vfunc_272 subsys=vgui_and_input
void ListPanel_vfunc_272(ListPanelObj* self, s32 itemId, s32 col, wchar_t* out, s32 outBytes)
{
    if (!out || !outBytes)
        return;
    out[0] = 0;
    void* kv = self->GetItemKV818(itemId);
    if (!kv || col < 0 || col >= self->m_nColCnt)
        return;
    const char* name = self->m_pCols[self->m_pColMap[col]].m_pHeader->GetNameC0();
    if (!name || !name[0])
        return;
    const char* s = KV_GetString_140474ae0(kv, name, g_szEmpty_141324120);
    if (!s || !name[0])
        return;
    const wchar_t* ws = nullptr;
    if (s[0] == '#')
    {
        s32 idx = g_pLocalize_14d40b388->FindIndex78(s + 1);
        if (idx != -1)
            ws = g_pLocalize_14d40b388->GetValueByIndexA8(idx);
    }
    if (!ws)
        ws = KV_GetWString_140474c80(kv, name, g_wszEmpty_141357d40);
    size_t maxChars = (size_t)outBytes / 2;
    wcsncpy(out, ws, maxChars);
    out[maxChars - 1] = 0;
}





















} // namespace AgS4eVguiKv3
#undef g_pMemAlloc_14d40b538
