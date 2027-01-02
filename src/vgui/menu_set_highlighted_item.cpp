#include "tier0/wide_bits.h"
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include "tier1/keyvalues_system.h"

namespace
{
struct KeyValues;
extern "C" KeyValues* InitKeyValueInt_140472FB0(KeyValues* kv, const char* name, const char* k, s32 v);

struct MenuItem {
    void** vtable;
    void UnhighlightA10() {
        typedef void (*Fn)(MenuItem*);
        reinterpret_cast<Fn>(vtable[0xA10 / 8])(this);
    }
};

struct MenuElem {
    MenuItem* item;
    s32 prev;
    s32 next;
};

template<typename T>
struct CUtlVec {
    T* mem;       // +0x00
    s64 alloc;    // +0x08
    u8 pad_10[8]; // +0x10
    s32 count;    // +0x18
};

struct Menu {
    void** vtable;
    u8 pad_08[0x290];
    MenuElem* m_items;          // +0x298
    s32 m_alloc;                // +0x2A0
    u8 pad_2A4[0x0C];
    s32 m_head;                 // +0x2B0
    u8 pad_2B4[0x08];
    s32 m_nextId;               // +0x2BC
    u8 pad_2C0[0x04];
    s32 m_maxIdx;               // +0x2C4
    u8 pad_2C8[0x48];
    CUtlVec<s32> m_sepIndices;  // +0x310
    CUtlVec<void*> m_sepPanels; // +0x330
    u8 pad_350[0x08];
    s32 m_highlightId;          // +0x358

    void PostActionSignal(KeyValues* kv) {
        typedef void (*Fn)(Menu*, KeyValues*);
        reinterpret_cast<Fn>(vtable[0x1C0 / 8])(this, kv);
    }
};

}

// @decomp va=0x140510d30 symbol=Menu_SetCurrentlyHighlightedItem_140510D30 status=cleaned name=vgui_Menu_SetCurrentlyHighlightedItem subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Menu_SetCurrentlyHighlightedItem_140510D30(Menu* self, s32 itemId) {
    const s64 old = self->m_highlightId;
    if (itemId == s32(old))
        return;
    if (u32(old) < u32(self->m_alloc) && s32(old) <= self->m_maxIdx)
    {
        auto* items = self->m_items;
        const s64 itemIndex = WideOps::ThroughCarry(old);
        if (items[old].prev != s32(old) || items[old].next == s32(old))
            items[itemIndex].item->UnhighlightA10();
    }
    KeyValues* kv = static_cast<KeyValues*>(KeyValueTree::GetSystem()->Alloc(0x50));
    if (kv)
        kv = InitKeyValueInt_140472FB0(kv, "MenuItemHighlight", "itemID", itemId);
    else
        kv = nullptr;
    self->PostActionSignal(kv);
    self->m_highlightId = itemId;
}
