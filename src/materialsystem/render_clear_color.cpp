#include "tier0/platform.h"

namespace
{
struct Node
{
    byte pad00[0x38];
    void* view;
    byte reserved[24];
};
struct Device
{
    struct Methods
    {
        void* pad00[50];
        void (*Clear)(Device*, void*, const float*);
    }* methods;
};
extern "C" Device* g_Device_14D3F7F10;
extern "C" s16 g_Base_141322F68;
extern "C" Node** g_Pages_167200588;
}

// @decomp va=0x1403fa3e0 symbol=Render_ClearBlack status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE void Render_ClearBlack(s16 id)
{
    u32 index = id - g_Base_141322F68;
    Device* device = g_Device_14D3F7F10;
    float color[4] = { 0.f, 0.f, 0.f, 1.f };
    Node& node = g_Pages_167200588[index >> 7][index & 127];
    device->methods->Clear(device, node.view, color);
}

// @decomp va=0x1403fee90 symbol=Render_ClearTransparent status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE void Render_ClearTransparent(s16 id)
{
    float color[4] = { 0.f, 0.f, 0.f, 0.f };
    u32 index = id - g_Base_141322F68;
    Node& node = g_Pages_167200588[index >> 7][index & 127];
    Device* device = g_Device_14D3F7F10;
    device->methods->Clear(device, node.view, color);
}
