#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct VirtualObj { void** vtbl; };
struct ListSlot { VirtualObj* panel; s32 prev; s32 next; };
static FORCEINLINE void** VT(void* p) { return *reinterpret_cast<void***>(p); }
extern "C" void UtlLinkedListInt_Unlink(void*, s32);
extern "C" void RemovePanelIndex_1404B61F0(void*, s32*);
}

// @decomp va=0x1404b8a20 size=178 status=cleaned symbol=ListViewPanel_RemoveItem subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ListViewPanel_RemoveItem(u8* self, s32 idxInput)
{
    s32 idx = idxInput;
    u8* list = self + 0x288;
    if (static_cast<u32>(idx) >= *reinterpret_cast<u32*>(list + 8) ||
        idx > *reinterpret_cast<s32*>(list + 0x2C)) {
        return;
    }
    ListSlot* mem = *reinterpret_cast<ListSlot**>(list);
    if (mem[idx].prev == idx && mem[idx].next != idx) {
        return;
    }
    _ReadWriteBarrier();
    VirtualObj* item = mem[idx].panel;
    reinterpret_cast<void (*)(void*)>(VT(item)[0x2B0 / 8])(item);
    UtlLinkedListInt_Unlink(list, idx);
    ListSlot* mem2 = *reinterpret_cast<ListSlot**>(list);
    mem2[idx].next = *reinterpret_cast<s32*>(list + 0x20);
    *reinterpret_cast<s32*>(list + 0x20) = idx;
    RemovePanelIndex_1404B61F0(self + 0x2C0, &idxInput);
    RemovePanelIndex_1404B61F0(self + 0x2F8, &idxInput);
    reinterpret_cast<void (*)(void*, bool, s32)>(VT(self)[0x240 / 8])(self, false, 0);
}
