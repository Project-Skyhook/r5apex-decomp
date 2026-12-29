// Source Engine vphysics: CVTFTexture::vfunc_2 (InitTexture) and CVTFTexture::vfunc_14 (ImageFileInfo) implementations.
#include "tier0/platform.h"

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
        void* unused[3];
        int (*ImageSize)(Texture*);
    }* methods;
    int major, minor;
    int width, height, depth, format;
    int mips, faces, frames, allocated;
    u32 flags;
    byte* image;
    byte state[0x1c];
    int resources, resourceBytes;
};
struct Resource
{
    unsigned type;
    int offset;
};
extern "C" Resource* GetResource_1405A28A0(Texture*, unsigned);
extern "C" int MemoryRequired_1401BFCD0(int, int, int, int, int, void*);
extern "C" int NumMips_1401BFE10(int, int, int);
extern "C" void Allocate_1405A12E0(byte**, int*, int);
extern "C" void Add_1405A2930(Texture*, unsigned);
extern "C" void Remove_1405A2B30(Texture*, unsigned);

static FORCEINLINE bool IsPowerOfTwo(int n)
{
    return !(n & (n - 1));
}
}

// @decomp va=0x1405a1370 symbol=InitTexture_1405A1370 status=cleaned name=CVTFTexture::vfunc_2 subsys=physics
extern "C" DECOMP_NOINLINE bool InitTexture_1405A1370(Texture* texture, int width, int height, int depth,
    int format, u32 flags, int frames, int mipCount)
{
    if (!depth)
        depth = 1;
    if (flags & 0x4000)
    {
        if (width != height)
            return false;
        if (depth != 1)
            return false;
    }
    if (format >= 13 && format <= 15)
    {
        if ((width > 2 && (width & 3)) || (height > 2 && (height & 3)) || (depth > 2 && (depth & 3)))
            return false;
    }
    texture->flags = flags;
    texture->width = width;
    texture->height = height;
    texture->depth = depth;
    texture->format = format != -2 ? format : 0;
    if ((flags & 0x900) == 0x900)
        mipCount = 1;
    texture->mips = mipCount == -1 ? NumMips_1401BFE10(width, height, depth) : mipCount;
    if (!IsPowerOfTwo(width) || !IsPowerOfTwo(height) || !IsPowerOfTwo(!depth))
        texture->mips = 1;
    texture->frames = frames;
    texture->resources = texture->resourceBytes = 0;
    texture->faces = flags & 0x4000 ? 6 : 1;
    int size = texture->methods->ImageSize(texture);
    Allocate_1405A12E0(&texture->image, &texture->allocated, size);
    if (size)
        Add_1405A2930(texture, 0x30);
    else
        Remove_1405A2B30(texture, 0x30);
    return true;
}

// @decomp va=0x1405a17d0 symbol=ImageFileInfo_1405A17D0 status=cleaned name=CVTFTexture::vfunc_14 subsys=physics
extern "C" DECOMP_NOINLINE void ImageFileInfo_1405A17D0(Texture* texture, int frame, int face, int mip,
    int* offsetOut, int* sizeOut)
{
    int offset = GetResource_1405A28A0(texture, 0x30)->offset;
    int width, height, depth;
    for (int i = texture->mips - 1; i > mip; --i)
    {
        texture->methods->ComputeMipLevelDimensions(texture, i, &width, &height, &depth);
        int bytes = MemoryRequired_1401BFCD0(width, height, depth, 1, texture->format, nullptr);
        offset += bytes * texture->faces * texture->frames;
    }
    texture->methods->ComputeMipLevelDimensions(texture, mip, &width, &height, &depth);
    int size = MemoryRequired_1401BFCD0(width, height, depth, 1, texture->format, nullptr);
    int faces = texture->faces;
    if (texture->methods->IsCubeMap(texture) && texture->major == 7 && texture->minor < 1)
    {
        faces = 6;
        if (face == 6)
            face = 5;
    }
    *offsetOut = offset + (frame * faces + face) * size;
    *sizeOut = size;
}
