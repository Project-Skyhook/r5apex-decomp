#include <cstring>
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Texture
{
    struct Methods
    {
        void* slots[43];
        u16 (*GetHandle)(Texture*, int);
    }* methods;
};

struct Bindings
{
    void* targets[8];
    byte pad[120];
    int count;
    byte reserved[20];
};

struct RenderState
{
    byte pad[40];
    Bindings bindings;
};
struct Parameters
{
    byte pad[48];
    u64 value, previous;
    byte tail[144];
};
struct Constants
{
    u16 handle;
    void* resource;
    Parameters data;
};
struct Device
{
    byte pad[0xf0];
    u16* active;
    byte pad2[8];
    u16 target, source;
};
struct Mapping { Parameters* data; u32 rowPitch, depthPitch; };
struct Context
{
    struct Methods
    {
        void* slots[14];
        int (*Map)(Context*, void*, int, int, int, Mapping*);
        void (*Unmap)(Context*, void*, int);
        void* pad[55];
        void (*SetBuffers)(Context*, int, int, void**);
    }* methods;
};
struct Settings { byte pad[24]; bool enabled; };
struct Manager
{
    struct Methods
    {
        void* slots[48];
        Settings* (*GetSettings)(Manager*);
    }* methods;
};
struct View { byte pad[8]; int width, height; };

extern "C"
{
    extern Device* g_Device_14D3F7E88;
    extern Context* g_Context_14D3F7F10;
    extern RenderState g_State_14D3FC740;
    extern Bindings g_Saved_1671FE420;
    extern Constants* g_Constants_14D3F7D88;
    extern Manager* g_Manager_14D40B320;
    void Prepare_14041AF20(u16);
    void SetBindings_140413660(Bindings*);
    void FirstPass_1403FE1C0(int, int, u16);
    void SecondPass_1403FDF70(int, int);
    void CopyTexHandles_140411260(u16, u16);
    void ShaderAPI_ClearCSState_M2();
    void sub_1403f1150();
    __declspec(noalias) void SwapFrameTargets_140413E30();
}
}

// @decomp va=0x1403fe440 symbol=DispatchFramePasses_1403FE440 status=cleaned name=DispatchFramePasses subsys=rendering
extern "C" DECOMP_NOINLINE void DispatchFramePasses_1403FE440(View* view, Texture* texture)
{
    Prepare_14041AF20(*g_Device_14D3F7E88->active);
    g_Saved_1671FE420 = g_State_14D3FC740.bindings;
    Mapping mapping;
    g_Context_14D3F7F10->methods->Map(g_Context_14D3F7F10, g_Constants_14D3F7D88->resource, 0, 4, 0, &mapping);
    Constants* constants = g_Constants_14D3F7D88;
    *mapping.data = constants->data;
    g_Context_14D3F7F10->methods->Unmap(g_Context_14D3F7F10, constants->resource, 0);
    Constants* buffer = g_Constants_14D3F7D88;
    _ReadBarrier();
    Context* context = g_Context_14D3F7F10;
    context->methods->SetBuffers(context, 0, 1, &buffer->resource);

    Bindings empty = g_State_14D3FC740.bindings;
    memset(empty.targets, 0, sizeof(empty.targets));
    empty.count = 0;
    SetBindings_140413660(&empty);

    u16 handle = texture->methods->GetHandle(texture, 0);
    int x = (view->width + 7) / 8;
    int y = (view->height + 7) / 8;
    FirstPass_1403FE1C0(x, y, handle);
    SecondPass_1403FDF70(x, y);
    CopyTexHandles_140411260(g_Constants_14D3F7D88->handle, g_Device_14D3F7E88->target);
    if (!g_Manager_14D40B320->methods->GetSettings(g_Manager_14D40B320)->enabled)
        CopyTexHandles_140411260(handle, g_Device_14D3F7E88->source);

    g_Constants_14D3F7D88->data.previous = g_Constants_14D3F7D88->data.value;
    ShaderAPI_ClearCSState_M2();
    sub_1403f1150();
    SetBindings_140413660(&g_Saved_1671FE420);
    SwapFrameTargets_140413E30();
}
