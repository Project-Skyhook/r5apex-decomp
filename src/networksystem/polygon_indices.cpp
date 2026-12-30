#include "networksystem/polygon_indices.h"
#include <string.h>

namespace PolygonDraw
{
// Pack adjacent indices into the same store. The vertex limit keeps each index in its own lane.
FORCEINLINE void WritePair(u16* dst, u32 base, u32 a, u32 b)
{
    u32 packed = base + (a | b << 16);
    memcpy(dst, &packed, sizeof(packed));
}

FORCEINLINE void WriteFour(u16* dst, u64 base, u64 a, u64 b, u64 c, u64 d)
{
    u64 packed = base + (a | b << 16 | c << 32 | d << 48);
    memcpy(dst, &packed, sizeof(packed));
}

// @decomp va=0x1402fe870 symbol=ProjectFirst_1402FE870 status=cleaned name=WritePolygonIndices subsys=network
extern "C" DECOMP_NOINLINE bool ProjectFirst_1402FE870(const Polygon* polygon, IndexBuffer* buffer)
{
    u32 start = buffer->indexCount;
    u32 end = start + polygon->count * 3 - 6;
    if (end > buffer->capacity)
        return false;

    u16 base = static_cast<u16>(buffer->vertexCount);
    u16* out = buffer->indices + start;
    buffer->indexCount = end;
    u32 pair = base * 0x10001u;
    u64 four = base * 0x1000100010001ull;
    // Clipping produces polygons of three to twelve vertices.
    switch (polygon->count)
    {
    case 3:
        out[0] = base;
        WritePair(out + 1, pair, 1, 2);
        return true;
    case 4:
        WritePair(out, pair, 0, 1);
        WriteFour(out + 2, four, 2, 2, 3, 0);
        return true;
    case 5:
        out[0] = base;
        WriteFour(out + 1, four, 1, 2, 0, 2);
        WriteFour(out + 5, four, 3, 0, 3, 4);
        return true;
    case 6:
        WriteFour(out, four, 0, 1, 2, 0);
        WriteFour(out + 4, four, 2, 4, 2, 3);
        WriteFour(out + 8, four, 4, 0, 4, 5);
        return true;
    case 7:
        out[0] = base;
        WritePair(out + 1, pair, 1, 2);
        WriteFour(out + 3, four, 0, 2, 6, 2);
        WriteFour(out + 7, four, 4, 6, 2, 3);
        WriteFour(out + 11, four, 4, 4, 5, 6);
        return true;
    case 8:
        WritePair(out, pair, 0, 1);
        WriteFour(out + 2, four, 2, 0, 2, 6);
        WriteFour(out + 6, four, 0, 6, 7, 2);
        WriteFour(out + 10, four, 4, 6, 2, 3);
        WriteFour(out + 14, four, 4, 4, 5, 6);
        return true;
    case 9:
        out[0] = base;
        WriteFour(out + 1, four, 1, 2, 0, 2);
        WriteFour(out + 5, four, 7, 0, 7, 8);
        WriteFour(out + 9, four, 2, 3, 7, 3);
        WriteFour(out + 13, four, 4, 5, 3, 5);
        WriteFour(out + 17, four, 7, 5, 6, 7);
        return true;
    case 10:
        WriteFour(out, four, 0, 1, 2, 0);
        WriteFour(out + 4, four, 2, 8, 0, 8);
        WriteFour(out + 8, four, 9, 2, 3, 4);
        WriteFour(out + 12, four, 2, 4, 6, 2);
        WriteFour(out + 16, four, 6, 8, 4, 5);
        WriteFour(out + 20, four, 6, 6, 7, 8);
        return true;
    case 11:
        out[0] = base;
        WritePair(out + 1, pair, 1, 2);
        WriteFour(out + 3, four, 0, 2, 9, 0);
        WriteFour(out + 7, four, 9, 10, 2, 3);
        WriteFour(out + 11, four, 7, 2, 7, 9);
        WriteFour(out + 15, four, 3, 4, 5, 3);
        WriteFour(out + 19, four, 5, 7, 5, 6);
        WriteFour(out + 23, four, 7, 7, 8, 9);
        return true;
    case 12:
        WritePair(out, pair, 0, 1);
        WriteFour(out + 2, four, 2, 0, 2, 10);
        WriteFour(out + 6, four, 0, 10, 11, 2);
        WriteFour(out + 10, four, 3, 4, 2, 4);
        WriteFour(out + 14, four, 8, 2, 8, 10);
        WriteFour(out + 18, four, 4, 5, 6, 4);
        WriteFour(out + 22, four, 6, 8, 6, 7);
        WriteFour(out + 26, four, 8, 8, 9, 10);
        return true;
    default:
        __assume(0);
    }
}

// @decomp va=0x1402febe0 symbol=ProjectSecond_1402FEBE0 status=cleaned name=WritePolygonIndicesReversed subsys=network
extern "C" DECOMP_NOINLINE bool ProjectSecond_1402FEBE0(const Polygon* polygon, IndexBuffer* buffer)
{
    u32 start = buffer->indexCount;
    u32 end = start + polygon->count * 3 - 6;
    if (end > buffer->capacity)
        return false;

    u16 base = static_cast<u16>(buffer->vertexCount);
    u16* out = buffer->indices + start;
    buffer->indexCount = end;
    u32 pair = base * 0x10001u;
    u64 four = base * 0x1000100010001ull;
    // Clipping produces polygons of three to twelve vertices.
    switch (polygon->count)
    {
    case 3:
        out[0] = base;
        WritePair(out + 1, pair, 2, 1);
        return true;
    case 4:
        WritePair(out, pair, 0, 2);
        WriteFour(out + 2, four, 1, 0, 3, 2);
        return true;
    case 5:
        out[0] = base;
        WriteFour(out + 1, four, 2, 1, 0, 3);
        WriteFour(out + 5, four, 2, 0, 4, 3);
        return true;
    case 6:
        WriteFour(out, four, 0, 2, 1, 0);
        WriteFour(out + 4, four, 4, 2, 2, 4);
        WriteFour(out + 8, four, 3, 0, 5, 4);
        return true;
    case 7:
        out[0] = base;
        WritePair(out + 1, pair, 2, 1);
        WriteFour(out + 3, four, 0, 6, 2, 2);
        WriteFour(out + 7, four, 6, 4, 2, 4);
        WriteFour(out + 11, four, 3, 4, 6, 5);
        return true;
    case 8:
        WritePair(out, pair, 0, 2);
        WriteFour(out + 2, four, 1, 2, 0, 6);
        WriteFour(out + 6, four, 0, 7, 6, 6);
        WriteFour(out + 10, four, 4, 2, 2, 4);
        WriteFour(out + 14, four, 3, 6, 5, 4);
        return true;
    case 9:
        out[0] = base;
        WriteFour(out + 1, four, 2, 1, 0, 7);
        WriteFour(out + 5, four, 2, 0, 8, 7);
        WriteFour(out + 9, four, 2, 7, 3, 3);
        WriteFour(out + 13, four, 5, 4, 3, 7);
        WriteFour(out + 17, four, 5, 5, 7, 6);
        return true;
    case 10:
        WriteFour(out, four, 0, 2, 1, 0);
        WriteFour(out + 4, four, 8, 2, 0, 9);
        WriteFour(out + 8, four, 8, 2, 4, 3);
        WriteFour(out + 12, four, 2, 6, 4, 2);
        WriteFour(out + 16, four, 8, 6, 4, 6);
        WriteFour(out + 20, four, 5, 6, 8, 7);
        return true;
    case 11:
        out[0] = base;
        WritePair(out + 1, pair, 2, 1);
        WriteFour(out + 3, four, 0, 9, 2, 0);
        WriteFour(out + 7, four, 10, 9, 2, 7);
        WriteFour(out + 11, four, 3, 2, 9, 7);
        WriteFour(out + 15, four, 3, 5, 4, 3);
        WriteFour(out + 19, four, 7, 5, 5, 7);
        WriteFour(out + 23, four, 6, 7, 9, 8);
        return true;
    case 12:
        WritePair(out, pair, 0, 2);
        WriteFour(out + 2, four, 1, 0, 10, 2);
        WriteFour(out + 6, four, 0, 11, 10, 2);
        WriteFour(out + 10, four, 4, 3, 2, 8);
        WriteFour(out + 14, four, 4, 2, 10, 8);
        WriteFour(out + 18, four, 4, 6, 5, 4);
        WriteFour(out + 22, four, 8, 6, 6, 8);
        WriteFour(out + 26, four, 7, 8, 10, 9);
        return true;
    default:
        __assume(0);
    }
}
}
