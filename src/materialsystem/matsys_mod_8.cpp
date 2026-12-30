// Consolidated Source Engine decompilation unit.
#include "materialsystem/antialiasing_modes.h"
#include <intrin.h>
#include <cstring>
#include <string.h>

// --- Merged from zqrd_walk.cpp ---
namespace src_m0 {
// Rendering: traverses the material texture tree.

namespace
{
struct Texture
{
    void** methods;
};
struct Links
{
    u16 left;
    u16 right;
    u16 parent;
    u16 tag;
};
struct Node
{
    Links links;
    void* key;
    Texture* texture;
};
struct TextureTree
{
    void* less;
    Node* nodes;
    u8 reserved[16];
    union
    {
        volatile u64 rootStorage;
        struct
        {
            u16 root;
            u16 size;
            u16 firstFree;
            u16 last;
        };
    };
    u8 pendingPadding[0x248];
    Texture* deferredRelease[256];
    volatile long deferredCount;
};

extern "C" TextureTree g_MaterialTree_141986B60;
extern "C" Links* LookupEntry_1403E7710(TextureTree*, u16);
template<Links* (*Lookup)(TextureTree*, u16)>
FORCEINLINE u16 Leftmost(TextureTree* tree, u16 index)
{
    while (Lookup(tree, index)->left != 0xffff)
        index = Lookup(tree, index)->left;
    return index;
}

template<Links* (*Lookup)(TextureTree*, u16)>
FORCEINLINE u16 NextTexture(TextureTree* tree, u16 index)
{
    const u16 right = Lookup(tree, index)->right;
    const auto* links = Lookup(tree, index);
    if (right != 0xffff)
        return Leftmost<Lookup>(tree, links->right);

    u16 parent = links->parent;
    while (Lookup(tree, Lookup(tree, index)->parent)->right == index)
    {
        index = parent;
        if (index == 0xffff)
            break;
        parent = Lookup(tree, index)->parent;
    }
    return parent;
}
}

namespace
{
FORCEINLINE u16 Leftmost(TextureTree* tree, u16 index)
{
    return Leftmost<LookupEntry_1403E7710>(tree, index);
}

FORCEINLINE u16 NextTexture(TextureTree* tree, u16 index)
{
    return NextTexture<LookupEntry_1403E7710>(tree, index);
}

FORCEINLINE u16 Leftmost(u16 index)
{
    return Leftmost(&g_MaterialTree_141986B60, index);
}

FORCEINLINE u16 NextTexture(u16 index)
{
    return NextTexture(&g_MaterialTree_141986B60, index);
}
}

// @decomp va=0x1403e68d0 symbol=WalkMaterialTree_1403E68D0 status=cleaned name=WalkMaterialTree subsys=rendering
extern "C" DECOMP_NOINLINE void WalkMaterialTree_1403E68D0()
{
    for (u32 cursor = Leftmost(static_cast<u16>(g_MaterialTree_141986B60.rootStorage)); cursor != 0xffff; cursor = NextTexture(static_cast<u16>(cursor)))
    {
    }
}
} // namespace src_m0

// --- Merged from zqsl_dispatch.cpp ---
namespace src_m1 {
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
} // namespace src_m1

// --- Merged from zqsp_renderpools.cpp ---
namespace src_m2 {
namespace
{
struct Pool
{
    u32 first, last, stride, capacity;
    void* data;
    u32 count;
};
struct Index
{
    u32 count, capacity;
    void* data;
    u32* buckets;
    u64 cursor, generation;
    u32 mask;
};
template<int Size> struct Entry
{
    u32 next;
    byte data[Size - 4];
};
struct Counters
{
    u64 values[4];
    u32 count;
};
extern "C"
{
void Init_140414350();
void Setup_140419910();
void Setup_1403EE5C0();
void Setup_1404084E0();
void Setup_140415190();
extern void (*InitLock_141296970)(void*);
extern byte Lock_163F15380[], Lock_163FE9040[], Lock_167181640[], Lock_167198720[], Lock_167198960[];
extern byte Current_14171A08A;
extern u64 Slots_163F151D0[6], Mask_14171AE78, Active_163F15378;
extern byte Map_163F103D0[1024], Map_163F183C0[1024], Map_163FD8FC0[65536];
extern byte Map_163FE9A80[512], Map_163FE9F00[512], Flags_163F187C0[2048], Flags_163FEA100[256];
extern Counters Counters_163FEA2F0, Counters_163FEA350;
extern Pool Pool_163FE8FC0, Pool_163FE8FE0, Pool_167198700, Pool_167198940;
extern Entry<48> Entries_163F153C0[256], Entries_163F18FC0[16384];
extern Entry<16> Entries_167198740[32];
extern Entry<32> Entries_167198980[2048];
extern float Limit_163FEA200, Scale_163FEA204;
extern u64 State_163FE9000;
extern Index Index_167181680, Index_1671916B0;
extern byte Data_1671856B0[], Data_1671916E0[];
extern u32 Buckets_1671816B0[4096], Buckets_1671946E0[4096];
}
template<int Size, int Count>
static FORCEINLINE void Initialize(Pool& pool, Entry<Size> (&entries)[Count])
{
    pool.first = 0;
    pool.last = Count - 1;
    pool.stride = Size;
    pool.capacity = Count;
    pool.data = entries;
    pool.count = 0;

    // The capacity is the sentinel after the final free entry.
    auto* cursor = static_cast<Entry<Size>*>(pool.data);
    u32 i = 0;
    while (i < Count - 1)
        (cursor++)->next = ++i;
    cursor->next = Count;
}
static FORCEINLINE void Initialize(Index& index, byte* data, u32* buckets)
{
    index.count = 0;
    index.capacity = 3072;
    index.data = data;
    index.buckets = buckets;
    index.mask = 4095;
    memset(buckets, -1, 4096 * sizeof(u32));
    index.cursor = 0;
    index.generation = 0;
}
}

// @decomp va=0x1404066e0 symbol=RenderPools_1404066E0 status=cleaned name=RenderPools subsys=rendering
extern "C" DECOMP_NOINLINE void RenderPools_1404066E0()
{
    Init_140414350();
    InitLock_141296970(Lock_163F15380);
    Current_14171A08A = 0xff;
    memset(Slots_163F151D0, 0, sizeof(Slots_163F151D0));
    Mask_14171AE78 = ~0ull;
    memset(Map_163F103D0, 255, sizeof(Map_163F103D0));
    Active_163F15378 = 0;
    InitLock_141296970(Lock_163FE9040);
    memset(Map_163F183C0, -1, sizeof(Map_163F183C0));
    memset(Map_163FD8FC0, -1, sizeof(Map_163FD8FC0));
    memset(Map_163FE9A80, -1, sizeof(Map_163FE9A80));
    memset(Map_163FE9F00, -1, sizeof(Map_163FE9F00));
    memset(Flags_163F187C0, 0, sizeof(Flags_163F187C0));
    memset(Flags_163FEA100, 0, sizeof(Flags_163FEA100));

    memset(Counters_163FEA2F0.values, 0, sizeof(Counters_163FEA2F0.values));
    memset(Counters_163FEA350.values, 0, sizeof(Counters_163FEA350.values));
    Initialize(Pool_163FE8FC0, Entries_163F153C0);
    Initialize(Pool_163FE8FE0, Entries_163F18FC0);
    Limit_163FEA200 = 16.0f;
    Scale_163FEA204 = 0.00008f;
    State_163FE9000 = 0;
    Counters_163FEA2F0.count = 0;
    Counters_163FEA350.count = 0;

    Setup_140419910();
    InitLock_141296970(Lock_167181640);
    Initialize(Index_167181680, Data_1671856B0, Buckets_1671816B0);
    Initialize(Index_1671916B0, Data_1671916E0, Buckets_1671946E0);

    InitLock_141296970(Lock_167198720);
    Initialize(Pool_167198700, Entries_167198740);
    InitLock_141296970(Lock_167198960);
    Initialize(Pool_167198940, Entries_167198980);
    Setup_1403EE5C0();
    Setup_1404084E0();
    Setup_140415190();
}
} // namespace src_m2

// --- Merged from zqsp_setmode.cpp ---
namespace src_m3 {
namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct Config
{
    u32 width, height, numerator, denominator;
    u32 pad;
    byte flags;
    byte gap[7];
    float gamma;
};
struct Mode
{
    u32 width, height, numerator, denominator;
    u32 format, scanline, scaling;
};
struct Modes
{
    u32 capacity, count;
    Mode* data;
    Modes* next;
};
extern "C"
{
extern byte __ImageBase[];
extern bool Initialized_14D3F143C;
extern int (*QueryPerformanceFrequency_1412968A8)(s64*);
extern s64 Frequency_1671FC7B0;
extern Object Keys_141F105C0;
extern void* MainWindow_1671FC580;
extern void* ActiveWindow_1671FC588;
extern bool Hidden_1671FC590;
extern u32 ClientWidth_1671FC5B4, ClientHeight_1671FC5B8;
extern u32 Width_14D3F7F50, Height_14D3F7F54;
extern u64 State_14D3FBF68;
extern u32 Count_14D3FBF70;
extern Object* Device_14D3F7F08;
extern Object* Context_14D3F7F10;
extern void* Frames_1671FC660[16][2];
extern void* Extra_1671FC760;
extern u32 FrameNumbers_1671FC768[];
extern u32 Current_1671FC7A8;
extern bool Fullscreen_1671FC5B0;
void Update_140405710();
void Size_140405FC0(u32, u32);
void CreateSwapChain_140406400(void*, Config*);
void Setup_140406270();
void Set_1404057D0(bool);
void Apply_140405B50(bool);
void Init_14040C030();
void Gamma_140403F20(float);
}
static FORCEINLINE bool Valid(int adapter, Config* config)
{
    auto* tables = reinterpret_cast<Modes**>(__ImageBase + 0x23f0ea50);
    for (auto* list = tables[adapter]; list; list = list->next)
    {
        for (u64 i = 0; i < list->count; ++i)
        {
            auto& mode = list->data[i];
            if (mode.width == config->width && mode.height == config->height &&
                ((!config->numerator && !config->denominator) ||
                 (mode.numerator == config->numerator && mode.denominator == config->denominator)))
                return true;
        }
    }
    return false;
}
}

// @decomp va=0x140406fa0 symbol=SetMode_140406FA0 status=cleaned name=SetMode subsys=rendering
extern "C" DECOMP_NOINLINE int SetMode_140406FA0(void* hwnd, int adapter, Config* config)
{
    if (!(config->flags & 1) && !Valid(adapter, config))
        return 0;
    Initialized_14D3F143C = true;
    QueryPerformanceFrequency_1412968A8(&Frequency_1671FC7B0);
    Call<0x40, void>(&Keys_141F105C0, "WIN32WIDE", true);
    Call<0x40, void>(&Keys_141F105C0, "WIN32HIDEF", true);
    Call<0x40, void>(&Keys_141F105C0, "WIN32LODEF", false);
    Call<0x40, void>(&Keys_141F105C0, "GAMECONSOLEWIDE", false);
    Call<0x40, void>(&Keys_141F105C0, "GAMECONSOLEHIDEF", false);
    Call<0x40, void>(&Keys_141F105C0, "GAMECONSOLELODEF", false);
    Call<0x40, void>(&Keys_141F105C0, "ANAMORPHIC", false);
    Call<0x40, void>(&Keys_141F105C0, "DURANGO", false);
    MainWindow_1671FC580 = hwnd;
    Hidden_1671FC590 = false;
    ActiveWindow_1671FC588 = hwnd;
    Update_140405710();
    Size_140405FC0(config->width, config->height);
    u32 width, height;
    if (ClientWidth_1671FC5B4 && ClientHeight_1671FC5B8)
    {
        width = Width_14D3F7F50 = ClientWidth_1671FC5B4;
        height = Height_14D3F7F54 = ClientHeight_1671FC5B8;
    }
    else
    {
        height = Height_14D3F7F54;
        width = Width_14D3F7F50;
    }
    State_14D3FBF68 = 0;
    Count_14D3FBF70 = 1;
    Call<0x40, void>(&Keys_141F105C0, "WIDESCREEN_16_9", float(width) / float(height) > 1.77f);
    CreateSwapChain_140406400(hwnd, config);

    auto* queries = reinterpret_cast<void**>(__ImageBase + 0x271fc5e0);
    for (u32 i = 0; i < 1; ++i)
    {
        u64 desc = 0;
        Call<0xc0, int>(Device_14D3F7F08, &desc, &queries[i]);
        for (int j = 0; j < 2; ++j)
            Call<0xc0, int>(Device_14D3F7F08, &desc, &Frames_1671FC660[i][j]);
        if (!i)
            Call<0xc0, int>(Device_14D3F7F08, &desc, &Extra_1671FC760);
        Call<0xe0, void>(Context_14D3F7F10, Frames_1671FC660[i][0]);
        FrameNumbers_1671FC768[i] = 1;
    }
    Current_1671FC7A8 = 0;
    Setup_140406270();
    Set_1404057D0((config->flags >> 3) & 1);
    Apply_140405B50((config->flags >> 3) & 1);
    Init_14040C030();
    Gamma_140403F20(config->gamma);
    return Fullscreen_1671FC5B0 != (u8(~config->flags) & 1) ? 2 : 1;
}
} // namespace src_m3

// --- Merged from zqsp_swapchain.cpp ---
namespace src_m4 {
namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct Rect { int left, top, right, bottom; };
struct Config
{
    int width, height;
    byte gap[12];
    byte flags, pad, buffers, reserved, aaMode;
};
struct Mode
{
    int width, height;
    u32 numerator, denominator, format, scanline, scaling;
};
struct Samples { u32 count, quality; };
struct Desc
{
    Mode mode;
    Samples samples;
    u32 usage, buffers;
    void* window;
    int windowed;
    u32 effect, flags;
};
extern "C"
{
extern void* MainWindow_1671FC580;
extern u32 SampleCount_1671FC5A8, SampleQuality_1671FC5AC, ScreenSamples_14D3F7F58;
extern Object* Factory_14D3F7EF8;
extern Object* Device_14D3F7F00;
extern Object* SwapChain_1671FC598;
extern Object* Adapter_163F0EA30;
extern bool Fullscreen_1671FC5B0, Switching_1671FC591;
extern void* (*GetDC_141296C78)(void*);
extern int (*ReleaseDC_141296AB8)(void*, void*);
extern int (*EnumMonitors_141296D90)(void*, Rect*, int (*)(void*, void*, Rect*, s64), s64);
extern int (*GetClientRect_141296AF0)(void*, Rect*);
extern int (*ShowWindow_141296C38)(void*, int);
extern void* (*SetFocus_141296D88)(void*);
extern void* (*SetActiveWindow_141296C88)(void*);
extern void (*Sleep_1412968F8)(u32);
int Monitor_140403C30(void*, void*, Rect*, s64);
void Update_140405710();
}
static FORCEINLINE int SetFullscreen()
{
    Object* output = nullptr;
    int result = Call<0x38, int>(Adapter_163F0EA30, 0, &output);
    Object* selected = output;
    if (result == int(0x887a0002))
        selected = nullptr;
    return Call<0x50, int>(SwapChain_1671FC598, 1, selected);
}
}

// @decomp va=0x140406400 symbol=CreateSwapChain_140406400 status=cleaned name=CreateSwapChain subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CreateSwapChain_140406400(void* hwnd, Config* __restrict config)
{
    auto* dc = GetDC_141296C78(MainWindow_1671FC580);
    EnumMonitors_141296D90(dc, nullptr, Monitor_140403C30, 0);
    ReleaseDC_141296AB8(MainWindow_1671FC580, dc);

    u8 aaMode = config->aaMode;
    u32 sampleCount, sampleQuality;
    if (SupportsAntiAliasingMode_140405E40(aaMode))
    {
        sampleCount = g_AntiAliasingModes_14171AC70[aaMode].sampleCount;
        sampleQuality = g_AntiAliasingModes_14171AC70[aaMode].requiredQuality;
    }
    else
    {
        sampleCount = g_AntiAliasingModes_14171AC70[0].sampleCount;
        sampleQuality = g_AntiAliasingModes_14171AC70[0].requiredQuality;
    }
    SampleQuality_1671FC5AC = sampleQuality;

    Samples samples = {1, 0};
    Desc desc;
    desc.mode.width = config->width;
    desc.mode.height = config->height;
    SampleCount_1671FC5A8 = sampleCount;
    ScreenSamples_14D3F7F58 = sampleCount;
    desc.mode.format = 29;
    desc.mode.scanline = 0;
    desc.mode.scaling = 0;
    desc.mode.numerator = 0;
    desc.mode.denominator = 0;

    Rect rect;
    GetClientRect_141296AF0(hwnd, &rect);
    desc.mode.width = rect.right - rect.left;
    desc.mode.height = rect.bottom - rect.top;
    desc.samples = samples;
    desc.usage = 0x70;
    desc.buffers = config->buffers + 1;
    desc.window = hwnd;
    desc.windowed = 1;
    desc.effect = 0;
    desc.flags = 2;
    Call<0x50, int>(Factory_14D3F7EF8, Device_14D3F7F00, &desc, &SwapChain_1671FC598);
    Call<0x40, int>(Factory_14D3F7EF8, hwnd, 3);

    Fullscreen_1671FC5B0 = !(config->flags & 1);
    if (!(config->flags & 1))
    {
        Mode mode;
        mode.width = config->width;
        int h = config->height;
        Switching_1671FC591 = true;
        mode.format = 29;
        mode.scanline = 0;
        mode.scaling = 0;
        mode.numerator = 0;
        mode.denominator = 0;
        mode.height = h;
        Call<0x70, int>(SwapChain_1671FC598, &mode);
        SetFullscreen();

        bool success;
        {
            int fullscreen = 0;
            Call<0x58, int>(SwapChain_1671FC598, &fullscreen, nullptr);
            success = fullscreen == 1;
        }
        if (!success)
        {
            u32 retries = 0;
            int status;
            do
            {
                ShowWindow_141296C38(hwnd, 6);
                ShowWindow_141296C38(hwnd, 9);
                SetFocus_141296D88(hwnd);
                SetActiveWindow_141296C88(hwnd);
                status = SetFullscreen();
                if (status)
                {
                    ++retries;
                    Sleep_1412968F8(100);
                }
            }
            while (retries < 5 && status);
            if (retries == 5)
                Fullscreen_1671FC5B0 = false;
        }
        else
        {
            Call<0x70, int>(SwapChain_1671FC598, &mode);
            Call<0x68, int>(SwapChain_1671FC598, 0, mode.width, mode.height, 29, 2);
        }
        Switching_1671FC591 = false;
    }
    Update_140405710();
}
} // namespace src_m4

// --- Merged from zqsp_swapresize.cpp ---
namespace src_m5 {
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
} // namespace src_m5
