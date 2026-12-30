// @decomp-flags /Os
#include "tier0/memalloc.h"

extern "C" void Free_14117FCF0(void*, int);
extern "C" void ConstructPanelData_140925080(void*, void*);

// @decomp va=0x14094e1a0 symbol=SetHudPanelData_14094E1A0 status=cleaned name=SetHudPanelData subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void SetHudPanelData_14094E1A0(u8* self, void* source)
{
    auto& data = *reinterpret_cast<void**>(self + 0x338);
    if (source)
    {
        if (data)
            Free_14117FCF0(data, 16);
        void* storage = MemAlloc_Get()->AllocImpl(16);
        if (storage)
        {
            ConstructPanelData_140925080(storage, source);
            data = storage;
        }
        else
            data = nullptr;
    }
    else
    {
        if (data)
            Free_14117FCF0(data, 16);
        data = nullptr;
    }
}
