// Detour navmesh polygon reference validation and off-mesh connection lookup.

#include "tier0/platform.h"

// Detour navmesh poly ref validation and off-mesh connection lookup


namespace DetourNavMesh_W14
{
struct dtPoly
{
    u8 pad00[0x1C];
    u16 flags;            // +0x1C
    u8 pad1e;
    u8 areaAndtype;       // +0x1F
    u16 region;           // +0x20
    u8 pad22[0x12];
};
static_assert(sizeof(dtPoly) == 0x34, "dtPoly size");

struct dtMeshHeader
{
    u8 pad00[0x18];
    u32 polyCount;        // +0x18
    u8 pad1c[0x20];
    u32 offMeshBase;      // +0x3C
};

struct dtOffMeshConnection
{
    u8 pad00[0x34];
};
static_assert(sizeof(dtOffMeshConnection) == 0x34, "dtOffMeshConnection size");

struct dtMeshTile
{
    u32 salt;                         // +0x00
    u32 pad04;
    dtMeshHeader* header;             // +0x08
    dtPoly* polys;                    // +0x10
    u8 pad18[0x38];
    dtOffMeshConnection* offMeshCons; // +0x50
    u8 pad58[0x28];
};
static_assert(sizeof(dtMeshTile) == 0x80, "dtMeshTile size");

struct dtNavMesh
{
    u8 pad00[0x10];
    dtMeshTile* m_tiles;              // +0x10
    u32** m_reachability;             // +0x18
    u8 pad20[0x2C];
    s32 m_numRegions;                 // +0x4C
    u8 pad50[0x24];
    u32 m_maxTiles;                   // +0x74
    u8 pad78[0x08];
    u32 m_saltBits;                   // +0x80
    u32 m_tileBits;                   // +0x84
    u32 m_polyBits;                   // +0x88

    FORCEINLINE void decodePolyId(u32 ref, u32& salt, u32& it, u32& ip) const
    {
        const u32 saltMask = (1u << m_saltBits) - 1;
        const u32 tileMask = (1u << m_tileBits) - 1;
        const u32 polyMask = (1u << m_polyBits) - 1;
        salt = (ref >> (m_polyBits + m_tileBits)) & saltMask;
        it = (ref >> m_polyBits) & tileMask;
        ip = ref & polyMask;
    }
};

} // namespace DetourNavMesh_W14

using namespace DetourNavMesh_W14;

// @decomp va=0x140f44cf0 symbol=dtNavMesh_isValidPolyRef_140F44CF0 status=cleaned name=sub_140f44cf0 subsys=particles
extern "C" DECOMP_NOINLINE bool dtNavMesh_isValidPolyRef_140F44CF0(const dtNavMesh* self, u32 ref)
{
    if (!ref)
        return false;
    u32 salt, it, ip;
    self->decodePolyId(ref, salt, it, ip);
    if (it >= self->m_maxTiles)
        return false;
    if (self->m_tiles[it].salt != salt || self->m_tiles[it].header == nullptr)
        return false;
    if (ip >= self->m_tiles[it].header->polyCount)
        return false;
    return true;
}

// @decomp va=0x140f44df0 symbol=dtNavMesh_getOffMeshConnectionByRef_140F44DF0 status=cleaned name=sub_140f44df0 subsys=particles
extern "C" DECOMP_NOINLINE const dtOffMeshConnection* dtNavMesh_getOffMeshConnectionByRef_140F44DF0(const dtNavMesh* self, u32 ref)
{
    const dtMeshTile* tile = nullptr;
    const dtPoly* poly = nullptr;
    if (!ref)
        return nullptr;
    u32 salt, it, ip;
    self->decodePolyId(ref, salt, it, ip);
    if (it >= self->m_maxTiles)
        return nullptr;
    if (self->m_tiles[it].salt != salt || self->m_tiles[it].header == nullptr)
        return nullptr;
    if (ip >= self->m_tiles[it].header->polyCount)
        return nullptr;
    tile = &self->m_tiles[it];
    poly = &self->m_tiles[it].polys[ip];
    if ((poly->areaAndtype >> 6) != 1)
        return nullptr;
    return &tile->offMeshCons[ip - tile->header->offMeshBase];
}
