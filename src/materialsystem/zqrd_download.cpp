// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier0/platform.h"
#include <string.h>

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
