#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct Binding
{
    s16* handles;
    u32 targetCount;
    s16 depth;
    void** views;
    u32 viewCount, first;
    int flags, x, y, w, h;
};
struct Viewport { float x, y, width, height, minDepth, maxDepth; };
struct Description { u32 width, height; byte pad[64]; };
extern "C"
{
    extern Object* Context_14D3F7F10;
    extern Object* Swap_1671FC598;
    extern Object Keys_141F105C0;
    extern u32 ClientWidth_1671FC5B4, ClientHeight_1671FC5B8;
    extern u32 Width_14D3F7F50, Height_14D3F7F54;
    extern void* Resource_14D3F7D38;
    extern void* Pool_14D3F7E88;
    extern u16* Handles_14D3F7D88;
    extern u32 Released_14D403070;
    extern int Detail_14171AC64;
    extern int Mode_14D3F7D84;
    extern u16 Color_14D3F7D70, Depth_14D3F7D72;
    extern bool Active_14C1DB0DE;
    extern u16 Left_14D3F7EDC, Right_14D3F7EE2;
    extern bool Enabled_14D3F7C88;
    extern int Quality_14D3F7C70;
    void Setup_140406270();
    void Size_140405FC0(u32, u32);
    void Set_1404057D0(bool);
    void Apply_140405B50(bool);
    void SetTargets_140413C20(Binding*, Viewport*);
    void Clear_1403F68F0();
    void Build_1403F63C0(void*, bool);
    void Free_140410F80(u16, bool);
    void Update_1403FDCF0();
    void ClearDetail_1403FBB20();
    void BuildDetail_1403FB510();
    void CreateTargets_1403F9D50();
    void SetupViews_1403FFB50();
    void SetQuality_1403F07D0(int);
    void Reload_1403F5B40();
}
static FORCEINLINE void Release(u16 handle)
{
    ++Released_14D403070;
    Free_140410F80(handle, true);
}
}

// @decomp va=0x140407430 symbol=ResizeBuffers_140407430 status=cleaned name=ResizeBuffers subsys=rendering
extern "C" DECOMP_NOINLINE void ResizeBuffers_140407430(u32 width, u32 height, u32 count, bool flag)
{
    Call<0x108, void>(Context_14D3F7F10, 0, nullptr, nullptr);
    Setup_140406270();
    Call<0x68, int>(Swap_1671FC598, count, width, height, 29, 2);
    struct
    {
        s16 handles[8];
        union { Binding binding; Description desc; volatile u64 dimensions; };
        alignas(16) Viewport viewport;
    } frame;
    auto& binding = frame.binding;
    auto& viewport = frame.viewport;
    auto& handles = frame.handles;
    {
        auto& desc = frame.desc;
        memset(&desc, 0, sizeof(desc));
        Call<0x60, int>(Swap_1671FC598, &desc);
        // The swap-chain description starts with packed width and height.
        width = static_cast<u32>(frame.dimensions);
        height = desc.height;
        Size_140405FC0(width, height);
    }
    if (ClientWidth_1671FC5B4 && ClientHeight_1671FC5B8)
    {
        width = ClientWidth_1671FC5B4;
        height = ClientHeight_1671FC5B8;
    }
    Width_14D3F7F50 = width;
    Height_14D3F7F54 = height;
    Call<0x40, void>(&Keys_141F105C0, "WIDESCREEN_16_9", float(width) / float(height) > 1.77f);
    Set_1404057D0(flag);
    Apply_140405B50(flag);
    handles[0] = -2;
    viewport.minDepth = 0;
    viewport.maxDepth = 1;
    memset(&binding, 0, sizeof(binding));
    binding.handles = handles;
    binding.targetCount = 1;
    binding.depth = -1;
    binding.y = binding.x = binding.flags = 0;
    binding.w = width;
    binding.h = height;
    SetTargets_140413C20(&binding, &viewport);
    if (Resource_14D3F7D38)
    {
        Clear_1403F68F0();
        memset(Resource_14D3F7D38, 0, 88);
        Build_1403F63C0(Resource_14D3F7D38, flag);
    }
    if (Pool_14D3F7E88)
    {
        Release(*Handles_14D3F7D88);
        Update_1403FDCF0();
    }
    if (Detail_14171AC64 >= 1)
    {
        ClearDetail_1403FBB20();
        BuildDetail_1403FB510();
    }
    if (Mode_14D3F7D84 == 1)
    {
        Release(Color_14D3F7D70);
        Release(Depth_14D3F7D72);
        CreateTargets_1403F9D50();
    }
    if (Active_14C1DB0DE)
    {
        if (Left_14D3F7EDC)
            Release(Left_14D3F7EDC);
        if (Right_14D3F7EE2)
            Release(Right_14D3F7EE2);
        SetupViews_1403FFB50();
    }
    if (Enabled_14D3F7C88)
    {
        SetQuality_1403F07D0(Quality_14D3F7C70);
        Reload_1403F5B40();
    }
}
