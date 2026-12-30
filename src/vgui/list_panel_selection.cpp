// @decomp-flags /d2SSAOptimizer-
#include "panel_action_messages.h"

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
