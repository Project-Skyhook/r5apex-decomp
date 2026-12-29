// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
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
    byte reserved[0x18];
    byte fadeLevel, minAlpha;
};

static FORCEINLINE byte Level(int n, const int& count)
{
    if (n < 1)
        return 1;
    if (n > count)
        return byte(count);
    return n;
}

static FORCEINLINE float Saturate(float t)
{
    if (t < 0.0f)
        return 0.0f;
    if (t > 1.0f)
        return 1.0f;
    return t;
}
}

// @decomp va=0x1405a5240 symbol=FadeAlpha_1405A5240 status=cleaned name=FadeAlpha::vfunc_50 subsys=physics
extern "C" DECOMP_NOINLINE void FadeAlpha_1405A5240(Texture* texture)
{
    for (int mip = 0; mip < texture->mips; ++mip)
    {
        int width, height, depth;
        texture->methods->ComputeMipLevelDimensions(texture, mip, &width, &height, &depth);
        int count = width * height * depth;
        byte level = Level(texture->fadeLevel, texture->mips);
        float scale = Saturate(float(mip) / float(level));
        for (int frame = 0; frame < texture->frames; ++frame)
        {
            for (int face = 0; face < texture->faces; ++face)
            {
                struct Color { byte r, g, b, a; };
                Color* p = (Color*)texture->methods->ImageData(texture, frame, face, mip);
                const int offset = count * int(sizeof(Color));
                Color* end = reinterpret_cast<Color*>(size_t(p) + offset);
                for (; p < end; ++p)
                {
                    p->a = byte(int(p->a * scale));
                    p->a = p->a < texture->minAlpha ? texture->minAlpha : p->a;
                }
            }
        }
    }
}
