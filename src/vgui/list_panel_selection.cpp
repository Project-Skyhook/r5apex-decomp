// @decomp-flags /d2SSAOptimizer-
#include "panel_action_messages.h"

namespace
{
struct ListPanel
{
    byte pad00[0x2f8];
    ListElem* items;
    u32 capacity;
    byte pad304[0x20];
    int last;
    byte pad328[0x68];
    UtlVecInt selected;
};
}

// @decomp va=0x1404b1bc0 symbol=ListPanel_IsItemSelected status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool ListPanel_IsItemSelected(ListPanel* panel, int item)
{
    if (u32(item) >= panel->capacity || item > panel->last)
        return false;
    if (panel->items[item].next == item && panel->items[item].prev != item)
        return false;
    for (int i = 0; i < panel->selected.m_Size; ++i)
        if (panel->selected.m_pMemory[i] == item)
        {
            if (i >= 0)
                return true;
            break;
        }
    return false;
}

// @decomp va=0x1404b1c30 size=365 symbol=ListPanel_SelectItem status=cleaned name=ListPanel_SelectItem subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ListPanel_SelectItem(u8* self, s32 itemID) {
    if (static_cast<u32>(itemID) >= static_cast<u32>(*reinterpret_cast<s32*>(self + 0x300)) ||
        itemID > *reinterpret_cast<s32*>(self + 0x324)) {
        return;
    }
    s64 offset = static_cast<s64>(itemID) * 2;
    ListElem* elems = *reinterpret_cast<ListElem**>(self + 0x2F8);
    if (reinterpret_cast<ListElem*>(reinterpret_cast<u64*>(elems) + offset)->next == itemID &&
        reinterpret_cast<ListElem*>(reinterpret_cast<u64*>(elems) + offset)->prev != itemID) {
        return;
    }
    *reinterpret_cast<s32*>(self + 0x3B0) = itemID;
    AddToTailInt(reinterpret_cast<UtlVecInt*>(self + 0x390), itemID);
    KeyValues* kv = new KeyValues("ItemSelected");
    reinterpret_cast<void (*)(void*, KeyValues*)>(VT(self)[0x1C0 / 8])(self, kv);
    for (s32 i = 0; i < 2; ++i) {
        void* p = reinterpret_cast<void**>(self + 0x150)[i];
        if (p) {
            reinterpret_cast<void (*)(void*, s32)>(VT(p)[0x08 / 8])(p, 3);
        }
    }
    reinterpret_cast<void (*)(void*)>(VT(self)[0x28 / 8])(self);
}
