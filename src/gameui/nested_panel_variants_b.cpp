// @decomp-flags /d2ssa-sdsu-trees-
#include "tier0/platform.h"

struct CNestedPanelRui2;
struct PanelAllocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t bytes) = 0;
};

extern "C" PanelAllocator* Allocator_14D40B538;
extern "C" PanelAllocator* CreateGlobalMemAlloc();
extern "C" CNestedPanelRui2* CNestedPanel_Ctor(CNestedPanelRui2*, void*, void*);

// @decomp va=0x140979580 symbol=CreateNestedPanel_140979580 status=cleaned name=sub_140979580 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE CNestedPanelRui2* CreateNestedPanel_140979580()
{
    if (!Allocator_14D40B538)
        Allocator_14D40B538 = CreateGlobalMemAlloc();
    auto* panel = static_cast<CNestedPanelRui2*>(Allocator_14D40B538->Alloc(0x3e0));
    return panel ? CNestedPanel_Ctor(panel, nullptr, nullptr) : nullptr;
}
