// @decomp-ltcg
// VGUI BuildGroup, FrameSystemButton, layout snap, Win32 surface texture,
// tab control, drag-and-drop filter, message dispatch, and clipboard helpers.

#include <stdint.h>
#include <stddef.h>
#include "tier0/platform.h"

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef int32_t s32;
typedef int64_t s64;
typedef uint64_t u64;

extern "C" {
    __declspec(dllimport) void* __stdcall GetActiveWindow();
    __declspec(dllimport) s32 __stdcall OpenClipboard(void*);
    __declspec(dllimport) s32 __stdcall CloseClipboard();
    __declspec(dllimport) void* __stdcall GetClipboardData(u32);
    __declspec(dllimport) size_t __stdcall GlobalSize(void*);
    __declspec(dllimport) void* __stdcall GlobalLock(void*);
    __declspec(dllimport) s32 __stdcall GlobalUnlock(void*);
    __declspec(dllimport) s32 __stdcall MultiByteToWideChar(u32, u32, const char*, s32, wchar_t*, s32);
}

namespace AgW5fVguiLtcg {

struct VirtualObj {
    void** vtbl;
};

struct BuildGroup {
    u8 pad00[0x18];
    s32 m_hCursorTL;    // +0x18
    s32 m_hCursorBL;    // +0x1C
    s32 m_hCursorL;     // +0x20
    s32 m_nPad24;
    s32 m_hCursorOther; // +0x28
};

struct FrameSystemButton {
    void** vtbl;
    u8 pad08[0x478];
    u8 m_flags480;      // +0x480
    u8 pad481[0x07];
    void* m_pImage;     // +0x488
};

struct SnapOwner {
    u8 pad00[0x278];
    void* m_pPanel;     // +0x278
    u8 pad280[0x24];
    s32 m_nSnapDist;    // +0x2A4
};

struct SurfSlot {
    u8 pad00[0x18];
    s32 m_nRef;
    u32 pad1C;
    void* m_pBuf;
    s32 m_w;
    u32 pad2C;
}; // 0x30

struct TabEntry {
    void* m_pPage;
    s16 m_nId;
    u8 pad0A[0x06];
}; // 0x10

struct TabCtrl {
    void** vtbl;
    u8 pad08[0x280];
    void* m_pActivePage; // +0x288
    TabEntry* m_pTabs;   // +0x290
    u8 pad298[0x2C];
    s32 m_nActiveIdx;    // +0x2C4
};

struct KeyValues {
    u8 pad00[3];
    u8 m_iKeyNameLo;     // +0x03
    u8 pad04[4];
    const char* m_sValue; // +0x08
    const wchar_t* m_wsValue; // +0x10
    union {
        s32 m_iValue;
        float m_flValue;
        void* m_pValue;
    }; // +0x18
    u8 pad20[0x08];
    int8_t m_iDataType;  // +0x28
    u8 pad29;
    u16 m_iKeyNameHi;    // +0x2A
};

struct PanelChildLink {
    u8 pad00[0x10];
    u16 next;  // +0x10
    u16 prev;  // +0x12
    u8 pad14[4];
}; // 0x18

struct PanelSlot {
    u16 first; // +0x00
    u16 last;  // +0x02
    u16 count; // +0x04
    u8 pad06[4];
}; // 0x0A

struct PanelTree {
    PanelChildLink* children; // +0x00
    u8 pad08[0x10];
    PanelSlot* slots;         // +0x18
    u8 pad20[0x28];
    u16* parents;             // +0x48
};

struct KeySymTable {
    void** vtbl;
    void FreeKV(void* kv) {
        reinterpret_cast<void (*)(KeySymTable*, void*)>(vtbl[0x10 / 8])(this, kv);
    }
    const char* GetString(s32 sym) {
        return reinterpret_cast<const char* (*)(KeySymTable*, s32)>(vtbl[0x20 / 8])(this, sym);
    }
};

struct LabelHolder {
    void** vtbl;
    u8 pad08[0x280];
    VirtualObj* m_pText; // +0x288
};

extern "C" {
    VirtualObj* g_pVGuiInput_w5f;
    VirtualObj* g_pVGuiPanel_w5f;
    VirtualObj* g_pVGuiLocalize_w5f;
    u8 g_surfaceTexBuf_w5f[0x100];
    KeySymTable g_keySyms_w5f;
    const char g_empty_w5f[] = "";

    void BaseButton_OnCursorMoved_4c6fd0_w5f(void* p, s32 x, s32 y);
    void* Win32Surf_CreateTex_532b60_w5f(void* buf, const void* rgba, s32 w, s32 h, s32 fmt, s32 a, s32 b);
    void Win32Surf_BindTex_impl_531600_w5f(void* slot, void* tex, u16 b);
    bool DragAccept_51d8a0_w5f(u8* self, VirtualObj* target);
    s32 StrICmp_466d30_w5f(const char* a, const char* b);
    void KV_SetString_4750f0_w5f(KeyValues* kv, const char* key, const char* val);
    bool BaseOnMsg_4cdca0_w5f(LabelHolder* self, KeyValues* kv);
    void MemMove_119e100_w5f(void* dst, const void* src, size_t n);
    void FrameSysBtn_Toggle_4bbbc0_w5f(void* btn);
    KeyValues* KV_FindKey_4744e0_w5f(KeyValues* kv, const char* name, bool create);
    KeyValues* KV_Copy_475760_w5f(KeyValues* kv);
    void KV_FreeTree_473210_w5f(KeyValues* kv);
    void Panel_Unlink_480f00_w5f(PanelTree* t, u16 parent, u16 child);
}

static FORCEINLINE void** VT(void* p) {
    return *reinterpret_cast<void***>(p);
}

static FORCEINLINE void PanelGetSize_w5f(void* panel, s32& w, s32& h) {
    VirtualObj* ip = g_pVGuiPanel_w5f;
    void** ipv = ip->vtbl;
    u64 vp = reinterpret_cast<u64 (*)(void*)>(VT(panel)[0])(panel);
    reinterpret_cast<void (*)(void*, u64, s32&, s32&)>(ipv[0x60 / 8])(ip, vp, w, h);
}

static FORCEINLINE void PanelGetPos_w5f(void* panel, s32& x, s32& y) {
    VirtualObj* ip = g_pVGuiPanel_w5f;
    void** ipv = ip->vtbl;
    u64 vp = reinterpret_cast<u64 (*)(void*)>(VT(panel)[0])(panel);
    reinterpret_cast<void (*)(void*, u64, s32&, s32&)>(ipv[0x98 / 8])(ip, vp, x, y);
}

static DECOMP_NOINLINE void Win32Surf_BindTex_531600_w5f(void* slot, void* tex, s32 /*unused*/, u16 b) {
    Win32Surf_BindTex_impl_531600_w5f(slot, tex, b);
}

extern "C" __declspec(dllexport) void _keep_ag_w5f_vgui_ltcg(void* a, void* b) {
    Win32Surf_BindTex_531600_w5f(a, b, 0, 0);
}

} // namespace AgW5fVguiLtcg

using namespace AgW5fVguiLtcg;

// @decomp va=0x14048e520 size=225 status=cleaned symbol=BuildGroup__vfunc_25_w5f
extern "C" DECOMP_NOINLINE s32 BuildGroup__vfunc_25_w5f(BuildGroup* self, void* panel) {
    s32 mx, my;
    reinterpret_cast<void (*)(void*, s32&, s32&)>(g_pVGuiInput_w5f->vtbl[0x40 / 8])(g_pVGuiInput_w5f, mx, my);

    s32 px, py;
    PanelGetPos_w5f(panel, px, py);
    mx -= px;
    my -= py;

    s32 pw, ph;
    PanelGetSize_w5f(panel, pw, ph);

    if (mx < 2) {
        if (my < 4) {
            return self->m_hCursorTL;
        }
        if (my < ph - 4) {
            return self->m_hCursorL;
        }
        return self->m_hCursorBL;
    }
    return self->m_hCursorOther;
}

// @decomp va=0x1404bc220 size=198 status=cleaned symbol=FrameSystemButton__vfunc_107_w5f
extern "C" DECOMP_NOINLINE void FrameSystemButton__vfunc_107_w5f(FrameSystemButton* self, s32 x, s32 y) {
    BaseButton_OnCursorMoved_4c6fd0_w5f(self, x, y);
    if (self->m_flags480 & 1) {
        s32 imgW, imgH;
        reinterpret_cast<void (*)(void*, s32&, s32&)>(VT(self->m_pImage)[0x10 / 8])(self->m_pImage, imgW, imgH);
        s32 w, h;
        PanelGetSize_w5f(self, w, h);
        if (x > w - imgW - 2 && reinterpret_cast<s32 (*)(void*)>(VT(self)[0xA18 / 8])(self) > 1) {
            reinterpret_cast<void (*)(void*, s32)>(VT(self)[0x958 / 8])(self, 1);
            reinterpret_cast<void (*)(void*, bool)>(VT(self)[0x928 / 8])(self, false);
        } else {
            reinterpret_cast<void (*)(void*, s32)>(VT(self)[0x958 / 8])(self, 0);
            reinterpret_cast<void (*)(void*, bool)>(VT(self)[0x928 / 8])(self, true);
        }
    }
}

// @decomp va=0x1404a2fb0 size=380 status=cleaned symbol=BuildMode_SnapPanel_4a2fb0_w5f
extern "C" DECOMP_NOINLINE bool BuildMode_SnapPanel_4a2fb0_w5f(
    SnapOwner* self, s32 bx, s32 by, s32 bw, s32 bh, s32* px, s32* py) {
    bool snapped = false;
    s32 bx1 = bx + bw;
    s32 by1 = by + bh;

    VirtualObj* ip = g_pVGuiPanel_w5f;
    void** ipv = ip->vtbl;
    u64 vp = reinterpret_cast<u64 (*)(void*)>(VT(self->m_pPanel)[0])(self->m_pPanel);
    s32 pw, ph;
    reinterpret_cast<void (*)(void*, u64, s32&, s32&)>(ipv[0x60 / 8])(ip, vp, pw, ph);

    s32 y = *py;
    bool overlapY = (y > by && y < by1) || (y + ph > by && y + ph < by1) || (y < by && y + ph > by1);
    s32 x = *px;
    bool overlapX = (x > bx && x < bx1) || (x + pw > bx && x + pw < bx1) || (x < bx && x + pw > bx1);
    if (!overlapY && !overlapX) {
        return false;
    }
    s32 snap = self->m_nSnapDist;
    if (x <= bx1 + snap && x >= bx1 - snap) {
        if (overlapY) {
            *px = bx1;
            snapped = true;
        }
    } else if (x + pw >= bx - snap && x + pw <= bx + snap) {
        if (overlapY) {
            *px = bx - pw;
            snapped = true;
        }
    }
    if (y <= by1 + snap && y >= by1 - snap) {
        if (overlapX) {
            *py = by1;
            snapped = true;
        }
    } else if (y + ph <= by + snap && y + ph >= by - snap) {
        if (overlapX) {
            *py = by - ph;
            snapped = true;
        }
    }
    return snapped;
}

// @decomp va=0x140518590 size=169 status=cleaned symbol=CWin32Surface__vfunc_86_w5f
extern "C" DECOMP_NOINLINE bool CWin32Surface__vfunc_86_w5f(
    void* /*self*/, s32 id, const void* rgba, s32 w, s32 h, s32 fmt, s32 a, s32 b) {
    SurfSlot* base = *reinterpret_cast<SurfSlot**>(g_surfaceTexBuf_w5f);
    SurfSlot* slot = &base[id];
    if (slot->m_nRef > 0) {
        slot->m_nRef = 0;
        slot->m_pBuf = nullptr;
    }
    void* tex = Win32Surf_CreateTex_532b60_w5f(g_surfaceTexBuf_w5f, rgba, w, h, fmt, a, b);
    (*reinterpret_cast<SurfSlot**>(g_surfaceTexBuf_w5f))[id].m_w = w;
    if (!tex) {
        return false;
    }
    Win32Surf_BindTex_531600_w5f(&(*reinterpret_cast<SurfSlot**>(g_surfaceTexBuf_w5f))[id], tex, 0, 0xFFFF);
    return true;
}

// @decomp va=0x1404ac8b0 size=125 status=cleaned symbol=shared_vfunc_4ac8b0_w5f
extern "C" DECOMP_NOINLINE void shared_vfunc_4ac8b0_w5f(TabCtrl* self, s32 idx, void* page, s32 id) {
    reinterpret_cast<void (*)(void*, s32)>(self->vtbl[0x8B0 / 8])(self, idx);
    TabEntry* t = &self->m_pTabs[idx];
    if (t->m_pPage != page || t->m_nId != id) {
        t->m_pPage = page;
        self->m_pTabs[idx].m_nId = static_cast<s16>(id);
        reinterpret_cast<void (*)(void*, bool, bool)>(self->vtbl[0x240 / 8])(self, false, false);
    }
}

// @decomp va=0x1404c8df0 size=121 status=cleaned symbol=shared_vfunc_4c8df0_w5f
extern "C" DECOMP_NOINLINE void shared_vfunc_4c8df0_w5f(void* self, s32* x, s32* y, s32* w, s32* h) {
    *x = 0;
    *y = 0;
    s32 pw, ph;
    PanelGetSize_w5f(self, pw, ph);
    *w = pw;
    s32 pw2, ph2;
    PanelGetSize_w5f(self, pw2, ph2);
    *h = ph2;
}

// @decomp va=0x1404cdef0 size=112 status=cleaned symbol=Panel_ToHandle_4cdef0_w5f
extern "C" DECOMP_NOINLINE u64* Panel_ToHandle_4cdef0_w5f(u64* out, void* panel) {
    if (panel) {
        VirtualObj* inp = g_pVGuiInput_w5f;
        void** inv = inp->vtbl;
        u64 vp = reinterpret_cast<u64 (*)(void*)>(VT(panel)[0])(panel);
        *out = reinterpret_cast<u64 (*)(void*, u64)>(inv[0x90 / 8])(inp, vp);
    } else {
        *out = 0xFFFFFFFFFFFFFFFFULL;
    }
    return reinterpret_cast<u64*>(panel);
}

// @decomp va=0x14051d930 size=158 status=cleaned symbol=Drag_CanDrop_51d930_w5f
extern "C" DECOMP_NOINLINE bool Drag_CanDrop_51d930_w5f(u8* self, VirtualObj* target, bool commit) {
    if (!target)
        return true;
    s32 idx = *reinterpret_cast<s32*>(self + 0x940);
    u8* entry = (idx == -1) ? (self + 0x368) : (*reinterpret_cast<u8**>(self + 0x948) + static_cast<s64>(idx) * 0x5E0);
    void* filter = *reinterpret_cast<void**>(entry + 0x530);
    if (filter && !reinterpret_cast<bool (*)(VirtualObj*, void*)>(target->vtbl[0x180 / 8])(target, filter))
        return false;
    if (!commit)
        return true;
    return DragAccept_51d8a0_w5f(self, target);
}

// @decomp va=0x1404ac490 size=175 status=cleaned symbol=shared_vfunc_4ac490_w5f
extern "C" DECOMP_NOINLINE bool shared_vfunc_4ac490_w5f(LabelHolder* self, KeyValues* kv) {
    const char* name = kv ? g_keySyms_w5f.GetString((static_cast<s32>(kv->m_iKeyNameHi) << 8) | kv->m_iKeyNameLo) : g_empty_w5f;
    if (StrICmp_466d30_w5f(name, "GetText") == 0) {
        char buf[0x200];
        reinterpret_cast<void (*)(VirtualObj*, char*, s32)>(self->m_pText->vtbl[0x110 / 8])(self->m_pText, buf, 0xFF);
        KV_SetString_4750f0_w5f(kv, "text", buf);
        return true;
    }
    return BaseOnMsg_4cdca0_w5f(self, kv);
}

// @decomp va=0x140511ee0 size=184 status=cleaned symbol=CSystem__GetClipboardText_w5f
extern "C" DECOMP_NOINLINE s64 CSystem__GetClipboardText_w5f(void*, s64 offset, char* out, s64 outLen) {
    s64 copied = 0;
    if (out && outLen > 0 && OpenClipboard(GetActiveWindow())) {
        void* hData = GetClipboardData(13);
        if (hData) {
            s64 avail = static_cast<s64>(GlobalSize(hData)) - offset;
            if (avail > 0) {
                copied = (outLen < avail) ? outLen : avail;
                char* ptr = static_cast<char*>(GlobalLock(hData));
                if (ptr) {
                    MemMove_119e100_w5f(out, ptr + offset, copied);
                    GlobalUnlock(hData);
                }
            }
        }
        CloseClipboard();
    }
    return copied;
}

// @decomp va=0x1404bb380 size=256 status=cleaned symbol=MenuBar__vfunc_243_w5f
extern "C" DECOMP_NOINLINE void MenuBar__vfunc_243_w5f(u8* self, void* msg) {
    for (s32 i = 0; i < *reinterpret_cast<s32*>(self + 0x298); ++i) {
        VirtualObj* b = reinterpret_cast<VirtualObj**>(*reinterpret_cast<void**>(self + 0x280))[i];
        if (reinterpret_cast<bool (*)(VirtualObj*)>(b->vtbl[0x8D8 / 8])(b)) {
            for (s32 j = 0; j < *reinterpret_cast<s32*>(self + 0x298); ++j) {
                VirtualObj* ip = g_pVGuiPanel_w5f;
                void** iv = ip->vtbl;
                u64 mod = reinterpret_cast<u64 (*)(u8*)>(VT(self)[0x100 / 8])(self);
                void* p = reinterpret_cast<void* (*)(VirtualObj*, void*, u64)>(iv[0x270 / 8])(ip, msg, mod);
                void** arr = *reinterpret_cast<void***>(self + 0x280);
                if (p == arr[j] && j != i) {
                    FrameSysBtn_Toggle_4bbbc0_w5f(arr[i]);
                    FrameSysBtn_Toggle_4bbbc0_w5f(p);
                }
            }
        }
    }
}

// @decomp va=0x1404c8870 size=374 status=cleaned symbol=shared_vfunc_4c8870_w5f
extern "C" DECOMP_NOINLINE void shared_vfunc_4c8870_w5f(u8* self, KeyValues* kv) {
    if (!(self[0x108] & 4)) {
        KeyValues* pk = KV_FindKey_4744e0_w5f(kv, "panel", true);
        if (pk) {
            pk->m_pValue = self;
            pk->m_iDataType = 4;
        }
        s32 i = *reinterpret_cast<s32*>(self + 0xB8) - 1;
        for (; i > 0; --i) {
            u64 target = reinterpret_cast<u64 (*)(VirtualObj*, u64)>(g_pVGuiInput_w5f->vtbl[0x98 / 8])(g_pVGuiInput_w5f, (*reinterpret_cast<u64**>(self + 0xA0))[i]);
            if (target) {
                VirtualObj* ip = g_pVGuiPanel_w5f;
                void** iv = ip->vtbl;
                u64 vp = reinterpret_cast<u64 (*)(u8*)>(VT(self)[0])(self);
                reinterpret_cast<void (*)(VirtualObj*, u64, KeyValues*, u64, float)>(iv[0xB8 / 8])(ip, target, KV_Copy_475760_w5f(kv), vp, 0.0f);
            }
        }
        if (i == 0) {
            u64 target = reinterpret_cast<u64 (*)(VirtualObj*, u64)>(g_pVGuiInput_w5f->vtbl[0x98 / 8])(g_pVGuiInput_w5f, (*reinterpret_cast<u64**>(self + 0xA0))[0]);
            if (target) {
                VirtualObj* ip = g_pVGuiPanel_w5f;
                void** iv = ip->vtbl;
                u64 vp = reinterpret_cast<u64 (*)(u8*)>(VT(self)[0])(self);
                reinterpret_cast<void (*)(VirtualObj*, u64, KeyValues*, u64, float)>(iv[0xB8 / 8])(ip, target, kv, vp, 0.0f);
                return;
            }
        }
    }
    if (kv) {
        KV_FreeTree_473210_w5f(kv);
        g_keySyms_w5f.FreeKV(kv);
    }
}

// @decomp va=0x140481700 size=242 status=cleaned symbol=PanelTree_InsertChild_481700_w5f
extern "C" DECOMP_NOINLINE void PanelTree_InsertChild_481700_w5f(PanelTree* self, u16 parent, u16 before, u16 child) {
    Panel_Unlink_480f00_w5f(self, parent, child);
    PanelChildLink* link = &self->children[child];
    link->prev = before;
    if (before == 0xFFFF) {
        link->next = self->slots[parent].last;
        self->slots[parent].last = child;
    } else {
        PanelChildLink* b = &self->children[before];
        link->next = b->next;
        b->next = child;
    }
    if (link->next == 0xFFFF) {
        self->slots[parent].first = child;
    } else {
        self->children[link->next].prev = child;
    }
    ++self->slots[parent].count;
    if (self->parents) {
        self->parents[child] = parent;
    }
}

// @decomp va=0x1404db030 size=155 status=cleaned symbol=RichTextCommon__vfunc_283_w5f
extern "C" DECOMP_NOINLINE const wchar_t* RichTextCommon__vfunc_283_w5f(void*, const char* text, wchar_t* out, u64 outBytes) {
    if (text[0] == '#') {
        s32 idx = reinterpret_cast<s32 (*)(VirtualObj*, const char*)>(g_pVGuiLocalize_w5f->vtbl[0x78 / 8])(g_pVGuiLocalize_w5f, text + 1);
        if (idx != -1) {
            return reinterpret_cast<const wchar_t* (*)(VirtualObj*, s32)>(g_pVGuiLocalize_w5f->vtbl[0xA8 / 8])(g_pVGuiLocalize_w5f, idx);
        }
    }
    out[0] = 0;
    s32 cch = static_cast<s32>(outBytes >> 1);
    MultiByteToWideChar(65001, 0, text, -1, out, cch);
    out[(outBytes >> 1) - 1] = 0;
    return out;
}

// @decomp va=0x1404ab950 size=105 status=cleaned symbol=shared_vfunc_4ab950_w5f
extern "C" DECOMP_NOINLINE void shared_vfunc_4ab950_w5f(u8* self, s32 a, s32 b) {
    *reinterpret_cast<s32*>(self + 0x2B0) = a;
    *reinterpret_cast<s32*>(self + 0x2B4) = b;
    s32 w, h;
    PanelGetSize_w5f(self, w, h);
    struct ChildInfo {
        u8 pad00[0x34];
        s32 m_nWidth;
        u8 pad38[0x18];
        u8 m_bDirty : 1;
    };
    ChildInfo* child = *reinterpret_cast<ChildInfo**>(self + 0x288);
    child->m_nWidth = w - *reinterpret_cast<s32*>(self + 0x2B0);
    child->m_bDirty = 1;
}
