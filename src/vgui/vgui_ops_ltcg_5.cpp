// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include <stdint.h>
#include <stddef.h>
#include "tier0/platform.h"
#include <new>
#include <string.h>
#include <stdarg.h>
#include <ctype.h>
#include <stdlib.h>

// --- Merged from vgui_ops_ltcg_17.cpp ---
namespace ag_u0 {
// VGUI linked-list containers, panel handle lookups, and list/menu controls.


typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef int32_t s32;
typedef int64_t s64;
typedef uint64_t u64;

namespace AgW5gVguiLtcg2 {

struct VirtualObj {
    void** vtbl;
};

struct LinkedElem {
    VirtualObj* elem;
    s32 prev;
    s32 next;
};

struct UtlLinked {
    LinkedElem* m_Mem;     // +0x00
    s32 m_AllocCount;      // +0x08
    s32 m_GrowSize;        // +0x0C
    s32 m_StartSize;       // +0x10
    s32 m_Pad;             // +0x14
    s32 m_Head;            // +0x18
    s32 m_Tail;            // +0x1C
    s32 m_Free;            // +0x20
    s32 m_Count;           // +0x24
    s32 m_Pad2;            // +0x28
    s32 m_LastAlloc;       // +0x2C
};

struct IKeyValuesSystem {
    void** vtbl;
    void FreeKeyValuesMemory(void* p) {
        reinterpret_cast<void (*)(IKeyValuesSystem*, void*)>(vtbl[0x10 / 8])(this, p);
    }
};

struct SectionedListPanelObj {
    u8 pad0[0x288];
    u64 m_hEditPanel;      // +0x288
    u8 pad1[0x28];
    UtlLinked m_Items;     // +0x2B8
    u8 pad2[0x60];
    u64 m_hAltEditPanel;   // +0x348
    s32 m_iEditItem;       // +0x350
    u8 pad3[0x1D];
    u8 m_bNeedsLayout;     // +0x371
};

struct MenuObj {
    u8 pad0[0x298];
    UtlLinked m_Items;     // +0x298
};

struct ListPanelObj {
    u8 pad0[0x408];
    u64 m_hEditPanel;      // +0x408
};

struct ListViewPanelObj {
    u8 pad0[0x288];
    UtlLinked m_Items;     // +0x288
    u8 pad1[0x20];
    s32 m_VisibleCount;    // +0x2D8
    u8 pad2[0x1C];
    s32* m_SelMem;         // +0x2F8
    u8 pad3[0x10];
    s32 m_SelCount;        // +0x310
};

struct CVGuiTreeObj {
    u8 pad0[0x280];
    UtlLinked m_Nodes;     // +0x280
    u8 pad1[0x28];
    void* m_pSelected;     // +0x2D8
};

extern "C" {
    extern VirtualObj* g_PanelHandles_14D40B3C0;
    extern VirtualObj* g_PanelInterface_14D40B358;
    extern IKeyValuesSystem g_KeyValuesSystem_vl2g;
    extern void* g_PanelMap_167F4FAF0;
    extern u64 g_hGlobalPanel_vl2g;

    s32 KV_FindKey_4748f0_w5g(void* kv, const char* name, bool create);
    void ListViewItem_Unselect_4b7c00_w5g(u8* item);
    void SectionItem_SetCol_4e6a50_w5g(u8* item, s32 col);
    void KV_Clear_473210_w5g(void* kv);
    void* KV_MakeCopy_475760_w5g(void* kv);
    bool Panel_CheckFlag_4c8360_w5g(void* self);
}

static FORCEINLINE void** VT(void* p) {
    return *reinterpret_cast<void***>(p);
}

static FORCEINLINE bool IsValidIndex(UtlLinked* list, s32 idx) {
    if (static_cast<u32>(idx) >= static_cast<u32>(list->m_AllocCount)) {
        return false;
    }
    if (idx > list->m_LastAlloc) {
        return false;
    }
    LinkedElem* e = &list->m_Mem[idx];
    return (e->prev != idx) || (e->next == idx);
}

static FORCEINLINE void PurgeList(UtlLinked* list) {
    if (list->m_LastAlloc == -1) {
        return;
    }
    s32 elem = list->m_Head;
    while (elem != -1) {
        LinkedElem* mem = list->m_Mem;
        s32 next = mem[elem].next;
        mem[elem].prev = elem;
        mem[elem].next = (next == -1) ? list->m_Free : next;
        elem = next;
    }
    if (list->m_Head != -1) {
        list->m_Free = list->m_Head;
    }
    list->m_Head = -1;
    list->m_Tail = -1;
    list->m_Count = 0;
}

static FORCEINLINE VirtualObj* HandleToPanel(u64 h) {
    if (h != 0xFFFFFFFFFFFFFFFFULL) {
        void* vp = reinterpret_cast<void* (*)(void*, u64)>(
            VT(g_PanelHandles_14D40B3C0)[0x98 / 8])(g_PanelHandles_14D40B3C0, h);
        if (vp) {
            return reinterpret_cast<VirtualObj* (*)(void*, void*, void*)>(
                VT(g_PanelInterface_14D40B358)[0x270 / 8])(g_PanelInterface_14D40B358, vp, &g_PanelMap_167F4FAF0);
        }
    }
    return nullptr;
}

} // namespace AgW5gVguiLtcg2

using namespace AgW5gVguiLtcg2;

// @decomp va=0x1404ab630 size=195 status=cleaned symbol=shared_vfunc_4ab630_w5g
extern "C" DECOMP_NOINLINE void shared_vfunc_4ab630_w5g(u8* self) {
    if (HandleToPanel(*reinterpret_cast<u64*>(self + 0x2D0)) &&
        !Panel_CheckFlag_4c8360_w5g(self)) {
        VirtualObj* p = HandleToPanel(*reinterpret_cast<u64*>(self + 0x2D0));
        reinterpret_cast<void (*)(void*, bool)>(VT(p)[0x78 / 8])(p, false);
    }
}

// @decomp va=0x1404acaf0 size=293 status=cleaned symbol=shared_vfunc_4acaf0_w5g
extern "C" DECOMP_NOINLINE void shared_vfunc_4acaf0_w5g(u8* self, void* vp, void* extra) {
    if (HandleToPanel(*reinterpret_cast<u64*>(self + 0x2D0)) &&
        vp == reinterpret_cast<void* (*)(void*)>(VT(self)[0])(self) &&
        !Panel_CheckFlag_4c8360_w5g(self)) {
        VirtualObj* p = HandleToPanel(*reinterpret_cast<u64*>(self + 0x2D0));
        reinterpret_cast<void (*)(void*, bool)>(VT(p)[0x78 / 8])(p, false);
        return;
    }
    VirtualObj* parent = reinterpret_cast<VirtualObj* (*)(void*)>(VT(self)[0x170 / 8])(self);
    if (parent) {
        reinterpret_cast<void (*)(void*, void*, void*)>(VT(parent)[0x6A0 / 8])(parent, vp, extra);
    }
}

// @decomp va=0x1404b1fd0 size=183 status=cleaned symbol=ListPanel__vfunc_273_w5g
extern "C" DECOMP_NOINLINE void* ListPanel__vfunc_273_w5g(u8* self, s32 row, s32 col) {
    void* kv = reinterpret_cast<void* (*)(void*, s32)>(VT(self)[0x818 / 8])(self, row);
    if (!kv) {
        return nullptr;
    }
    if (col < 0 || col >= *reinterpret_cast<s32*>(self + 0x2E8)) {
        return nullptr;
    }
    u8* colArr = *reinterpret_cast<u8**>(self + 0x288);
    VirtualObj* colObj = *reinterpret_cast<VirtualObj**>(
        colArr + static_cast<u64>((*reinterpret_cast<u8**>(self + 0x2D0))[col]) * 0x78);
    const char* name = reinterpret_cast<const char* (*)(void*)>(VT(colObj)[0xC0 / 8])(colObj);
    if (!name || !*name) {
        return nullptr;
    }
    if (!*reinterpret_cast<void**>(self + 0x3F8)) {
        return nullptr;
    }
    s32 idx = KV_FindKey_4748f0_w5g(kv, name, false);
    if (idx < 0 || idx >= *reinterpret_cast<s32*>(*reinterpret_cast<u8**>(self + 0x3F8) + 0x18)) {
        return nullptr;
    }
    if (idx <= 0) {
        return nullptr;
    }
    return (*reinterpret_cast<void***>(*reinterpret_cast<u8**>(self + 0x3F8)))[idx];
}

// @decomp va=0x1404b6070 size=274 status=cleaned symbol=ListPanel__vfunc_299_w5g
extern "C" DECOMP_NOINLINE void ListPanel__vfunc_299_w5g(ListPanelObj* self) {
    if (!HandleToPanel(self->m_hEditPanel)) {
        return;
    }
    VirtualObj* p = HandleToPanel(self->m_hEditPanel);
    reinterpret_cast<void (*)(void*, bool)>(VT(p)[0x130 / 8])(p, false);
    VirtualObj* p2 = HandleToPanel(self->m_hEditPanel);
    reinterpret_cast<void (*)(void*, void*)>(VT(p2)[0x188 / 8])(p2, nullptr);
    self->m_hEditPanel = 0xFFFFFFFFFFFFFFFFULL;
}

// @decomp va=0x1404b8ae0 size=217 status=cleaned symbol=ListViewPanel__vfunc_244_w5g
extern "C" DECOMP_NOINLINE void ListViewPanel__vfunc_244_w5g(ListViewPanelObj* self) {
    s32 i = self->m_Items.m_Head;
    while (i != -1) {
        VirtualObj* item = self->m_Items.m_Mem[i].elem;
        reinterpret_cast<void (*)(void*)>(VT(item)[0x2B0 / 8])(item);
        i = self->m_Items.m_Mem[i].next;
    }
    PurgeList(&self->m_Items);
    self->m_SelCount = 0;
    self->m_VisibleCount = 0;
}

// @decomp va=0x1404b9070 size=216 status=cleaned symbol=ListViewPanel__vfunc_255_w5g
extern "C" DECOMP_NOINLINE void ListViewPanel__vfunc_255_w5g(ListViewPanelObj* self) {
    for (s32 i = 0; i < self->m_SelCount; ++i) {
        s32 idx = self->m_SelMem[i];
        if (IsValidIndex(&self->m_Items, idx)) {
            u8* item = reinterpret_cast<u8*>(self->m_Items.m_Mem[idx].elem);
            if (item[0x348]) {
                item[0x348] = 0;
                ListViewItem_Unselect_4b7c00_w5g(item);
                reinterpret_cast<void (*)(void*, bool, s32)>(VT(item)[0x240 / 8])(item, false, 0);
                reinterpret_cast<void (*)(void*)>(VT(item)[0x28 / 8])(item);
            }
        }
    }
    self->m_SelCount = 0;
}

// @decomp va=0x1404ba520 size=87 status=cleaned symbol=UtlList_RemoveAll_4ba520_w5g
extern "C" DECOMP_NOINLINE void UtlList_RemoveAll_4ba520_w5g(UtlLinked* list) {
    PurgeList(list);
}

// @decomp va=0x1404d2f80 size=230 status=cleaned symbol=shared_vfunc_4d2f80_w5g
extern "C" DECOMP_NOINLINE bool shared_vfunc_4d2f80_w5g(u8* self) {
    if (!HandleToPanel(g_hGlobalPanel_vl2g)) {
        return false;
    }
    if (reinterpret_cast<u8*>(HandleToPanel(g_hGlobalPanel_vl2g)) == self) {
        return true;
    }
    u8* sub = *reinterpret_cast<u8**>(self + 0x30);
    if (!sub[0x78]) {
        VirtualObj* parent = reinterpret_cast<VirtualObj* (*)(void*)>(VT(self)[0x170 / 8])(self);
        if (parent) {
            VirtualObj* p2 = reinterpret_cast<VirtualObj* (*)(void*)>(VT(self)[0x170 / 8])(self);
            return reinterpret_cast<bool (*)(void*)>(VT(p2)[0x578 / 8])(p2);
        }
    }
    return false;
}

// @decomp va=0x1404ea0b0 size=266 status=cleaned symbol=SectionedListPanel__vfunc_249_w5g
extern "C" DECOMP_NOINLINE bool SectionedListPanel__vfunc_249_w5g(
    SectionedListPanelObj* self, s32 idx, s32 col, void* kv) {
    if (!IsValidIndex(&self->m_Items, idx)) {
        return false;
    }
    reinterpret_cast<void (*)(void*, bool, s32)>(VT(self)[0x240 / 8])(self, false, 0);
    SectionItem_SetCol_4e6a50_w5g(reinterpret_cast<u8*>(self->m_Items.m_Mem[idx].elem), col);
    u8* item = reinterpret_cast<u8*>(self->m_Items.m_Mem[idx].elem);
    void* oldKv = *reinterpret_cast<void**>(item + 0x338);
    if (oldKv) {
        KV_Clear_473210_w5g(oldKv);
        g_KeyValuesSystem_vl2g.FreeKeyValuesMemory(oldKv);
    }
    *reinterpret_cast<void**>(item + 0x338) = KV_MakeCopy_475760_w5g(kv);
    reinterpret_cast<void (*)(void*, bool, s32)>(VT(item)[0x240 / 8])(item, false, 0);
    VirtualObj* item2 = self->m_Items.m_Mem[idx].elem;
    reinterpret_cast<void (*)(void*, bool, s32)>(VT(item2)[0x240 / 8])(item2, false, 0);
    self->m_bNeedsLayout = 1;
    return true;
}

// @decomp va=0x1404ea2f0 size=67 status=cleaned symbol=SectionedListPanel__vfunc_257_w5g
extern "C" DECOMP_NOINLINE void SectionedListPanel__vfunc_257_w5g(u8* self, s32 idx, s32 val) {
    struct PanelObj {
        u8 pad[0x2B8];
        UtlLinked list;
    };
    PanelObj* p = reinterpret_cast<PanelObj*>(self);
    if (IsValidIndex(&p->list, idx)) {
        VirtualObj* item = p->list.m_Mem[idx].elem;
        reinterpret_cast<void (*)(void*, s32)>(VT(item)[0x7F0 / 8])(item, val);
    }
}

// @decomp va=0x1404eb380 size=177 status=cleaned symbol=SectionedListPanel__vfunc_264_w5g
extern "C" DECOMP_NOINLINE s32 SectionedListPanel__vfunc_264_w5g(SectionedListPanelObj* self) {
    if (!HandleToPanel(self->m_hEditPanel)) {
        return -1;
    }
    u8* p = reinterpret_cast<u8*>(HandleToPanel(self->m_hEditPanel));
    return *reinterpret_cast<s32*>(p + 0x328);
}

// @decomp va=0x1404eb980 size=292 status=cleaned symbol=SectionedListPanel__vfunc_281_w5g
extern "C" DECOMP_NOINLINE void SectionedListPanel__vfunc_281_w5g(SectionedListPanelObj* self) {
    if (!HandleToPanel(self->m_hAltEditPanel)) {
        return;
    }
    reinterpret_cast<void (*)(void*, s32)>(VT(self)[0x878 / 8])(self, self->m_iEditItem);
    VirtualObj* p = HandleToPanel(self->m_hAltEditPanel);
    reinterpret_cast<void (*)(void*, bool)>(VT(p)[0x130 / 8])(p, false);
    VirtualObj* p2 = HandleToPanel(self->m_hAltEditPanel);
    reinterpret_cast<void (*)(void*, void*)>(VT(p2)[0x188 / 8])(p2, nullptr);
    self->m_hAltEditPanel = 0xFFFFFFFFFFFFFFFFULL;
}

// @decomp va=0x1404ebb20 size=188 status=cleaned symbol=SectionedListPanel__vfunc_103_w5g
extern "C" DECOMP_NOINLINE void SectionedListPanel__vfunc_103_w5g(SectionedListPanelObj* self) {
    if (HandleToPanel(self->m_hEditPanel)) {
        VirtualObj* p = HandleToPanel(self->m_hEditPanel);
        reinterpret_cast<void (*)(void*, bool)>(VT(p)[0x78 / 8])(p, false);
        return;
    }
    reinterpret_cast<void (*)(void*)>(VT(self)[0x28 / 8])(self);
}

// @decomp va=0x1405081e0 size=242 status=cleaned symbol=CVGuiTree__vfunc_246_w5g
extern "C" DECOMP_NOINLINE void CVGuiTree__vfunc_246_w5g(CVGuiTreeObj* self) {
    for (s32 i = 0; i < self->m_Nodes.m_AllocCount; ++i) {
        if (IsValidIndex(&self->m_Nodes, i)) {
            VirtualObj* node = self->m_Nodes.m_Mem[i].elem;
            reinterpret_cast<void (*)(void*)>(VT(node)[0x2B0 / 8])(node);
        }
    }
    PurgeList(&self->m_Nodes);
    self->m_pSelected = nullptr;
    reinterpret_cast<void (*)(void*)>(VT(self)[0x7D8 / 8])(self);
}

// @decomp va=0x140510990 size=69 status=cleaned symbol=Menu__vfunc_269_w5g
extern "C" DECOMP_NOINLINE void Menu__vfunc_269_w5g(MenuObj* self, s32 idx, bool val) {
    if (IsValidIndex(&self->m_Items, idx)) {
        VirtualObj* item = self->m_Items.m_Mem[idx].elem;
        reinterpret_cast<void (*)(void*, bool)>(VT(item)[0x1F0 / 8])(item, val);
    }
}

// @decomp va=0x140510a80 size=69 status=cleaned symbol=Menu__vfunc_271_w5g
extern "C" DECOMP_NOINLINE void Menu__vfunc_271_w5g(MenuObj* self, s32 idx, bool val) {
    if (IsValidIndex(&self->m_Items, idx)) {
        VirtualObj* item = self->m_Items.m_Mem[idx].elem;
        reinterpret_cast<void (*)(void*, bool)>(VT(item)[0x130 / 8])(item, val);
    }
}
} // namespace ag_u0

// --- Merged from vgui_ops_ltcg_18.cpp ---
namespace ag_u1 {
// VGUI Menu key-mode notification handler.


typedef uint8_t u8;
typedef uint32_t u32;
typedef int32_t s32;
typedef uint64_t u64;

namespace AgW5hVguiLtcg {

struct VirtualObj {
    void** vtbl;
};

struct IKeyValuesSystem {
    void** vtbl;
    void* AllocKeyValuesMemory(s32 size) {
        return reinterpret_cast<void* (*)(IKeyValuesSystem*, s32)>(vtbl[0x08 / 8])(this, size);
    }
    s32 GetSymbolForStringCaseSensitive(s32* pCaseInsensitive, const char* name, bool bCreate) {
        return reinterpret_cast<s32 (*)(IKeyValuesSystem*, s32*, const char*, bool)>(
            vtbl[0x50 / 8])(this, pCaseInsensitive, name, bCreate);
    }
};

struct KeyValues {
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

    FORCEINLINE KeyValues(const char* name) {
        m_iKeyName &= 0xFF000000u;
        reinterpret_cast<u8*>(&m_iKeyName)[3] = 0;
        *reinterpret_cast<u32*>(&m_iDataType) = 0;
        m_pNext = nullptr;
        m_pSub = nullptr;
        m_pChain = nullptr;
        m_sValue = nullptr;
        m_wsValue = nullptr;
        m_pPeer = nullptr;
        extern IKeyValuesSystem g_KeyValuesSystem_w5hv1;
        s32 hash = -1;
        s32 sym = g_KeyValuesSystem_w5hv1.GetSymbolForStringCaseSensitive(&hash, name, true);
        m_iKeyName = (m_iKeyName & 0xFF000000u) | static_cast<u32>(hash & 0x00FFFFFF);
        reinterpret_cast<u8*>(&m_iKeyName)[3] = static_cast<u8>(sym);
        m_iKeyNameCaseSensitive2 = static_cast<int16_t>(sym >> 8);
    }

    FORCEINLINE static void* operator new(size_t sz) {
        extern IKeyValuesSystem g_KeyValuesSystem_w5hv1;
        return g_KeyValuesSystem_w5hv1.AllocKeyValuesMemory(static_cast<s32>(sz));
    }
};

extern "C" {
    extern IKeyValuesSystem g_KeyValuesSystem_w5hv1;
    extern VirtualObj* g_pVGui_w5hv1;
}

static FORCEINLINE void** VT(void* p) {
    return *reinterpret_cast<void***>(p);
}

} // namespace AgW5hVguiLtcg

using namespace AgW5hVguiLtcg;

// @decomp va=0x140510c10 size=288 status=cleaned symbol=Menu__vfunc_128_w5hv1
extern "C" DECOMP_NOINLINE void Menu__vfunc_128_w5hv1(u8* self) {
    *reinterpret_cast<s32*>(self + 0x35C) = 1;
    void* target = reinterpret_cast<void* (*)(void*)>(VT(self)[0x178 / 8])(self);
    if (!target) {
        return;
    }
    KeyValues* kv = new KeyValues("KeyModeSet");
    VirtualObj* mgr = g_pVGui_w5hv1;
    void** mgrVt = VT(mgr);
    void* vpSelf = reinterpret_cast<void* (*)(void*)>(VT(self)[0])(self);
    void* vpTarget = reinterpret_cast<void* (*)(void*)>(VT(self)[0x178 / 8])(self);
    reinterpret_cast<void (*)(void*, void*, KeyValues*, void*, float)>(mgrVt[0xB8 / 8])(
        mgr, vpTarget, kv, vpSelf, 0.0f);
}
} // namespace ag_u1

// --- Merged from vgui_ops_ltcg_19.cpp ---
namespace ag_u2 {
// VGUI linked-list RemoveAll and iterator-checked unlink helpers.

namespace
{
struct Node_28_20_vgui
{
    u8  pad00[0x20];
    u16 m_Prev;
    u16 m_Next;
    u32 pad24;
};
static_assert(sizeof(Node_28_20_vgui) == 0x28, "Node_28_20_vgui size");

struct UtlList_vgui
{
    Node_28_20_vgui* m_pMemory;
    s64              m_nAllocCount;
    s64              m_nGrowSize;
    u16              m_Head;
    u16              m_Tail;
    u16              m_FirstFree;
    u16              m_Count;
    u16              m_w20;
    u16              m_w22;

    void RemoveAll()
    {
        if (m_w22 != 0xFFFFu)
        {
            u16 i = m_Head;
            while (i != 0xFFFFu)
            {
                u16 next = m_pMemory[i].m_Next;
                Node_28_20_vgui& elem = m_pMemory[i];
                elem.m_Prev = i;
                elem.m_Next = (next == 0xFFFFu) ? m_FirstFree : next;
                i = next;
            }
            if (m_Head != 0xFFFFu)
                m_FirstFree = m_Head;
            m_Head = 0xFFFFu;
            m_Tail = 0xFFFFu;
            m_Count = 0;
        }
    }
};

struct VguiRec32 { u8 data[32]; };

struct VguiBlk32
{
    VguiBlk32* next;
    ptrdiff_t  count;
    VguiRec32  recs[1];
};

struct VguiIter32
{
    VguiBlk32* block;
    ptrdiff_t  index;
};

struct VguiNode20
{
    u8          pad00[0x20];
    VguiNode20* next;
    VguiNode20* prev;
};

struct VguiList20
{
    u8          pad00[0x18];
    VguiNode20* head;
    VguiNode20* tail;
    u8          pad28[8];
    s64         count;
    u8          pad38[8];
    VguiIter32  it;
};

static DECOMP_NOINLINE bool IsAfter32_482070(void*, const VguiRec32* r, const VguiIter32& it)
{
    VguiBlk32* b = it.block;
    if (!b || it.index < 0 || it.index >= b->count)
        return false;
    const VguiRec32* first = b->recs;
    if (r >= first && r < first + b->count)
        return reinterpret_cast<intptr_t>(r) > reinterpret_cast<intptr_t>(b->recs + it.index);
    for (b = b->next; b; b = b->next)
    {
        const VguiRec32* bf = b->recs;
        if (r >= bf && r < bf + b->count)
            return true;
    }
    return false;
}
} // namespace

// @decomp va=0x14052d760 size=117 symbol=UtlList_RemoveAll_14052D760 status=cleaned name=sub_14052d760 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void UtlList_RemoveAll_14052D760(UtlList_vgui* self)
{
    self->RemoveAll();
}

// @decomp va=0x1404813c0 size=111 symbol=VguiList_Unlink_1404813C0 status=cleaned name=sub_1404813c0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VguiList_Unlink_1404813C0(VguiList20* self, VguiNode20* node)
{
    if (!node || IsAfter32_482070(self, reinterpret_cast<VguiRec32*>(node), self->it))
        return;
    if (node->next == node)
        return;
    if (node->next)
        node->next->prev = node->prev;
    else
        self->head = node->prev;
    if (node->prev)
        node->prev->next = node->next;
    else
        self->tail = node->next;
    node->prev = node;
    node->next = node;
    --self->count;
}
} // namespace ag_u2

// --- Merged from vgui_ops_ltcg_2.cpp ---
namespace ag_u3 {
// VGUI core control helpers: ListPanel column flags and comparator, MenuButton
// activation, string construction, selection notification, and focus release.


namespace AgS4cVguiCore
{

struct VGuiPanel
{
    void** vtable;
    void Call28()
    {
        typedef void (*Fn)(VGuiPanel*);
        (*(Fn*)((u8*)vtable + 0x28))(this);
    }
    void SetAlpha(s32 alpha)
    {
        typedef void (*Fn)(VGuiPanel*, s32);
        (*(Fn*)((u8*)vtable + 0x78))(this, alpha);
    }
    void Invalidate(s32 a, s32 b)
    {
        typedef void (*Fn)(VGuiPanel*, s32, s32);
        (*(Fn*)((u8*)vtable + 0x240))(this, a, b);
    }
    void SetMenuOpen(s32 a, void* b, s32 c)
    {
        typedef void (*Fn)(VGuiPanel*, s32, void*, s32);
        (*(Fn*)((u8*)vtable + 0x828))(this, a, b, c);
    }
    void SetItemFlag(s32 col, u8 flag)
    {
        typedef void (*Fn)(VGuiPanel*, s32, u8);
        (*(Fn*)((u8*)vtable + 0x7F8))(this, col, flag);
    }
};

struct ColumnDesc
{
    u8 pad_00[0x29];
    u8 m_bFlag; // +0x29
    u8 pad_2A[0x4E];
}; // size 0x78

struct ListPanel307 : public VGuiPanel
{
    u8          pad_008[0x280];
    ColumnDesc* m_pColumns;    // +0x288
    u8          pad_290[0x40];
    u8*         m_pColOrder;   // +0x2D0
    u8          pad_2D8[0x10];
    s32         m_nNumCols;    // +0x2E8
};

struct CompareItem
{
    u8  pad_00[0x54];
    s32 m_nRow; // +0x54
    s32 m_nCol; // +0x58
};

struct MenuButtonPanel : public VGuiPanel
{
    u8    pad_008[0x480];
    void* m_pMenu; // +0x488
};

struct StdString
{
    char   m_Buf[0x10]; // +0x00
    size_t m_nLen;      // +0x10
    size_t m_nCap;      // +0x18
};

struct TreeElem
{
    u8 pad_00[0x50];
    u8 m_nFlags; // +0x50
};

struct TreeOwner : public VGuiPanel
{
    u8        pad_008[0x280];
    TreeElem* m_pElem; // +0x288
    u8        pad_290[0x66];
    u8        m_bFlag; // +0x2F6
};

struct FocusSubIface
{
    void** vtable;
    VGuiPanel* GetPrimary()
    {
        typedef VGuiPanel* (*Fn)(FocusSubIface*);
        return (*(Fn*)((u8*)vtable + 0x40))(this);
    }
    VGuiPanel* GetFallback()
    {
        typedef VGuiPanel* (*Fn)(FocusSubIface*);
        return (*(Fn*)((u8*)vtable + 0x08))(this);
    }
};

struct FocusOwner : public VGuiPanel
{
    u8            pad_008[0x280];
    FocusSubIface m_Sub; // +0x288
};

extern "C"
{
    extern void       MenuButton_Base94_1404986d0(MenuButtonPanel* self);
    extern StdString* StdString_Assign_1401e1300(StdString* self, const char* s, size_t len);
    extern void       TreeElem_Update_140501520(TreeElem* elem);
}

// @decomp va=0x1404b5a10 symbol=ListPanel_vfunc_307 status=cleaned name=vgui::ListPanel::vfunc_307 subsys=vgui_and_input
extern "C" void ListPanel_vfunc_307(ListPanel307* self, s32 col)
{
    if (col < 0 || col >= self->m_nNumCols)
        return;
    u8 idx = self->m_pColOrder[col];
    u8 flag = self->m_pColumns[idx].m_bFlag;
    self->SetItemFlag(col, flag);
}

// @decomp va=0x1404aec20 symbol=ListPanel_CompareByPos status=cleaned name=ListPanel_CompareByPos subsys=vgui_and_input
extern "C" s32 ListPanel_CompareByPos(void* ctx, const CompareItem* a, const CompareItem* b)
{
    if (a->m_nRow < b->m_nRow)
        return 1;
    if (a->m_nRow > b->m_nRow)
        return -1;
    if (a->m_nCol < b->m_nCol)
        return 1;
    if (a->m_nCol > b->m_nCol)
        return -1;
    return (a < b) ? 1 : -1;
}

// @decomp va=0x1404bbfa0 symbol=MenuButton_vfunc_94 status=cleaned name=vgui::MenuButton::vfunc_94 subsys=vgui_and_input
extern "C" void MenuButton_vfunc_94(MenuButtonPanel* self)
{
    MenuButton_Base94_1404986d0(self);
    void* menu = self->m_pMenu;
    if (menu)
        self->SetMenuOpen(1, menu, 0);
}

// @decomp va=0x1404aa3f0 symbol=VGui_StdStringCtorFromCStr status=cleaned name=VGui_StdStringCtorFromCStr subsys=vgui_and_input
extern "C" StdString* VGui_StdStringCtorFromCStr(StdString* self, const char* s)
{
    self->m_nLen = 0;
    self->m_nCap = 0x0F;
    self->m_Buf[0] = '\0';
    size_t len = strlen(s);
    StdString_Assign_1401e1300(self, s, len);
    return self;
}

// @decomp va=0x1404ae1e0 symbol=VGui_SetSelectedAndNotify status=cleaned name=VGui_SetSelectedAndNotify subsys=vgui_and_input
extern "C" void VGui_SetSelectedAndNotify(TreeOwner* self, bool selected)
{
    self->m_bFlag = selected;
    TreeElem* elem = self->m_pElem;
    elem->m_nFlags = (elem->m_nFlags & 0xFDu) | (u8)((selected ? 1 : 0) << 1);
    if (elem->m_nFlags & 0x02u)
        TreeElem_Update_140501520(elem);
    self->Invalidate(0, 0);
}

// @decomp va=0x14049f920 symbol=VGui_ReleaseFocusAndNotify status=cleaned name=shared_vfunc_49f920 subsys=vgui_and_input
extern "C" void VGui_ReleaseFocusAndNotify(FocusOwner* self)
{
    VGuiPanel* target = self->m_Sub.GetPrimary();
    if (!target)
        target = self->m_Sub.GetFallback();
    if (target && target != self)
        target->SetAlpha(0);
    self->Call28();
}

} // namespace AgS4cVguiCore
} // namespace ag_u3

// --- Merged from vgui_ops_ltcg_20.cpp ---
namespace ag_u4 {
// VGUI factory helper (vgui_and_input).

namespace AgW5kVguiLtcg
{
struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void  v2() = 0;
    virtual void  v3() = 0;
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;
};

static IMemAlloc* g_pMemAlloc;
static volatile u64 g_vguiSink;

static DECOMP_NOINLINE void* CvarToggleCheckButton_Init_14049DD20(void* p, s32, s32, s32, s32)
{
    if (p)
        g_vguiSink = reinterpret_cast<u64>(p);
    return p;
}

extern "C" __declspec(dllexport) void* __keep_ag_w5k_vgui_ltcg_factory(void* p)
{
    return CvarToggleCheckButton_Init_14049DD20(p, 0, 0, 0, 0);
}

extern "C" IMemAlloc* CreateGlobalMemAlloc();

static FORCEINLINE void* Allocate(size_t n)
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc->Alloc(n);
}
} // namespace AgW5kVguiLtcg

using namespace AgW5kVguiLtcg;

// @decomp va=0x14049dbc0 size=66 symbol=CreateCvarToggleCheckButton_14049DBC0 status=cleaned name=sub_14049dbc0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* CreateCvarToggleCheckButton_14049DBC0()
{
    void* mem = Allocate(0x4b0);
    return mem ? CvarToggleCheckButton_Init_14049DD20(mem, 0, 0, 0, 0) : nullptr;
}
} // namespace ag_u4

// --- Merged from vgui_ops_ltcg_3.cpp ---
namespace ag_u5 {
// VGUI panel focus/input/listener handlers, menu submenu closing, button state
// updates, TreeNode notifications, font name lookup, and CVGui debug printing.


namespace AgS4cVguiPanels
{

struct VGuiPanel
{
    void** vtable;
    void* GetVPanel()
    {
        typedef void* (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x00))(this);
    }
    void SetAlpha78(s32 alpha)
    {
        typedef void (*Fn)(VGuiPanel*, s32);
        (*(Fn*)((u8*)vtable + 0x78))(this, alpha);
    }
    void SetAlpha(s32 alpha)
    {
        typedef void (*Fn)(VGuiPanel*, s32);
        (*(Fn*)((u8*)vtable + 0x88))(this, alpha);
    }
    bool IsChildVisible88()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x88))(this);
    }
    void SetVisible(bool visible)
    {
        typedef void (*Fn)(VGuiPanel*, bool);
        (*(Fn*)((u8*)vtable + 0x130))(this, visible);
    }
    bool IsVisible()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x138))(this);
    }
    bool IsDepressed()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x1F8))(this);
    }
    bool HasFocus()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x230))(this);
    }
    bool IsFocusOwner()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x298))(this);
    }
    bool IsMouseOver()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x2A8))(this);
    }
    void Call370(s32 code)
    {
        typedef void (*Fn)(VGuiPanel*, s32);
        (*(Fn*)((u8*)vtable + 0x370))(this, code);
    }
    void OnKeyPressedFallback(s32 code)
    {
        typedef void (*Fn)(VGuiPanel*, s32);
        (*(Fn*)((u8*)vtable + 0x400))(this, code);
    }
    void Call428()
    {
        typedef void (*Fn)(VGuiPanel*);
        (*(Fn*)((u8*)vtable + 0x428))(this);
    }
    bool IsKeyHandled()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x488))(this);
    }
    void CloseMenu(s32 mode)
    {
        typedef void (*Fn)(VGuiPanel*, s32);
        (*(Fn*)((u8*)vtable + 0x8C8))(this, mode);
    }
    bool IsComboExpanded()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x8F0))(this);
    }
    bool CheckCode950(s32 code)
    {
        typedef bool (*Fn)(VGuiPanel*, s32);
        return (*(Fn*)((u8*)vtable + 0x950))(this, code);
    }
    void SetStateSlot(s32 slot, bool flag)
    {
        typedef void (*Fn)(VGuiPanel*, s32, bool);
        (*(Fn*)((u8*)vtable + 0x9A8))(this, slot, flag);
    }
    void CloseNav()
    {
        typedef void (*Fn)(VGuiPanel*);
        (*(Fn*)((u8*)vtable + 0xAE0))(this);
    }
    void OpenNav()
    {
        typedef void (*Fn)(VGuiPanel*);
        (*(Fn*)((u8*)vtable + 0xAF0))(this);
    }
};

struct PanelHandleSlot
{
    u32        m_nSerial; // +0x00
    u32        pad_04;
    VGuiPanel* m_pPanel;  // +0x08
}; // size 0x10

struct FocusPanel : public VGuiPanel
{
    u8  pad_008[0xE0];
    u32 m_hParent; // +0xE8
};

struct MenuItemPanel : public VGuiPanel
{
    u8         pad_008[0x468];
    VGuiPanel* m_pSubMenu; // +0x470
};

struct MenuListNode
{
    MenuItemPanel* m_pItem; // +0x00
    s32            m_nPrev; // +0x08
    s32            m_nNext; // +0x0C
}; // size 0x10

struct VGuiMenu : public VGuiPanel
{
    u8            pad_008[0x290];
    MenuListNode* m_pItems; // +0x298
    u8            pad_2A0[0x10];
    s32           m_nHead;  // +0x2B0
};

struct BuildModeNavCombo : public VGuiPanel
{
    u8    pad_008[0x768];
    void* m_pList; // +0x770
};

struct IKeyValuesSystem
{
    void** vtable;
    void* AllocKeyValuesMemory(s32 size)
    {
        typedef void* (*Fn)(IKeyValuesSystem*, s32);
        return (*(Fn*)((u8*)vtable + 0x08))(this, size);
    }
};

struct PanelListenerList
{
    u8     pad_00[0xA0];
    void** m_pData;   // +0xA0
    u8     pad_A8[0x10];
    s32    m_nCount;  // +0xB8
};

struct IInputIface
{
    void** vtable;
    void* PanelToInternal(void* vpanel)
    {
        typedef void* (*Fn)(IInputIface*, void*);
        return (*(Fn*)((u8*)vtable + 0x90))(this, vpanel);
    }
};

struct TreeViewIface
{
    void** vtable;
    bool CanNotifyModify()
    {
        typedef bool (*Fn)(TreeViewIface*);
        return (*(Fn*)((u8*)vtable + 0x8B8))(this);
    }
    void NotifyModify(s32 itemId, const char* original, const char* changed)
    {
        typedef void (*Fn)(TreeViewIface*, s32, const char*, const char*);
        (*(Fn*)((u8*)vtable + 0x8B0))(this, itemId, original, changed);
    }
};

struct TreeNodeOwner
{
    u8             pad_00[0x27C];
    s32            m_nItemId;   // +0x27C
    u8             pad_280[0x60];
    TreeViewIface* m_pTreeView; // +0x2E0
};

struct INameObj
{
    void** vtable;
    const char* GetName()
    {
        typedef const char* (*Fn)(INameObj*);
        return (*(Fn*)((u8*)vtable + 0x00))(this);
    }
};

struct IFontManager
{
    void** vtable;
    bool IsValidHandle(s32 handle)
    {
        typedef bool (*Fn)(IFontManager*, s32);
        return (*(Fn*)((u8*)vtable + 0x18))(this, handle);
    }
    INameObj* GetEntry(s32 handle)
    {
        typedef INameObj* (*Fn)(IFontManager*, s32);
        return (*(Fn*)((u8*)vtable + 0x38))(this, handle);
    }
};

struct ClickChildObj
{
    void** vtable;
    void Notify(s32 code)
    {
        typedef void (*Fn)(ClickChildObj*, s32);
        (*(Fn*)((u8*)vtable + 0x08))(this, code);
    }
};

struct ClickPanel : public VGuiPanel
{
    u8             pad_008[0x148];
    ClickChildObj* m_pChildren[2]; // +0x150
    u8             pad_160[0x21A];
    u8             m_bUseChildren; // +0x37A
};

extern "C"
{
    extern PanelHandleSlot* g_pHandleSlots;      // 0x1641e4f28
    extern u32              g_nHandleCap;        // 0x1641e4f40
    extern IInputIface*     g_pIInput;           // 0x14d40b3c0
    extern IKeyValuesSystem g_KeyValuesSys;      // 0x141f105c0
    extern IFontManager     g_FontManager;       // 0x141f0b080
    extern s32              g_nDPrintfSeq;       // 0x1696cccd8
    extern void             Panel_SetFocusInternal_1404c4130(FocusPanel* self, bool a, bool b, bool c);
    extern void             Panel_ClearFocus_1404c68c0(FocusPanel* self);
    extern void             NavCombo_HandleMouse_1404f6120(BuildModeNavCombo* self, s32 code);
    extern bool             Panel_CheckCanKey_1404c5740(void* vpanel);
    extern void*            KeyValues_CtorInt_140472fb0(void* mem, const char* name, const char* key, s32 val);
    extern void             Panel_PostMessage_1404c4fb0(VGuiPanel* self, void* kv);
    extern void             UtlVec_GrowBy_1401ee690(void* vec, s32 delta);
    extern const char*      KeyValues_GetString_140474ae0(void* kv, const char* key, const char* def);
    extern char*            CRT_strncpy(char* dst, const char* src, size_t len);
    extern s32              V_snprintf_14047cbe0(char* dst, size_t size, const char* fmt, ...);
    extern s32              V_vsnprintf_14047cc70(char* dst, size_t size, const char* fmt, va_list ap);
}

static VGuiPanel* ResolvePanelHandle(u32 handle)
{
    if (handle == 0xFFFFFFFFu)
        return nullptr;
    u32 idx = handle & 0xFFFFFu;
    if (idx >= g_nHandleCap)
        return nullptr;
    PanelHandleSlot* slot = &g_pHandleSlots[idx];
    if ((slot->m_nSerial & 0x7FFFFFFFu) != (handle >> 20) || (s32)slot->m_nSerial < 0)
        return nullptr;
    return slot->m_pPanel;
}

// @decomp va=0x1404c6820 symbol=VGuiPanel_UpdateFocusState status=cleaned name=shared_vfunc_4c6820 subsys=vgui_and_input
extern "C" void VGuiPanel_UpdateFocusState(FocusPanel* self)
{
    if (self->IsFocusOwner())
    {
        VGuiPanel* parent = ResolvePanelHandle(self->m_hParent);
        if (parent->IsChildVisible88())
            Panel_SetFocusInternal_1404c4130(self, true, false, true);
    }
    else
    {
        Panel_ClearFocus_1404c68c0(self);
        self->Call428();
    }
}

// @decomp va=0x14050eee0 symbol=VGuiMenu_CloseOtherSubmenus status=cleaned name=VGuiMenu_CloseOtherSubmenus subsys=vgui_and_input
extern "C" void VGuiMenu_CloseOtherSubmenus(VGuiMenu* self, MenuItemPanel* keepItem)
{
    s32 idx = self->m_nHead;
    while (idx != -1)
    {
        MenuItemPanel* item = self->m_pItems[idx].m_pItem;
        if (item != keepItem && item->m_pSubMenu)
        {
            if (item->m_pSubMenu->IsVisible())
                item->m_pSubMenu->SetVisible(false);
            item->CloseMenu(0);
        }
        idx = self->m_pItems[idx].m_nNext;
    }
}

// @decomp va=0x1404985b0 symbol=Button_SetSelectedState status=cleaned name=shared_vfunc_4985b0 subsys=vgui_and_input
extern "C" void Button_SetSelectedState(VGuiPanel* self, bool selected)
{
    if (self->HasFocus())
        self->SetAlpha(0);

    if (selected)
    {
        self->SetStateSlot(1, true);
        self->SetStateSlot(3, false);
        self->SetStateSlot(2, false);
    }
    else
    {
        self->SetStateSlot(1, false);
        self->SetStateSlot(3, false);
        self->SetStateSlot(2, true);
    }
}

// @decomp va=0x14049bfa0 symbol=CBuildModeNavCombo_vfunc_110 status=cleaned name=CBuildModeNavCombo::vfunc_110 subsys=vgui_and_input
extern "C" void CBuildModeNavCombo_vfunc_110(BuildModeNavCombo* self, s32 code)
{
    if (!self->m_pList || !self->IsDepressed())
        return;

    if (!self->IsMouseOver())
    {
        self->CloseNav();
        return;
    }

    if (self->IsComboExpanded())
    {
        NavCombo_HandleMouse_1404f6120(self, code);
        self->CloseNav();
    }
    else
    {
        self->SetAlpha78(0);
        self->OpenNav();
    }
}

// @decomp va=0x1404c5d70 symbol=VGuiPanel_OnKeyCodePressed status=cleaned name=shared_vfunc_4c5d70 subsys=vgui_and_input
extern "C" void VGuiPanel_OnKeyCodePressed(VGuiPanel* self, s32 code)
{
    if (!Panel_CheckCanKey_1404c5740(self->GetVPanel()))
        return;
    if (self->IsKeyHandled())
    {
        self->OnKeyPressedFallback(code);
        return;
    }
    void* mem = g_KeyValuesSys.AllocKeyValuesMemory(0x50);
    if (mem)
        mem = KeyValues_CtorInt_140472fb0(mem, "KeyCodePressed", "code", code);
    Panel_PostMessage_1404c4fb0(self, mem);
}

// @decomp va=0x1404c8720 symbol=VGuiPanel_AddListenerInternal status=cleaned name=shared_vfunc_4c8720 subsys=vgui_and_input
extern "C" void VGuiPanel_AddListenerInternal(PanelListenerList* self, void* vpanel)
{
    void* entry = g_pIInput->PanelToInternal(vpanel);
    s32 count = self->m_nCount;
    for (s32 i = 0; i < count; ++i)
    {
        if (self->m_pData[i] == entry)
        {
            if (i != -1)
                return;
            break;
        }
    }
    UtlVec_GrowBy_1401ee690(&self->m_pData, 1);
    self->m_pData[count] = entry;
}

// @decomp va=0x1405053e0 symbol=TreeNode_OnModified status=cleaned name=vgui::TreeNode::vfunc_243 subsys=vgui_and_input
extern "C" void TreeNode_OnModified(TreeNodeOwner* self, void* kv)
{
    const char* orig = KeyValues_GetString_140474ae0(kv, "original", "");
    const char* changed = KeyValues_GetString_140474ae0(kv, "changed", "");
    if (self->m_pTreeView->CanNotifyModify())
    {
        self->m_pTreeView->NotifyModify(self->m_nItemId, orig, changed);
    }
}

// @decomp va=0x140541f40 symbol=CMatSystemSurface_GetFontName status=cleaned name=CMatSystemSurface::vfunc_39 subsys=vgui_and_input
extern "C" bool CMatSystemSurface_GetFontName(void* self, s32 handle, char* outBuf, s32 bufLen)
{
    if (!g_FontManager.IsValidHandle(handle))
        return false;
    INameObj* entry = g_FontManager.GetEntry(handle);
    if (!entry)
        return false;
    CRT_strncpy(outBuf, entry->GetName(), (size_t)bufLen);
    if (bufLen > 0)
        outBuf[bufLen - 1] = '\0';
    return true;
}

// @decomp va=0x140499ce0 symbol=VGuiPanel_HandleClick status=cleaned name=shared_vfunc_499ce0 subsys=vgui_and_input
extern "C" void VGuiPanel_HandleClick(ClickPanel* self, s32 code)
{
    if (!self->IsDepressed() || !self->CheckCode950(code))
        return;
    if (self->m_bUseChildren)
    {
        for (s32 i = 0; i < 2; ++i)
        {
            if (self->m_pChildren[i])
                self->m_pChildren[i]->Notify(5);
        }
    }
    else
    {
        self->Call370(code);
    }
}

// @decomp va=0x1405299f0 symbol=CVGui_DPrintf2 status=cleaned name=CVGui::DPrintf2 subsys=vgui_and_input
extern "C" void CVGui_DPrintf2(void* self, const char* fmt, ...)
{
    char buf[0x800];
    V_snprintf_14047cbe0(buf, sizeof(buf), "%d:", g_nDPrintfSeq++);
    va_list args;
    va_start(args, fmt);
    size_t len = strlen(buf);
    V_vsnprintf_14047cc70(buf + len, sizeof(buf) - len, fmt, args);
    va_end(args);
}

} // namespace AgS4cVguiPanels
} // namespace ag_u5

// --- Merged from vgui_ops_ltcg_4.cpp ---
namespace ag_u6 {
// VGUI control virtual functions: ListPanel, ScrollBarButton, AnimatingImagePanel,
// CheckButton, CBuildModeNavCombo, ListViewPanel, Slider, RichTextCommon,
// GuiMessageBox, and shared panel dispatch/layout overrides.


namespace AgS4dVguiControls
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
        (*(Fn*)((u8*)vtable + 0x10))(this, ptr);
    }
};

struct IVGuiPanelMgr
{
    void** vtable;
    s32 GetItemId128()
    {
        typedef s32 (*Fn)(IVGuiPanelMgr*);
        return (*(Fn*)((u8*)vtable + 0x128))(this);
    }
    void GetItemText(char* buf, s32 maxLen, s32 itemId, void* arg)
    {
        typedef void (*Fn)(IVGuiPanelMgr*, char*, s32, s32, void*);
        (*(Fn*)((u8*)vtable + 0x88))(this, buf, maxLen, itemId, arg);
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
    void Invalidate()
    {
        typedef void (*Fn)(VGuiPanel*);
        (*(Fn*)((u8*)vtable + 0x28))(this);
    }
    void SetVisible(bool b)
    {
        typedef void (*Fn)(VGuiPanel*, bool);
        (*(Fn*)((u8*)vtable + 0x78))(this, b);
    }
    void* GetParent170()
    {
        typedef void* (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x170))(this);
    }
    void SendMessage1C0(void* msg)
    {
        typedef void (*Fn)(VGuiPanel*, void*);
        (*(Fn*)((u8*)vtable + 0x1C0))(this, msg);
    }
    bool IsEnabled1F8()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x1F8))(this);
    }
    bool IsFlag1F8Int(s32 a)
    {
        typedef bool (*Fn)(VGuiPanel*, s32);
        return (*(Fn*)((u8*)vtable + 0x1F8))(this, a);
    }
    bool Func298()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x298))(this);
    }
    void Func398(bool a, s32 b)
    {
        typedef void (*Fn)(VGuiPanel*, bool, s32);
        (*(Fn*)((u8*)vtable + 0x398))(this, a, b);
    }
    void OnKey410(u16 key)
    {
        typedef void (*Fn)(VGuiPanel*, u16);
        (*(Fn*)((u8*)vtable + 0x410))(this, key);
    }
    bool Func480()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x480))(this);
    }
    void SetChild790(VGuiPanel* a, void* msg, VGuiPanel* b, void* c)
    {
        typedef void (*Fn)(VGuiPanel*, VGuiPanel*, void*, VGuiPanel*, void*);
        (*(Fn*)((u8*)vtable + 0x790))(this, a, msg, b, c);
    }
    void Func7F8()
    {
        typedef void (*Fn)(VGuiPanel*);
        (*(Fn*)((u8*)vtable + 0x7F8))(this);
    }
    void Func838()
    {
        typedef void (*Fn)(VGuiPanel*);
        (*(Fn*)((u8*)vtable + 0x838))(this);
    }
    void SetText840(const char* text, bool flag)
    {
        typedef void (*Fn)(VGuiPanel*, const char*, bool);
        (*(Fn*)((u8*)vtable + 0x840))(this, text, flag);
    }
    bool IsEdit8F0()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x8F0))(this);
    }
    void Func8F0Int(s32 a)
    {
        typedef void (*Fn)(VGuiPanel*, s32);
        (*(Fn*)((u8*)vtable + 0x8F0))(this, a);
    }
    void OnBeforeSelect8F8()
    {
        typedef void (*Fn)(VGuiPanel*);
        (*(Fn*)((u8*)vtable + 0x8F8))(this);
    }
    void OnSelect908(s32 idx)
    {
        typedef void (*Fn)(VGuiPanel*, s32);
        (*(Fn*)((u8*)vtable + 0x908))(this, idx);
    }
    bool Func930()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x930))(this);
    }
    bool Func950(s32 a)
    {
        typedef bool (*Fn)(VGuiPanel*, s32);
        return (*(Fn*)((u8*)vtable + 0x950))(this, a);
    }
    void SetState9A8(s32 idx, bool state)
    {
        typedef void (*Fn)(VGuiPanel*, s32, bool);
        (*(Fn*)((u8*)vtable + 0x9A8))(this, idx, state);
    }
    void Release(s32 flags)
    {
        typedef void (*Fn)(VGuiPanel*, s32);
        (*(Fn*)((u8*)vtable + 0x08))(this, flags);
    }
    void SetKeyFocus(void* vpanel)
    {
        typedef void (*Fn)(VGuiPanel*, void*);
        (*(Fn*)((u8*)vtable + 0x10))(this, vpanel);
    }
    s32 GetTime30()
    {
        typedef s32 (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x30))(this);
    }
    void GetSize10(s32& w, s32& h)
    {
        typedef void (*Fn)(VGuiPanel*, s32&, s32&);
        (*(Fn*)((u8*)vtable + 0x10))(this, w, h);
    }
    void SetSize20(s32 w, s32 h)
    {
        typedef void (*Fn)(VGuiPanel*, s32, s32);
        (*(Fn*)((u8*)vtable + 0x20))(this, w, h);
    }
    void* GetKey48(void* a, void* b)
    {
        typedef void* (*Fn)(VGuiPanel*, void*, void*);
        return (*(Fn*)((u8*)vtable + 0x48))(this, a, b);
    }
    bool IsFlag158(void* vp)
    {
        typedef bool (*Fn)(VGuiPanel*, void*);
        return (*(Fn*)((u8*)vtable + 0x158))(this, vp);
    }
    void SendKey6A0(void* vp, void* key)
    {
        typedef void (*Fn)(VGuiPanel*, void*, void*);
        (*(Fn*)((u8*)vtable + 0x6A0))(this, vp, key);
    }
};

struct ListPanel3b0 : public VGuiPanel
{
    u8         pad_008[0x148];
    VGuiPanel* m_pChildren[2]; // +0x150
    u8         pad_160[0x250];
    s32        m_nSelected;    // +0x3B0
};

struct SizeObj
{
    void** vtable;
    void ComputeSize()
    {
        typedef void (*Fn)(SizeObj*);
        (*(Fn*)((u8*)vtable + 0x10))(this);
    }
    u8  pad_008[0x20];
    s32 m_nWidth;  // +0x28
    s32 m_nHeight; // +0x2C
};

struct SizeOwner
{
    u8       pad_00[0x240];
    SizeObj* m_pSize; // +0x240
};

struct AnimImagePanel : public VGuiPanel
{
    u8  pad_008[0x274];
    s32 m_nCurFrame;   // +0x27C
    s32 m_nNextTime;   // +0x280
    s32 m_nFrameDelay; // +0x284
    u8  pad_288[0x18];
    s32 m_nNumFrames;  // +0x2A0
    u8  pad_2A4[0x0C];
    u8  m_bPlaying;    // +0x2B0
};

struct CheckBtn : public VGuiPanel
{
    u8 pad_008[0x46C];
    u8 m_bChecked; // +0x474
};

struct NavComboSub : public VGuiPanel
{
    u8  pad_008[0x350];
    s32 m_nSel; // +0x358
};

struct NavCombo : public VGuiPanel
{
    u8           pad_008[0x768];
    NavComboSub* m_pList; // +0x770
};

struct SliderPanel : public VGuiPanel
{
    u8         pad_008[0x2C0];
    VGuiPanel* m_pKnobA; // +0x2C8
    VGuiPanel* m_pKnobB; // +0x2D0
};

struct RichTextPanel
{
    void** vtable;
    u8  pad_08[0x281];
    u8  m_bEnabled;    // +0x289
    u8  pad_28A[0x06];
    u16* m_pChars;     // +0x290
    u8  pad_298[0x10];
    s32 m_nLen;        // +0x2A8
    u8  pad_2AC[0x50];
    s32 m_nCursorPos;  // +0x2FC
    u8  m_bDirty;      // +0x300
    u8  pad_301[0x03];
    s32 m_nSelStart;   // +0x304
    s32 m_nSelEnd;     // +0x308
};

struct MsgBoxPanel
{
    u8    pad_00[0x3D8];
    void* m_pKV; // +0x3D8
};

extern "C"
{
    extern VGuiPanel*     g_pInput_14d40b3b8;
    extern VGuiPanel*     g_pIVGui_14d40b358;
    extern VGuiPanel*     g_pSystem_14d40b370;
    extern IVGuiPanelMgr* g_pKeyValues_14d40b388;
    extern IMemAlloc      g_KVAlloc_141f105c0;

    extern bool  CheckPanel_1404c5740(void* vpanel);
    extern void  BuildMode_Update_1404ab7f0(VGuiPanel* self, const char* text, s32 flags);
    extern void* KV_InitBool_140472fb0(void* kv, const char* name, const char* key, bool val);
    extern void* KV_InitBoolInt_140472fb0(void* kv, const char* name, const char* key, s32 val);
    extern void* KV_InitStr_140472dc0(void* kv, const char* name, const char* key, const void* val);
    extern void  CheckBtn_SetState_140497b30(CheckBtn* self, bool state);
    extern void  NavCombo_OnChanged_14049c8c0(NavCombo* self, s32 sel);
    extern void  NavCombo_BaseKey_1404f75d0(NavCombo* self, u16 key);
    extern void  SliderBaseLayout_1404c91e0(SliderPanel* self);
    extern s32   iswspace_1411bbe04(u16 ch);
    extern void  StrFree_140473210(void* kv);
}

// @decomp va=0x1404b1da0 symbol=ListPanel_vfunc_290 status=cleaned name=vgui::ListPanel::vfunc_290 subsys=vgui_and_input
void ListPanel_vfunc_290(ListPanel3b0* self, s32 idx)
{
    if (self->m_nSelected != idx)
    {
        self->OnBeforeSelect8F8();
        self->OnSelect908(idx);
        for (int i = 0; i < 2; ++i)
        {
            if (self->m_pChildren[i])
                self->m_pChildren[i]->Release(3);
        }
    }
}

// @decomp va=0x1404c51b0 symbol=shared_vfunc_4c51b0 status=cleaned name=shared_vfunc_4c51b0 subsys=vgui_and_input
void shared_vfunc_4c51b0(VGuiPanel* self, s32 a, s32 b)
{
    if (!self->Func298() && self->Func480() && CheckPanel_1404c5740(self->GetVPanel()))
    {
        typedef void (*Fn)(VGuiPanel*, s32, s32);
        (*(Fn*)((u8*)self->vtable + 0x390))(self, a, b);
    }
}

// @decomp va=0x1404c5220 symbol=shared_vfunc_4c5220 status=cleaned name=shared_vfunc_4c5220 subsys=vgui_and_input
void shared_vfunc_4c5220(VGuiPanel* self, s32 a, s32 b)
{
    if (!self->Func298() && self->Func480() && CheckPanel_1404c5740(self->GetVPanel()))
        self->Func398(a != 0, b);
}

// @decomp va=0x1404ab8e0 symbol=shared_vfunc_4ab8e0 status=cleaned name=shared_vfunc_4ab8e0 subsys=vgui_and_input
void shared_vfunc_4ab8e0(VGuiPanel* self, void* arg)
{
    IVGuiPanelMgr* sub = *(IVGuiPanelMgr**)((u8*)self + 0x288);
    s32 id = sub->GetItemId128();
    if (id != -1)
    {
        char buf[0x800];
        g_pKeyValues_14d40b388->GetItemText(buf, 0x800, id, arg);
        BuildMode_Update_1404ab7f0(self, buf, 0);
    }
}

// @decomp va=0x1404c8e70 symbol=shared_vfunc_4c8e70 status=cleaned name=shared_vfunc_4c8e70 subsys=vgui_and_input
void shared_vfunc_4c8e70(SizeOwner* self, s32* outW, s32* outH)
{
    SizeObj* s = self->m_pSize;
    if (s)
    {
        if (s->m_nWidth == -1 || s->m_nHeight == -1)
            s->ComputeSize();
        *outW = s->m_nWidth;
        *outH = s->m_nHeight;
        return;
    }
    *outW = 5;
    *outH = 5;
}

// @decomp va=0x1404e3890 symbol=ScrollBarButton_vfunc_112 status=cleaned name=ScrollBarButton::vfunc_112 subsys=vgui_and_input
void ScrollBarButton_vfunc_112(VGuiPanel* self, s32 btn)
{
    if (self->IsFlag1F8Int(btn) && self->Func950(btn) && self->Func930())
    {
        self->Func8F0Int(0);
        self->Invalidate();
        g_pInput_14d40b3b8->SetKeyFocus(nullptr);
    }
}

// @decomp va=0x1404a7e60 symbol=shared_vfunc_4a7e60 status=cleaned name=shared_vfunc_4a7e60 subsys=vgui_and_input
void shared_vfunc_4a7e60(VGuiPanel* self, void* arg)
{
    IVGuiPanelMgr* sub = *(IVGuiPanelMgr**)((u8*)self + 0x2F8);
    s32 id = sub->GetItemId128();
    if (id != -1)
    {
        char buf[0x800];
        g_pKeyValues_14d40b388->GetItemText(buf, 0x800, id, arg);
        self->SetText840(buf, true);
    }
}

// @decomp va=0x1404842f0 symbol=AnimatingImagePanel_vfunc_33 status=cleaned name=vgui::AnimatingImagePanel::vfunc_33 subsys=vgui_and_input
void AnimatingImagePanel_vfunc_33(AnimImagePanel* self)
{
    if (self->m_bPlaying)
    {
        if (g_pSystem_14d40b370->GetTime30() >= self->m_nNextTime)
        {
            self->m_nNextTime = g_pSystem_14d40b370->GetTime30() + self->m_nFrameDelay;
            ++self->m_nCurFrame;
            if (self->m_nCurFrame < 0 || self->m_nCurFrame >= self->m_nNumFrames)
                self->m_nCurFrame = 0;
            self->Invalidate();
        }
    }
}

// @decomp va=0x140498650 symbol=shared_vfunc_498650 status=cleaned name=shared_vfunc_498650 subsys=vgui_and_input
void shared_vfunc_498650(VGuiPanel* self)
{
    if (self->IsEnabled1F8())
    {
        self->SetState9A8(1, false);
        self->SetState9A8(3, true);
        self->SetState9A8(2, false);
    }
    else
    {
        self->SetState9A8(1, false);
        self->SetState9A8(3, false);
        self->SetState9A8(2, true);
    }
}

// @decomp va=0x14049ae00 symbol=CheckButton_vfunc_286 status=cleaned name=vgui::CheckButton::vfunc_286 subsys=vgui_and_input
void CheckButton_vfunc_286(CheckBtn* self, bool state)
{
    if (self->m_bChecked)
    {
        void* mem = g_KVAlloc_141f105c0.Alloc(0x50);
        void* kv = mem ? KV_InitBool_140472fb0(mem, "CheckButtonChecked", "state", state) : nullptr;
        self->SendMessage1C0(kv);
        CheckBtn_SetState_140497b30(self, state);
    }
}

// @decomp va=0x14049c840 symbol=CBuildModeNavCombo_vfunc_130 status=cleaned name=CBuildModeNavCombo::vfunc_130 subsys=vgui_and_input
void CBuildModeNavCombo_vfunc_130(NavCombo* self, u16 key)
{
    if (!self->IsEdit8F0() && key != 9)
    {
        s32 prev = self->m_pList->m_nSel;
        self->m_pList->OnKey410(key);
        if (self->m_pList->m_nSel != prev)
            NavCombo_OnChanged_14049c8c0(self, self->m_pList->m_nSel);
        else
            NavCombo_BaseKey_1404f75d0(self, key);
    }
    else
    {
        NavCombo_BaseKey_1404f75d0(self, key);
    }
}

// @decomp va=0x14049b8d0 symbol=CBuildModeNavCombo_vfunc_334 status=cleaned name=CBuildModeNavCombo::vfunc_334 subsys=vgui_and_input
void CBuildModeNavCombo_vfunc_334(NavCombo* self, void* text, void* data)
{
    void* mem = g_KVAlloc_141f105c0.Alloc(0x50);
    void* kv = mem ? KV_InitStr_140472dc0(mem, "SetText", "text", text) : nullptr;
    self->m_pList->SetChild790((VGuiPanel*)text, kv, self, data);
}

// @decomp va=0x14049f9b0 symbol=shared_vfunc_49f9b0 status=cleaned name=shared_vfunc_49f9b0 subsys=vgui_and_input
void shared_vfunc_49f9b0(VGuiPanel* self, void* a, void* b)
{
    if (!g_pIVGui_14d40b358->IsFlag158(a))
        b = ((VGuiPanel*)((u8*)self + 0x288))->GetKey48(a, b);
    void* vp = self->GetVPanel();
    VGuiPanel* parent = (VGuiPanel*)self->GetParent170();
    if (parent)
        parent->SendKey6A0(vp, b);
}

// @decomp va=0x1404b98c0 symbol=ListViewPanel_vfunc_110 status=cleaned name=vgui::ListViewPanel::vfunc_110 subsys=vgui_and_input
void ListViewPanel_vfunc_110(VGuiPanel* self, s32 code)
{
    if (code == 0x6C || code == 0x6D)
    {
        self->Func7F8();
        self->SetVisible(false);
        if (code == 0x6D)
        {
            void* mem = g_KVAlloc_141f105c0.Alloc(0x50);
            void* kv = mem ? KV_InitBoolInt_140472fb0(mem, "OpenContextMenu", "itemID", -1) : nullptr;
            self->SendMessage1C0(kv);
        }
    }
}

// @decomp va=0x1404ec940 symbol=Slider_vfunc_139 status=cleaned name=vgui::Slider::vfunc_139 subsys=vgui_and_input
void Slider_vfunc_139(SliderPanel* self)
{
    SliderBaseLayout_1404c91e0(self);
    self->Func838();
    VGuiPanel* a = self->m_pKnobA;
    if (a)
    {
        s32 w, h;
        a->GetSize10(w, h);
        a->SetSize20(w, h);
    }
    VGuiPanel* b = self->m_pKnobB;
    if (b)
    {
        s32 w, h;
        b->GetSize10(w, h);
        b->SetSize20(w, h);
    }
}

// @decomp va=0x1404dddb0 symbol=RichTextCommon_vfunc_111 status=cleaned name=vgui::RichTextCommon::vfunc_111 subsys=vgui_and_input
void RichTextCommon_vfunc_111(RichTextPanel* self, s32 code)
{
    if (!self->m_bEnabled || code != 0x6C)
        return;
    typedef void (*FnVoid)(void*);
    ((FnVoid)self->vtable[0x370 / 8])(self);
    ((FnVoid)self->vtable[0x8E8 / 8])(self);
    s32 start = self->m_nCursorPos;
    ((FnVoid)self->vtable[0x8E0 / 8])(self);
    s32 pos = self->m_nCursorPos;
    if (pos > 0 && pos - 1 < self->m_nLen && iswspace_1411bbe04(self->m_pChars[pos - 1]))
    {
        --self->m_nCursorPos;
        pos = pos - 1;
    }
    self->m_nSelStart = start;
    self->m_nSelEnd = pos;
    self->m_bDirty = 1;
}

// @decomp va=0x1404bea80 symbol=GuiMessageBox_vfunc_310 status=cleaned name=vgui::GuiMessageBox::vfunc_310 subsys=vgui_and_input
void GuiMessageBox_vfunc_310(MsgBoxPanel* self, const char* cmd)
{
    void* old = self->m_pKV;
    if (old)
    {
        StrFree_140473210(old);
        g_KVAlloc_141f105c0.Free(old);
    }
    void* mem = g_KVAlloc_141f105c0.Alloc(0x50);
    self->m_pKV = mem ? KV_InitStr_140472dc0(mem, "Command", "command", cmd) : nullptr;
}

} // namespace AgS4dVguiControls
} // namespace ag_u6

// --- Merged from vgui_ops_ltcg_5.cpp ---
namespace ag_u7 {
// VGUI core services and utility helpers: image drawing shims, hotkey parsing,
// drag-drop hover handling, bitmap size query, tree/layout helpers, system
// queries (free disk space, default browser), Win32 focus/IME helpers, scheme
// lookup, and recursive child search.


namespace AgS4dVguiCore
{

struct IAllocator
{
    void** vtable;
    void* Alloc(size_t size)
    {
        typedef void* (*Fn)(IAllocator*, size_t);
        return (*(Fn*)((u8*)vtable + 0x08))(this, size);
    }
    void Free28(void* ptr)
    {
        typedef void (*Fn)(IAllocator*, void*);
        (*(Fn*)((u8*)vtable + 0x28))(this, ptr);
    }
};

struct Surface
{
    void** vtable;
    void DrawSetTextColor(s32 r, s32 g, s32 b, s32 a)
    {
        typedef void (*Fn)(Surface*, s32, s32, s32, s32);
        (*(Fn*)((u8*)vtable + 0xC8))(this, r, g, b, a);
    }
    void DrawTexturedRect(s32 x0, s32 y0, s32 x1, s32 y1)
    {
        typedef void (*Fn)(Surface*, s32, s32, s32, s32);
        (*(Fn*)((u8*)vtable + 0x168))(this, x0, y0, x1, y1);
    }
};

struct VGuiPanel
{
    void** vtable;
    bool IsValid230()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x230))(this);
    }
    void Release(s32 flags)
    {
        typedef void (*Fn)(VGuiPanel*, s32);
        (*(Fn*)((u8*)vtable + 0x08))(this, flags);
    }
    s32 GetSelected828()
    {
        typedef s32 (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x828))(this);
    }
    void SetRange778(s32 val)
    {
        typedef void (*Fn)(VGuiPanel*, s32);
        (*(Fn*)((u8*)vtable + 0x778))(this, val);
    }
    s32 GetRange780()
    {
        typedef s32 (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x780))(this);
    }
    f32 GetVisibleCount9A0()
    {
        typedef f32 (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x9A0))(this);
    }
};

struct FontOwner : public VGuiPanel
{
    u8         pad_008[0x148];
    VGuiPanel* m_pChildren[2]; // +0x150
    u8         pad_160[0x214];
    u16        m_hStr;         // +0x374
};

struct DragDropTarget
{
    u8    pad_00[0x10];
    void* m_pPanel; // +0x10
};

struct DropGlobalA
{
    void** vtable;
    bool IsActive()
    {
        typedef bool (*Fn)(DropGlobalA*);
        return (*(Fn*)((u8*)vtable + 0x50))(this);
    }
};

struct DropSub
{
    u8         pad_00[0x40];
    VGuiPanel* m_pPanel; // +0x40
};

struct DropGlobalB
{
    void** vtable;
    DropSub* GetDragInfo()
    {
        typedef DropSub* (*Fn)(DropGlobalB*);
        return (*(Fn*)((u8*)vtable + 0x30))(this);
    }
};

struct BitmapObj
{
    u8  pad_00[0x08];
    s32 m_nTexId;  // +0x08
    u8  pad_0C[0x01];
    u8  m_bValid;  // +0x0D
    u8  pad_0E[0x1A];
    s32 m_nWidth;  // +0x28
    s32 m_nHeight; // +0x2C
};

struct ScrollList : public VGuiPanel
{
    u8         pad_008[0x370];
    VGuiPanel* m_pScrollBar; // +0x378
};

struct SizeObj
{
    void** vtable;
    u8  pad_008[0x20];
    s32 m_nWidth;  // +0x28
    s32 m_nHeight; // +0x2C
};

struct SizeOwner
{
    u8       pad_00[0x240];
    SizeObj* m_pSize; // +0x240
};

struct TreeChild
{
    SizeOwner* m_pOwner; // +0x00
    void*      m_pSelf;  // +0x08
    u8         pad_10[0x18];
}; // size 0x28

struct TreeLayout
{
    u8         pad_00[0x08];
    TreeChild* m_pChildren; // +0x08
    u8         pad_10[0x10];
    s32        m_nCount;    // +0x20
    u8         pad_24[0x04];
    s32        m_nW;        // +0x28
    s32        m_nH;        // +0x2C
};

struct TreeVec
{
    void** m_pData;  // +0x00
    u8     pad_08[0x38];
    void** m_pItems; // +0x40
    u8     pad_48[0x10];
    s32    m_nCount; // +0x58
};

struct KeyEntry
{
    u16         m_nKey;  // +0x00
    u8          pad_02[0x06];
    const char* m_pName; // +0x08
    u8          pad_10[0x10];
}; // size 0x20

struct TreeNode
{
    void** vtable;
    u8 pad_08[0x274];
    s32 m_nIdx;           // +0x27C
    u8 pad_280[0x10];
    TreeNode** m_Children;// +0x290
    u8 pad_298[0x10];
    s32 m_nChildCount;    // +0x2A8
    u8 pad_2AC[0x04];
    u8 m_bExpanded;       // +0x2B0
    u8 pad_2B1[0x0F];
    void* m_pSubC0;       // +0x2C0
    void* m_pSubC8;       // +0x2C8
    u8 pad_2D0[0x10];
    void* m_pTree;        // +0x2E0
};

struct InputCtx
{
    u8 pad_00[0x6C];
    s32 m_nActive; // +0x6C
};

extern "C"
{
    extern Surface*    g_pSurface_14d40b3b0;
    extern IAllocator* g_pMemAlloc_14d40b538;
    extern DropGlobalA g_DropA_1641e5740;
    extern DropGlobalB g_DropB_1641e58d0;
    extern VGuiPanel*  g_pSurface_14d410958;
    extern KeyEntry    g_KeyTable_14171dc30[];
    extern void      (*g_pMsgFn_1412968c0)(const char* msg);
    extern s32       (*g_pGetDiskFree_141296330)(const char* dir, u64* freeBytes, u64* totalBytes, u64* totalFree);
    extern char        g_szBrowserPath_16a28dfb0[0x104];
    extern const char  g_szHttpKey_141395530[];
    extern void*       g_pInputCtx_141878d68;
    extern void*       g_pInputMgr_14c199eb0;
    extern s64         g_nMatPrefixLen_1413233c8;
    extern const char* g_pLastScheme_14d410970;

    extern void*       (__stdcall * __imp_GetFocusHwnd_141296b68)();
    extern s32         (__stdcall * __imp_ShellExec_141296a90)(void* hwnd, const char* op, const char* file, const char* params);

    extern void        sub_140497e40(FontOwner* self);
    extern void        TreeVec_Clear_1404812b0(TreeVec* self);
    extern IAllocator* GetMemAlloc_140462930();
    extern int         V_snprintf_140511ac0(char* dst, size_t sz, const char* fmt, ...);
    extern s32         strnicmp_1411bc620(const char* a, const char* b, s64 n);
    extern s32         V_snprintf_14047cbe0(char* dst, s32 cap, const char* fmt, ...);
    extern char*       strstr_14119e548(char* s, const char* sub);
    extern void*       memcpy_1411bd6d0(void* dst, const void* src, s64 n);
    extern void*       FindChild_14048f9e0(void* self, const char* name);
}

// @decomp va=0x1404a8db0 symbol=Image_DrawSetTextColor status=cleaned name=vgui::Image::DrawSetTextColor subsys=vgui_and_input
void Image_DrawSetTextColor(void*, s32 r, s32 g, s32 b, s32 a)
{
    g_pSurface_14d40b3b0->DrawSetTextColor(r, g, b, a);
}

// @decomp va=0x1404a8ee0 symbol=Image_DrawTexturedRect status=cleaned name=vgui::Image::DrawTexturedRect subsys=vgui_and_input
void Image_DrawTexturedRect(void*, s32 x0, s32 y0, s32 x1, s32 y1)
{
    g_pSurface_14d40b3b0->DrawTexturedRect(x0, y0, x1, y1);
}

// @decomp va=0x1404ab520 symbol=sub_1404ab520 status=cleaned name=sub_1404ab520 subsys=vgui_and_input
int sub_1404ab520(void*, const char* str)
{
    const char* p = str;
    while (*p)
    {
        if (*p == '&')
        {
            ++p;
            if (*p != '&')
            {
                if (*p == '\0')
                    break;
                if (isalnum(*p))
                    return tolower(*p);
            }
        }
        ++p;
    }
    return 0;
}

// @decomp va=0x140497f40 symbol=sub_140497f40 status=cleaned name=sub_140497f40 subsys=vgui_and_input
void sub_140497f40(FontOwner* self)
{
    if (self->IsValid230())
    {
        for (int i = 0; i < 2; ++i)
        {
            if (self->m_pChildren[i])
                self->m_pChildren[i]->Release(4);
        }
        sub_140497e40(self);
    }
}

// @decomp va=0x1405131d0 symbol=CSurfaceDragDropTarget_DragOver status=cleaned name=CSurfaceDragDropTarget::DragOver subsys=vgui_and_input
s32 CSurfaceDragDropTarget_DragOver(DragDropTarget* self, s32, s32, s32* outEffect)
{
    *outEffect = 0;
    if (self->m_pPanel && g_DropA_1641e5740.IsActive())
    {
        DropSub* sub = g_DropB_1641e58d0.GetDragInfo();
        if (sub)
        {
            typedef bool (*Fn)(VGuiPanel*, void*);
            if ((*(Fn*)((u8*)sub->m_pPanel->vtable + 0x70))(sub->m_pPanel, self->m_pPanel))
                *outEffect = 1;
        }
    }
    return 0;
}

// @decomp va=0x140529d80 symbol=Bitmap_vfunc_3 status=cleaned name=vgui::Bitmap::vfunc_3 subsys=vgui_and_input
void Bitmap_vfunc_3(BitmapObj* self, s32* outW, s32* outH)
{
    *outW = 0;
    *outH = 0;
    if (self->m_bValid)
    {
        if (self->m_nWidth == 0 && self->m_nHeight == 0)
        {
            typedef void (*Fn)(VGuiPanel*, s32, s32*, s32*);
            (*(Fn*)((u8*)g_pSurface_14d410958->vtable + 0x160))(g_pSurface_14d410958, self->m_nTexId, &self->m_nWidth, &self->m_nHeight);
        }
        *outW = self->m_nWidth;
        *outH = self->m_nHeight;
    }
}

// @decomp va=0x1404b19a0 symbol=sub_1404b19a0 status=cleaned name=sub_1404b19a0 subsys=vgui_and_input
void sub_1404b19a0(ScrollList* self)
{
    s32 sel = self->GetSelected828();
    s32 top = self->m_pScrollBar->GetRange780();
    s32 vis = (s32)self->GetVisibleCount9A0();
    if (sel < top)
        self->m_pScrollBar->SetRange778(sel);
    else if (sel >= top + vis)
        self->m_pScrollBar->SetRange778(sel - vis + 1);
}

// @decomp va=0x1404c8ee0 symbol=sub_1404c8ee0 status=cleaned name=sub_1404c8ee0 subsys=vgui_and_input
void sub_1404c8ee0(TreeLayout* self)
{
    self->m_nW = -1;
    self->m_nH = -1;
    for (s32 i = 0; i < self->m_nCount; ++i)
    {
        TreeChild* ch = &self->m_pChildren[i];
        TreeLayout* layout = (TreeLayout*)ch->m_pSelf;
        if (layout)
        {
            sub_1404c8ee0(layout);
        }
        else if (ch->m_pOwner && ch->m_pOwner->m_pSize)
        {
            sub_1404c8ee0((TreeLayout*)ch->m_pOwner->m_pSize);
        }
    }
}

// @decomp va=0x140480600 symbol=sub_140480600 status=cleaned name=sub_140480600 subsys=vgui_and_input
void sub_140480600(TreeVec* self)
{
    TreeVec_Clear_1404812b0(self);
    for (s32 i = 0; i < self->m_nCount; ++i)
    {
        if (!g_pMemAlloc_14d40b538)
            g_pMemAlloc_14d40b538 = GetMemAlloc_140462930();
        g_pMemAlloc_14d40b538->Free28(self->m_pItems[i]);
    }
    self->m_nCount = 0;
}

// @decomp va=0x14051fe30 symbol=sub_14051fe30 status=cleaned name=sub_14051fe30 subsys=vgui_and_input
void sub_14051fe30(u16 key)
{
    KeyEntry* found = nullptr;
    for (u32 i = 0; i < 0xA8; ++i)
    {
        if (g_KeyTable_14171dc30[i].m_nKey == key)
        {
            found = &g_KeyTable_14171dc30[i];
            break;
        }
    }
    if (found)
    {
        char buf[0x400];
        V_snprintf_140511ac0(buf, 0x200, "I", found->m_pName ? found->m_pName : "?");
        g_pMsgFn_1412968c0(buf);
        g_pMsgFn_1412968c0("\n");
    }
}

// @decomp va=0x1405126b0 symbol=CSystem_GetFreeDiskSpace status=cleaned name=CSystem::GetFreeDiskSpace subsys=vgui_and_input
double CSystem_GetFreeDiskSpace(void*, const char* path)
{
    char buf[260];
    strcpy(buf, path);
    char* slash = strstr(buf, "\\");
    if (slash)
        slash[1] = '\0';
    u64 freeBytes, totalBytes, totalFree;
    if (g_pGetDiskFree_141296330(buf, &freeBytes, &totalBytes, &totalFree))
        return (double)freeBytes;
    return 0.0;
}

// @decomp va=0x140512f40 symbol=CSystem_GetDefaultBrowser status=cleaned name=CSystem::GetDefaultBrowser subsys=vgui_and_input
const char* CSystem_GetDefaultBrowser(void* self)
{
    g_szBrowserPath_16a28dfb0[0] = '\0';
    char* p = g_szBrowserPath_16a28dfb0;
    typedef bool (*FnGetReg)(void*, const char*, char*, s32);
    if (((FnGetReg)(*(void***)self)[0x68 / 8])(self, g_szHttpKey_141395530, p, 0x104))
    {
        if (strlen(p) > 6)
            return p;
    }
    if (__imp_ShellExec_141296a90(nullptr, p, nullptr, nullptr))
    {
        if (strlen(p) > 6)
            return p;
    }
    return nullptr;
}

// @decomp va=0x140518330 symbol=CWin32Surface_HasFocus status=cleaned name=CWin32Surface::HasFocus subsys=vgui_and_input
bool CWin32Surface_HasFocus(void* self)
{
    void* focus = __imp_GetFocusHwnd_141296b68();
    if (!focus)
        return false;
    typedef s32 (*FnCount)(void*);
    typedef void* (*FnGet)(void*, s32);
    typedef void** (*FnHwnd)(void*);
    for (s32 i = 0; i < ((FnCount)(*(void***)self)[0x340 / 8])(self); ++i)
    {
        void* child = ((FnGet)(*(void***)self)[0x348 / 8])(self, i);
        if (focus == *((FnHwnd)(*(void***)child)[0x10 / 8])(child))
            return true;
    }
    return false;
}

// @decomp va=0x140505470 symbol=TreeNode_SetFont_505470 status=cleaned name=vgui::TreeNode::SetFont subsys=vgui_and_input
void TreeNode_SetFont_505470(TreeNode* self, s32 font)
{
    if (!font)
        return;
    typedef void (*FnFont)(void*, s32);
    typedef void (*FnInv)(void*, bool, bool);
    ((FnFont)(*(void***)self->m_pSubC0)[0x8B8 / 8])(self->m_pSubC0, font);
    ((FnFont)(*(void***)self->m_pSubC8)[0x130 / 8])(self->m_pSubC8, font);
    ((FnInv)self->vtable[0x240 / 8])(self, false, false);
    for (s32 i = 0; i < self->m_nChildCount; ++i)
        TreeNode_SetFont_505470(self->m_Children[i], font);
}

// @decomp va=0x140520220 symbol=CInputWin32_GetIMELanguage status=cleaned name=CInputWin32::GetIMELanguage subsys=vgui_and_input
void CInputWin32_GetIMELanguage(void*, char* outBuf, s32 bufSize)
{
    InputCtx* ctx = (InputCtx*)g_pInputCtx_141878d68;
    if (!ctx->m_nActive)
        return;
    void* mgr = g_pInputMgr_14c199eb0;
    if (!mgr)
        return;
    typedef u16 (*FnGetId)(void*);
    typedef void (*FnGetName)(void*, const char*, char*, s32);
    u16 id = ((FnGetId)(*(void***)mgr)[0x10 / 8])(mgr);
    KeyEntry* table = g_KeyTable_14171dc30;
    for (u32 i = 0; i < 0xA8; ++i)
    {
        if (table[i].m_nKey == id)
        {
            KeyEntry* entry = &table[i];
            if (entry)
            {
                ((FnGetName)(*(void***)mgr)[0x20 / 8])(mgr, entry->m_pName, outBuf, bufSize);
                return;
            }
            break;
        }
    }
    outBuf[0] = '\0';
}

// @decomp va=0x140523940 symbol=CSchemeManager_GetScheme status=cleaned name=CSchemeManager::GetScheme subsys=vgui_and_input
void CSchemeManager_GetScheme(void* self, const char* name)
{
    if (!strnicmp_1411bc620("material/", name, g_nMatPrefixLen_1413233c8) ||
        !strnicmp_1411bc620("material\\", name, g_nMatPrefixLen_1413233c8))
    {
        name += g_nMatPrefixLen_1413233c8;
    }
    char buf[256];
    V_snprintf_14047cbe0(buf, 256, "%s", name);
    char* ext = strstr_14119e548(buf, "_gen.rpak");
    if (ext)
        *ext = '\0';
    g_pLastScheme_14d410970 = buf;
    typedef void* (*FnGetRoot)(void*);
    typedef void (*FnLoad)(void*, const char*);
    void* root = ((FnGetRoot)(*(void***)self)[0x90 / 8])(self);
    ((FnLoad)(*(void***)root)[0xD0 / 8])(root, buf);
}

// @decomp va=0x14048f930 symbol=sub_14048f930 status=cleaned name=sub_14048f930 subsys=vgui_and_input
void sub_14048f930(void* self, char* outBuf, s32, void* panel)
{
    s32 idx = 1;
    typedef const char* (*FnGetName)(void*);
    const char* name = ((FnGetName)(*(void***)panel)[0xC8 / 8])(panel);
    char prefix[25];
    memcpy_1411bd6d0(prefix, name, 25);
    prefix[24] = '\0';
    V_snprintf_14047cbe0(outBuf, 0xFF, "%s%d", prefix, idx);
    while (FindChild_14048f9e0(self, outBuf))
    {
        ++idx;
        V_snprintf_14047cbe0(outBuf, 0xFF, "%s%d", prefix, idx);
    }
}

} // namespace AgS4dVguiCore
} // namespace ag_u7
