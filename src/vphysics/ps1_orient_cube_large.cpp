// Source Engine vphysics: CVTFTexture::vfunc_47 (OrientCubeMap) implementation.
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
extern "C" bool Rotate_1401B8950(byte*, byte*, int, int);
extern "C" bool FlipA_1401B8BD0(byte*, byte*, int, int, int);
extern "C" bool FlipB_1401B8D00(byte*, byte*, int, int, int);
}

// @decomp va=0x1405a4640 symbol=OrientCubeMap_1405A4640 status=cleaned name=CVTFTexture::vfunc_47 subsys=physics
extern "C" DECOMP_NOINLINE void OrientCubeMap_1405A4640(Texture* texture)
{
    if (!texture->methods->IsCubeMap(texture))
        return;
    for (int mip = 0; mip < texture->mips; ++mip)
    {
        int width, height, depth;
        texture->methods->ComputeMipLevelDimensions(texture, mip, &width, &height, &depth);
        for (int frame = 0; frame < texture->frames; ++frame)
        {
            for (int face = 0; face < 6; ++face)
            {
                int format = texture->format;
                int size = width;
                byte* data = texture->methods->ImageData(texture, frame, face, mip);
                switch (face)
                {
                case 0:
                case 4:
                    Rotate_1401B8950(data, data, size, format);
                    FlipA_1401B8BD0(data, data, size, size, format);
                    break;
                case 1:
                    Rotate_1401B8950(data, data, size, format);
                    FlipB_1401B8D00(data, data, size, size, format);
                    break;
                case 2:
                    if (Rotate_1401B8950(data, data, size, format))
                        Rotate_1401B8950(data, data, size, format);
                    FlipB_1401B8D00(data, data, size, size, format);
                    break;
                case 3:
                    FlipB_1401B8D00(data, data, size, size, format);
                    break;
                case 5:
                    FlipB_1401B8D00(data, data, size, size, format);
                    Rotate_1401B8950(data, data, size, format);
                    break;
                }
            }
        }
    }
}
