// VGUI panel and list control methods.

#include <stdint.h>
#include "tier0/platform.h"

typedef uint8_t u8;
typedef uint32_t u32;
typedef int32_t s32;

namespace AgW5eVguiCore {

struct SecItem_vc {
    struct Vtbl {
        void* pad0[67];
        void (*SetColor)(SecItem_vc*, u32);
        void* pad1[4];
        void (*InvalidateLayout)(SecItem_vc*, bool, bool);
        void* pad2[208];
        void (*SetCustomColor)(SecItem_vc*, bool);
    }* vtbl;
};

struct SecSlot_vc {
    SecItem_vc* item;
    s32 prev;
    s32 next;
};

struct SectionedList_vc {
    u8 pad00[0x2B8];
    SecSlot_vc* m_pItems;
    u32 m_nCap;
    u8 pad2C4[0x20];
    s32 m_nLastAlloc;
};

struct DrawingContext_vc {
    void* reserved;
    void* device;
};

struct ContextSource_vc {
    struct Vtbl {
        void* reserved[2];
        DrawingContext_vc* (*GetContext)(ContextSource_vc*);
    }* vtbl;
};

struct Win32Surface_vc {
    u8 panel[0x58];
    ContextSource_vc* contextSource;
};

struct TreeIdItem_vc {
    u8 pad00[0x27C];
    s32 id;
};

struct UtlVecInt_vc {
    s32* m_pMemory;
    s64 m_nAlloc;
    s64 m_nGrow;
    s32 m_nSize;
    u32 pad1C;

    FORCEINLINE void AddToTail(const s32& val);
};

struct TreeSel_vc {
    u8 pad00[0x2F0];
    TreeIdItem_vc** kids;
    u8 pad2F8[0x10];
    s32 count;
};

struct Panel_4c5aa0_vc {
    void** vtbl;
    u8 pad08[0x50];
    s32 m_nVal58;
};

struct ListCol_vc {
    void*** m_pHdr00;
    u8 pad08[0x10];
    void*** m_pPanel18;
    u8 pad20[9];
    u8 m_bHidden29;
    u8 m_bLocked2A;
    u8 pad2B[0x4D];
}; // size 0x78

struct ListPanelVis_vc {
    void** vtbl;
    u8 pad08[0x280];
    ListCol_vc* m_pCols;
    u8 pad290[0x40];
    u8* m_pMap;
};

struct IPanel_vc {
    struct Vtbl {
        void* pad0[19];
        void (*GetPos)(IPanel_vc*, void*, s32*, s32*);                  // +0x98
        void* pad1[3];
        void (*SendMsg)(IPanel_vc*, void*, void*, void*, float);        // +0xB8
        void* pad2[16];
        void (*RequestFocus)(IPanel_vc*, void*);                        // +0x140
        void* pad3[1];
        bool (*HasParent)(IPanel_vc*, void*, void*);                    // +0x150
        void* pad4[35];
        void* (*FindChild)(IPanel_vc*, const char*, const char*);       // +0x270
        bool (*IsMouseInputEnabled)(IPanel_vc*, void*);                 // +0x278
        void (*SetMouseInputEnabled)(IPanel_vc*, void*, bool);          // +0x280
    }* vtbl;
};

struct IInput_vc {
    struct Vtbl {
        void* pad0[4];
        void* (*GetFocus)(IInput_vc*);                                  // +0x20
        void* pad1[3];
        void (*GetCursorPos)(IInput_vc*, s32*, s32*);                   // +0x40
        void* pad2[47];
        void (*SetModalSubTree)(IInput_vc*, void*);                     // +0x1C0
    }* vtbl;
};

struct TreeNode_152_vc {
    void** vtbl;
    u8 pad08[0x28];
    u8* m_pExpanded30;
};

struct Panel280_vc {
    void** vtbl;
    u8 pad08[0x278];
    void* m_pVal280;
};

struct PanelVec464_vc {
    void** vtbl;
    u8 pad08[0x45C];
    s32 m_nIdx464;
};

struct Dragger_vc {
    void** vtbl;
    u8 pad08[0x270];
    s32 m_nCol278;
    u8 pad27C[8];
    bool m_bEnabled284;
};

struct Panel4a78c0_vc {
    void** vtbl;
    u8 pad08[0x278];
    void*** m_pSub280;
};

struct NavMenu_vc {
    u8 pad00[0x350];
    u8 m_bBit0 : 1;
    u8 m_bBit1 : 1;
    u8 m_bRest : 6;
    u8 pad351[0x27];
    s32 m_nVal378;
};

struct NavCombo_vc {
    u8 pad00[0x770];
    NavMenu_vc* m_pMenu770;
};

struct SecList284_vc {
    void** vtbl;
    u8 pad08[0x350];
    s32 m_nTotalH358;
    u8 pad35C[0x15];
    u8 m_bDirty371;
};

struct IPanel284_vc {
    struct Vtbl {
        void* pad0[12];
        void (*GetSize)(IPanel284_vc*, void*, s32*, s32*);
    }* vtbl;
};

struct BuildDialog314_vc {
    void** vtbl;
    u8 pad08[0x3C8];
    void*** m_pCombo3D0;
    u8 pad3D8[0x20];
    void*** m_pSave3F8;
    u8 pad400[0x38];
    void* m_pKV438;
};

struct IKVSysFree_vc {
    struct Vtbl {
        void* pad0[2];
        void (*Free)(IKVSysFree_vc*, void*);
    }* vtbl;
};

struct PropDesc_vc {
    const char* name;
    void* pad08[4];
    u8* (*GetPtr)(void*);
};

struct FontPage_vc {
    u8 pad00[0x16];
    u8 m_idx[1];
};

struct FontGlyph_vc {
    u8 pad00[0x08];
    short a;
    short b;
    short c;
}; // size 0x0E

struct FontData_vc {
    u8 pad00[0x08];
    FontPage_vc* m_pPages;
    FontGlyph_vc* m_pGlyphs;
    u64 pad18;
}; // size 0x20

struct BitmapFont_vc {
    u8 pad00[0xC50];
    s32 m_nFontIdxC50;
    float m_flScaleC54;
};

struct FrameSysBtn139_vc {
    void** vtbl;
    u8 pad08[0x478];
    u32 m_flags480;
    u8 pad484[4];
    void*** m_pImg488;
    s32 m_nIdx490;
};

struct IPanel139_vc {
    struct Vtbl {
        void* pad0[12];
        void (*GetSize)(IPanel139_vc*, void*, s32*, s32*);
    }* vtbl;
};

struct Color_vc {
    u8 r, g, b, a;
};

struct FrameSysBtn62_vc {
    void** vtbl;
    u8 pad08[0x498];
    void* m_pEnImg4A0;
    void* m_pDisImg4A8;
    Color_vc m_enCol4B0;
    Color_vc m_disCol4B4;
};

struct IKVSys_vc {
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
};

extern "C" {
    __declspec(dllimport) unsigned long GetNearestColor(void*, unsigned long);
    void UtlVecInt_Ensure_317430_vc(UtlVecInt_vc* vec, s64 count);
    void UtlVecInt_Grow_1e9c50_vc(UtlVecInt_vc* vec, s64 count);
    bool Check_4c5740_vc(void* vp);
    IPanel_vc* g_pPanel_vc;
    IInput_vc* g_pInput_vc;
    void* g_kvSys_vc;
    void* KV_InitInt_472fb0_vc(void* mem, const char* name, const char* key, s32 val);
    void PushVecPtr_1e97e0_vc(void* vec, void** elem);
    void Call_4a06a0_vc(void* self);
    void sub_1404fdde0_vc(NavCombo_vc* self, bool a, s32 b);
    IPanel284_vc* g_pPanel284_vc;
    void SecList_4e8720_vc(SecList284_vc* self);
    void SecList_4e8b50_vc(SecList284_vc* self, s32* out);
    void KV_Free_473210_vc(void* kv);
    IKVSysFree_vc g_kvSysFree_vc;
    s32 KV_GetInt_4748f0_vc(void* kv, const char* key, s32 def);
    FontData_vc* g_pFonts_vc;
    IPanel139_vc* g_pPanel139_vc;
    void shared_vfunc_4981a0_vc(FrameSysBtn139_vc* self);
    void shared_vfunc_4c3f70_btn62_vc(FrameSysBtn62_vc* self, bool enabled);
}

inline void UtlVecInt_vc::AddToTail(const s32& val) {
    s32 idx = m_nSize;
    s64 need = static_cast<s64>(idx + 1) - m_nAlloc;
    if (need > 0) {
        UtlVecInt_Grow_1e9c50_vc(this, need);
    }
    ++m_nSize;
    m_pMemory[idx] = val;
}

} // namespace AgW5eVguiCore

using namespace AgW5eVguiCore;

// @decomp va=0x1404ea1c0 size=129 status=cleaned symbol=SectionedListPanel__vfunc_253_vc
extern "C" DECOMP_NOINLINE void SectionedListPanel__vfunc_253_vc(SectionedList_vc* self, s32 index, u32 color) {
    if (static_cast<u32>(index) < self->m_nCap && index <= self->m_nLastAlloc) {
        SecSlot_vc* items = self->m_pItems;
        if (items[index].prev == index && items[index].next != index) {
            return;
        }
        SecItem_vc* item = self->m_pItems[index].item;
        item->vtbl->SetColor(item, color);
        self->m_pItems[index].item->vtbl->SetCustomColor(self->m_pItems[index].item, true);
        self->m_pItems[index].item->vtbl->InvalidateLayout(self->m_pItems[index].item, false, false);
    }
}

// @decomp va=0x140515520 size=55 status=cleaned symbol=CWin32Surface__vfunc_14_vc
extern "C" DECOMP_NOINLINE unsigned long CWin32Surface__vfunc_14_vc(Win32Surface_vc* surface, u8 r, u8 g, u8 b) {
    unsigned long color = static_cast<unsigned long>(
        (static_cast<u8>(r) | (static_cast<unsigned short>(static_cast<u8>(g)) << 8)) |
        (static_cast<unsigned long>(static_cast<u8>(b)) << 16)
    );
    ContextSource_vc* src = surface->contextSource;
    return GetNearestColor(src->vtbl->GetContext(src)->device, color);
}

// @decomp va=0x1405087e0 size=157 status=cleaned symbol=CVGuiTree__vfunc_261_vc
extern "C" DECOMP_NOINLINE void CVGuiTree__vfunc_261_vc(TreeSel_vc* self, UtlVecInt_vc* out) {
    out->m_nSize = 0;
    s64 count = self->count;
    UtlVecInt_Ensure_317430_vc(out, count);
    for (s64 i = 0; i < count; ++i) {
        out->AddToTail(self->kids[i]->id);
    }
}

// @decomp va=0x1404c5aa0 size=141 status=cleaned symbol=shared_vfunc_4c5aa0_vc
extern "C" DECOMP_NOINLINE void shared_vfunc_4c5aa0_vc(Panel_4c5aa0_vc* self, s32 arg) {
    using VP = void* (__fastcall*)(void*);
    using BoolFn = bool (__fastcall*)(void*);
    using VoidFn = void (__fastcall*)(void*);
    using IntFn = void (__fastcall*)(void*, s32);
    self->m_nVal58 = 0;
    if (!Check_4c5740_vc(reinterpret_cast<VP>(self->vtbl[0])(self))) {
        return;
    }
    if (reinterpret_cast<BoolFn>(self->vtbl[0x2A0 / 8])(self)) {
        return;
    }
    if (!reinterpret_cast<BoolFn>(self->vtbl[0x480 / 8])(self)) {
        reinterpret_cast<VoidFn>(self->vtbl[0x688 / 8])(self);
        return;
    }
    if (!reinterpret_cast<BoolFn>(self->vtbl[0x298 / 8])(self)) {
        reinterpret_cast<IntFn>(self->vtbl[0x3B0 / 8])(self, arg);
        reinterpret_cast<VoidFn>(self->vtbl[0x688 / 8])(self);
    }
}

// @decomp va=0x1404b07c0 size=133 status=cleaned symbol=ListPanel__vfunc_255_vc
extern "C" DECOMP_NOINLINE void ListPanel__vfunc_255_vc(ListPanelVis_vc* self, s32 col, bool visible) {
    bool hidden = !visible;
    ListCol_vc* c = &self->m_pCols[self->m_pMap[col]];
    if (c->m_bHidden29 == hidden || c->m_bLocked2A) {
        return;
    }
    c->m_bHidden29 = hidden;
    using SetVisFn = void (__fastcall*)(void*, bool);
    using InvFn = void (__fastcall*)(void*, bool, bool);
    if (hidden) {
        reinterpret_cast<SetVisFn>(c->m_pHdr00[0][0x130 / 8])(c->m_pHdr00, false);
        reinterpret_cast<SetVisFn>(c->m_pPanel18[0][0x130 / 8])(c->m_pPanel18, false);
    } else {
        reinterpret_cast<SetVisFn>(c->m_pHdr00[0][0x130 / 8])(c->m_pHdr00, true);
        reinterpret_cast<SetVisFn>(c->m_pPanel18[0][0x130 / 8])(c->m_pPanel18, true);
    }
    reinterpret_cast<InvFn>(self->vtbl[0x240 / 8])(self, false, false);
}

// @decomp va=0x1404c3f70 size=139 status=cleaned symbol=shared_vfunc_4c3f70_vc
extern "C" DECOMP_NOINLINE void shared_vfunc_4c3f70_vc(void*** self, bool enabled) {
    using GetVP = void* (__fastcall*)(void*);
    using InvFn = void (__fastcall*)(void*, bool, bool);
    using RepFn = void (__fastcall*)(void*);
    IPanel_vc* p1 = g_pPanel_vc;
    IPanel_vc::Vtbl* v1 = p1->vtbl;
    if (enabled != v1->IsMouseInputEnabled(p1, reinterpret_cast<GetVP>(self[0][0])(self))) {
        IPanel_vc* p2 = g_pPanel_vc;
        IPanel_vc::Vtbl* v2 = p2->vtbl;
        v2->SetMouseInputEnabled(p2, reinterpret_cast<GetVP>(self[0][0])(self), enabled);
        reinterpret_cast<InvFn>(self[0][0x240 / 8])(self, false, false);
        reinterpret_cast<RepFn>(self[0][0x28 / 8])(self);
    }
}

// @decomp va=0x1404ae780 size=137 status=cleaned symbol=Dragger__vfunc_111_vc
extern "C" DECOMP_NOINLINE void Dragger__vfunc_111_vc(Dragger_vc* self) {
    if (self->m_bEnabled284) {
        void* mem = reinterpret_cast<IKVSys_vc*>(&g_kvSys_vc)->Alloc(0x50);
        void* msg = mem ? KV_InitInt_472fb0_vc(mem, "ResizeColumnToContents", "column", self->m_nCol278) : nullptr;
        using GetParentFn = void* (__fastcall*)(void*);
        using PostFn = void (__fastcall*)(void*, void*, void*, float);
        void** v = self->vtbl;
        void* parent = reinterpret_cast<GetParentFn>(v[0x170 / 8])(self);
        reinterpret_cast<PostFn>(v[0x158 / 8])(self, parent, msg, 0.0f);
    }
}

// @decomp va=0x140506e50 size=124 status=cleaned symbol=TreeNode__vfunc_152_vc
extern "C" DECOMP_NOINLINE bool TreeNode__vfunc_152_vc(TreeNode_152_vc* self) {
    s32 cx, cy;
    g_pInput_vc->vtbl->GetCursorPos(g_pInput_vc, &cx, &cy);
    s32 px, py;
    IPanel_vc* p = g_pPanel_vc;
    IPanel_vc::Vtbl* pv = p->vtbl;
    using GetVP = void* (__fastcall*)(void*);
    pv->GetPos(p, reinterpret_cast<GetVP>(self->vtbl[0])(self), &px, &py);
    cx -= px;
    cy -= py;
    if (cx < 20) {
        return false;
    }
    return *reinterpret_cast<bool*>(self->m_pExpanded30);
}

// @decomp va=0x14049e9e0 size=127 status=cleaned symbol=shared_vfunc_49e9e0_vc
extern "C" DECOMP_NOINLINE void shared_vfunc_49e9e0_vc(Panel280_vc* self, const char* name) {
    using StrFn = const char* (__fastcall*)(void*);
    IPanel_vc* p = g_pPanel_vc;
    IPanel_vc::Vtbl* pv = p->vtbl;
    void*** child = static_cast<void***>(pv->FindChild(p, name, reinterpret_cast<StrFn>(self->vtbl[0x100 / 8])(self)));
    if (child) {
        using SetPtrFn = void (__fastcall*)(void*, void*);
        reinterpret_cast<SetPtrFn>(child[0][0x290 / 8])(child, self->m_pVal280);
        reinterpret_cast<SetPtrFn>(child[0][0x1B0 / 8])(child, self);
    }
}

// @decomp va=0x1404a7610 size=127 status=cleaned symbol=shared_vfunc_4a7610_vc
extern "C" DECOMP_NOINLINE void shared_vfunc_4a7610_vc(void*** self) {
    using BoolFn = bool (__fastcall*)(void*);
    using GetVP = void* (__fastcall*)(void*);
    using SetBoolFn = void (__fastcall*)(void*, bool);
    if (reinterpret_cast<BoolFn>(self[0][0x298 / 8])(self)) {
        return;
    }
    void* focus = g_pInput_vc->vtbl->GetFocus(g_pInput_vc);
    if (focus) {
        IPanel_vc* p = g_pPanel_vc;
        IPanel_vc::Vtbl* pv = p->vtbl;
        if (pv->HasParent(p, focus, reinterpret_cast<GetVP>(self[0][0])(self))) {
            return;
        }
    }
    reinterpret_cast<SetBoolFn>(self[0][0x78 / 8])(self, false);
}

// @decomp va=0x140499a10 size=123 status=cleaned symbol=shared_vfunc_499a10_vc
extern "C" DECOMP_NOINLINE void shared_vfunc_499a10_vc(PanelVec464_vc* self, const char* name) {
    s32 idx = self->m_nIdx464;
    if (idx < 0) {
        return;
    }
    using StrFn = const char* (__fastcall*)(void*);
    IPanel_vc* p = g_pPanel_vc;
    IPanel_vc::Vtbl* pv = p->vtbl;
    void* child = pv->FindChild(p, name, reinterpret_cast<StrFn>(self->vtbl[0x100 / 8])(self));
    PushVecPtr_1e97e0_vc(reinterpret_cast<u8*>(self) + (static_cast<s64>(self->m_nIdx464) + 0x1C) * 0x20, &child);
}

// @decomp va=0x1404c4c50 size=123 status=cleaned symbol=shared_vfunc_4c4c50_vc
extern "C" DECOMP_NOINLINE void shared_vfunc_4c4c50_vc(void*** self) {
    using BoolFn = bool (__fastcall*)(void*);
    using GetVP = void* (__fastcall*)(void*);
    if (reinterpret_cast<BoolFn>(self[0][0x200 / 8])(self)) {
        IInput_vc* inp = g_pInput_vc;
        IInput_vc::Vtbl* iv = inp->vtbl;
        iv->SetModalSubTree(inp, reinterpret_cast<GetVP>(self[0][0])(self));
    } else {
        IPanel_vc* p = g_pPanel_vc;
        IPanel_vc::Vtbl* pv = p->vtbl;
        pv->RequestFocus(p, reinterpret_cast<GetVP>(self[0][0])(self));
    }
}

// @decomp va=0x1404cda70 size=123 status=cleaned symbol=shared_vfunc_4cda70_vc
extern "C" DECOMP_NOINLINE void shared_vfunc_4cda70_vc(void*** self, void*** target, void* msg, float delay) {
    using GetVP = void* (__fastcall*)(void*);
    IPanel_vc* p = g_pPanel_vc;
    IPanel_vc::Vtbl* pv = p->vtbl;
    void* srcVP = reinterpret_cast<GetVP>(self[0][0])(self);
    void* dstVP = reinterpret_cast<GetVP>(target[0][0])(target);
    pv->SendMsg(p, dstVP, msg, srcVP, delay);
}

// @decomp va=0x1404a78c0 size=107 status=cleaned symbol=shared_vfunc_4a78c0_vc
extern "C" DECOMP_NOINLINE void shared_vfunc_4a78c0_vc(
    Panel4a78c0_vc* self, void* a1, void* a2, void* a3, void* a4
) {
    using Fn = void (__fastcall*)(void*, void*, void*, void*, void*);
    reinterpret_cast<Fn>(self->m_pSub280[0][0x20 / 8])(self->m_pSub280, a1, a2, a3, a4);
    Call_4a06a0_vc(self);
    using InvFn = void (__fastcall*)(void*, bool, bool);
    reinterpret_cast<InvFn>(self->vtbl[0x240 / 8])(self, false, false);
    using GetPtr = void*** (__fastcall*)(void*);
    void*** obj = reinterpret_cast<GetPtr>(self->vtbl[0x818 / 8])(self);
    using GetChild = void*** (__fastcall*)(void*);
    void*** child = reinterpret_cast<GetChild>(obj[0][1])(obj);
    if (child) {
        using SetBool = void (__fastcall*)(void*, bool);
        reinterpret_cast<SetBool>(child[0][0x78 / 8])(child, false);
    }
}

// @decomp va=0x14049f8b0 size=101 status=cleaned symbol=shared_vfunc_49f8b0_vc
extern "C" DECOMP_NOINLINE void* shared_vfunc_49f8b0_vc(void*** self, s32 dir) {
    if (dir == 1) {
        using Fn = void* (__fastcall*)(void*, s32);
        return reinterpret_cast<Fn>(self[0][0x88 / 8])(self, 0);
    }
    if (dir == -1) {
        using Fn = void* (__fastcall*)(void*, s32);
        return reinterpret_cast<Fn>(self[0][0x80 / 8])(self, 0);
    }
    using GetVP = void* (__fastcall*)(void*);
    using Fn = void* (__fastcall*)(void*, void*, s32);
    return reinterpret_cast<Fn>(self[0][0x6A0 / 8])(self, reinterpret_cast<GetVP>(self[0][0])(self), 0);
}

// @decomp va=0x14049c9d0 size=75 status=cleaned symbol=CBuildModeNavCombo__vfunc_352_vc
extern "C" DECOMP_NOINLINE void CBuildModeNavCombo__vfunc_352_vc(NavCombo_vc* self, bool b, s32 val) {
    sub_1404fdde0_vc(self, b, val);
    NavMenu_vc* menu = self->m_pMenu770;
    menu->m_nVal378 = val;
    menu->m_bBit1 = b;
}

// @decomp va=0x1404ebd50 size=153 status=cleaned symbol=SectionedListPanel__vfunc_284_vc
extern "C" DECOMP_NOINLINE void SectionedListPanel__vfunc_284_vc(SecList284_vc* self, s32* outW, s32* outH) {
    using BoolFn = bool (__fastcall*)(void*);
    using GetVP = void* (__fastcall*)(void*);
    if (reinterpret_cast<BoolFn>(self->vtbl[0x2B8 / 8])(self)) {
        if (self->m_bDirty371) {
            SecList_4e8720_vc(self);
            self->m_bDirty371 = 0;
        }
        SecList_4e8b50_vc(self, &self->m_nTotalH358);
    }
    s32 w, h;
    IPanel284_vc* p = g_pPanel284_vc;
    IPanel284_vc::Vtbl* pv = p->vtbl;
    pv->GetSize(p, reinterpret_cast<GetVP>(self->vtbl[0])(self), &w, &h);
    *outW = w;
    *outH = self->m_nTotalH358;
}

// @decomp va=0x140494c80 size=134 status=cleaned symbol=BuildModeDialog__vfunc_314_vc
extern "C" DECOMP_NOINLINE void BuildModeDialog__vfunc_314_vc(BuildDialog314_vc* self) {
    using VoidFn = void (__fastcall*)(void*);
    using StrFn = const char* (__fastcall*)(void*);
    using SetStr = void (__fastcall*)(void*, const char*);
    using SetBool = void (__fastcall*)(void*, bool);
    void*** combo = self->m_pCombo3D0;
    reinterpret_cast<VoidFn>(combo[0][0x40 / 8])(combo);
    void*** combo2 = self->m_pCombo3D0;
    void** v = self->vtbl;
    const char* name = reinterpret_cast<StrFn>(combo2[0][0x18 / 8])(combo2);
    reinterpret_cast<SetStr>(v[0x998 / 8])(self, name);
    void* kv = self->m_pKV438;
    if (kv) {
        KV_Free_473210_vc(kv);
        g_kvSysFree_vc.vtbl->Free(&g_kvSysFree_vc, kv);
    }
    self->m_pKV438 = nullptr;
    reinterpret_cast<SetBool>(self->m_pSave3F8[0][0x1F0 / 8])(self->m_pSave3F8, true);
}

// @decomp va=0x1404ced10 size=68 status=cleaned symbol=CBoolProperty__SetData_vc
extern "C" DECOMP_NOINLINE void CBoolProperty__SetData_vc(
    void*, void* obj, void* kv, const PropDesc_vc* desc
) {
    const char* name;
    u8* ptr = desc->GetPtr(obj);
    name = desc->name;
    *ptr = (KV_GetInt_4748f0_vc(kv, name, 0) != 0);
}

// @decomp va=0x140531490 size=148 status=cleaned symbol=CBitmapFont__vfunc_5_vc
extern "C" DECOMP_NOINLINE void CBitmapFont__vfunc_5_vc(
    BitmapFont_vc* self, s32 ch, s32* outA, s32* outB, s32* outC
) {
    FontData_vc* fd = g_pFonts_vc + self->m_nFontIdxC50;
    s32 idx = fd->m_pPages->m_idx[ch];
    *outA = static_cast<s32>(static_cast<float>(fd->m_pGlyphs[idx].a) * self->m_flScaleC54);
    *outB = static_cast<s32>(static_cast<float>(fd->m_pGlyphs[idx].b) * self->m_flScaleC54);
    *outC = static_cast<s32>(static_cast<float>(fd->m_pGlyphs[idx].c) * self->m_flScaleC54);
}

// @decomp va=0x1404bbfe0 size=219 status=cleaned symbol=FrameSystemButton__vfunc_139_vc
extern "C" DECOMP_NOINLINE void FrameSystemButton__vfunc_139_vc(FrameSysBtn139_vc* self) {
    shared_vfunc_4981a0_vc(self);
    if ((self->m_flags480 & 1) && self->m_nIdx490 >= 0 && self->m_pImg488) {
        using GetVP = void* (__fastcall*)(void*);
        using GetSz = void (__fastcall*)(void*, s32*, s32*);
        using SetSz = void (__fastcall*)(void*, s32, s32);
        using SetPos = void (__fastcall*)(void*, s32, s32, s32);
        s32 w, h;
        IPanel139_vc* p = g_pPanel139_vc;
        IPanel139_vc::Vtbl* pv = p->vtbl;
        pv->GetSize(p, reinterpret_cast<GetVP>(self->vtbl[0])(self), &w, &h);
        s32 iw, ih;
        void*** img = self->m_pImg488;
        reinterpret_cast<GetSz>(img[0][0x10 / 8])(img, &iw, &ih);
        reinterpret_cast<SetSz>(img[0][0x20 / 8])(img, iw, ih);
        s32 iw2, ih2;
        reinterpret_cast<GetSz>(self->m_pImg488[0][0x10 / 8])(self->m_pImg488, &iw2, &ih2);
        reinterpret_cast<SetPos>(self->vtbl[0x858 / 8])(self, self->m_nIdx490, w - iw2 - 2, iw2);
    }
}

// @decomp va=0x1404a37a0 size=249 status=cleaned symbol=FrameSystemButton__vfunc_62_vc
extern "C" DECOMP_NOINLINE void FrameSystemButton__vfunc_62_vc(FrameSysBtn62_vc* self, bool enabled) {
    shared_vfunc_4c3f70_btn62_vc(self, enabled);
    using BoolFn = bool (__fastcall*)(void*);
    using SetImg = void (__fastcall*)(void*, s32, void*, s32);
    using SetCol = void (__fastcall*)(void*, Color_vc);
    using SetCol2 = void (__fastcall*)(void*, Color_vc, Color_vc);
    if (reinterpret_cast<BoolFn>(self->vtbl[0x1F8 / 8])(self)) {
        if (self->m_pEnImg4A0) {
            reinterpret_cast<SetImg>(self->vtbl[0x828 / 8])(self, 0, self->m_pEnImg4A0, 0);
        }
        reinterpret_cast<SetCol>(self->vtbl[0x210 / 8])(self, self->m_enCol4B0);
        reinterpret_cast<SetCol2>(self->vtbl[0x988 / 8])(self, self->m_enCol4B0, self->m_enCol4B0);
        reinterpret_cast<SetCol2>(self->vtbl[0x990 / 8])(self, self->m_enCol4B0, self->m_enCol4B0);
        reinterpret_cast<SetCol2>(self->vtbl[0x998 / 8])(self, self->m_enCol4B0, self->m_enCol4B0);
    } else {
        if (self->m_pDisImg4A8) {
            reinterpret_cast<SetImg>(self->vtbl[0x828 / 8])(self, 0, self->m_pDisImg4A8, 0);
        }
        reinterpret_cast<SetCol>(self->vtbl[0x210 / 8])(self, self->m_disCol4B4);
        reinterpret_cast<SetCol2>(self->vtbl[0x988 / 8])(self, self->m_disCol4B4, self->m_disCol4B4);
        reinterpret_cast<SetCol2>(self->vtbl[0x990 / 8])(self, self->m_disCol4B4, self->m_disCol4B4);
        reinterpret_cast<SetCol2>(self->vtbl[0x998 / 8])(self, self->m_disCol4B4, self->m_disCol4B4);
    }
}
