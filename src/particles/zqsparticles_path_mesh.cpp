#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct PathParameters
{
    float origin[3];
    float tileWidth, tileHeight;
    int maxTiles, maxPolys;
    unsigned visibilityCount;
    int reserved, visibilitySets, flags;
};
struct Tile
{
    int salt;
    byte pad[0x70 - 4];
    Tile* next;
    byte tail[8];
};
struct Mesh
{
    Tile** lookup;
    Tile* free;
    Tile* tiles;
    void** visibility;
    byte pad[0x10];
    PathParameters params;
    float origin[3];
    float tileWidth, tileHeight;
    int reserved;
    int maxTiles;
    unsigned lookupSize, lookupMask, saltBits, tileBits, polygonBits;
};
struct Allocator
{
    struct
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
    }* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void* SetMemory_14119FFD0(void*, int, size_t);

static FORCEINLINE Allocator* GetAllocator()
{
    auto* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = CreateAllocator_140462930();
    return allocator;
}

static FORCEINLINE void* Alloc(size_t size)
{
    auto* allocator = GetAllocator();
    return allocator->methods->Alloc(allocator, size);
}

static FORCEINLINE unsigned NextPowerOfTwo(unsigned size)
{
    unsigned bits = size - 1;
    bits |= bits >> 1;
    bits |= bits >> 2;
    bits |= bits >> 4;
    bits |= bits >> 8;
    bits |= bits >> 16;
    return bits + 1;
}

static FORCEINLINE unsigned Log2(unsigned value)
{
    unsigned shift = value > 0xffff ? 16 : 0;
    value >>= shift;
    unsigned result = shift;
    shift = value > 0xff ? 8 : 0;
    value >>= shift;
    result |= shift;
    shift = value > 0xf ? 4 : 0;
    value >>= shift;
    result |= shift;
    shift = value > 3 ? 2 : 0;
    value >>= shift;
    unsigned low;
    _addcarry_u32(0, (value >> 1) | shift, 0, &low);
    return low | result;
}
}

// @decomp va=0x140f445a0 symbol=InitPathMesh_140F445A0 status=cleaned name=InitPathMesh subsys=particles
extern "C" DECOMP_NOINLINE unsigned InitPathMesh_140F445A0(Mesh* mesh, const PathParameters* params)
{
    mesh->params = *params;
    mesh->origin[0] = params->origin[0];
    mesh->origin[1] = params->origin[1];
    mesh->origin[2] = params->origin[2];
    mesh->tileWidth = params->tileWidth;
    mesh->tileHeight = params->tileHeight;
    const int maxTiles = params->maxTiles;
    mesh->maxTiles = maxTiles;
    const int lookupCapacity = params->maxTiles;
    unsigned lookupSize = _mm_cvtsi128_si32(_mm_cvtsi32_si128(NextPowerOfTwo(lookupCapacity / 4)));
    mesh->lookupSize = lookupSize;
    if (!lookupSize)
    {
        mesh->lookupSize = 1;
        lookupSize = mesh->lookupSize;
    }
    mesh->lookupMask = lookupSize - 1;
    const s32 tileBytes = static_cast<u32>(maxTiles) * 128u;
    mesh->tiles = static_cast<Tile*>(Alloc(tileBytes));
    if (!mesh->tiles)
        return 0x80000004;
    const s32 lookupBytes = mesh->lookupSize * 8u;
    mesh->lookup = static_cast<Tile**>(Alloc(lookupBytes));
    if (!mesh->lookup)
        return 0x80000004;
    SetMemory_14119FFD0(mesh->tiles, 0, sizeof(Tile) * mesh->maxTiles);
    SetMemory_14119FFD0(mesh->lookup, 0, sizeof(Tile*) * static_cast<s32>(mesh->lookupSize));

    const int sets = params->visibilitySets;
    if (sets)
    {
        const s32 bytes = static_cast<s32>(static_cast<u32>(sets) * sizeof(void*));
        auto* visibility = static_cast<void**>(Alloc(bytes));
        mesh->visibility = visibility;
        if (visibility)
            SetMemory_14119FFD0(visibility, 0, bytes);
        const unsigned cells = mesh->params.visibilityCount;
        mesh->params.visibilitySets = sets;
        mesh->params.reserved = ((cells + 31) >> 5) * cells * sizeof(unsigned);
        if (!mesh->visibility)
            return 0x80000004;
    }

    mesh->free = nullptr;
    for (int i = mesh->maxTiles - 1; i >= 0; --i)
    {
        mesh->tiles[i].salt = 1;
        mesh->tiles[i].next = mesh->free;
        u64 offset;
        _addcarry_u64(0, sizeof(Tile) * static_cast<u64>(i), 0, &offset);
        mesh->free = reinterpret_cast<Tile*>(reinterpret_cast<u64>(mesh->tiles) + offset);
    }
    const unsigned tileBits = Log2(NextPowerOfTwo(params->maxTiles));
    mesh->tileBits = tileBits;
    const unsigned polygonBits = Log2(NextPowerOfTwo(params->maxPolys));
    mesh->polygonBits = polygonBits;
    mesh->saltBits = 32 - tileBits - polygonBits;
    return 0x40000000;
}

