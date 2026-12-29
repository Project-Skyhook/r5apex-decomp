// @decomp-flags /GA
// @decomp-remove-flags /GT
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

// --- Merged from zqfr_material_float.cpp ---
namespace src_m0 {
// Material system: reads a float material parameter value.

namespace
{
struct Parameter
{
    u16 id;
    u16 offset;
    u8 type;
    signed char flags;
};

struct Material
{
    u8 reserved[0x26];
    u8 state;
    u8 padding[0x11];
    Parameter* parameters;
    u8* data[2];
};

extern "C" bool LoadVars_1403AD7E0(Material*, void*, void*, void*);

static FORCEINLINE void Prepare(Material* self)
{
    if (!(self->state & 0x18))
        LoadVars_1403AD7E0(self, nullptr, nullptr, nullptr);
}

extern __declspec(thread) int g_MaterialMode;
}

// @decomp va=0x1403b06a0 symbol=Material_ParameterFloat status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE float Material_ParameterFloat(Material* self, short index)
{
    Prepare(self);
    auto& entry = self->parameters[index];
    int mode = g_MaterialMode;
    auto value = entry.offset + self->data[mode];
    if (!entry.type)
        return static_cast<float>(*reinterpret_cast<int*>(value));
    return *reinterpret_cast<float*>(value);
}
} // namespace src_m0

// --- Merged from zqfr_material_parameters.cpp ---
namespace src_m1 {
// Material system: reads raw and 2/3/4-component material parameter values.

namespace
{
struct Parameter
{
    u16 id;
    u16 offset;
    u8 type;
    signed char flags;
};

struct Material
{
    u8 reserved[0x26];
    u8 state;
    u8 padding[0x11];
    Parameter* parameters;
    u8* data[2];
};

extern "C" bool LoadVars_1403AD7E0(Material*, void*, void*, void*);

static FORCEINLINE void Prepare(Material* self)
{
    if (!(self->state & 0x18))
        LoadVars_1403AD7E0(self, nullptr, nullptr, nullptr);
}

extern __declspec(thread) volatile int g_MaterialMode;

static FORCEINLINE u8* Value(Material* self, short index)
{
    Prepare(self);
    int mode = g_MaterialMode;
    return self->parameters[index].offset + self->data[mode];
}
}

// @decomp va=0x1403b0720 symbol=Material_ParameterData status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE u8* Material_ParameterData(Material* self, short index)
{
    return Value(self, index);
}

// @decomp va=0x1403b0780 symbol=Material_Parameter2 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Material_Parameter2(Material* self, short index, float* dest)
{
    auto values = reinterpret_cast<float*>(Value(self, index));
    dest[0] = values[0];
    dest[1] = values[1];
}

// @decomp va=0x1403b0800 symbol=Material_Parameter3 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Material_Parameter3(Material* self, short index, float* dest)
{
    auto values = reinterpret_cast<float*>(Value(self, index));
    dest[0] = values[0];
    dest[1] = values[1];
    dest[2] = values[2];
}

// @decomp va=0x1403b0880 symbol=Material_Parameter4 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Material_Parameter4(Material* self, short index, float* dest)
{
    auto values = reinterpret_cast<float*>(Value(self, index));
    dest[0] = values[0];
    dest[1] = values[1];
    dest[2] = values[2];
    dest[3] = values[3];
}
} // namespace src_m1

// --- Merged from zqrd_download.cpp ---
namespace src_m2 {
extern "C" __declspec(thread) int g_ThreadMode_14;

namespace
{
struct Region { int x, y, width, height; };
struct Image
{
    struct Methods
    {
        void (*Destroy)(Image*, int);
    }* methods;
};
struct Generator
{
    struct Methods
    {
        void* slots[3];
        bool (*KeepsImage)(Generator*);
    }* methods;
};

struct Texture
{
    byte pad[20];
    u32 flags, state;
    byte pad2[8];
    int format;
    byte pad3[8];
    u16 width, height, depth, mips, frames;
    byte pad4[6];
    u16 requested, current;
    byte pad5[20];
    Generator* generator;
    byte pad6[12];
    u32 extraFlags;
};
struct Context
{
    struct Methods
    {
        void* slots[6];
        void (*SetTarget)(Context*, Texture*);
        void* more[136];
        void (*Push)(Context*);
        void (*Pop)(Context*);
    }* methods;
};
struct MaterialSystem
{
    struct Methods
    {
        void* slots[126];
        Context* (*GetContext)(MaterialSystem*);
    }* methods;
};
struct CommandBuffer { void* reserved; byte* data; u32 writeOffset; };
extern "C" CommandBuffer* Reserve_1403DE660(void (*)(CommandBuffer*), u32, u32);
extern "C" void Commit_1403DF1B0(u32);
extern "C" void Flush_1403DF090();
extern "C" void Play_1401E9C20(CommandBuffer*);
extern "C" void Play_1403DAD20(CommandBuffer*);
extern "C" void Play_1403DAD50(CommandBuffer*);
extern "C" void Render_SetClearColor4f(float, float, float, float);
extern "C" void ClearWithColor_140404380(u8, u8, u8);
extern "C" MaterialSystem g_Materials_1635A6540;
extern "C" int ContextMode_14171A9B4;
extern "C" bool g_Enabled_14D3F143C;
extern "C" Image* Texture_Recreate_1403D9EB0(Texture*);
extern "C" void Apply_1403DA440(Texture*, Image*);
extern "C" void UploadTexture_1403D9BD0(Texture*, const Region*);
extern "C" bool Allocate_1403DA380(Texture*, int, int, int, int);
extern "C" void ComputeTextureSize_1403D7080(Texture*, bool, void*);
extern "C" void Load_1403D9FD0(Texture*, void*);
extern "C" void Finish_1403D7960(Texture*);
struct Apply { decltype(&Apply_1403DA440) execute; Texture* texture; Image* image; };
struct Color { decltype(&Render_SetClearColor4f) execute; float r, g, b, a; };
struct Clear { decltype(&ClearWithColor_140404380) execute; u8 color, depth, stencil; };

template<typename T>
static FORCEINLINE T* Reserve(void (*play)(CommandBuffer*))
{
    auto* buffer = Reserve_1403DE660(play, sizeof(T), alignof(T) - 1);
    return reinterpret_cast<T*>(buffer->data + buffer->writeOffset);
}
static FORCEINLINE void ClearTarget(Texture* texture)
{
    if (texture->format == 47 || texture->format == 48 || texture->format == 71)
        return;
    Context* ctx = g_Materials_1635A6540.methods->GetContext(&g_Materials_1635A6540);
    ctx->methods->Push(ctx);
    ctx->methods->SetTarget(ctx, texture);
    Color* color = Reserve<Color>(Play_1403DAD20);
    color->execute = Render_SetClearColor4f;
    color->b = color->g = color->r = 0;
    color->a = 1;
    Commit_1403DF1B0(sizeof(Color));
    Clear* clear = Reserve<Clear>(Play_1403DAD50);
    memset(clear, 0, sizeof(*clear));
    clear->execute = ClearWithColor_140404380;
    clear->color = true;
    clear->depth = false;
    clear->stencil = false;
    Commit_1403DF1B0(sizeof(Clear));
    ctx->methods->Pop(ctx);
    Flush_1403DF090();
}
}

// @decomp va=0x1403d74a0 symbol=DownloadTexture_1403D74A0 status=cleaned name=DownloadTexture subsys=rendering
extern "C" DECOMP_NOINLINE void DownloadTexture_1403D74A0(Texture* __restrict texture, const Region* region, u32 extra, void* source)
{
    if ((texture->flags & 0x8800000) == 0x8800000)
        return;
    texture->extraFlags = extra;
    if (ContextMode_14171A9B4 >= 2 || !g_Enabled_14D3F143C)
    {
        texture->flags |= extra;
        return;
    }

    if (g_ThreadMode_14 == 1)
        return Apply_1403DA440(texture, Texture_Recreate_1403D9EB0(texture));

    texture->flags |= extra;
    if (region)
        UploadTexture_1403D9BD0(texture, region);
    else if (u8(texture->flags >> 11) & 1)
    {
        int w = texture->width, h = texture->height, d = texture->depth, frames = texture->frames;
        Image* image = Texture_Recreate_1403D9EB0(texture);
        if (!Allocate_1403DA380(texture, w, h, d, frames))
        {
            if (image && (!texture->generator || !texture->generator->methods->KeepsImage(texture->generator)))
                image->methods->Destroy(image, 1);
        }
        else if (image)
        {
            Apply* cmd = Reserve<Apply>(Play_1401E9C20);
            cmd->execute = Apply_1403DA440;
            cmd->texture = texture;
            cmd->image = image;
            Commit_1403DF1B0(sizeof(Apply));
        }
    }
    else if (texture->flags & 0x618000)
    {
        int w = texture->width, h = texture->height, d = texture->depth, frames = texture->frames;
        ComputeTextureSize_1403D7080(texture, true, nullptr);
        if (Allocate_1403DA380(texture, w, h, d, frames))
            ClearTarget(texture);
    }
    else
        Load_1403D9FD0(texture, source);
    Finish_1403D7960(texture);
    texture->current = texture->requested;
}
} // namespace src_m2

// --- Merged from zqsl_halfpass.cpp ---
namespace src_m3 {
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
} // namespace src_m3
