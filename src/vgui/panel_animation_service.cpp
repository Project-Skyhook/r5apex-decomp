// @decomp-remove-flag /GT
// @decomp-flags /GA
#include "tier0/memalloc.h"

extern "C" void* ConstructAnimationController_140484830(void*, void*);

// @decomp va=0x1404847a0 symbol=GetPanelService_1404847A0 status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* GetPanelService_1404847A0()
{
    static void* instance = []() -> void*
    {
        auto* allocator = MemAlloc_Get();
        void* mem = allocator->AllocImpl(0x328);
        return mem ? ConstructAnimationController_140484830(mem, nullptr) : nullptr;
    }();
    return instance;
}
