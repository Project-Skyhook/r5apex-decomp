// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include <string.h>
#include <stddef.h>
#include "tier0/platform.h"

// --- Merged from zqrd_targets.cpp ---
namespace src_m0 {
namespace
{
struct Texture
{
    struct Methods
    {
        void* slots[43];
        s16 (*GetDepth)(Texture*, int);
        void* pad[2];
        void (*GetHandles)(Texture*, u32, s16*, s16*);
    }* methods;
};

struct Frame
{
    Texture* targets[8];
    Texture* outputs[8];
    Texture* depth;
    s16 overrideHandle;
    int x, y, w, h, flags;
};
struct Viewport { float x, y, width, height, minDepth, maxDepth; };
struct RenderContext
{
    byte pad[88];
    Frame* frames;
    byte reserved[16];
    int count;
    byte rest[56];
    Viewport viewport;
};
struct Entry
{
    byte pad[32];
    void* view;
    byte reserved[42];
    u16 count;
    byte tail[4];
};
struct Binding
{
    s16* handles;
    u32 targetCount;
    s16 depth;
    void** views;
    u32 viewCount, first;
    int flags, x, y, w, h;
};
extern "C" Entry** g_TexturePages_167200588;
extern "C" s16 g_TextureBase_141322F68;
extern "C" void SetTargets_140413C20(Binding*, Viewport*);
}

// @decomp va=0x1403d3320 symbol=ApplyTargets_1403D3320 status=cleaned name=ApplyTargets subsys=rendering
extern "C" DECOMP_NOINLINE void ApplyTargets_1403D3320(RenderContext* context)
{
    Frame* __restrict frame=&context->frames[context->count-1];
    s16 handles[8]={-1,-2,-2,-2,-2,-2,-2,-2};
    s16 outputs[8]={-2,-2,-2,-2,-2,-2,-2,-2};
    s16 depth=-1;
    u32 numTargets=0;
    for (u32 i=0; i<8; ++i)
    {
        if (Texture* texture=frame->targets[i])
        {
            s16 z;
            texture->methods->GetHandles(texture,i,&handles[i],&z);
            if (!i)
                depth=z;
            if (handles[i]!=-2)
                numTargets=i+1;
        }
    }
    u32 numViews=0, first=0, next=0;
    for (u32 i=0; i<8; ++i)
    {
        if (Texture* texture=frame->outputs[i])
        {
            texture->methods->GetHandles(texture,i,&outputs[next++],nullptr);
            ++numViews;
            first=first?first:i;
        }
    }
    if (frame->depth)
        depth=frame->depth->methods->GetDepth(frame->depth,0);
    if (frame->overrideHandle)
        depth=frame->overrideHandle;
    if (handles[0]==-1 && numTargets<1)
        numTargets=1;
    void* views[8];
    for (u32 i=0; i<numViews; ++i)
    {
        u64 index=u32(outputs[i]-g_TextureBase_141322F68);
        // Keep the page index independent of the slot multiplication.
        u64 top=index;
        _addcarry_u64(0,0,top,&top);
        u64 id=index&127;
        u64 high=top>>7;
        u64 off=id*sizeof(Entry);
        auto* page=g_TexturePages_167200588[high];
        void** view=reinterpret_cast<void**>(reinterpret_cast<byte*>(page)+(off+offsetof(Entry,view)));
        if (*reinterpret_cast<u16*>(reinterpret_cast<byte*>(page)+off+offsetof(Entry,count)))
            view=static_cast<void**>(*view);
        views[i]=*view;
    }
    Binding binding;
    memset(&binding,0,sizeof(binding));
    binding.handles=handles;
    binding.flags=frame->flags;
    binding.x=frame->x;
    binding.y=frame->y;
    binding.w=frame->w;
    binding.h=frame->h;
    binding.views=views;
    binding.targetCount=numTargets;
    binding.depth=depth;
    binding.first=first;
    binding.viewCount=numViews;
    SetTargets_140413C20(&binding,&context->viewport);
}
} // namespace src_m0

// --- Merged from zqrd_upload.cpp ---
namespace src_m1 {
namespace
{
struct Region { int x, y, width, height; };
struct Image
{
    struct Methods
    {
        void (*Destroy)(Image*, int);
        void* slots[19];
        int (*Pitch)(Image*, int);
        void* reserved;
        int (*Format)(Image*);
        void* pad[14];
        void (*MipRegion)(Image*, Region*, int, Region*);
        void* pad2[2];
        void* (*Pixels)(Image*, int, int, int, int, int, int);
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
    byte pad2[26];
    u16 mips, frames;
    byte reserved[14];
    u16* handles;
    byte rest[8];
    Generator* generator;
};
struct CommandBuffer { void* reserved; byte* data; u32 writeOffset; };
struct Upload
{
    void (*execute)(u16, u32, u32, u32, u32, u32, u32, u32, u32, u32, void*);
    u16 handle;
    int mip, face, x, y, z, width, height, format, pitch;
    void* pixels;
};
static_assert(sizeof(Upload) == 0x38, "Texture upload command size");
extern "C" Image* TexOpenVtf_1403D99F0(Texture*, const Region*, Region*);
extern "C" bool TextureAlloc_1403D6A70(Texture*, int, int);
extern "C" void Play_1403DACB0(CommandBuffer*);
extern "C" void Exec_140411AC0(u16, u32, u32, u32, u32, u32, u32, u32, u32, u32, void*);
extern "C" CommandBuffer* Reserve_1403DE660(void (*)(CommandBuffer*), u32, u32);
extern "C" void Commit_1403DF1B0(u32);
extern "C" void Flush_1403DF090();

static FORCEINLINE void Queue(u16 handle, int mip, int face, int x, int y, int width, int height, int format, int pitch, void* pixels)
{
    auto* buffer = Reserve_1403DE660(Play_1403DACB0, sizeof(Upload), alignof(Upload) - 1);
    u64 address;
    _addcarry_u64(0, buffer->writeOffset, reinterpret_cast<u64>(buffer->data), &address);
    auto* cmd = reinterpret_cast<Upload*>(address);
    memset(cmd, 0, sizeof(*cmd));
    cmd->execute = Exec_140411AC0;
    cmd->handle = handle;
    cmd->mip = mip;
    cmd->face = face;
    cmd->x = x;
    cmd->y = y;
    cmd->z = 0;
    cmd->width = width;
    cmd->height = height;
    cmd->format = format;
    cmd->pitch = pitch;
    cmd->pixels = pixels;
    Commit_1403DF1B0(sizeof(Upload));
}
static FORCEINLINE void Cleanup(Texture* texture, Image* image)
{
    if ((!texture->generator || !texture->generator->methods->KeepsImage(texture->generator)) && image)
        image->methods->Destroy(image, 1);
}
}

// @decomp va=0x1403d9bd0 symbol=UploadTexture_1403D9BD0 status=cleaned name=UploadTexture subsys=rendering
extern "C" DECOMP_NOINLINE void UploadTexture_1403D9BD0(Texture* texture, const Region* source)
{
    Region region;
    Image* image = TexOpenVtf_1403D99F0(texture, source, &region);
    if (!(u8(texture->state >> 1) & 1) && !TextureAlloc_1403D6A70(texture, 0, -1))
    {
        if (texture->generator && texture->generator->methods->KeepsImage(texture->generator))
            return;
        if (!image)
            return;
        image->methods->Destroy(image, 1);
        return;
    }

    int faces = 1;
    if (u8(texture->flags >> 14) & 1)
        faces = 6;
    for (int frame = 0; frame < texture->frames; ++frame)
    {
        for (int face = 0; face < faces; ++face)
        {
            for (int mip = 0; mip < texture->mips; ++mip)
            {
                Region part;
                image->methods->MipRegion(image, &region, mip, &part);
                int pitch = image->methods->Pitch(image, mip);
                void* pixels = image->methods->Pixels(image, frame, face, mip, part.x, part.y, 0);
                int format = image->methods->Format(image);
                Queue(texture->handles[frame], mip, face, part.x, part.y, part.width, part.height, format, pitch, pixels);
            }
        }
    }
    // Queued uploads refer to image data until the queue drains.
    Flush_1403DF090();
    Cleanup(texture, image);
}
} // namespace src_m1

// --- Merged from zqrd_usage.cpp ---
namespace src_m2 {
// Rendering: clears shader handle usage flags across the global table.

namespace
{
struct ShaderHandle
{
    byte reserved[0x12];
    u16 usage;
    byte links[6];
    u16 next;
    byte padding[4];
};

struct ShaderHandleTable
{
    ShaderHandle** pages;
    u32 capacity;
    u32 meta;
    u16 head;
    byte padding[0x16];

    FORCEINLINE ShaderHandle& Get(u32 handle) const
    {
        const u32 bits = meta;
        const int shift = s32(bits) >> 27;
        const s64 mask = static_cast<s64>(static_cast<s32>(bits << 5)) >> 5;
        return pages[size_t(handle) >> shift][handle & mask];
    }

    FORCEINLINE void ClearUsage()
    {
        for (u32 i = head; i != 0xffff; i = Get(i).next)
            Get(i).usage = 0;
    }
};
static_assert(sizeof(ShaderHandleTable) == 0x28, "Shader handle table size");
extern "C" ShaderHandleTable g_ShaderHandles_163F15200;
extern "C" ShaderHandleTable g_ShaderHandles_163F15228;
extern "C" ShaderHandleTable g_ShaderHandles_163F15250;
extern "C" ShaderHandleTable g_ShaderHandles_163F15278;
extern "C" ShaderHandleTable g_ShaderHandles_163F152A0;
extern "C" ShaderHandleTable g_ShaderHandles_163F152C8;
}

// @decomp va=0x1404180c0 symbol=ClearShaderHandleUsage_1404180C0 status=cleaned name=ClearShaderHandleUsage subsys=rendering
extern "C" DECOMP_NOINLINE void ClearShaderHandleUsage_1404180C0()
{
    g_ShaderHandles_163F15200.ClearUsage();
    g_ShaderHandles_163F15228.ClearUsage();
    g_ShaderHandles_163F15250.ClearUsage();
    g_ShaderHandles_163F15278.ClearUsage();
    g_ShaderHandles_163F152A0.ClearUsage();
    g_ShaderHandles_163F152C8.ClearUsage();
}
} // namespace src_m2
