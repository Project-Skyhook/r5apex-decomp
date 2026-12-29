// @decomp-ltcg
// VGUI linked-list containers, panel handle lookups, and list/menu controls.

#include <stdint.h>
#include <stddef.h>
#include "tier0/platform.h"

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
    extern VirtualObj* g_pVGuiPanel_vl2g;
    extern IKeyValuesSystem g_KeyValuesSystem_vl2g;
    extern void* g_panelMap_vl2g;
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
            VT(g_pVGuiPanel_vl2g)[0x98 / 8])(g_pVGuiPanel_vl2g, h);
        if (vp) {
            return reinterpret_cast<VirtualObj* (*)(void*, void*, void*)>(
                VT(g_pVGuiPanel_vl2g)[0x270 / 8])(g_pVGuiPanel_vl2g, vp, &g_panelMap_vl2g);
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
