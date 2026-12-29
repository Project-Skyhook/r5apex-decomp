// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// @decomp-ltcg
// VGUI control and container matched functions (< 400 B).

#include <stdint.h>
#include <string.h>
#include <math.h>
#include "tier0/platform.h"

namespace AgS4fVgui {

// ---------------------------------------------------------------------------
// 0x1404b6270 (240 B) sub_1404b6270
// ---------------------------------------------------------------------------
struct RBNode32 {
    s32 left;
    s32 right;
    s32 parent;
    s32 tag;
    u8  elem[0x10];
}; // size 0x20

struct RBTree32 {
    bool (*lessFunc)(const void*, const void*);
    RBNode32* mem;
    u8        pad_10[0x10];
    s32       root;  // +0x20
    s32       count; // +0x24
};

// ---------------------------------------------------------------------------
// 0x1405313a0 (230 B) CBitmapFont::vfunc_13
// ---------------------------------------------------------------------------
struct BitmapFont {
    u8    pad_00[0x10];
    u16   nameSym;  // +0x10
    u8    pad_12[4];
    u16   flags;    // +0x16
    u8    pad_18[0xC3C];
    float scaleX;   // +0xC54
    float scaleY;   // +0xC58
};

// ---------------------------------------------------------------------------
// 0x140483b80 (294 B) vgui::ContinuousAnalogBar::vfunc_135
// ---------------------------------------------------------------------------
struct IPanelVtbl {
    void* pad0[7];
    void (*GetAlpha)(void* self, void* vp, float* out);       // +0x38
    void* pad1[4];
    void (*GetSize)(void* self, void* vp, s32* w, s32* h);    // +0x60
};
struct IPanel {
    IPanelVtbl* vtbl;
};

struct ISurfaceBar {
    void** vtable;
    void DrawSetColor(u32 rgba) {
        typedef void (*Fn)(ISurfaceBar*, u32);
        (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x68))(this, rgba);
    }
    void DrawFilledRect(s32 x0, s32 y0, s32 x1, s32 y1) {
        typedef void (*Fn)(ISurfaceBar*, s32, s32, s32, s32);
        (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x80))(this, x0, y0, x1, y1);
    }
};

struct AnalogBar {
    void** vtable;
    u8     pad_08[0xD8];
    u32    m_FgColor;    // +0xE0
    u8     pad_E4[0x19C];
    s32    m_iDir;       // +0x280
    float  m_flProgress; // +0x284
    void* GetVPanel() {
        typedef void* (*Fn)(AnalogBar*);
        return (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x00))(this);
    }
};

// ---------------------------------------------------------------------------
// 0x1404c5570 (367 B) shared_vfunc_4c5570
// ---------------------------------------------------------------------------
struct ISystemTick {
    void** vtable;
    s32 GetTickMillis() {
        typedef s32 (*Fn)(ISystemTick*);
        return (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x30))(this);
    }
};

struct AnimList {
    void** vtable;
    u8     pad_08[0x28];
    s32    m_iEndTime; // +0x30
    s32    m_iDelay;   // +0x34
    u8     m_nFlags;   // +0x38
    void OnUpdate(void* child) {
        typedef void (*Fn)(AnimList*, void*);
        (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x08))(this, child);
    }
    void OnAdd(void* panel) {
        typedef void (*Fn)(AnimList*, void*);
        (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x18))(this, panel);
    }
};

struct VGuiWidget {
    void**    vtable;
    u8        pad_08[0x38];
    AnimList* m_pAnim;  // +0x40
    u8        pad_48[0xE0];
    void*     m_pChild; // +0x128
    void* GetVPanel() {
        typedef void* (*Fn)(VGuiWidget*);
        return (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x00))(this);
    }
    VGuiWidget* GetParent() {
        typedef VGuiWidget* (*Fn)(VGuiWidget*);
        return (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x170))(this);
    }
    bool IsDisabled() {
        typedef bool (*Fn)(VGuiWidget*);
        return (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x298))(this);
    }
    bool IsHidden() {
        typedef bool (*Fn)(VGuiWidget*);
        return (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x2A0))(this);
    }
    void Paint() {
        typedef void (*Fn)(VGuiWidget*);
        (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x360))(this);
    }
    bool ShouldPaint() {
        typedef bool (*Fn)(VGuiWidget*);
        return (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x480))(this);
    }
};

extern "C" {
    extern IPanel*      g_pIPanel_14d40b358;
    extern ISurfaceBar* g_pISurface_14d40b3b0;
    extern ISystemTick* g_pSystem_14d40b370;
    extern void*        g_pSymTable_14d40e7d0;
    extern float        g_GlobalAlpha_14171c6c4;

    s32*  Links32_1404b6910(RBTree32* tree, s32 idx);
    s32   NewNode32_1402262f0(RBTree32* tree);
    void  Rebalance32_1404b7470(RBTree32* tree, s32 idx);

    void  V_FileBase_14047cf50(const char* in, char* out, s32 size);
    void  SymInit_14047fdc0();
    const char* GetNetSymName_14033d690(void* tbl, u16* sym);
    s32   V_stricmp_140466d30(const char* a, const char* b);
}

static __forceinline float CalcPanelAlpha(VGuiWidget* self) {
    if (!g_pIPanel_14d40b358 || !self->GetVPanel())
        return 1.0f;
    float alpha;
    IPanel* ip = g_pIPanel_14d40b358;
    IPanelVtbl* ipVtbl = ip->vtbl;
    ipVtbl->GetAlpha(ip, self->GetVPanel(), &alpha);
    for (VGuiWidget* p = self->GetParent(); p; p = p->GetParent()) {
        IPanel* ip2 = g_pIPanel_14d40b358;
        IPanelVtbl* ip2Vtbl = ip2->vtbl;
        float pa;
        ip2Vtbl->GetAlpha(ip2, p->GetVPanel(), &pa);
        alpha *= pa;
    }
    return alpha;
}

// @decomp va=0x1404b6270 symbol=sub_1404b6270 status=cleaned name=CUtlRBTree32_Insert32 subsys=vgui_and_input
s32 sub_1404b6270(RBTree32* tree, const void* elem) {
    s32 cur = tree->root;
    s32 parent = -1;
    bool leftChild = false;
    while (cur != -1) {
        parent = cur;
        bool less = tree->lessFunc(elem, tree->mem[cur].elem);
        s32* links = Links32_1404b6910(tree, cur);
        if (less) {
            cur = links[0];
            leftChild = true;
        } else {
            cur = links[1];
            leftChild = false;
        }
    }
    s32 idx = NewNode32_1402262f0(tree);
    RBNode32* n = &tree->mem[idx];
    n->parent = parent;
    n->left = -1;
    n->right = -1;
    n->tag = 0;
    if (parent != -1) {
        s32* plinks = &tree->mem[parent].left;
        if (leftChild)
            plinks[0] = idx;
        else
            plinks[1] = idx;
    } else {
        tree->root = idx;
    }
    Rebalance32_1404b7470(tree, idx);
    ++tree->count;
    memcpy(tree->mem[idx].elem, elem, 16);
    return idx;
}

// @decomp va=0x1405313a0 symbol=CBitmapFont_vfunc_13 status=cleaned name=CBitmapFont::IsEqualTo subsys=vgui_and_input
bool CBitmapFont_vfunc_13(BitmapFont* self, const char* fileName, float scaleX, float scaleY, s32 flags) {
    char baseName[260];
    if (fileName)
        V_FileBase_14047cf50(fileName, baseName, 260);
    else
        baseName[0] = '\0';
    u16 sym = self->nameSym;
    SymInit_14047fdc0();
    const char* name = GetNetSymName_14033d690(g_pSymTable_14d40e7d0, &sym);
    return V_stricmp_140466d30(baseName, name) == 0
        && static_cast<float>(fabs(static_cast<double>(self->scaleY - scaleY))) < 0.001f
        && static_cast<float>(fabs(static_cast<double>(self->scaleX - scaleX))) < 0.001f
        && self->flags == flags;
}

// @decomp va=0x140483b80 symbol=AnalogBar_vfunc_135 status=cleaned name=vgui::ContinuousAnalogBar::Paint subsys=vgui_and_input
void AnalogBar_vfunc_135(AnalogBar* self) {
    s32 w, h;
    IPanel* ip = g_pIPanel_14d40b358;
    IPanelVtbl* ipVtbl = ip->vtbl;
    void* vp = self->GetVPanel();
    ipVtbl->GetSize(ip, vp, &w, &h);
    g_pISurface_14d40b3b0->DrawSetColor(self->m_FgColor);
    switch (self->m_iDir) {
    case 0:
        g_pISurface_14d40b3b0->DrawFilledRect(0, 0, static_cast<s32>(static_cast<float>(w) * self->m_flProgress), h);
        break;
    case 1:
        g_pISurface_14d40b3b0->DrawFilledRect(-static_cast<s32>((self->m_flProgress - 1.0f) * static_cast<float>(w)), 0, w, h);
        break;
    case 2:
        g_pISurface_14d40b3b0->DrawFilledRect(0, -static_cast<s32>((self->m_flProgress - 1.0f) * static_cast<float>(h)), w, h);
        break;
    case 3:
        g_pISurface_14d40b3b0->DrawFilledRect(0, 0, w, static_cast<s32>(static_cast<float>(h) * self->m_flProgress));
        break;
    default:
        break;
    }
}

// @decomp va=0x1404c5570 symbol=shared_vfunc_4c5570 status=cleaned name=VGuiWidget_PaintRecursive subsys=vgui_and_input
void shared_vfunc_4c5570(VGuiWidget* self) {
    if (self->IsHidden() || !self->ShouldPaint() || self->IsDisabled())
        return;
    AnimList* anim = self->m_pAnim;
    if (anim) {
        anim->m_nFlags |= 4;
        anim->m_iEndTime = g_pSystem_14d40b370->GetTickMillis() + anim->m_iDelay;
        if (self->m_pChild)
            self->m_pAnim->OnUpdate(self->m_pChild);
        self->m_pAnim->OnAdd(self);
    }
    *reinterpret_cast<volatile float*>(&g_GlobalAlpha_14171c6c4) = CalcPanelAlpha(self);
    self->Paint();
}

} // namespace AgS4fVgui
