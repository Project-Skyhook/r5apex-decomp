// Source Engine vphysics: SerializeImage implementation.
#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Texture
{
    struct Methods
    {
        void* reserved[31];
        bool (*IsCubeMap)(Texture*);
        void* pad[3];
        void (*ComputeMipLevelDimensions)(Texture*, int, int*, int*, int*);
        int (*MipSize)(Texture*, int);
        void* unused[2];
        int (*ImageSize)(Texture*);
        void* imageInfo;
        byte* (*ImageData)(Texture*, int, int, int);
    }* methods;
    int major, minor;
    int width, height, depth, format;
    int mips, faces, frames, allocated;
    u32 flags;
    byte* image;
    float reflectivity[3];
    byte state[0x104 - 0x4c];
    u32 options;
};

struct Buffer
{
    byte* data;
    ptrdiff_t capacity, grow, get, put;
    byte error, flags;
    int tabs;
    ptrdiff_t maxPut, offset;
    bool (*getOverflow)(Buffer*, ptrdiff_t);
    bool (*putOverflow)(Buffer*, ptrdiff_t);

    FORCEINLINE bool CheckPut(ptrdiff_t size)
    {
        if ((error & 1) || (flags & 8))
            return false;
        if (put < offset || capacity < put - offset + size)
        {
            if (!putOverflow(this, size))
            {
                error |= 1;
                return false;
            }
        }
        return true;
    }

    FORCEINLINE void Terminate(ptrdiff_t end)
    {
        if (end > maxPut)
        {
            if (!(flags & 8) && !(error & 1))
            {
                if (CheckPut(1))
                    data[end - offset] = 0;
                else
                {
                    _ReadWriteBarrier();
                    error &= ~1;
                }
            }
            maxPut = end;
        }
    }
};
}
extern "C" void* Copy_14119E100(void*, const void*, size_t);

static FORCEINLINE void Put_14047EC90(Buffer* b, const void* data, ptrdiff_t size)
{
    if (size && b->CheckPut(size))
    {
        ptrdiff_t position = static_cast<const volatile Buffer*>(b)->put - b->offset;
        Copy_14119E100(b->data + position, data, size);
        b->put += size;
        b->Terminate(b->put);
    }
}

// @decomp va=0x1405a2c70 symbol=SerializeImage_1405A2C70 status=cleaned name=SerializeImage subsys=physics
extern "C" DECOMP_NOINLINE bool SerializeImage_1405A2C70(Texture* texture, Buffer* output)
{
    for (int mip = texture->mips - 1; mip >= 0; --mip)
    {
        int size = texture->methods->MipSize(texture, mip);
        for (int frame = 0; frame < texture->frames; ++frame)
        {
            for (int face = 0; face < texture->faces; ++face)
            {
                byte* data = texture->methods->ImageData(texture, frame, face, mip);
                Put_14047EC90(output, data, size);
            }
        }
    }
    return !output->error;
}
