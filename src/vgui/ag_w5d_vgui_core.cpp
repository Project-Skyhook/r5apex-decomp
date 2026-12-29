// Core VGUI linked-list, panel, tree, menu, surface, and dialog routines.

#include <stdint.h>
#include "tier0/platform.h"

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int32_t s32;
typedef int64_t s64;

namespace AgW5dVguiCore {

struct GlobalNode_vc {
    s32 m_nPrev;                 // +0x00
    s32 m_nNext;                 // +0x04
    u8 pad08[0x18];
}; // size 0x20

struct GlobalList_vc {
    GlobalNode_vc* m_pMem;       // +0x00
    u32 m_nAlloc;                // +0x08
    u8 pad0C[0x0C];
    s32 m_nHead;                 // +0x18
    s32 m_nCount;                // +0x1C
    s32 m_nMaxAlloc;             // +0x20
};

struct TreeNode_vc {
    void** vtbl;
    u8 pad08[0x288];
    TreeNode_vc** m_pKids290;    // +0x290
    u8 pad298[0x10];
    s32 m_nKidCount2A8;          // +0x2A8
    u8 pad2AC[0x04];
    u8 m_bExpanded2B0;           // +0x2B0
};

struct MenuNode_vc {
    void*** m_pItem;             // +0x00
    s32 m_nPrev;                 // +0x08
    s32 m_nNext;                 // +0x0C
}; // size 0x10

struct Menu_vc {
    void** vtbl;
    u8 pad08[0x290];
    MenuNode_vc* m_pNodes;       // +0x298
    u8 pad2A0[0x10];
    s32 m_nHead2B0;              // +0x2B0
};

struct SecHeader_vc {
    u64 pad00;
    void*** m_pPanel;            // +0x08
    u8 pad10[0x28];
}; // size 0x38

struct SecList_vc {
    void** vtbl;
    u8 pad08[0x290];
    SecHeader_vc* m_pSecs298;    // +0x298
    u8 pad2A0[0x10];
    s32 m_nSecCount2B0;          // +0x2B0
    u32 pad2B4;
    MenuNode_vc* m_pItems2B8;    // +0x2B8
    u8 pad2C0[0x10];
    s32 m_nItemHead2D0;          // +0x2D0
};

struct Panel39c_vc {
    void** vtbl;
    u8 pad08[0x394];
    u8 m_flags39C;               // +0x39C
};

struct PropDesc_vc {
    const char* m_pszName;       // +0x00
    u8 pad08[0x20];
    const char* (__fastcall* GetStr)(void* obj); // +0x28
};

struct TreeNodeText_vc {
    void** vtbl;
    u8 pad08[0xD8];
    u32 m_fgColorE0;             // +0xE0
    u8 padE4[0x688];
    u8 m_bFlag76C;               // +0x76C
    u8 pad76D[0x23];
    u8 m_bFlag790;               // +0x790
};

struct RichText_vc {
    void** vtbl;
    u8 pad08[0x288];
    u16* m_pText290;             // +0x290
    u8 pad298[0x10];
    s32 m_nLen2A8;               // +0x2A8
};

struct ScrollSlider_vc {
    void** vtbl;
    u8 pad08[0x273];
    u8 m_bVertical27B;           // +0x27B
    u32 pad27C;
    s32 m_nLow280;               // +0x280
    s32 m_nHigh284;              // +0x284
};

struct Win32Surface_vc {
    void** vtbl;
};

struct MatEntry_vc {
    u8** m_pObj00;               // +0x00
    u8 pad08[0x10];
    s32 m_nFlag18;               // +0x18
    u8 pad1C[0x08];
    s32 m_nFallback24;           // +0x24
    s32 m_nHeight28;             // +0x28
    u32 pad2C;
}; // size 0x30

struct FontMode_vc {
    u8 pad00[0x6C];
    s32 m_nMode6C;               // +0x6C
};

struct IKVSys_vc {
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void Free(void* p) = 0;
};

struct BuildModeDlg_vc {
    void** vtbl;
    u8 pad08[0x3C0];
    void*** m_pTarget3C8;        // +0x3C8
    u8 pad3D0[0x28];
    void*** m_pSaveBtn3F8;       // +0x3F8
    u8 pad400[0x38];
    void* m_pKV438;              // +0x438
};

struct TreeList_vc {
    u8 pad00[0x298];
    MenuNode_vc* m_pNodes;       // +0x298
    u8 pad2A0[0x50];
    s32* m_pOrder2F0;            // +0x2F0
    u8 pad2F8[0x10];
    s32 m_nCount308;             // +0x308
};

struct WinPt_vc {
    s32 x, y;
};

extern "C" {
    GlobalList_vc g_ListA_vc;
    GlobalList_vc g_ListB_vc;
    GlobalList_vc g_ListC_vc;
    GlobalNode_vc* FindNodeA_vc(GlobalList_vc* list, s32 idx);
    GlobalNode_vc* FindNodeB_vc(GlobalList_vc* list, s32 idx);
    GlobalNode_vc* FindNodeC_vc(s32 unused_maxAlloc, s32 idx);

    void* g_pPanelMgr_vc;
    void* g_pInput_vc;
    void* g_pScheme_vc;
    void* g_pSurface_vc;
    void* g_KVSystem_vc;

    void SecList_Base141_vc(void* self, bool flag);
    void* KV_FindKey_vc(void* kv, const char* name, bool create);
    void KV_SetString_vc(void* kv, const char* val);
    void KV_Dtor_vc(void* kv);
    void TreeNodeText_Base134_vc(void* self);
    void TreeNode_SetExpanded_505a20_vc(void* self, bool exp);

    void* (__fastcall* g_pWindowFromPoint_vc)(WinPt_vc pt);
    u8 g_bCmdLineReady_vc;
    u8 g_CmdLine_vc;
    MatEntry_vc* g_pFonts_vc;
    s32 g_nFontCount_vc;
    FontMode_vc* g_pFontMode_vc;
}

static __forceinline void DeleteKV_vc(void* kv) {
    if (kv) {
        KV_Dtor_vc(kv);
        reinterpret_cast<IKVSys_vc*>(&g_KVSystem_vc)->Free(kv);
    }
}

static __forceinline void* CommandLine_vc() {
    return !g_bCmdLineReady_vc ? nullptr : &g_CmdLine_vc;
}

} // namespace AgW5dVguiCore

using namespace AgW5dVguiCore;

// @decomp va=0x1404d4d20 size=178 status=cleaned symbol=GlobalListA_RemoveAll_vc
extern "C" DECOMP_NOINLINE void GlobalListA_RemoveAll_vc() {
    if (g_ListA_vc.m_nMaxAlloc == -1) {
        return;
    }
    s32 i = (g_ListA_vc.m_nAlloc > 0) ? 0 : -1;
    while (i != -1) {
        if (static_cast<u32>(i) < g_ListA_vc.m_nAlloc && i <= g_ListA_vc.m_nMaxAlloc) {
            GlobalNode_vc* n = FindNodeA_vc(&g_ListA_vc, i);
            if (n->m_nPrev != i) {
                g_ListA_vc.m_pMem[i].m_nNext = g_ListA_vc.m_nHead;
                g_ListA_vc.m_pMem[i].m_nPrev = i;
                g_ListA_vc.m_nHead = i;
            }
        }
        if (i == g_ListA_vc.m_nMaxAlloc) {
            break;
        }
        s32 next = i + 1;
        i = (static_cast<u32>(next) < g_ListA_vc.m_nAlloc) ? next : -1;
    }
    g_ListA_vc.m_nMaxAlloc = -1;
    g_ListA_vc.m_nCount = 0;
}

// @decomp va=0x1404d5220 size=178 status=cleaned symbol=GlobalListB_RemoveAll_vc
extern "C" DECOMP_NOINLINE void GlobalListB_RemoveAll_vc() {
    if (g_ListB_vc.m_nMaxAlloc == -1) {
        return;
    }
    s32 i = (g_ListB_vc.m_nAlloc > 0) ? 0 : -1;
    while (i != -1) {
        if (static_cast<u32>(i) < g_ListB_vc.m_nAlloc && i <= g_ListB_vc.m_nMaxAlloc) {
            GlobalNode_vc* n = FindNodeB_vc(&g_ListB_vc, i);
            if (n->m_nPrev != i) {
                g_ListB_vc.m_pMem[i].m_nNext = g_ListB_vc.m_nHead;
                g_ListB_vc.m_pMem[i].m_nPrev = i;
                g_ListB_vc.m_nHead = i;
            }
        }
        if (i == g_ListB_vc.m_nMaxAlloc) {
            break;
        }
        s32 next = i + 1;
        i = (static_cast<u32>(next) < g_ListB_vc.m_nAlloc) ? next : -1;
    }
    g_ListB_vc.m_nMaxAlloc = -1;
    g_ListB_vc.m_nCount = 0;
}

// @decomp va=0x14053bf20 size=171 status=cleaned symbol=GlobalListC_RemoveAll_vc
extern "C" DECOMP_NOINLINE void GlobalListC_RemoveAll_vc() {
    if (g_ListC_vc.m_nMaxAlloc == -1) {
        return;
    }
    s32 i = (g_ListC_vc.m_nAlloc > 0) ? 0 : -1;
    while (i != -1) {
        if (static_cast<u32>(i) < g_ListC_vc.m_nAlloc && i <= g_ListC_vc.m_nMaxAlloc) {
            GlobalNode_vc* n = FindNodeC_vc(g_ListC_vc.m_nMaxAlloc, i);
            if (n->m_nPrev != i) {
                g_ListC_vc.m_pMem[i].m_nNext = g_ListC_vc.m_nHead;
                g_ListC_vc.m_pMem[i].m_nPrev = i;
                g_ListC_vc.m_nHead = i;
            }
        }
        if (i == g_ListC_vc.m_nMaxAlloc) {
            break;
        }
        s32 next = i + 1;
        i = (static_cast<u32>(next) < g_ListC_vc.m_nAlloc) ? next : -1;
    }
    g_ListC_vc.m_nMaxAlloc = -1;
    g_ListC_vc.m_nCount = 0;
}

// @decomp va=0x140505f00 size=153 status=cleaned symbol=TreeNode__SetVisible_vc
extern "C" DECOMP_NOINLINE void TreeNode__SetVisible_vc(TreeNode_vc* self, bool vis) {
    using GetVpFn = void* (__fastcall*)(TreeNode_vc*);
    using SetVisFn = void (__fastcall*)(void*, void*, bool);
    void* mgr = g_pPanelMgr_vc;
    void** mvtbl = *reinterpret_cast<void***>(mgr);
    void* vp = reinterpret_cast<GetVpFn>(self->vtbl[0])(self);
    reinterpret_cast<SetVisFn>(mvtbl[0xF0 / 8])(mgr, vp, vis);
    bool childVis = vis && self->m_bExpanded2B0;
    for (s32 i = 0; i < self->m_nKidCount2A8; ++i) {
        TreeNode__SetVisible_vc(self->m_pKids290[i], childVis);
    }
}

// @decomp va=0x1405102d0 size=156 status=cleaned symbol=Menu__vfunc_142_vc
extern "C" DECOMP_NOINLINE void Menu__vfunc_142_vc(Menu_vc* self, bool state) {
    using GetVpFn = void* (__fastcall*)(Menu_vc*);
    using SetTopFn = void (__fastcall*)(void*, void*, bool);
    using ClearFn = void (__fastcall*)(void*);
    using SetItemFn = void (__fastcall*)(void*, bool);
    void* mgr = g_pPanelMgr_vc;
    void** mvtbl = *reinterpret_cast<void***>(mgr);
    void* vp = reinterpret_cast<GetVpFn>(self->vtbl[0])(self);
    reinterpret_cast<SetTopFn>(mvtbl[0x1A8 / 8])(mgr, vp, state);
    reinterpret_cast<ClearFn>((*reinterpret_cast<void***>(g_pInput_vc))[0x3B8 / 8])(g_pInput_vc);
    for (s32 i = self->m_nHead2B0; i != -1; i = self->m_pNodes[i].m_nNext) {
        void*** item = self->m_pNodes[i].m_pItem;
        reinterpret_cast<SetItemFn>(item[0][0x470 / 8])(item, state);
    }
}

// @decomp va=0x1404e9490 size=167 status=cleaned symbol=SectionedListPanel__vfunc_141_vc
extern "C" DECOMP_NOINLINE void SectionedListPanel__vfunc_141_vc(SecList_vc* self, bool flag) {
    SecList_Base141_vc(self, flag);
    using Fn = void (__fastcall*)(void*, bool);
    for (s32 i = 0; i < self->m_nSecCount2B0; ++i) {
        SecHeader_vc* h = &self->m_pSecs298[i];
        reinterpret_cast<Fn>(h->m_pPanel[0][0x468 / 8])(h->m_pPanel, flag);
    }
    for (s32 i = self->m_nItemHead2D0; i != -1; i = self->m_pItems2B8[i].m_nNext) {
        void*** p = self->m_pItems2B8[i].m_pItem;
        reinterpret_cast<Fn>(p[0][0x468 / 8])(p, flag);
    }
}

// @decomp va=0x1404a4f10 size=153 status=cleaned symbol=Panel_4a4f10_vc
extern "C" DECOMP_NOINLINE void Panel_4a4f10_vc(Panel39c_vc* self) {
    using VoidFn = void (__fastcall*)(Panel39c_vc*);
    using BoolFn = bool (__fastcall*)(Panel39c_vc*);
    using IntFn = void (__fastcall*)(Panel39c_vc*, s32);
    using SetBoolFn = void (__fastcall*)(Panel39c_vc*, bool);
    using GetVpFn = void* (__fastcall*)(Panel39c_vc*);
    using RelFn = void (__fastcall*)(void*, void*, s32);
    reinterpret_cast<VoidFn>(self->vtbl[0x208 / 8])(self);
    if (reinterpret_cast<BoolFn>(self->vtbl[0x488 / 8])(self)) {
        reinterpret_cast<IntFn>(self->vtbl[0x78 / 8])(self, 0);
    }
    reinterpret_cast<SetBoolFn>(self->vtbl[0x130 / 8])(self, true);
    reinterpret_cast<SetBoolFn>(self->vtbl[0x1F0 / 8])(self, true);
    if (static_cast<int8_t>(self->m_flags39C) < 0) {
        self->m_flags39C &= 0x3F;
    }
    void* mgr = g_pPanelMgr_vc;
    void** mvtbl = *reinterpret_cast<void***>(mgr);
    void* vp = reinterpret_cast<GetVpFn>(self->vtbl[0])(self);
    reinterpret_cast<RelFn>(mvtbl[0x1D8 / 8])(mgr, vp, 0);
}

// @decomp va=0x1404ceeb0 size=153 status=cleaned symbol=CHFontProperty__GetData_vc
extern "C" DECOMP_NOINLINE void CHFontProperty__GetData_vc(void* self, void* panel, void* kv, PropDesc_vc* desc) {
    (void)self;
    using GetResFn = s32 (__fastcall*)(void*);
    using GetSchemeFn = void* (__fastcall*)(void*, s32);
    using GetFontNameFn = const char* (__fastcall*)(void*, const char*);
    void* mgr = g_pScheme_vc;
    void** mvtbl = *reinterpret_cast<void***>(mgr);
    s32 res = reinterpret_cast<GetResFn>((*reinterpret_cast<void***>(panel))[0xD0 / 8])(panel);
    void* scheme = reinterpret_cast<GetSchemeFn>(mvtbl[0x48 / 8])(mgr, res);
    if (!scheme) {
        return;
    }
    const char* fontKey = desc->GetStr(panel);
    const char* fontName = reinterpret_cast<GetFontNameFn>((*reinterpret_cast<void***>(scheme))[0x20 / 8])(scheme, fontKey);
    void* sub = KV_FindKey_vc(kv, desc->m_pszName, true);
    if (sub) {
        KV_SetString_vc(sub, fontName);
    }
}

// @decomp va=0x140503cf0 size=149 status=cleaned symbol=TreeNodeText__vfunc_134_vc
extern "C" DECOMP_NOINLINE void TreeNodeText__vfunc_134_vc(TreeNodeText_vc* self) {
    TreeNodeText_Base134_vc(self);
    if (!self->m_bFlag790 || !self->m_bFlag76C) {
        return;
    }
    using GetVpFn = void* (__fastcall*)(TreeNodeText_vc*);
    using GetSizeFn = void (__fastcall*)(void*, void*, s32*, s32*);
    using SetColFn = void (__fastcall*)(void*, u32);
    using DrawRectFn = void (__fastcall*)(void*, s32, s32, s32, s32);
    void* mgr = g_pPanelMgr_vc;
    void** mvtbl = *reinterpret_cast<void***>(mgr);
    void* vp = reinterpret_cast<GetVpFn>(self->vtbl[0])(self);
    s32 w, h;
    reinterpret_cast<GetSizeFn>(mvtbl[0x60 / 8])(mgr, vp, &w, &h);
    reinterpret_cast<SetColFn>((*reinterpret_cast<void***>(g_pSurface_vc))[0x68 / 8])(g_pSurface_vc, self->m_fgColorE0);
    reinterpret_cast<DrawRectFn>((*reinterpret_cast<void***>(g_pSurface_vc))[0x98 / 8])(g_pSurface_vc, 0, 0, w, h);
}

// @decomp va=0x140506dc0 size=140 status=cleaned symbol=TreeNode__vfunc_111_vc
extern "C" DECOMP_NOINLINE void TreeNode__vfunc_111_vc(TreeNode_vc* self, s32 code) {
    using GetCurFn = void (__fastcall*)(void*, s32*, s32*);
    using GetVpFn = void* (__fastcall*)(TreeNode_vc*);
    using AbsToLocFn = void (__fastcall*)(void*, void*, s32*, s32*);
    s32 cx, cy;
    reinterpret_cast<GetCurFn>((*reinterpret_cast<void***>(g_pInput_vc))[0x40 / 8])(g_pInput_vc, &cx, &cy);
    if (code != 0x6C) {
        return;
    }
    void* mgr = g_pPanelMgr_vc;
    void** mvtbl = *reinterpret_cast<void***>(mgr);
    void* vp = reinterpret_cast<GetVpFn>(self->vtbl[0])(self);
    s32 lx, ly;
    reinterpret_cast<AbsToLocFn>(mvtbl[0x98 / 8])(mgr, vp, &lx, &ly);
    cx -= lx;
    cy -= ly;
    if (cx > 20) {
        TreeNode_SetExpanded_505a20_vc(self, !self->m_bExpanded2B0);
    }
}

// @decomp va=0x1404decc0 size=138 status=cleaned symbol=RichTextCommon__vfunc_242_vc
extern "C" DECOMP_NOINLINE void RichTextCommon__vfunc_242_vc(RichText_vc* self, s32 start, u16* out, s32 byteSize) {
    if (!out) {
        return;
    }
    s32 maxChars = static_cast<s32>(static_cast<u64>(byteSize) >> 1);
    s32 end = start + maxChars - 1;
    s32 i = start;
    for (; i < end && i < self->m_nLen2A8; ++i) {
        out[i - start] = self->m_pText290[i];
    }
    out[i - start] = 0;
    out[maxChars - 1] = 0;
}

// @decomp va=0x1404e5fd0 size=136 status=cleaned symbol=ScrollBarSlider__vfunc_251_vc
extern "C" DECOMP_NOINLINE bool ScrollBarSlider__vfunc_251_vc(ScrollSlider_vc* self) {
    using GetCurFn = void (__fastcall*)(void*, s32*, s32*);
    using GetVpFn = void* (__fastcall*)(ScrollSlider_vc*);
    using AbsToLocFn = void (__fastcall*)(void*, void*, s32*, s32*);
    s32 cx, cy;
    reinterpret_cast<GetCurFn>((*reinterpret_cast<void***>(g_pInput_vc))[0x40 / 8])(g_pInput_vc, &cx, &cy);
    void* mgr = g_pPanelMgr_vc;
    void** mvtbl = *reinterpret_cast<void***>(mgr);
    void* vp = reinterpret_cast<GetVpFn>(self->vtbl[0])(self);
    s32 lx, ly;
    reinterpret_cast<AbsToLocFn>(mvtbl[0x98 / 8])(mgr, vp, &lx, &ly);
    s32 pos = self->m_bVertical27B ? (cy - ly) : (cx - lx);
    return pos >= self->m_nLow280 && pos < self->m_nHigh284;
}

// @decomp va=0x1405183d0 size=147 status=cleaned symbol=CWin32Surface__vfunc_71_vc
extern "C" DECOMP_NOINLINE bool CWin32Surface__vfunc_71_vc(Win32Surface_vc* self, s32 x, s32 y) {
    WinPt_vc pt = { x, y };
    void* hwnd = g_pWindowFromPoint_vc(pt);
    using GetCountFn = s32 (__fastcall*)(Win32Surface_vc*);
    using GetObjFn = void*** (__fastcall*)(Win32Surface_vc*, s32);
    using GetHwndFn = void** (__fastcall*)(void*);
    s32 n = reinterpret_cast<GetCountFn>(self->vtbl[0x340 / 8])(self);
    for (s32 i = 0; i < n; ++i) {
        void*** obj = reinterpret_cast<GetObjFn>(self->vtbl[0x348 / 8])(self, i);
        void** phwnd = reinterpret_cast<GetHwndFn>(obj[0][0x10 / 8])(obj);
        if (*phwnd == hwnd) {
            return true;
        }
        n = reinterpret_cast<GetCountFn>(self->vtbl[0x340 / 8])(self);
    }
    return false;
}

// @decomp va=0x140543310 size=147 status=cleaned symbol=CMatSystemSurface__vfunc_89_vc
extern "C" DECOMP_NOINLINE s32 CMatSystemSurface__vfunc_89_vc(void* self, s32 font) {
    (void)self;
    using CheckFn = s32 (__fastcall*)(void*, const char*);
    using GetFn = s32 (__fastcall*)(void*);
    void* cl = CommandLine_vc();
    if (reinterpret_cast<CheckFn>((*reinterpret_cast<void***>(cl))[0x58 / 8])(cl, "-tools")) {
        MatEntry_vc* e = &g_pFonts_vc[font];
        if (e->m_nFlag18 == 0) {
            return e->m_nFallback24;
        }
        void* obj = e->m_pObj00[1];
        return reinterpret_cast<GetFn>((*reinterpret_cast<void***>(obj))[0x40 / 8])(obj);
    }
    return (font < g_nFontCount_vc) ? g_pFonts_vc[font].m_nHeight28 : 0;
}

// @decomp va=0x140543280 size=140 status=cleaned symbol=CMatSystemSurface__vfunc_88_vc
extern "C" DECOMP_NOINLINE s32 CMatSystemSurface__vfunc_88_vc(void* self, s32 font) {
    (void)self;
    using CheckFn = s32 (__fastcall*)(void*, const char*);
    using GetFn = s32 (__fastcall*)(void*);
    void* cl = CommandLine_vc();
    if (reinterpret_cast<CheckFn>((*reinterpret_cast<void***>(cl))[0x58 / 8])(cl, "-tools")) {
        MatEntry_vc* e = &g_pFonts_vc[font];
        if (e->m_nFlag18 == 0) {
            return e->m_nFallback24;
        }
        void* obj = e->m_pObj00[1];
        return reinterpret_cast<GetFn>((*reinterpret_cast<void***>(obj))[0x38 / 8])(obj);
    }
    if (font < g_nFontCount_vc) {
        s32 h = g_pFonts_vc[font].m_nHeight28;
        if (h != 0) {
            return h;
        }
    }
    return g_pFontMode_vc->m_nMode6C;
}

// @decomp va=0x1404950d0 size=141 status=cleaned symbol=BuildModeDialog__vfunc_315_vc
extern "C" DECOMP_NOINLINE void BuildModeDialog__vfunc_315_vc(BuildModeDlg_vc* self) {
    if (self->m_pKV438) {
        using Fn2F8 = void (__fastcall*)(void*, void*);
        using Fn9A0 = void (__fastcall*)(BuildModeDlg_vc*, void*);
        reinterpret_cast<Fn2F8>(self->m_pTarget3C8[0][0x2F8 / 8])(self->m_pTarget3C8, self->m_pKV438);
        reinterpret_cast<Fn9A0>(self->vtbl[0x9A0 / 8])(self, self->m_pTarget3C8);
        DeleteKV_vc(self->m_pKV438);
        self->m_pKV438 = nullptr;
    }
    using SetEnFn = void (__fastcall*)(void*, bool);
    reinterpret_cast<SetEnFn>(self->m_pSaveBtn3F8[0][0x1F0 / 8])(self->m_pSaveBtn3F8, true);
}

// @decomp va=0x14050db40 size=119 status=cleaned symbol=Tree_CountVisibleItems_vc
extern "C" DECOMP_NOINLINE s32 Tree_CountVisibleItems_vc(TreeList_vc* self) {
    s32 vis = 0;
    s32 n = self->m_nCount308;
    for (s32 i = 0; i < n; ++i) {
        void*** p = self->m_pNodes[self->m_pOrder2F0[i]].m_pItem;
        using IsVisFn = bool (__fastcall*)(void*);
        if (reinterpret_cast<IsVisFn>(p[0][0x138 / 8])(p)) {
            ++vis;
        }
    }
    return vis;
}
