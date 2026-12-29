// Server Detour dtNavMesh::addTile navigation mesh tile loader and linker.
#include "tier0/platform.h"

namespace
{
struct Header
{
    unsigned magic, version;
    int x, y, layer, userId;
    int polys, maps, verts, links, detailMeshes, detailVerts, detailTris, nodes, connections;
    byte pad[0x30];
};
struct Tile
{
    unsigned salt;
    Header* header;
    byte *polys, *polyMap, *verts, *links, *detailMeshes, *detailVerts, *detailTris;
    byte *tree, *connections, *cells, *data;
    int size, flags;
    Tile* next;
    void* tracker;
};
struct Mesh
{
    Tile** lookup;
    Tile* free;
    Tile* tiles;
    byte pad[0x58];
    int count, limit, lookupSize, mask;
    unsigned saltBits, tileBits, polyBits;
};
static_assert(sizeof(Tile) == 128 && sizeof(Header) == 108, "Navigation tile layout");
extern "C" Tile* GetTileAt_140F44CA0(Mesh*, int, int, int);
}

// @decomp va=0x140f44a00 symbol=AddTile_140F44A00 status=cleaned name=dtNavMesh::addTile subsys=server_and_world
extern "C" DECOMP_NOINLINE unsigned AddTile_140F44A00(Mesh* mesh, void*, byte* data, int size, int, unsigned lastRef)
{
    Header* h = reinterpret_cast<Header*>(data);
    if (h->magic != 0x444e4156)
        return 0x80000001;
    if (h->version != 16)
        return 0x80000002;
    int userId = h->userId;
    if (userId != 1 && GetTileAt_140F44CA0(mesh, h->x, h->y, h->layer))
        return 0x80000000;

    Tile* tile;
    if (!lastRef)
    {
        tile = mesh->free;
        if (!tile)
            return 0x80000004;
        mesh->free = tile->next;
        tile->next = nullptr;
    }
    else
    {
        int index = (lastRef >> mesh->polyBits) & ((1 << mesh->tileBits) - 1);
        if (index >= mesh->limit)
            return 0x80000004;
        Tile* target = mesh->tiles + index;
        Tile* previous = nullptr;
        tile = mesh->free;
        while (tile && tile != target)
        {
            previous = tile;
            tile = tile->next;
        }
        if (tile != target)
            return 0x80000004;
        if (!previous)
            mesh->free = tile->next;
        else
            previous->next = tile->next;
        tile->salt = (lastRef >> (mesh->tileBits + mesh->polyBits)) & ((1u << mesh->saltBits) - 1);
    }

    tile->tracker = nullptr;
    if (userId != 1)
    {
        int hash = int(0x8da6b343u * h->x + 0xd8163841u * h->y);
        int bucket = hash & mesh->mask;
        tile->next = mesh->lookup[bucket];
        mesh->lookup[bucket] = tile;
    }

    int verts = h->verts * 12;
    int polys = h->polys * 52;
    int polyMap = h->polys * h->maps * 4;
    int links = h->links * 16;
    int detailMeshes = h->detailMeshes * 12;
    int detailVerts = h->detailVerts * 12;
    int detailTris = h->detailTris * 4;
    int tree = h->nodes * 16;
    int connections = h->connections * 52;

    byte* cursor = data + sizeof(Header);
    tile->verts = cursor;
    cursor += verts;
    tile->polys = cursor;
    cursor += polys;
    tile->polyMap = cursor;
    cursor += polyMap;
    tile->links = cursor;
    cursor += links;
    tile->detailMeshes = cursor;
    cursor += detailMeshes;
    tile->detailVerts = cursor;
    cursor += detailVerts;
    tile->detailTris = cursor;
    cursor += detailTris;
    tile->tree = cursor;
    cursor += tree;
    tile->connections = cursor;
    cursor += connections;
    tile->cells = cursor;
    if (!tree)
        tile->tree = nullptr;
    tile->header = h;
    tile->data = data;
    tile->size = size;
    tile->flags = 1;
    ++mesh->count;
    return 0x40000000;
}
