#include "tier0/platform.h"

namespace
{
struct Device
{
    struct Methods
    {
        void* pad[8];
        void (*BindPixel)(Device*, u32, u32, void**);
        void* pad48[6];
        void (*Unmap)(Device*, void*, u32);
        void* pad80[9];
        void (*BindVertex)(Device*, u32, u32, void**);
    }* methods;
};
extern "C" Device* g_Device_14D3F7F10;
extern "C" void* g_Table_141989BE0[];
extern "C" u32 g_Index_141F02D78;
}

// @decomp va=0x14040d490 symbol=Render_UnlockAndBind status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE void Render_UnlockAndBind()
{
    auto device = g_Device_14D3F7F10;
    device->methods->Unmap(device, g_Table_141989BE0[size_t(g_Index_141F02D78) + 0xaf234], 0);
    device = g_Device_14D3F7F10;
    device->methods->BindVertex(device, 61, 1, &g_Table_141989BE0[static_cast<u64>(g_Index_141F02D78) + 0xaf243]);
    device = g_Device_14D3F7F10;
    return device->methods->BindPixel(device, 61, 1, &g_Table_141989BE0[static_cast<u64>(g_Index_141F02D78) + 0xaf243]);
}
