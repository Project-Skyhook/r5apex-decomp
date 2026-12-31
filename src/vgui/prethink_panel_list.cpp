#include "tier0/platform.h"

namespace
{
struct List16Slot
{
    void* data;
    u16 prev;
    u16 next;
    u32 padding;
};

extern "C" u16 TreeNewNode_14052F250(void*);
extern "C" void UnlinkMaterial_1402ACA30(void*, u16);
}

static FORCEINLINE u16 AppendPanel(u8* self, void* panel)
{
    u8* list = self + 0x148;
    u16 idx = TreeNewNode_14052F250(list);
    if (idx == 0xFFFF)
        return 0xFFFF;
    UnlinkMaterial_1402ACA30(list, idx);
    List16Slot* mem = *reinterpret_cast<List16Slot**>(list);
    mem[idx].next = 0xFFFF;
    u16 head = *reinterpret_cast<u16*>(list + 0x1A);
    mem[idx].prev = head;
    *reinterpret_cast<u16*>(list + 0x1A) = idx;
    if (head == 0xFFFF)
    {
        *reinterpret_cast<u16*>(list + 0x18) = idx;
    }
    else
    {
        (*reinterpret_cast<List16Slot**>(list))[head].next = idx;
    }
    ++(*reinterpret_cast<u16*>(list + 0x1E));
    (*reinterpret_cast<List16Slot**>(list))[idx].data = panel;
    return idx;
}

// @decomp va=0x1405283b0 size=157 status=cleaned name=CVGui::AddPanelToPreThinkList subsys=vgui_and_input symbol=AddPanelToPreThinkList_1405283B0
extern "C" DECOMP_NOINLINE u16 AddPanelToPreThinkList_1405283B0(u8* self, void* panel)
{
    return AppendPanel(self, panel);
}
