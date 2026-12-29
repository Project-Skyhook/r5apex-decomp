// Source Engine materialsystem: ResetExposureBuffers implementation.
#include "tier0/platform.h"

namespace
{
struct BufferPair
{
    void* counter;
    void* counterView;
    void* indirect;
    void* indirectViews[3];
};
struct Exposure
{
    unsigned active;
    BufferPair levels[2];
};
struct Box
{
    unsigned left, top, front, right, bottom, back;
};
struct DrawArgs
{
    unsigned indices, instances, first;
    int base;
    unsigned start;
};
struct Context
{
    struct Methods
    {
        void* slots[48];
        void (*UpdateSubresource)(Context*, void*, unsigned, const Box*, const void*, unsigned, unsigned);
    }* methods;
};
extern "C" Context* g_Context_14D3F7F10;
}

// @decomp va=0x1403f11b0 symbol=ResetExposureBuffers_1403F11B0 status=cleaned name=ResetExposureBuffers subsys=rendering
extern "C" DECOMP_NOINLINE void ResetExposureBuffers_1403F11B0(Exposure* state)
{
    for (int i = 0; i < 2; ++i)
    {
        BufferPair& pair = state->levels[i];
        Box box;
        box.left = 0;
        box.right = sizeof(DrawArgs);
        box.top = 0;
        box.bottom = 1;
        box.front = 0;
        box.back = 1;
        DrawArgs args = {};
        args.instances = 1;
        args.first = 1;
        g_Context_14D3F7F10->methods->UpdateSubresource(g_Context_14D3F7F10, pair.indirect, 0, &box, &args, 0, 0);
        box.right = sizeof(unsigned);
        unsigned zero = 0;
        g_Context_14D3F7F10->methods->UpdateSubresource(g_Context_14D3F7F10, pair.counter, 0, &box, &zero, 0, 0);
    }
    state->active = 0;
}
