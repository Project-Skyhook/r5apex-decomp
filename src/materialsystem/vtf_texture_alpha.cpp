#include <intrin.h>
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"

namespace
{
struct RGB { float r, g, b; };
struct Texture
{
    struct Methods
    {
        void* reserved[31];
        bool (*IsCubeMap)(Texture*);
        void* pad[3];
        void (*ComputeMipLevelDimensions)(Texture*, int, int*, int*, int*);
        void* unused[3];
        int (*ImageSize)(Texture*);
        void* imageInfo;
        byte* (*ImageData)(Texture*, int, int, int);
    }* methods;
    int major, minor;
    int width, height, depth, format;
    int mips, faces, frames, allocated;
    u32 flags;
    byte* image;
    RGB reflectivity;
    byte state[0x104 - 0x4c];
    u32 options;
};
}

// @decomp va=0x1405a5690 symbol=ComputeAlphaFlags_1405A5690 status=cleaned name=CVTFTexture::ComputeAlphaFlags subsys=physics
extern "C" DECOMP_NOINLINE void ComputeAlphaFlags_1405A5690(Texture* texture)
{
    u32 options = texture->options;
    u32 flags = texture->flags & ~0x3000;
    texture->flags = static_cast<u32>(_mm_cvtsi128_si32(_mm_cvtsi32_si128(flags)));
    _ReadBarrier();
    if (texture->format != 0)
    {
        texture->options = options & ~0x4000;
        return;
    }
    if (options & 0x1000)
    {
        texture->flags = flags | 0x2000;
        return;
    }
    for (int frame = 0; frame < texture->frames; ++frame)
    {
        for (int face = 0; face < texture->faces; ++face)
        {
            for (int mip = 0; mip < texture->mips; ++mip)
            {
                bool transparent = false, opaque = false;
                byte* pixel = texture->methods->ImageData(texture, frame, face, mip);
                int width, height, depth;
                texture->methods->ComputeMipLevelDimensions(texture, mip, &width, &height, &depth);
                int count = width * height * depth;
                while (--count >= 0)
                {
                    if (!pixel[3])
                        transparent = true;
                    else if (pixel[3] == 255)
                        opaque = true;
                    else
                    {
                        texture->flags &= ~0x1000;
                        texture->flags |= 0x2000;
                        return;
                    }
                    pixel += 4;
                }
                if (transparent && opaque)
                    texture->flags |= 0x1000;
            }
        }
    }
}
