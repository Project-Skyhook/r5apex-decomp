#include "tier0/index_bits.h"
#include <intrin.h>
// @decomp-ltcg
#include <string.h>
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
        byte* (*Image)(Texture*);
    }* methods;
    int major, minor;
    int width, height, depth, format;
    int mips, faces, frames, allocated;
    u32 flags;
    byte* image;
    float reflectivity[3];
    byte state[0x70 - 0x4c];
    struct Pixel { byte r, g, b, a; };
    Pixel* original;
    byte storage[16];
    int count;
};

struct Edge
{
    int face, adjoiningFace, edge, adjoiningEdge, start, end;
    bool reversed;
};
static_assert(sizeof(Edge) == 28, "Edge link layout");

struct Corner
{
    int faces[3];
    int corners[3];
};
using Face = int[4];
extern "C" const Face* g_Faces_14171F368[6];
extern "C" const Face* g_AlternateFaces_14171F328[6];

static DECOMP_NOINLINE void BuildBoxAdjacency_1405A64E0(
    Texture*, Edge* edges, Corner* corners, bool alternate)
{
    const auto faces = alternate ? g_AlternateFaces_14171F328 : g_Faces_14171F368;
    int edgeCount = 0;
    for (int face = 0; face < 6; ++face)
    {
        for (int edge = 0; edge < 4; ++edge)
        {
            const int first = (*faces[face])[edge];
            const int last = (*faces[face])[(edge + 1) % 4];
            for (int adjoining = 0; adjoining < face; ++adjoining)
            {
                for (int candidate = 0; candidate < 4; ++candidate)
                {
                    const int start = (*faces[adjoining])[candidate];
                    const int end = (*faces[adjoining])[(candidate + 1) % 4];
                    if ((first == start && last == end) || (last == start && first == end))
                    {
                        auto& link = edges[edgeCount++];
                        link.face = face;
                        link.adjoiningFace = adjoining;
                        link.edge = edge;
                        link.adjoiningEdge = candidate;
                        link.start = start;
                        link.end = end;
                        link.reversed = first != start;
                    }
                }
            }
        }
    }
    for (int point = 0; point < 8; ++point)
    {
        int matchCount = 0;
        for (int face = 0; face < 6; ++face)
        {
            for (int corner = 0; corner < 4; ++corner)
            {
                if ((*faces[face])[corner] == point)
                {
                    corners[point].faces[matchCount] = face;
                    corners[point].corners[matchCount] = corner;
                    ++matchCount;
                }
            }
        }
    }
}

extern "C" void Insert_1405A6EA0(void*, int, int);

extern "C" void Prepare_1405A6A10(Texture*, Edge*, Corner*);
extern "C" void MatchEdge_1405A5DA0(Texture*, int, int, const Edge&);
extern "C" void MatchCorner_1405A60B0(Texture*, int, int, const Corner&);

static FORCEINLINE bool IsCompressed(int format)
{
    return format == 13 || format == 15;
}
}

// @decomp va=0x1405a6c90 symbol=MatchCubeMapBorders_1405A6C90 status=cleaned name=CVTFTexture::vfunc_55 subsys=physics
extern "C" DECOMP_NOINLINE void MatchCubeMapBorders_1405A6C90(Texture* texture, int stage, int format, bool skybox)
{
    if (!texture->methods->IsCubeMap(texture))
        return;
    if (stage == 1)
    {
        if (IsCompressed(format))
        {
            unsigned size = texture->methods->ImageSize(texture);
            unsigned count = size / sizeof(Texture::Pixel);
            texture->count = 0;
            Insert_1405A6EA0(&texture->original, 0, count);
            Texture::Pixel* pixels = texture->original;
            memcpy(pixels, texture->methods->Image(texture), size);
            struct PixelCursor { unsigned stop; int index; } cursor;
            cursor.stop = count;
            for (cursor.index = 0; cursor.index < cursor.stop; ++cursor.index)
            {
                Texture::Pixel& pixel = texture->original[cursor.index];
                byte red = IndexOps::ThroughCarry(pixel.r);
                byte blue = IndexOps::ThroughCarry(pixel.b);
                pixel.b = IndexOps::ThroughCarry(red);
                pixel.r = blue;
            }
            return;
        }
    }
    else if (!IsCompressed(format))
        return;

    Edge edges[12];
    Corner corners[8];
    BuildBoxAdjacency_1405A64E0(texture, edges, corners, skybox);
    unsigned delta;
    _subborrow_u32(0, texture->format, 13, &delta);
    if (!(delta & ~2u))
        Prepare_1405A6A10(texture, edges, corners);

    for (int mip = 0; mip < texture->mips; ++mip)
    {
        for (int frame = 0; frame < texture->frames; ++frame)
        {
            for (int edge = 0; edge < 12; ++edge)
                MatchEdge_1405A5DA0(texture, frame, mip, edges[edge]);
            for (int corner = 0; corner < 8; ++corner)
                MatchCorner_1405A60B0(texture, frame, mip, corners[corner]);
        }
    }
}
