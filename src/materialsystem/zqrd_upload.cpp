#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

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
