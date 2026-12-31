// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include <stdint.h>
#include <stddef.h>
#include "tier0/memalloc.h"
#include <string.h>

// --- Merged from vgui_ops_ltcg_13.cpp ---
namespace ag_u0 {
// VGUI IMemAlloc menu item creation, CUtlVector growth/copy, and KeyValues helpers.


typedef uint8_t u8;
typedef uint32_t u32;
typedef int32_t s32;
typedef int64_t s64;

namespace AgW5eVguiMem {

struct IKVSys_vm {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" {
    void GrowVecInt_1401E9C50(void* vec, s64 count);
    void PushVecPtr_1401E97E0(void* vec, void** elem);
    void* Ctor_14050BF30(void* mem, void* owner);
    void DestroyKeyValues_140473210(void* kv);
    void* KV_MakeCopy_140475760(void* kv);
    extern void* g_pKVSystem_141F105C0;
}

static FORCEINLINE void DeleteKV_vm(void* kv) {
    if (kv) {
        DestroyKeyValues_140473210(kv);
        reinterpret_cast<IKVSys_vm*>(&g_pKVSystem_141F105C0)->Free(kv);
    }
}

template <typename T, s64 InitCount>
struct UtlMem_vm {
    T* m_pMemory;
    s64 m_nAllocCount;
    s64 m_nGrowSize;

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize) {
        if (nGrowSize) {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        } else {
            if (!nAllocationCount) {
                nAllocationCount = InitCount;
            }
            while (nAllocationCount < nNewSize) {
                nAllocationCount *= 2;
            }
        }
        return nAllocationCount;
    }

    FORCEINLINE void Grow(s64 num) {
        if (m_nGrowSize < 0) {
            return;
        }
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocCount, m_nGrowSize, nAllocationRequested);
        if (nNew < nAllocationRequested) {
            if (nNew == 0 && nAllocationRequested < 0) {
                nNew = -1;
            } else {
                while (nNew < nAllocationRequested) {
                    nNew = (nNew + nAllocationRequested) / 2;
                }
            }
        }
        m_nAllocCount = nNew;
        if (m_pMemory) {
            m_pMemory = static_cast<T*>(MemAlloc_Get()->ReallocImpl(m_pMemory, m_nAllocCount * static_cast<s64>(sizeof(T))));
        } else {
            size_t nBytes = m_nAllocCount * static_cast<s64>(sizeof(T));
            m_pMemory = static_cast<T*>(MemAlloc_Get()->AllocImpl(nBytes));
        }
    }
};

template <typename T, s64 InitCount = 4>
struct UtlVec_vm {
    UtlMem_vm<T, InitCount> m_Memory;
    s32 m_Size;
    u32 pad1C;

    FORCEINLINE s32 AddUninitialized() {
        const s32 idx = m_Size;
        s64 need = static_cast<s64>(idx + 1) - m_Memory.m_nAllocCount;
        if (need > 0) {
            m_Memory.Grow(static_cast<s64>(idx + 1));
        }
        m_Size++;
        return idx;
    }

    FORCEINLINE void AddToTail(const T& elem) {
        const s32 idx = m_Size;
        s64 need = static_cast<s64>(idx + 1) - m_Memory.m_nAllocCount;
        if (need > 0) {
            m_Memory.Grow(static_cast<s64>(idx + 1));
        }
        m_Size++;
        m_Memory.m_pMemory[idx] = elem;
    }
};

struct UtlVecInt_vm {
    s32* m_pMemory;        // +0x00
    s64 m_nAllocCount;     // +0x08
    s64 m_nGrowSize;       // +0x10
    s32 m_nSize;           // +0x18
    u32 pad1C;

    FORCEINLINE void AddToTail(s32 val) {
        s32 idx = m_nSize;
        s64 need = static_cast<s64>(idx + 1) - m_nAllocCount;
        if (need > 0) {
            GrowVecInt_1401E9C50(this, need);
        }
        ++m_nSize;
        m_pMemory[idx] = val;
    }
};

struct UtlVecPtr_vm {
    void** m_pMemory;      // +0x00
    s64 m_nAllocCount;     // +0x08
    s64 m_nGrowSize;       // +0x10
    s32 m_nSize;           // +0x18
    u32 pad1C;
};

struct Menu_vm {
    u8 pad00[0x2BC];
    s32 m_nItemCount2BC;   // +0x2BC
    u8 pad2C0[0x50];
    UtlVecInt_vm m_vec310; // +0x310
    UtlVecPtr_vm m_vec330; // +0x330
};

struct MenuBar_vm {
    u8 pad00[0x280];
    UtlVec_vm<void*, 4> m_menus; // +0x280
};

struct TreeData_4d1be0_vm {
    u8 pad00[0x18];
    void** m_pItems;       // +0x18
    u8 pad20[0x10];
    s32 m_nCount;          // +0x30
};

struct Holder_4d1be0_vm {
    u8 pad00[0x30];
    TreeData_4d1be0_vm* m_pData; // +0x30
};

struct TreeChild_508890_vm {
    u8 pad00[0x288];
    void* m_pVal288;       // +0x288
};

struct Tree_508890_vm {
    u8 pad00[0x2F0];
    TreeChild_508890_vm** m_pKids; // +0x2F0
    u8 pad2F8[0x10];
    s32 m_nKidCount;               // +0x308
};

struct Entry24_vm {
    void* m_pVal00;
    void* m_pVal08;
    s32 m_nFlags10;
    u16 pad14;
    u8 m_bFlag16;
    u8 pad17;
}; // size 0x18

struct Holder_496ca0_vm {
    u8 pad00[0xC0];
    UtlVec_vm<Entry24_vm, 2> m_vec; // +0xC0
};

struct Holder_4bd910_vm {
    u8 pad00[0x4A0];
    void* m_pKV4A0; // +0x4A0
};

struct BuildModeDialog_vm {
    void** vtbl;
    u8 pad08[0x3C0];
    void*** m_pCtrl3C8;     // +0x3C8
    void*** m_pCtrl3D0;     // +0x3D0
    u8 pad3D8[0x20];
    void*** m_pCtrl3F8;     // +0x3F8
    u8 pad400[0x38];
    void* m_pKV438;         // +0x438
    void* m_pKV440;         // +0x440
    char m_szName[0x100];   // +0x448
};

} // namespace AgW5eVguiMem

using namespace AgW5eVguiMem;

// @decomp va=0x140511490 size=173 status=cleaned symbol=Menu__vfunc_263_vm
extern "C" DECOMP_NOINLINE void Menu__vfunc_263_vm(Menu_vm* self, s32 val) {
    UtlVecInt_vm* vec = &self->m_vec310;
    vec->AddToTail(val);

    void* mem = MemAlloc_Get()->AllocImpl(0x280);
    void* obj = mem ? Ctor_14050BF30(mem, self) : nullptr;
    PushVecPtr_1401E97E0(&self->m_vec330, &obj);
}

// @decomp va=0x1405113d0 size=179 status=cleaned symbol=Menu__vfunc_262_vm
extern "C" DECOMP_NOINLINE void Menu__vfunc_262_vm(Menu_vm* self) {
    s32 val = self->m_nItemCount2BC - 1;
    UtlVecInt_vm* vec = &self->m_vec310;
    vec->AddToTail(val);

    void* mem = MemAlloc_Get()->AllocImpl(0x280);
    void* obj = mem ? Ctor_14050BF30(mem, self) : nullptr;
    PushVecPtr_1401E97E0(&self->m_vec330, &obj);
}

// @decomp va=0x1404bac00 size=361 status=cleaned symbol=MenuBar__vfunc_239_vm
extern "C" DECOMP_NOINLINE void MenuBar__vfunc_239_vm(MenuBar_vm* self, void*** menu) {
    using Fn = void (__fastcall*)(void*, void*);
    reinterpret_cast<Fn>(menu[0][0x188 / 8])(menu, self);
    reinterpret_cast<Fn>(menu[0][0x1B0 / 8])(menu, self);
    void* p = menu;
    self->m_menus.AddToTail(p);
}

// @decomp va=0x1404d1be0 size=372 status=cleaned symbol=shared_vfunc_4d1be0_vm
extern "C" DECOMP_NOINLINE void shared_vfunc_4d1be0_vm(Holder_4d1be0_vm* self, UtlVec_vm<void*, 4>* out) {
    out->m_Size = 0;
    s64 count = self->m_pData->m_nCount;
    for (s64 i = 0; i < count; ++i) {
        out->AddToTail(self->m_pData->m_pItems[i]);
    }
}

// @decomp va=0x140508890 size=376 status=cleaned symbol=CVGuiTree__vfunc_263_vm
extern "C" DECOMP_NOINLINE void CVGuiTree__vfunc_263_vm(Tree_508890_vm* self, UtlVec_vm<void*, 4>* out) {
    out->m_Size = 0;
    s64 count = self->m_nKidCount;
    for (s64 i = 0; i < count; ++i) {
        TreeChild_508890_vm* kid = self->m_pKids[i];
        out->AddToTail(kid->m_pVal288);
    }
}

// @decomp va=0x140496ca0 size=394 status=cleaned symbol=Holder_496ca0_Add_vm
extern "C" DECOMP_NOINLINE void Holder_496ca0_Add_vm(Holder_496ca0_vm* self, void* p08, void* p00) {
    s32 idx = self->m_vec.AddUninitialized();
    self->m_vec.m_Memory.m_pMemory[idx].m_nFlags10 = 0;
    self->m_vec.m_Memory.m_pMemory[idx].m_pVal00 = p00;
    self->m_vec.m_Memory.m_pMemory[idx].m_pVal08 = p08;
    self->m_vec.m_Memory.m_pMemory[idx].m_bFlag16 = 0;
}

// @decomp va=0x1404bd910 size=108 status=cleaned symbol=Holder_SetKV4A0_vm
extern "C" DECOMP_NOINLINE void Holder_SetKV4A0_vm(Holder_4bd910_vm* self, void* kv) {
    if (self->m_pKV4A0) {
        DeleteKV_vm(self->m_pKV4A0);
        self->m_pKV4A0 = nullptr;
    }
    if (kv) {
        self->m_pKV4A0 = KV_MakeCopy_140475760(kv);
    }
}

// @decomp va=0x140495160 size=138 status=cleaned symbol=BuildModeDialog__vfunc_316_vm
extern "C" DECOMP_NOINLINE void BuildModeDialog__vfunc_316_vm(BuildModeDialog_vm* self) {
    if (self->m_pKV440) {
        DeleteKV_vm(self->m_pKV440);
        self->m_pKV440 = nullptr;
    }
    using GetKVFn = void* (__fastcall*)(void*);
    using GetStrFn = const char* (__fastcall*)(void*);
    self->m_pKV440 = reinterpret_cast<GetKVFn>(self->vtbl[0x9A8 / 8])(self);
    const char* name = reinterpret_cast<GetStrFn>(self->m_pCtrl3C8[0][0xC8 / 8])(self->m_pCtrl3C8);
    char* dst = self->m_szName;
    strncpy(dst, name, 0xFF);
    dst[0xFE] = '\0';
}
} // namespace ag_u0

// --- Merged from vgui_ops_ltcg_14.cpp ---
namespace ag_u1 {
// VGUI BuildGroup, FrameSystemButton, layout snap, Win32 surface texture,
// tab control, drag-and-drop filter, message dispatch, and clipboard helpers.


typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef int32_t s32;
typedef int64_t s64;
typedef uint64_t u64;

extern "C" {
    __declspec(dllimport) void* __stdcall GetDesktopWindow();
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
    extern VirtualObj* g_PanelHandles_14D40B3C0;
    extern VirtualObj* g_pVGuiInput_14D40B3B8;
    extern VirtualObj* g_pVGuiPanel_14D40B358;
    extern VirtualObj* g_Localize_14D40B388;
    u8 g_surfaceTexBuf_w5f[0x100];
    extern KeySymTable g_keySyms_141F105C0;
    const char g_empty_w5f[] = "";

    void BaseButton_OnCursorMoved_1404C6FD0(void* p, s32 x, s32 y);
    void* Win32Surf_CreateTex_140532B60(void* buf, const void* rgba, s32 w, s32 h, s32 fmt, s32 a, s32 b);
    void Win32Surf_BindTex_impl_531600_w5f(void* slot, void* tex, u16 b);
    bool DragAccept_14051D8A0(u8* self, VirtualObj* target);
    s32 StrICmp_140466D30(const char* a, const char* b);
    void KV_SetString_1404750F0(KeyValues* kv, const char* key, const char* val);
    bool BaseOnMsg_1404CDCA0(LabelHolder* self, KeyValues* kv);
    void MemMove_14119E100(void* dst, const void* src, size_t n);
    void FrameSysBtn_Toggle_1404BBBC0(void* btn);
    KeyValues* KV_FindKey_1404744E0(KeyValues* kv, const char* name, bool create);
    KeyValues* KV_Copy_140475760(KeyValues* kv);
    void KV_FreeTree_140473210(KeyValues* kv);
    void Panel_Unlink_140480F00(PanelTree* t, u16 parent, u16 child);
}

static FORCEINLINE void** VT(void* p) {
    return *reinterpret_cast<void***>(p);
}

static FORCEINLINE void PanelGetSize_w5f(void* panel, s32& w, s32& h) {
    VirtualObj* ip = g_pVGuiPanel_14D40B358;
    void** ipv = ip->vtbl;
    u64 vp = reinterpret_cast<u64 (*)(void*)>(VT(panel)[0])(panel);
    reinterpret_cast<void (*)(void*, u64, s32&, s32&)>(ipv[0x60 / 8])(ip, vp, w, h);
}

static FORCEINLINE void PanelGetPos_w5f(void* panel, s32& x, s32& y) {
    VirtualObj* ip = g_pVGuiPanel_14D40B358;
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
    reinterpret_cast<void (*)(void*, s32&, s32&)>(g_pVGuiInput_14D40B3B8->vtbl[0x40 / 8])(g_pVGuiInput_14D40B3B8, mx, my);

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
    BaseButton_OnCursorMoved_1404C6FD0(self, x, y);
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

    VirtualObj* ip = g_pVGuiPanel_14D40B358;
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
    void* tex = Win32Surf_CreateTex_140532B60(g_surfaceTexBuf_w5f, rgba, w, h, fmt, a, b);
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
        VirtualObj* inp = g_PanelHandles_14D40B3C0;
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
    return DragAccept_14051D8A0(self, target);
}

// @decomp va=0x1404ac490 size=175 status=cleaned symbol=shared_vfunc_4ac490_w5f
extern "C" DECOMP_NOINLINE bool shared_vfunc_4ac490_w5f(LabelHolder* self, KeyValues* kv) {
    const char* name = kv ? g_keySyms_141F105C0.GetString((static_cast<s32>(kv->m_iKeyNameHi) << 8) | kv->m_iKeyNameLo) : g_empty_w5f;
    if (StrICmp_140466D30(name, "GetText") == 0) {
        char buf[0x200];
        reinterpret_cast<void (*)(VirtualObj*, char*, s32)>(self->m_pText->vtbl[0x110 / 8])(self->m_pText, buf, 0xFF);
        KV_SetString_1404750F0(kv, "text", buf);
        return true;
    }
    return BaseOnMsg_1404CDCA0(self, kv);
}

// @decomp va=0x140511ee0 size=184 status=cleaned symbol=CSystem__GetClipboardText_w5f
extern "C" DECOMP_NOINLINE s64 CSystem__GetClipboardText_w5f(void*, s64 offset, char* out, s64 outLen) {
    s64 copied = 0;
    if (out && outLen > 0 && OpenClipboard(GetDesktopWindow())) {
        void* hData = GetClipboardData(13);
        if (hData) {
            s64 avail = static_cast<s64>(GlobalSize(hData)) - offset;
            if (avail > 0) {
                copied = (outLen < avail) ? outLen : avail;
                char* ptr = static_cast<char*>(GlobalLock(hData));
                if (ptr) {
                    MemMove_14119E100(out, ptr + offset, copied);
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
                VirtualObj* ip = g_pVGuiPanel_14D40B358;
                void** iv = ip->vtbl;
                u64 mod = reinterpret_cast<u64 (*)(u8*)>(VT(self)[0x100 / 8])(self);
                void* p = reinterpret_cast<void* (*)(VirtualObj*, void*, u64)>(iv[0x270 / 8])(ip, msg, mod);
                void** arr = *reinterpret_cast<void***>(self + 0x280);
                if (p == arr[j] && j != i) {
                    FrameSysBtn_Toggle_1404BBBC0(arr[i]);
                    FrameSysBtn_Toggle_1404BBBC0(p);
                }
            }
        }
    }
}

// @decomp va=0x1404c8870 size=374 status=cleaned symbol=shared_vfunc_4c8870_w5f
extern "C" DECOMP_NOINLINE void shared_vfunc_4c8870_w5f(u8* self, KeyValues* kv) {
    if (!(self[0x108] & 4)) {
        KeyValues* pk = KV_FindKey_1404744E0(kv, "panel", true);
        if (pk) {
            pk->m_pValue = self;
            pk->m_iDataType = 4;
        }
        s32 i = *reinterpret_cast<s32*>(self + 0xB8) - 1;
        for (; i > 0; --i) {
            u64 target = reinterpret_cast<u64 (*)(VirtualObj*, u64)>(g_PanelHandles_14D40B3C0->vtbl[0x98 / 8])(g_PanelHandles_14D40B3C0, (*reinterpret_cast<u64**>(self + 0xA0))[i]);
            if (target) {
                VirtualObj* ip = g_PanelHandles_14D40B3C0;
                void** iv = ip->vtbl;
                u64 vp = reinterpret_cast<u64 (*)(u8*)>(VT(self)[0])(self);
                reinterpret_cast<void (*)(VirtualObj*, u64, KeyValues*, u64, float)>(iv[0xB8 / 8])(ip, target, KV_Copy_140475760(kv), vp, 0.0f);
            }
        }
        if (i == 0) {
            u64 target = reinterpret_cast<u64 (*)(VirtualObj*, u64)>(g_PanelHandles_14D40B3C0->vtbl[0x98 / 8])(g_PanelHandles_14D40B3C0, (*reinterpret_cast<u64**>(self + 0xA0))[0]);
            if (target) {
                VirtualObj* ip = g_PanelHandles_14D40B3C0;
                void** iv = ip->vtbl;
                u64 vp = reinterpret_cast<u64 (*)(u8*)>(VT(self)[0])(self);
                reinterpret_cast<void (*)(VirtualObj*, u64, KeyValues*, u64, float)>(iv[0xB8 / 8])(ip, target, kv, vp, 0.0f);
                return;
            }
        }
    }
    if (kv) {
        KV_FreeTree_140473210(kv);
        g_keySyms_141F105C0.FreeKV(kv);
    }
}

// @decomp va=0x140481700 size=242 status=cleaned symbol=PanelTree_InsertChild_481700_w5f
extern "C" DECOMP_NOINLINE void PanelTree_InsertChild_481700_w5f(PanelTree* self, u16 parent, u16 before, u16 child) {
    Panel_Unlink_140480F00(self, parent, child);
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
        s32 idx = reinterpret_cast<s32 (*)(VirtualObj*, const char*)>(g_Localize_14D40B388->vtbl[0x78 / 8])(g_Localize_14D40B388, text + 1);
        if (idx != -1) {
            return reinterpret_cast<const wchar_t* (*)(VirtualObj*, s32)>(g_Localize_14D40B388->vtbl[0xA8 / 8])(g_Localize_14D40B388, idx);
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
} // namespace ag_u1

// --- Merged from vgui_ops_ltcg_15.cpp ---
namespace ag_u2 {
// Wave 5F VGUI LTCG batch 2: exact byte-for-byte matches (<= 399 B).


typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef int32_t s32;
typedef int64_t s64;
typedef uint64_t u64;

namespace AgW5fVguiLtcg2 {

struct Color {
    u8 r, g, b, a;
};

struct VirtualObj {
    void** vtbl;
};

struct TreeNode {
    u16 left;
    u16 right;
};

struct Tree16 {
    bool (*cmp)(const void*, const void*);
    u8* base;
    u8 pad10[0x10];
    u16 root;
    u8 pad22[0x0E];
    u8 flag30;
    u8 pad31;
    u16 len32;
    u32 pad34;
    const char* key38;
};

struct CFontObj {
    u8 pad00[0x10];
    u16 m_Name;
    u16 m_iTall;
    u16 m_iWeight;
    u16 m_iFlags;
    u16 pad18;
    u16 m_iBlur;
};

struct UtlVecPtrVL2 {
    void** m_pMemory;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;
    s32 m_Size;
    FORCEINLINE s32 Find(void* e) const {
        for (s32 i = 0; i < m_Size; ++i) {
            if (m_pMemory[i] == e) {
                return i;
            }
        }
        return -1;
    }
    FORCEINLINE void Remove(s32 elem) {
        s64 num = static_cast<s64>(m_Size - elem - 1);
        if (num > 0) {
            memmove(&m_pMemory[elem], &m_pMemory[elem + 1], static_cast<size_t>(num) * sizeof(void*));
        }
        m_Size--;
    }
    FORCEINLINE void FindAndRemove(void* e) {
        s32 i = Find(e);
        if (i != -1) {
            Remove(i);
        }
    }
};

struct IKeyValuesSystemVL2 {
    void** vtbl;
    void* AllocKeyValuesMemory(s32 size) {
        return reinterpret_cast<void* (*)(IKeyValuesSystemVL2*, s32)>(vtbl[0x08 / 8])(this, size);
    }
    void FreeKeyValuesMemory(void* p) {
        reinterpret_cast<void (*)(IKeyValuesSystemVL2*, void*)>(vtbl[0x10 / 8])(this, p);
    }
    s32 GetSymbolForString(s32* pHash, const char* name, bool bCreate) {
        return reinterpret_cast<s32 (*)(IKeyValuesSystemVL2*, s32*, const char*, bool)>(vtbl[0x50 / 8])(
            this, pHash, name, bCreate);
    }
};

extern "C" {
    extern IKeyValuesSystemVL2 g_KeyValuesSystem_141F105C0;
    extern VirtualObj g_VGuiMsg_1641E5740;
    extern VirtualObj* g_pVGuiInput_14D40B3B8;
    extern VirtualObj* g_pVGuiPanel_14D40B358;
    extern VirtualObj* g_MaterialSurface_14D410958;
    extern VirtualObj* g_Surface_14D40B3B0;
    extern void* g_pSymTable_14D40E7D0;
    extern void* g_vtable_BuildModeDialog_14136F5F0;
    extern UtlVecPtrVL2 g_BuildModeDialogs_1641E4F70;

    u16 Hash_140472550(const char*);
    u16 Hash_140472500(const char*);
    bool Sym_Cmp_14047FF00(Tree16*, const s32*, const s32*);
    TreeNode* Sym_Node_140481FC0(Tree16*, u16);
    void SymTable_Init_14047FDC0();
    const char* SymbolString_14033D690(void* tbl, const u16* sym);
    s32 V_stricmp_140466D30(const char* a, const char* b);
    void Panel_PostActionSignal_1404C4FB0(void* self, void* kv);
    void Base_OnKeyCodePressed_1404C76A0(void* self, s32 code);
    void KeyValues_DeleteThis_140473210(void* kv);
    void Base_Dtor_1404A4CD0(void* self);
    void FreeMem_14117FCF0(void* p, size_t sz);
    void* KeyValues_CtorStr_140472DC0(void* mem, const char* name, const char* key, const char* val);
    void Input_OnCursorMoved_14051D3C0(void* self, s32 x, s32 y);
    bool Input_14051D8A0(void* self, void* target);
    void Bitmap_Load_14052A150(void* self);
}

static FORCEINLINE void KV_Free_vl2(void* kv) {
    if (kv) {
        KeyValues_DeleteThis_140473210(kv);
        g_KeyValuesSystem_141F105C0.FreeKeyValuesMemory(kv);
    }
}

struct KeyValuesVL2 {
    u32 m_iKeyName;
    u32 pad04;
    void* m_sValue;
    void* m_wsValue;
    union {
        s32 m_iValue;
        void* m_pPeer;
    };
    u64 pad20;
    u8 m_iDataType;
    u8 m_bHasEscapeSequences;
    int16_t m_iKeyNameCaseSensitive2;
    u32 pad2C;
    void* m_pSub;
    void* m_pNext;
    void* m_pChain;
    u64 pad48;

    FORCEINLINE KeyValuesVL2(const char* name) {
        m_iKeyName &= 0xFF000000u;
        reinterpret_cast<u8*>(&m_iKeyName)[3] = 0;
        *reinterpret_cast<u32*>(&m_iDataType) = 0;
        m_pNext = nullptr;
        m_pSub = nullptr;
        m_pChain = nullptr;
        m_sValue = nullptr;
        m_wsValue = nullptr;
        m_pPeer = nullptr;
        s32 hash = -1;
        s32 sym = g_KeyValuesSystem_141F105C0.GetSymbolForString(&hash, name, true);
        m_iKeyName = (m_iKeyName & 0xFF000000u) | static_cast<u32>(hash & 0x00FFFFFF);
        reinterpret_cast<u8*>(&m_iKeyName)[3] = static_cast<u8>(sym);
        m_iKeyNameCaseSensitive2 = static_cast<int16_t>(sym >> 8);
    }

    FORCEINLINE static void* operator new(size_t sz) {
        return g_KeyValuesSystem_141F105C0.AllocKeyValuesMemory(static_cast<s32>(sz));
    }
};

struct RadioBtnVL2 {
    u8 pad00[0x320];
    u16 padBits : 6;
    u16 m_bDefault : 1;
    u16 padBits2 : 9;
    u8 pad322[0x06];
    void* m_pCmdKv;
    u8 pad330[0x46];
    u8 m_bHasSel;
    u8 pad377[0x111];
    s32 m_nSubTab;

    FORCEINLINE bool IsDefault() const { return m_bDefault; }
};

extern "C" {
    void FrameSysBtn_1404BBBC0(void* btn);
    void Shared_GetSettings_1404ACF90(void* self, void* kv);
    const char* KV_GetString_140474AE0(void* kv, const char* name, const char* def);
    KeyValuesVL2* FindKeyVL_1404744E0(KeyValuesVL2* kv, const char* name, bool create);
    void KV_SetStringVal_140474FD0(KeyValuesVL2* kv, const char* val);
}

static FORCEINLINE void KV_SetInt_vl2(KeyValuesVL2* kv, const char* name, s32 v) {
    KeyValuesVL2* k = FindKeyVL_1404744E0(kv, name, true);
    if (k) {
        k->m_iValue = v;
        k->m_iDataType = 2;
    }
}

static FORCEINLINE void** VT(void* p) {
    return *reinterpret_cast<void***>(p);
}

static FORCEINLINE u16 Tree16_Find_vl2(Tree16* self, const s32& key) {
    u16 invalid = 0xFFFF;
    u16 cur = self->root;
    while (cur != invalid) {
        const s32* elem = reinterpret_cast<const s32*>(self->base + static_cast<size_t>(cur) * 0x0C + 8);
        if (Sym_Cmp_14047FF00(self, &key, elem)) {
            cur = Sym_Node_140481FC0(self, cur)->left;
        } else if (Sym_Cmp_14047FF00(self, elem, &key)) {
            cur = Sym_Node_140481FC0(self, cur)->right;
        } else {
            break;
        }
    }
    return cur;
}

static FORCEINLINE s32 NormalizeFontFlags_vl2(s32 flags, s32 weight) {
    s32 out = 0;
    if (flags & 0x0001) out |= 0x02;
    if (flags & 0x0002) out |= 0x04;
    if (weight >= 500)  out |= 0x08;
    if (flags & 0x0010) out |= 0x10;
    if (flags & 0x0200) out |= 0x20;
    if (flags & 0x2000) out |= 0x40;
    if (flags & 0x0080) out |= 0x80;
    return out;
}

} // namespace AgW5fVguiLtcg2

using namespace AgW5fVguiLtcg2;

// @decomp va=0x140480190 size=238 status=cleaned symbol=sub_140480190_w5f
extern "C" DECOMP_NOINLINE u16* sub_140480190_w5f(Tree16* self, u16* out, const char* str) {
    if (!str) {
        *out = 0xFFFF;
        return out;
    }
    self->key38 = str;
    if (self->flag30) {
        self->len32 = Hash_140472550(str);
    } else {
        self->len32 = Hash_140472500(str);
    }
    s32 dummy = -1;
    *out = Tree16_Find_vl2(self, dummy);
    self->key38 = nullptr;
    self->len32 = 0;
    return out;
}

// @decomp va=0x1404841c0 size=303 status=cleaned symbol=AnimatingImagePanel__vfunc_134_w5f
extern "C" DECOMP_NOINLINE void AnimatingImagePanel__vfunc_134_w5f(u8* self) {
    s32 frame = *reinterpret_cast<s32*>(self + 0x27C);
    if (frame < 0 || frame >= *reinterpret_cast<s32*>(self + 0x2A0)) {
        return;
    }
    void* img = (*reinterpret_cast<void***>(self + 0x288))[frame];
    if (!img) {
        return;
    }
    reinterpret_cast<void (*)(void*, s32, s32, s32, s32)>(g_Surface_14D40B3B0->vtbl[0x70 / 8])(
        g_Surface_14D40B3B0, 255, 255, 255, 255);
    reinterpret_cast<void (*)(void*, s32, s32)>(VT(img)[0x08 / 8])(img, 0, 0);
    if (self[0x2B2]) {
        s32 ow, oh;
        reinterpret_cast<void (*)(void*, s32&, s32&)>(VT(img)[0x18 / 8])(img, ow, oh);
        VirtualObj* ip = g_pVGuiPanel_14D40B358;
        void** ipv = ip->vtbl;
        u64 vp = reinterpret_cast<u64 (*)(void*)>(VT(self)[0])(self);
        s32 pw, ph;
        reinterpret_cast<void (*)(void*, u64, s32&, s32&)>(ipv[0x60 / 8])(ip, vp, pw, ph);
        reinterpret_cast<void (*)(void*, s32, s32)>(VT(img)[0x20 / 8])(img, pw, ph);
        Color white = { 255, 255, 255, 255 };
        reinterpret_cast<void (*)(void*, Color)>(VT(img)[0x28 / 8])(img, white);
        reinterpret_cast<void (*)(void*)>(VT(img)[0])(img);
        reinterpret_cast<void (*)(void*, s32, s32)>(VT(img)[0x20 / 8])(img, ow, oh);
    } else {
        reinterpret_cast<void (*)(void*)>(VT(img)[0])(img);
    }
}

// @decomp va=0x1405351e0 size=349 status=cleaned symbol=CFont__IsEqualTo_w5f
extern "C" DECOMP_NOINLINE bool CFont__IsEqualTo_w5f(
    CFontObj* self, const char* name, s32 tall, s32 weight, s32 blur, s32 scanlines, s32 flags) {
    (void)scanlines;
    s32 reqFlags = NormalizeFontFlags_vl2(flags, weight);
    s32 myFlags = NormalizeFontFlags_vl2(self->m_iFlags, self->m_iWeight);
    u16 sym = self->m_Name;
    SymTable_Init_14047FDC0();
    const char* myName = SymbolString_14033D690(g_pSymTable_14D40E7D0, &sym);
    return (V_stricmp_140466D30(name, myName) == 0 &&
            self->m_iTall == tall &&
            self->m_iBlur == blur &&
            myFlags == reqFlags);
}

// @decomp va=0x1404ae580 size=330 status=cleaned symbol=ColumnButton__vfunc_110_w5f
extern "C" DECOMP_NOINLINE void ColumnButton__vfunc_110_w5f(u8* self, s32 code) {
    if (!reinterpret_cast<bool (*)(void*)>(VT(self)[0x1F8 / 8])(self)) {
        return;
    }
    if (code == 0x6D) {
        Panel_PostActionSignal_1404C4FB0(self, new KeyValuesVL2("OpenColumnChoiceMenu"));
        return;
    }
    if (!reinterpret_cast<bool (*)(void*, s32)>(VT(self)[0x950 / 8])(self, code)) {
        return;
    }
    if (!reinterpret_cast<bool (*)(void*)>(VT(self)[0x930 / 8])(self)) {
        return;
    }
    reinterpret_cast<void (*)(void*, bool)>(VT(self)[0x8F0 / 8])(self, true);
    reinterpret_cast<void (*)(void*)>(VT(self)[0x28 / 8])(self);
    VirtualObj* inp = g_pVGuiInput_14D40B3B8;
    void** inv = inp->vtbl;
    u64 vp = reinterpret_cast<u64 (*)(void*)>(VT(self)[0])(self);
    reinterpret_cast<void (*)(void*, u64)>(inv[0x10 / 8])(inp, vp);
}

// @decomp va=0x14049ea60 size=339 status=cleaned symbol=shared_vfunc_49ea60_w5f
extern "C" DECOMP_NOINLINE void shared_vfunc_49ea60_w5f(u8* self, s32 code) {
    if (code == 0x40) {
        void* helper = reinterpret_cast<void* (*)(void*)>(VT(self)[0x818 / 8])(self);
        void* target = reinterpret_cast<void* (*)(void*)>(VT(helper)[0x20 / 8])(helper);
        if (target &&
            reinterpret_cast<bool (*)(void*, void*)>(g_pVGuiPanel_14D40B358->vtbl[0xF8 / 8])(g_pVGuiPanel_14D40B358, target) &&
            reinterpret_cast<bool (*)(void*, void*)>(g_pVGuiPanel_14D40B358->vtbl[0x278 / 8])(g_pVGuiPanel_14D40B358, target) &&
            !(self[0x108] & 8)) {
            KeyValuesVL2* kv = new KeyValuesVL2("Hotkey");
            reinterpret_cast<void (*)(void*, void*, KeyValuesVL2*, float)>(VT(self)[0x160 / 8])(
                self, target, kv, 0.0f);
            return;
        }
        Base_OnKeyCodePressed_1404C76A0(self, 0x40);
        return;
    }
    Base_OnKeyCodePressed_1404C76A0(self, code);
}

// @decomp va=0x140490fb0 size=327 status=cleaned symbol=BuildModeDialog__vfunc_37_w5f
extern "C" DECOMP_NOINLINE void* BuildModeDialog__vfunc_37_w5f(u8* self, u32 flags) {
    *reinterpret_cast<void**>(self) = &g_vtable_BuildModeDialog_14136F5F0;
    g_BuildModeDialogs_1641E4F70.FindAndRemove(self);
    u8* sub = *reinterpret_cast<u8**>(self + 0x3F0);
    void* kv = *reinterpret_cast<void**>(sub + 0x20);
    if (kv) {
        KV_Free_vl2(kv);
        sub = *reinterpret_cast<u8**>(self + 0x3F0);
    }
    void* p28 = *reinterpret_cast<void**>(sub + 0x28);
    reinterpret_cast<void (*)(void*)>(VT(p28)[0x798 / 8])(p28);
    KV_Free_vl2(*reinterpret_cast<void**>(self + 0x438));
    KV_Free_vl2(*reinterpret_cast<void**>(self + 0x440));
    Base_Dtor_1404A4CD0(self);
    if (flags & 1) {
        FreeMem_14117FCF0(self, 0x578);
    }
    return self;
}

// @decomp va=0x14051faf0 size=345 status=cleaned symbol=CInputWin32__vfunc_87_w5f
extern "C" DECOMP_NOINLINE bool CInputWin32__vfunc_87_w5f(u8* self, const char* cmd) {
    void* mem = g_KeyValuesSystem_141F105C0.AllocKeyValuesMemory(0x50);
    void* kv = mem ? KeyValues_CtorStr_140472DC0(mem, "CommandEvent", "command", cmd) : nullptr;
    s32 idx = *reinterpret_cast<s32*>(self + 0x940);
    u8* ctx = (idx == -1) ? (self + 0x368) : (*reinterpret_cast<u8**>(self + 0x948) + static_cast<s64>(idx) * 0x5E0);
    Input_OnCursorMoved_14051D3C0(self, *reinterpret_cast<s32*>(ctx + 0x538), *reinterpret_cast<s32*>(ctx + 0x53C));
    void* target = *reinterpret_cast<void**>(ctx + 0x510);
    reinterpret_cast<void (*)(void*, void*, void*, u64, float)>(g_VGuiMsg_1641E5740.vtbl[0xB8 / 8])(
        &g_VGuiMsg_1641E5740, target, kv, 0, 0.0f);
    void* focus = *reinterpret_cast<void**>(ctx + 0x510);
    if (focus) {
        s32 idx2 = *reinterpret_cast<s32*>(self + 0x940);
        u8* ctx2 = (idx2 == -1) ? (self + 0x368) : (*reinterpret_cast<u8**>(self + 0x948) + static_cast<s64>(idx2) * 0x5E0);
        void* cap = *reinterpret_cast<void**>(ctx2 + 0x530);
        if (cap && !reinterpret_cast<bool (*)(void*, void*)>(VT(focus)[0x180 / 8])(focus, cap)) {
            goto done;
        }
        if (!Input_14051D8A0(self, focus)) {
            goto done;
        }
    }
    reinterpret_cast<void (*)(void*, void*)>(g_MaterialSurface_14D410958->vtbl[0x2A0 / 8])(
        g_MaterialSurface_14D410958, *reinterpret_cast<void**>(ctx + 0x510));
done:
    reinterpret_cast<void (*)(void*)>(g_VGuiMsg_1641E5740.vtbl[0xC0 / 8])(&g_VGuiMsg_1641E5740);
    return true;
}

// @decomp va=0x14052a000 size=326 status=cleaned symbol=Bitmap__vfunc_12_w5f
extern "C" DECOMP_NOINLINE void Bitmap__vfunc_12_w5f(u8* self, float dx, float dy) {
    if (!self[0x0D]) {
        return;
    }
    if (*reinterpret_cast<s32*>(self + 0x08) == -1) {
        *reinterpret_cast<s32*>(self + 0x08) = reinterpret_cast<s32 (*)(void*, bool)>(
            g_MaterialSurface_14D410958->vtbl[0x1A0 / 8])(g_MaterialSurface_14D410958, false);
    }
    if (!self[0x0C]) {
        Bitmap_Load_14052A150(self);
    }
    reinterpret_cast<void (*)(void*, s32, s32, s32, s32)>(g_MaterialSurface_14D410958->vtbl[0x70 / 8])(
        g_MaterialSurface_14D410958, self[0x20], self[0x21], self[0x22], self[0x23]);
    reinterpret_cast<void (*)(void*, s32)>(g_MaterialSurface_14D410958->vtbl[0x158 / 8])(
        g_MaterialSurface_14D410958, *reinterpret_cast<s32*>(self + 0x08));
    s32 w = *reinterpret_cast<s32*>(self + 0x28);
    if (!w) {
        reinterpret_cast<void (*)(void*, s32*, s32*)>(VT(self)[0x18 / 8])(
            self, reinterpret_cast<s32*>(self + 0x28), reinterpret_cast<s32*>(self + 0x2C));
        w = *reinterpret_cast<s32*>(self + 0x28);
    }
    float c = 1.0f;
    float s = 0.0f;
    switch (*reinterpret_cast<s32*>(self + 0x38)) {
    case 1:  c = 0.0f;  s = -1.0f; break;
    case 2:  c = 0.0f;  s = 1.0f;  break;
    case 3:  c = -1.0f; s = 0.0f;  break;
    }
    s32 x0 = *reinterpret_cast<s32*>(self + 0x18);
    s32 y0 = *reinterpret_cast<s32*>(self + 0x1C);
    s32 x1 = x0 + w;
    s32 y1 = y0 + *reinterpret_cast<s32*>(self + 0x2C);
    float rx = c * dx - s * dy;
    float ry = s * dx + c * dy;
    reinterpret_cast<void (*)(void*, s32, s32, s32, s32, float, float)>(
        g_MaterialSurface_14D410958->vtbl[0x170 / 8])(g_MaterialSurface_14D410958, x0, y0, x1, y1, rx, ry);
}

// @decomp va=0x1404bae00 size=297 status=cleaned symbol=MenuBar__vfunc_129_w5f
extern "C" DECOMP_NOINLINE void MenuBar__vfunc_129_w5f(u8* self, s32 code) {
    switch (code) {
    case 0x59:
        for (s32 i = 1; i < *reinterpret_cast<s32*>(self + 0x298); ++i) {
            void* btn = (*reinterpret_cast<void***>(self + 0x280))[i];
            if (reinterpret_cast<bool (*)(void*)>(VT(btn)[0x8D8 / 8])(btn)) {
                FrameSysBtn_1404BBBC0((*reinterpret_cast<void***>(self + 0x280))[i]);
                FrameSysBtn_1404BBBC0((*reinterpret_cast<void***>(self + 0x280))[i - 1]);
                break;
            }
        }
        break;
    case 0x5B:
        for (s32 i = 0; i < *reinterpret_cast<s32*>(self + 0x298) - 1; ++i) {
            void* btn = (*reinterpret_cast<void***>(self + 0x280))[i];
            if (reinterpret_cast<bool (*)(void*)>(VT(btn)[0x8D8 / 8])(btn)) {
                FrameSysBtn_1404BBBC0((*reinterpret_cast<void***>(self + 0x280))[i]);
                FrameSysBtn_1404BBBC0((*reinterpret_cast<void***>(self + 0x280))[i + 1]);
                break;
            }
        }
        break;
    }
}

// @decomp va=0x1404d9730 size=288 status=cleaned symbol=RadioButton__vfunc_96_w5f
extern "C" DECOMP_NOINLINE void RadioButton__vfunc_96_w5f(u8* self, KeyValuesVL2* out) {
    Shared_GetSettings_1404ACF90(self, out);
    void* cmdKv = *reinterpret_cast<void**>(self + 0x328);
    if (cmdKv) {
        const char* cmd = KV_GetString_140474AE0(cmdKv, "command", "");
        KeyValuesVL2* k = FindKeyVL_1404744E0(out, "command", true);
        if (k) {
            KV_SetStringVal_140474FD0(k, cmd);
        }
    }
    KV_SetInt_vl2(out, "default", reinterpret_cast<RadioBtnVL2*>(self)->IsDefault());
    if (self[0x376]) {
        KV_SetInt_vl2(out, "selected", reinterpret_cast<bool (*)(void*)>(VT(self)[0x8F8 / 8])(self));
    }
    KV_SetInt_vl2(out, "SubTabPosition", *reinterpret_cast<s32*>(self + 0x488));
    KV_SetInt_vl2(out, "TabPosition", reinterpret_cast<s32 (*)(void*)>(VT(self)[0xA20 / 8])(self));
}
} // namespace ag_u2

// --- Merged from vgui_ops_ltcg_16.cpp ---
namespace ag_u3 {
// VGUI controls, menu color propagation, list panel item flags, and message dispatch.


typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef int32_t s32;
typedef int64_t s64;
typedef uint64_t u64;

namespace AgW5gVguiLtcg {

struct Color {
    u8 r, g, b, a;
};

struct VirtualObj {
    void** vtbl;
};

struct IKeyValuesSystem {
    void** vtbl;
    void FreeKeyValuesMemory(void* p) {
        reinterpret_cast<void (*)(IKeyValuesSystem*, void*)>(vtbl[0x10 / 8])(this, p);
    }
};

struct ListSlot {
    u8* data;
    s32 prev;
    s32 next;
}; // 0x10

struct KeyValues {
    u8 pad00[0x18];
    s32 m_iValue;
    u8 pad1C[0x0C];
    u8 m_iDataType;
};

struct MsgEntry {
    u8 pad00[0x08];
    void* fn;
    s32 msg;
    s32 sub;
}; // 0x18

struct MsgMap {
    u8 pad00[0x28];
    MsgMap* base;
    u8 pad30[0x20];
    MsgEntry* entries;
    u8 pad58[0x10];
    s32 count;
};

extern "C" {
    extern void* g_convarUnset_141F0A3A0;
    extern void* g_pSymTable_14D40E7D0;
    extern VirtualObj* g_pVGuiPanel_14D40B358;
    extern IKeyValuesSystem g_KeySymbols_141F105C0;

    u8* Find_4bf040_impl_w5g(s32 id);
    void SymTable_Init_14047FDC0();
    const char* SymTable_String_14033D690(void* tbl, const u16* sym);
    KeyValues* KeyValues_FindKey_1404744E0(void* kv, const char* name, bool bCreate);
    void KeyValues_Dtor_140473210(void* kv);
    void RichText_Grow_1401E9C50(void* vec, s64 count);
    void* Panel_FindHandler_1404C5F10(u8* self, void* fn);
}

static DECOMP_NOINLINE u8* Find_4bf040_w5g(void* /*self*/, s32 id) {
    return Find_4bf040_impl_w5g(id);
}

extern "C" __declspec(dllexport) void _keep_ag_w5g_vgui_ltcg() {
    Find_4bf040_w5g(nullptr, 0);
}

static FORCEINLINE void** VT(void* p) {
    return *reinterpret_cast<void***>(p);
}

static FORCEINLINE bool IsValidIdx_w5g(u8* self, s32 idx, u32 maxOff, u32 highOff, u32 memOff) {
    if (static_cast<u32>(idx) >= *reinterpret_cast<u32*>(self + maxOff) ||
        idx > *reinterpret_cast<s32*>(self + highOff)) {
        return false;
    }
    ListSlot* mem = *reinterpret_cast<ListSlot**>(self + memOff);
    return mem[idx].prev != idx || mem[idx].next == idx;
}

} // namespace AgW5gVguiLtcg

using namespace AgW5gVguiLtcg;

// @decomp va=0x14049e0b0 size=72 status=cleaned symbol=CvarToggleCheckButton__vfunc_325_w5g
extern "C" DECOMP_NOINLINE void CvarToggleCheckButton__vfunc_325_w5g(u8* self) {
    if (*reinterpret_cast<void**>(self + 0x498) != &g_convarUnset_141F0A3A0) {
        bool selected = reinterpret_cast<bool (*)(void*)>(VT(self)[0x8F8 / 8])(self);
        self[0x4A8] = selected;
        VirtualObj* cv = *reinterpret_cast<VirtualObj**>(self + 0x498);
        reinterpret_cast<void (*)(void*, s32)>(VT(cv)[0x08 / 8])(cv, selected ? 1 : 0);
    }
}

// @decomp va=0x1404b5420 size=96 status=cleaned symbol=ListPanel__vfunc_279_w5g
extern "C" DECOMP_NOINLINE void ListPanel__vfunc_279_w5g(u8* self, s32 idx, bool disabled) {
    if (!IsValidIdx_w5g(self, idx, 0x300, 0x324, 0x2F8)) {
        return;
    }
    ListSlot* mem = *reinterpret_cast<ListSlot**>(self + 0x2F8);
    void* kv = *reinterpret_cast<void**>(mem[idx].data);
    KeyValues* key = KeyValues_FindKey_1404744E0(kv, "disabled", true);
    if (key) {
        key->m_iValue = disabled ? 1 : 0;
        key->m_iDataType = 2;
    }
}

// @decomp va=0x1404c4fb0 size=162 status=cleaned symbol=Panel_PostActionSignal_4c4fb0_w5g
extern "C" DECOMP_NOINLINE void Panel_PostActionSignal_4c4fb0_w5g(u8* self, void* kv) {
    if (reinterpret_cast<void* (*)(void*)>(VT(self)[0x178 / 8])(self)) {
        VirtualObj* mgr = g_pVGuiPanel_14D40B358;
        void** mgrVt = VT(mgr);
        void* vp = reinterpret_cast<void* (*)(void*)>(VT(self)[0])(self);
        void* target = reinterpret_cast<void* (*)(void*)>(VT(self)[0x178 / 8])(self);
        reinterpret_cast<void (*)(void*, void*, void*, void*)>(mgrVt[0x1F0 / 8])(
            mgr, target, kv, vp);
    }
    if (kv) {
        KeyValues_Dtor_140473210(kv);
        g_KeySymbols_141F105C0.FreeKeyValuesMemory(kv);
    }
}

// @decomp va=0x1404c6040 size=170 status=cleaned symbol=Panel_FindHandler_4c6040_w5g
extern "C" DECOMP_NOINLINE void* Panel_FindHandler_4c6040_w5g(u8* self, s32 msg, s32 sub) {
    MsgMap* map = reinterpret_cast<MsgMap* (*)(void*)>(VT(self)[0x120 / 8])(self);
    while (map) {
        s32 count = map->count;
        for (s32 i = 0; i < count; ++i) {
            MsgEntry* e = &map->entries[i];
            if (e->msg == msg && e->sub == sub) {
                void* res = Panel_FindHandler_1404C5F10(self, e->fn);
                if (res) {
                    return res;
                }
            }
        }
        map = map->base;
    }
    return nullptr;
}

// @decomp va=0x1404c6160 size=73 status=cleaned symbol=shared_vfunc_4c6160_w5g
extern "C" DECOMP_NOINLINE const char* shared_vfunc_4c6160_w5g(u8* self) {
    s32 id = reinterpret_cast<s32 (*)(void*)>(VT(self)[0x3C0 / 8])(self);
    u8* entry = Find_4bf040_w5g(self, id);
    if (entry) {
        u16 sym = *reinterpret_cast<u16*>(entry + 4);
        SymTable_Init_14047FDC0();
        return SymTable_String_14033D690(g_pSymTable_14D40E7D0, &sym);
    }
    return "";
}

// @decomp va=0x1404c61b0 size=66 status=cleaned symbol=shared_vfunc_4c61b0_w5g
extern "C" DECOMP_NOINLINE const char* shared_vfunc_4c61b0_w5g(u8* self) {
    s32 id = reinterpret_cast<s32 (*)(void*)>(VT(self)[0x3C0 / 8])(self);
    u8* entry = Find_4bf040_w5g(self, id);
    if (entry) {
        u16 sym = *reinterpret_cast<u16*>(entry + 6);
        SymTable_Init_14047FDC0();
        return SymTable_String_14033D690(g_pSymTable_14D40E7D0, &sym);
    }
    return nullptr;
}

// @decomp va=0x1404df790 size=102 status=cleaned symbol=RichTextCommon__vfunc_299_w5g
extern "C" DECOMP_NOINLINE void RichTextCommon__vfunc_299_w5g(u8* self) {
    u8* vec = self + 0x2B0;
    *reinterpret_cast<s32*>(self + 0x2C8) = 0;
    s32 sz = *reinterpret_cast<s32*>(vec + 0x18);
    s64 need = static_cast<s64>(sz + 1) - *reinterpret_cast<s64*>(vec + 8);
    if (need > 0) {
        RichText_Grow_1401E9C50(vec, need);
    }
    *reinterpret_cast<s32*>(vec + 0x18) += 1;
    s32* data = *reinterpret_cast<s32**>(vec);
    data[0] = 999999;
    *reinterpret_cast<s32*>(self + 0x2F4) = 0;
    self[0x2F0] = 1;
}

// @decomp va=0x140510370 size=113 status=cleaned symbol=Menu__vfunc_66_w5g
extern "C" DECOMP_NOINLINE void Menu__vfunc_66_w5g(u8* self, Color col) {
    *reinterpret_cast<Color*>(self + 0xE4) = col;
    s32 i = *reinterpret_cast<s32*>(self + 0x2B0);
    while (i != -1) {
        ListSlot* mem = *reinterpret_cast<ListSlot**>(self + 0x298);
        VirtualObj* sub = *reinterpret_cast<VirtualObj**>(mem[i].data + 0x470);
        if (sub) {
            reinterpret_cast<void (*)(void*, Color)>(VT(sub)[0x210 / 8])(sub, col);
        }
        i = (*reinterpret_cast<ListSlot**>(self + 0x298))[i].next;
    }
}

// @decomp va=0x1405103f0 size=113 status=cleaned symbol=Menu__vfunc_67_w5g
extern "C" DECOMP_NOINLINE void Menu__vfunc_67_w5g(u8* self, Color col) {
    *reinterpret_cast<Color*>(self + 0xE0) = col;
    s32 i = *reinterpret_cast<s32*>(self + 0x2B0);
    while (i != -1) {
        ListSlot* mem = *reinterpret_cast<ListSlot**>(self + 0x298);
        VirtualObj* sub = *reinterpret_cast<VirtualObj**>(mem[i].data + 0x470);
        if (sub) {
            reinterpret_cast<void (*)(void*, Color)>(VT(sub)[0x218 / 8])(sub, col);
        }
        i = (*reinterpret_cast<ListSlot**>(self + 0x298))[i].next;
    }
}
} // namespace ag_u3
