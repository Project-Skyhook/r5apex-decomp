#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Viewport { float x, y, width, height, minDepth, maxDepth; };
struct Binding
{
    s16* handles;
    u32 targetCount;
    s16 depth;
    void** views;
    u32 viewCount, first;
    int flags, x, y, w, h;
};
struct Bindings
{
    void* targets[8];
    void* depth;
    byte pad[136];
};
struct RenderState
{
    byte pad[28];
    int dirty[2];
    Bindings bindings;
};
struct Context
{
    struct Methods
    {
        void* slots[7];
        void (*SetVSBuffers)(Context*, int, int, void**);
        void* pad[8];
        void (*SetPSBuffers)(Context*, int, int, void**);
    }* methods;
};
struct CommandBuffer { void* pad; byte* data; u32 offset; };
struct Texture { void* view; byte pad[24]; };
struct alignas(16) Mask { u32 v[8]; };
extern "C"
{
    extern Context* g_Context_14D3F7F10;
    extern RenderState g_State_14D3FC740;
    extern Bindings g_Saved_1671FE420;
    extern __declspec(thread) int g_ThreadMode_10;
    extern bool g_Pending_14D3F7D81, g_Complete_14D3F7D83, g_Active_14D3F7D80, g_Ready_14D3F7D82;
    extern s16 g_Target_14D3F7D70, g_Depth_14D3F7D72;
    extern u32 g_Width_14D3F7F50, g_Height_14D3F7F54;
    extern u64 g_Texture_14D3F7C70;
    extern void* g_Buffer_14D3F7C78;
    extern Texture g_Textures_167198990[];
    extern Mask g_Masks_163FEA230[2];
    void Play_14026AA50(CommandBuffer*);
    extern CommandBuffer* (*g_Reserve_14C1DF318)(void (*)(CommandBuffer*), u32, u32);
    extern void (*g_Commit_14C1DF328)(u32);
    void Reset_1403FA3E0(s16);
    void SetTargets_140413C20(Binding*, Viewport*);
}
}

// @decomp-remove-flags /GT
// @decomp-flags /GA
// @decomp va=0x1403fa440 symbol=BeginHalfPass_1403FA440 status=cleaned name=BeginHalfPass subsys=rendering
extern "C" DECOMP_NOINLINE void BeginHalfPass_1403FA440()
{
    if (g_ThreadMode_10)
    {
        if (!g_Pending_14D3F7D81)
        {
            g_Complete_14D3F7D83 = false;
            g_Pending_14D3F7D81 = true;
            auto* cmd = g_Reserve_14C1DF318(Play_14026AA50, 8, 7);
            *reinterpret_cast<void (**)()>(cmd->data + cmd->offset) = BeginHalfPass_1403FA440;
            g_Commit_14C1DF328(8);
        }
        return;
    }
    u32 width = u32(g_Width_14D3F7F50 * 0.5f);
    u32 height = u32(g_Height_14D3F7F54 * 0.5f);
    s16 depth = g_Depth_14D3F7D72;
    if (g_Active_14D3F7D80)
    {
        Reset_1403FA3E0(g_Target_14D3F7D70);
        g_Active_14D3F7D80 = false;
    }
    g_Saved_1671FE420 = g_State_14D3FC740.bindings;
    {
        Viewport viewport = {0, 0, float(width), float(height), 0, 1};
        Binding binding = {};
        binding.handles = &g_Target_14D3F7D70;
        binding.flags = 0;
        binding.x = 0;
        binding.y = 0;
        void* view = g_Textures_167198990[g_Texture_14D3F7C70 & 0x7ff].view;
        binding.targetCount = 1;
        binding.views = &view;
        binding.depth = depth;
        binding.w = width;
        binding.h = height;
        binding.first = 7;
        binding.viewCount = 1;
        SetTargets_140413C20(&binding, &viewport);
    }
    g_Context_14D3F7F10->methods->SetPSBuffers(g_Context_14D3F7F10, 10, 1, &g_Buffer_14D3F7C78);
    g_Context_14D3F7F10->methods->SetVSBuffers(g_Context_14D3F7F10, 10, 1, &g_Buffer_14D3F7C78);
    Mask first;
    Mask second;
    for (int i = 0; i < 8; ++i)
        first.v[i] = 0xfff8000;
    for (int i = 0; i < 8; ++i)
        second.v[i] = 0x500000;
    g_Masks_163FEA230[0] = first;
    g_Masks_163FEA230[1] = second;
    g_Ready_14D3F7D82 = true;
}
