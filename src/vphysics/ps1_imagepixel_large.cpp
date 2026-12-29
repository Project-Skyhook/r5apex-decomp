// Source Engine vphysics: CVTFTexture::vfunc_40 (PixelData) implementation.
#include "tier0/platform.h"

namespace
{
struct Texture
{
    struct Methods
    {
        void* reserved[20];
        int (*RowSize)(Texture*, int);
        int (*SliceSize)(Texture*, int);
        void* pad2[9];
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
    float reflectivity[3];
    byte state[0x104 - 0x4c];
    u32 options;
};

struct Format
{
    const char* name;
    byte bytes;
    byte state[6];
    byte flags;
};
extern "C" const Format g_Formats_141716900[128];
}

// @decomp va=0x1405a3380 symbol=PixelData_1405A3380 status=cleaned name=CVTFTexture::vfunc_40 subsys=physics
extern "C" DECOMP_NOINLINE byte* PixelData_1405A3380(Texture* texture, int frame, int face, int mip, int x, int y, int z)
{
    int slice = texture->methods->SliceSize(texture, mip);
    int row = texture->methods->RowSize(texture, mip);
    const Format& format = g_Formats_141716900[texture->format + 1];
    int bytes = (format.flags & 1) ? 0 : format.bytes;
    return texture->methods->ImageData(texture, frame, face, mip) + (x * bytes + y * row + z * slice);
}
