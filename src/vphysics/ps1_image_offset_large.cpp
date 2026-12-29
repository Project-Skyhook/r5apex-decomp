// Source Engine vphysics: ImageOffset implementation.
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
    int resources;
};

extern "C" int MemoryRequired_1401BFCD0(int, int, int, int, int, void*);
extern "C" int FaceSize_1405A34A0(Texture*, int, int);
}

// @decomp va=0x1405a35a0 symbol=ImageOffset_1405A35A0 status=cleaned name=ImageOffset subsys=physics
extern "C" DECOMP_NOINLINE int ImageOffset_1405A35A0(Texture* texture, int frame, int face, int mip, int format)
{
    int size = FaceSize_1405A34A0(texture, 0, format);
    int offset = (frame * texture->faces + face) * size;
    for (int i = 0; i < mip; ++i)
    {
        int width, height, depth;
        texture->methods->ComputeMipLevelDimensions(texture, i, &width, &height, &depth);
        offset += MemoryRequired_1401BFCD0(width, height, depth, 1, format, nullptr);
    }
    return offset;
}
