// @decomp-flags /fp:precise
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from zqrd_clips.cpp ---
namespace src_m0 {
namespace
{
struct Plane { float x, y, z, d; };
struct State
{
    byte pad[0xf8];
    u8 flags;
    byte reserved[7];
    Plane* planes;
    byte rest[16];
    int count;
};
struct Device
{
    struct Methods
    {
        void* slots[10];
        int (*Limit)(Device*);
    }* methods;
};
extern "C" Device g_Device_141F03730;
extern "C" Plane g_ClipPlane_14198A140;
extern "C" u32 g_Dirty_141989D64, g_Flags_14D3FC740;
extern "C" void UpdatePlane_14040A960();

static FORCEINLINE void SetPlane(const Plane& plane)
{
    g_ClipPlane_14198A140.x = plane.x;
    g_ClipPlane_14198A140.y = plane.y;
    g_ClipPlane_14198A140.z = plane.z;
    g_ClipPlane_14198A140.d = -plane.d;
    UpdatePlane_14040A960();
    g_Dirty_141989D64 |= 4;
}
}

// @decomp va=0x1403d2ff0 symbol=ApplyClipPlanes_1403D2FF0 status=cleaned name=ApplyClipPlanes subsys=rendering
extern "C" DECOMP_NOINLINE void ApplyClipPlanes_1403D2FF0(State* state)
{
    int max = g_Device_141F03730.methods->Limit(&g_Device_141F03730);
    int count = state->flags & 1 ? state->count : 0;
    union { u32 bits; float value; } disabled;
    // The all-ones NaN marks unused clip planes.
    disabled.bits = ~0u;
    if (max >= count)
    {
        int i = 0;
        for (; i < count; ++i)
        {
            SetPlane(state->planes[i]);
            g_Flags_14D3FC740 |= 4;
        }
        for (; i < max; ++i)
        {
            g_Flags_14D3FC740 &= ~4u;
            SetPlane({disabled.value, disabled.value, disabled.value, disabled.value});
        }
    }
    else
    {
        for (int i = count - max; i < count; ++i)
        {
            SetPlane(state->planes[i]);
            g_Flags_14D3FC740 |= 4;
        }
    }
}
} // namespace src_m0

// --- Merged from zqrd_full.cpp ---
namespace src_m1 {
namespace
{
struct Texture
{
    struct Methods
    {
        void* slots[3];
        int (*Width)(Texture*);
        int (*Height)(Texture*);
    }* methods;
};
struct Frame { Texture* target; byte pad[152]; };
struct Context { byte pad[88]; Frame* frames; byte reserved[16]; int count; };
struct Vertex
{
    float x, y, z;
    float nx, ny, nz;
    // Keep UV writes after the position and normal in the mapped stream.
    volatile float u, v;
    float tx, ty, tz;
    float bx, by, bz;
};
static_assert(sizeof(Vertex) == 56, "Quad vertex stride");
struct Format { u64 flags, stride, reserved; };
struct Matrix { __m128 columns[4]; };
struct Renderer
{
    byte pad[0x574];
    u32 dirty, depth[3];
    byte rest[8];
    Matrix stack[3][16];
};
extern "C" int g_Width_14D3F7F50, g_Height_14D3F7F54;
extern "C" Renderer g_Renderer_141989BE0;
extern "C" Matrix g_Identity_141312B00;
extern "C" Vertex* LockQuad_140408D00(int, Format*, int);
extern "C" void BindMaterial_1403D3C90(Context*, void*, void*);
extern "C" void UnlockDynamicBuf_140408E20(u32);
extern "C" void Call410080_140410080(void*, void*, u32, u8);

static FORCEINLINE void SetVertex(Vertex& vertex, float x, float y, float u, float v)
{
    vertex.x = x;
    vertex.y = y;
    vertex.z = 0;
    vertex.nx = 0;
    vertex.ny = 0;
    vertex.nz = 1;
    vertex.u = u;
    vertex.v = v;
    vertex.tx = 0;
    vertex.ty = 1;
    vertex.tz = 0;
    vertex.bx = 1;
    vertex.by = 0;
    vertex.bz = 0;
}
}

// @decomp va=0x1403d3860 symbol=DrawFullscreen_1403D3860 status=cleaned name=DrawFullscreen subsys=rendering
extern "C" DECOMP_NOINLINE void DrawFullscreen_1403D3860(Context* context, void* material)
{
    Texture* target = context->frames[context->count - 1].target;
    int width, height;
    if (target)
    {
        width = target->methods->Width(target);
        height = target->methods->Height(target);
    }
    else
    {
        width = g_Width_14D3F7F50;
        height = g_Height_14D3F7F54;
    }
    if (!width || !height)
        return;

    // Sample the centers of the outermost texels.
    float w = float(width);
    float du = w ? 1.0f / w : 0;
    float h = float(height);
    float dv = h ? 1.0f / h : 0;
    float left = du * 0.5f, top = dv * 0.5f;
    float right = (w - 0.5f) * du, bottom = (h - 0.5f) * dv;

    Format format = {0x2000d01, sizeof(Vertex), 0};
    Vertex* vertices = LockQuad_140408D00(4, &format, 20);
    if (vertices)
    {
        BindMaterial_1403D3C90(context, material, nullptr);
        Renderer& renderer = g_Renderer_141989BE0;
        renderer.dirty |= 2;
        renderer.stack[1][++renderer.depth[1]] = g_Identity_141312B00;
        renderer.dirty |= 4;
        renderer.stack[2][++renderer.depth[2]] = g_Identity_141312B00;
        SetVertex(vertices[0], -1, -1, left, bottom);
        SetVertex(vertices[1], -1, 1, left, top);
        SetVertex(vertices[2], 1, 1, right, top);
        SetVertex(vertices[3], 1, -1, right, bottom);
        UnlockDynamicBuf_140408E20(4);
        Call410080_140410080(&format, nullptr, 0xffffffffu, 0);
        --renderer.depth[1];
        renderer.dirty |= 6;
        --renderer.depth[2];
    }
}
} // namespace src_m1

// --- Merged from zqrd_layer.cpp ---
namespace src_m2 {
namespace
{
struct Context
{
    struct Methods
    {
        void* slots[67];
        void (*Resources)(Context*, u32, u32, void**);
        void* pad2;
        void (*Shader)(Context*, void*, void*, u32);
        void (*Samplers)(Context*, u32, u32, void**);
        void (*Constants)(Context*, u32, u32, void**);
    }* methods;
};
struct Entry
{
    byte pad[24];
    void *srv, *uav, *readView, *writeView;
    byte pad2[22];
    u16 sampler, srvArray, uavArray;
    u32 tail;
};
struct Settings
{
    byte pad[96];
    int mode;
    float scale;
    int layer,flagA,flagB;
    byte pad3[20];
    int alternate;
};
struct Command
{
    void* pad;
    int result, reserved;
    void* constants;
    byte pad2[96];
    u16 input, first, second, output;
};
extern "C" Context* g_Context_14D3F7F10;
extern "C" Entry** g_TexturePages_167200588;
extern "C" short g_TextureBase_141322F68;
extern "C" void* g_Output_14D4031D0;
extern "C" u32 g_Count_14D403218;
extern "C" void* g_Samplers_167200590[];
extern "C" void* g_Shader_163F151F8;
extern "C" void SetTexSlot_140413580(u32,u16,u32);
extern "C" bool Shader_SelectPS_1404189A0(int, int, u8*);
extern "C" void* CreateSamp_140413050(u32 idx);

static FORCEINLINE Entry& Lookup(u16 handle)
{
    u64 index=u32(s16(handle)-g_TextureBase_141322F68);
    return g_TexturePages_167200588[index>>7][index&127];
}
static FORCEINLINE void BindInput(u16 handle)
{
    u16& flags=Lookup(handle).sampler;
    void* p=Lookup(handle).srv;
    void* resource=Lookup(handle).srvArray ? *static_cast<void**>(p) : p;
    g_Context_14D3F7F10->methods->Resources(g_Context_14D3F7F10,0,1,&resource);
    u64 index=flags;
    if (!g_Samplers_167200590[index])
        g_Samplers_167200590[index]=CreateSamp_140413050(index);
    void* sampler=g_Samplers_167200590[index];
    g_Context_14D3F7F10->methods->Samplers(g_Context_14D3F7F10,0,1,&sampler);
}
}


// @decomp va=0x14041cf00 symbol=BindLayer_14041CF00 status=cleaned name=BindLayer subsys=rendering
extern "C" DECOMP_NOINLINE int BindLayer_14041CF00(void*,Settings** settings,Command* cmd)
{
    Settings* s=*settings;
    int variant;
    if (s->mode > 0.0f)
    {
        if (!s->alternate)
            variant=s->mode!=3;
        else
            variant=2+(s->mode!=3);
    }
    else
        variant=s->scale==1.0f ? 5 : 4;
    // Preserve the register allocation for the two permutation flags.
    if (Shader_SelectPS_1404189A0(5,reinterpret_cast<Settings*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(s))))->flagA+2*(s->flagB+2*variant),nullptr))
        g_Context_14D3F7F10->methods->Shader(g_Context_14D3F7F10,g_Shader_163F151F8,nullptr,0);
    g_Context_14D3F7F10->methods->Constants(g_Context_14D3F7F10,0,1,&cmd->constants);
    BindInput(cmd->input);
    if (cmd->first) SetTexSlot_140413580(1,cmd->first,0);
    if (cmd->second) SetTexSlot_140413580(2,cmd->second,0);
    u16 handle=cmd->output;
    if (s->layer>0)
    {
        void* p=Lookup(handle).uav;
        void* view=Lookup(handle).uavArray ? static_cast<void**>(p)[u16(s->layer)] : p;
        int result=cmd->result;
        g_Output_14D4031D0=view;
        if (g_Count_14D403218 > 1) return result;
        g_Count_14D403218=1;
        return result;
    }
    else
    {
        void* p=Lookup(handle).uav;
        g_Output_14D4031D0=Lookup(handle).uavArray ? *static_cast<void**>(p) : p;
        g_Count_14D403218=1>=g_Count_14D403218 ? 1 : g_Count_14D403218;
    }
    return cmd->result;
}
} // namespace src_m2

// --- Merged from zqsp_ringframe.cpp ---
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
struct ConVar
{
    byte pad[0x68];
    float number;
    int value;
};
extern "C"
{
extern byte __ImageBase[];
extern Object* Context_14D3F7F10;
extern Object* Materials_14D40B378;
extern u32 Query_14D3FD060;
extern const u64 Capacity_14130A138, Capacity_14130A0C8;
extern u64 Available_14D3FC4D0[2];
extern u32 Ring_1671FCFB4, Frame_14D3FC840;
extern u64 Cursor_14D3FC5C0, Size_14D3FC5D0, Flags_14D3FC5D8;
extern u32 Stride_14D3FC5C8, Slot_14D3FC5CC;
extern void* Vertex_14D3FC5E8;
extern void* Index_14D3FC5F0;
extern byte Map_14198BAF0[2][0x14000], Lookup_1419B3AF0[0xa000];
extern u32 Count_141AADAF0, Limits_141AADAF4[2];
extern byte Reset_141AADAFC;
extern ConVar* Setting_141F03458;
extern ConVar* Setting_141F031D8;
extern ConVar* Setting_141989B88;
extern ConVar* Setting_141989A38;
extern ConVar* Setting_141F03278;
extern ConVar* Setting_141F033B8;
extern u32 Dirty_141989D64, Options_141989FD8;
extern u32 Bits_141989FDC;
extern u32 Flags_1635A651C;
extern bool Enable_14172DCCC;
extern float Value_141989E90, Value_14198A014, Value_141989FD4;
void* Fill_14119FFD0(void*, int, size_t);
void Update_14040BDB0();
}
template<class T> static FORCEINLINE void Set(T& value, T next)
{
    if (next != value)
    {
        value = next;
        Dirty_141989D64 |= 4;
    }
}
}

// @decomp va=0x1404093f0 symbol=RingFrame_1404093F0 status=cleaned name=RingFrame subsys=rendering
extern "C" DECOMP_NOINLINE void RingFrame_1404093F0(u32 frame)
{
    auto** queries = reinterpret_cast<void**>(__ImageBase + 0xd3fc848);
    Call<0xd8, void>(Context_14D3F7F10, queries[Query_14D3FD060]);
    Available_14D3FC4D0[0] = Capacity_14130A138;
    Available_14D3FC4D0[1] = Capacity_14130A0C8;
    Ring_1671FCFB4 = (Ring_1671FCFB4 - 1) & 1;
    Frame_14D3FC840 = frame;
    Size_14D3FC5D0 = 0;
    Cursor_14D3FC5C0 = 0;
    Vertex_14D3FC5E8 = reinterpret_cast<void**>(__ImageBase + 0x271fc880)[Ring_1671FCFB4];
    Index_14D3FC5F0 = reinterpret_cast<void**>(__ImageBase + 0x271fc890)[Ring_1671FCFB4];
    Stride_14D3FC5C8 = 0;
    Slot_14D3FC5CC = 2;
    Flags_14D3FC5D8 = 0;

    Fill_14119FFD0(Map_14198BAF0[frame & 1], 0xffff, 0x14000);
    Fill_14119FFD0(Lookup_1419B3AF0, 255, sizeof(Lookup_1419B3AF0));
    Count_141AADAF0 = 0;
    Limits_141AADAF4[0] = Limits_141AADAF4[1] = ~0u;
    Reset_141AADAFC = 1;

    Set(Value_141989E90, Setting_141F03458->number);
    u32 flags = (Setting_141989B88->value ? 2 : 0) |
                (Setting_141F031D8->value ? 4 : 0) |
                (Setting_141989A38->value ? 1 : 0);
    Set(Options_141989FD8, flags);
    u32 dynamic = !Setting_141989A38->value && (Flags_1635A651C & 0x400000);
    if (dynamic != (Bits_141989FDC & 1))
    {
        Bits_141989FDC = (Bits_141989FDC & ~1u) | dynamic;
        Dirty_141989D64 |= 4;
    }
    u32 display = (Call<0x180, byte*>(Materials_14D40B378)[0x15] & 3) && Enable_14172DCCC;
    if (display != ((Bits_141989FDC >> 1) & 1))
    {
        Bits_141989FDC = (Bits_141989FDC & ~2u) | (display << 1);
        Dirty_141989D64 |= 4;
    }
    Set(Value_14198A014, Setting_141F03278->number);
    Set(Value_141989FD4, Setting_141F033B8->number);
    Update_14040BDB0();
}
} // namespace src_m3
