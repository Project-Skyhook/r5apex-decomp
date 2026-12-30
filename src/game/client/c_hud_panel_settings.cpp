#include "tier0/memalloc.h"

extern "C" void Free_14117FCF0(void*, int);
extern "C" void ConstructPanelData_140925080(void*, void*);

extern "C" int g_User_14D4DCF8C;
extern "C" byte g_DefaultType_1423323C0;
extern "C" void SetValue_14094DD90(u8*, float, bool);
extern "C" void Refresh_14094E240(u8*);

// @decomp va=0x14094e0b0 symbol=SetHudPanelValue_14094E0B0 status=cleaned name=SetHudPanelValue subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void SetHudPanelValue_14094E0B0(u8* self, void* source)
{
    auto& data = *reinterpret_cast<void**>(self + 0x330);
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
        if (data && *reinterpret_cast<void**>(data) != &g_DefaultType_1423323C0)
        {
            void* value = reinterpret_cast<void**>(data)[2 * s64(g_User_14D4DCF8C) + 1];
            SetValue_14094DD90(self, *reinterpret_cast<float*>(static_cast<u8*>(value) + 0x68), true);
        }
        Refresh_14094E240(self);
    }
    else
    {
        if (data)
            Free_14117FCF0(data, 16);
        data = nullptr;
    }
}
