// @decomp-ltcg
#include <intrin.h>
#include <stddef.h>
#include <cassert>
// Source Engine: Loads BSP collision model lumps (vertices, surface properties, BVH nodes, leaf data, and header info).

#include "tier0/platform.h"

struct Allocator
{
    struct VTable
    {
        void* pad0[1];
        void* (*Alloc)(Allocator*, size_t);   // 0x08
        void* pad1[3];
        void (*Free)(Allocator*, void*);       // 0x28
    }* vtable;
};

struct HunkAllocEntry
{
    void* m_pPtr;          // 0x00
    u64 m_nSize;           // 0x08
    u64 m_nAlign;          // 0x10
};
static_assert(sizeof(HunkAllocEntry) == 0x18, "HunkAllocEntry size");

struct Submodel;
struct CollisionData
{
    char m_szName[0x60];       // 0x000
    int m_nBspVersion;         // 0x060
    int m_nNumVertices;        // 0x064
    int m_nNumPackedVertices;  // 0x068
    int m_nNumContentsMasks;   // 0x06c
    int m_nNumSurfProps;       // 0x070
    int m_nNumSurfNames;       // 0x074
    int m_nNumBvhNodes;        // 0x078
    int m_nNumBvhLeafData;     // 0x07c
    void* m_pVertices;         // 0x080
    void* m_pPackedVertices;   // 0x088
    void* m_pContentsMasks;    // 0x090
    void* m_pSurfProps;        // 0x098
    void* m_pSurfNames;        // 0x0a0
    void* m_pBvhNodes;         // 0x0a8
    void* m_pBvhLeafData;      // 0x0b0
    int m_nNumModels;          // 0x0b8
    u32 padbc;                 // 0x0bc
    void* m_pModelData;        // 0x0c0
    int m_nC8;                 // 0x0c8
    int m_nCC;                 // 0x0cc
    u8 pad0d0[0x138];          // 0x0d0
    Submodel* m_Models;        // 0x208
};

static_assert(offsetof(CollisionData, m_Models) == 0x208, "BSP submodel pointer");

struct MapLump;

extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" int g_BspVersion_1666EC6C4;
extern "C" char g_MapName_1666ED300[];
extern "C" HunkAllocEntry g_HunkEntries_167043860[];
extern "C" unsigned g_HunkEntryCount_16705B9E8;

extern "C" Allocator* GetAllocator_140462930();
extern "C" char* strncpy_1411BD6D0(char*, const char*, size_t);
extern "C" void* memcpy_14119E100(void*, const void*, size_t);
extern "C" void* memset_14119FFD0(void*, int, size_t);
extern "C" void SysError_140464C60(const char*, ...);
extern "C" void MapLump_Load_14024C4A0(MapLump*, int);
extern "C" void Hunk_TagAlloc_140210860(const char*, const char*, const char*);
extern "C" void* AllocAligned_1401CB0B0(size_t, size_t);
extern "C" int LoadLumpSimple_140222AF0(int lumpId, void** outPtr, const char* name);
extern "C" void BuildCollision_14020FF40(CollisionData* data);

static FORCEINLINE void* HunkAlloc(size_t size, size_t align)
{
    unsigned idx = g_HunkEntryCount_16705B9E8++;
    Allocator* a = g_pMemAlloc_14D40B538;
    if (!a)
    {
        a = GetAllocator_140462930();
        g_pMemAlloc_14D40B538 = a;
    }
    void* ptr = a->vtable->Alloc(a, size);
    HunkAllocEntry& e = g_HunkEntries_167043860[idx];
    e.m_nSize = size;
    e.m_nAlign = align;
    e.m_pPtr = ptr;
    return ptr;
}

static FORCEINLINE void* HunkAllocZeroed(size_t size, size_t align)
{
    unsigned idx = g_HunkEntryCount_16705B9E8++;
    Allocator* a = g_pMemAlloc_14D40B538;
    if (!a)
    {
        a = GetAllocator_140462930();
        g_pMemAlloc_14D40B538 = a;
    }
    void* ptr = a->vtable->Alloc(a, size);
    memset_14119FFD0(ptr, 0, size);
    HunkAllocEntry& e = g_HunkEntries_167043860[idx];
    e.m_nSize = size;
    e.m_nAlign = align;
    e.m_pPtr = ptr;
    return ptr;
}

static FORCEINLINE void* HunkAllocAligned(size_t size, size_t align)
{
    unsigned idx = g_HunkEntryCount_16705B9E8++;
    void* ptr = AllocAligned_1401CB0B0(size, align);
    HunkAllocEntry& e = g_HunkEntries_167043860[idx];
    e.m_nSize = size;
    e.m_nAlign = align;
    e.m_pPtr = ptr;
    return ptr;
}

static FORCEINLINE void FreeMem(void* p)
{
    if (!p)
        return;
    Allocator* a = g_pMemAlloc_14D40B538;
    if (!a)
    {
        a = GetAllocator_140462930();
        g_pMemAlloc_14D40B538 = a;
    }
    a->vtable->Free(a, p);
}

struct MapLump
{
    u32 m_nSize;           // 0x00
    u8 pad04[0x0c];        // 0x04
    void* m_pOwned;        // 0x10
    void* m_pData;         // 0x18
    u8 pad20[0x0d];        // 0x20
    bool m_bPersistent;    // 0x2d
    u8 pad2e[0x112];       // 0x2e

    FORCEINLINE ~MapLump()
    {
        FreeMem(m_pOwned);
    }
};
static_assert(sizeof(MapLump) == 0x140, "MapLump size");

static FORCEINLINE int LoadLumpArray(int lumpId, void** outPtr, size_t elemSize, size_t align, const char* name)
{
    MapLump lump;
    MapLump_Load_14024C4A0(&lump, lumpId);
    *outPtr = nullptr;
    u32 size = lump.m_nSize;
    if (size == 0)
        return 0;

    if (size % elemSize != 0)
    {
        SysError_140464C60("%s lump has bad size %i\n", name, static_cast<int>(size));
        return 0;
    }

    u32 count = static_cast<u32>(size / elemSize);
    if (lump.m_bPersistent)
    {
        *outPtr = lump.m_pData;
        return static_cast<int>(count);
    }

    Hunk_TagAlloc_140210860("%s [%s]", g_MapName_1666ED300, name);
    void* dst = (align >= 0x40) ? HunkAllocAligned(size, align) : HunkAlloc(size, align);
    memcpy_14119E100(dst, lump.m_pData, size);
    *outPtr = dst;
    return static_cast<int>(count);
}

struct DiskSubmodel
{
    byte header[0x20];
    u32 node, leaf, vertex, flags;
    u32 fields[4];
};

struct Submodel
{
    void* nodes;
    void* surfaceProperties;
    void* leafData;
    void* vertices;
    void* masks;
    void* surfaceNames;
    u32 flags, reserved;
    u32 fields[4];
};
static_assert(sizeof(DiskSubmodel) == 64 && sizeof(Submodel) == 72, "BSP submodel layout");

// Each submodel points into the shared collision arrays.
static DECOMP_NOINLINE int LoadModels_140222C50(int lumpId, Submodel** output, const char* name, CollisionData* data)
{
    MapLump lump;
    MapLump_Load_14024C4A0(&lump, lumpId);
    *output = nullptr;
    const u32 size = lump.m_nSize;
    if (!size)
        return 0;
    if (size % sizeof(DiskSubmodel))
    {
        SysError_140464C60("%s lump has bad size %i\n", name, static_cast<int>(size));
        return 0;
    }
    const auto* models = static_cast<const DiskSubmodel*>(lump.m_pData);
    const u32 count = size / sizeof(DiskSubmodel);
    Hunk_TagAlloc_140210860("%s [%s]", g_MapName_1666ED300, name);
    *output = static_cast<Submodel*>(HunkAlloc(sizeof(Submodel) * count, alignof(Submodel)));
    for (u32 i = 0; i < count; ++i)
    {
        const auto& src = models[i];
        auto& dst = (*output)[i];
        dst.nodes = static_cast<byte*>(data->m_pBvhNodes) + size_t(src.node) * 64;
        dst.surfaceProperties = data->m_pSurfProps;
        dst.leafData = static_cast<u32*>(data->m_pBvhLeafData) + src.leaf;
        dst.vertices = (src.flags & 1)
            ? static_cast<byte*>(data->m_pPackedVertices) + size_t(src.vertex) * 6
            : static_cast<byte*>(data->m_pVertices) + size_t(src.vertex) * 12;
        dst.masks = data->m_pContentsMasks;
        dst.surfaceNames = data->m_pSurfNames;
        dst.flags = src.flags;
        dst.reserved = 0;
        dst.fields[0] = src.fields[0];
        dst.fields[1] = src.fields[1];
        dst.fields[2] = src.fields[2];
        dst.fields[3] = src.fields[3];
    }
    return static_cast<int>(count);
}

// @decomp va=0x14020f2f0 symbol=Mod_LoadCollisionData_14020F2F0 status=cleaned name=Mod_LoadCollisionData subsys=engine_core
extern "C" DECOMP_NOINLINE bool Mod_LoadCollisionData_14020F2F0(const char* name, CollisionData* data)
{
    strncpy_1411BD6D0(data->m_szName, name, 0x60);
    data->m_szName[0x5f] = '\0';
    _WriteBarrier();

    int ver = g_BspVersion_1666EC6C4;
    data->m_nBspVersion = ver;
    if (ver < 0x2c)
        SysError_140464C60("BSP Version is too old.  Please recompile the map.");

    data->m_nNumVertices = LoadLumpArray(3, &data->m_pVertices, 12, 4, "Map vertexes");
    data->m_nNumPackedVertices = LoadLumpArray(0x14, &data->m_pPackedVertices, 6, 2, "Packed vertices");
    data->m_nNumContentsMasks = LoadLumpSimple_140222AF0(0x10, &data->m_pContentsMasks, "Contents masks");
    data->m_nNumSurfProps = LoadLumpArray(0x11, &data->m_pSurfProps, 8, 8, "Surface properties");
    data->m_nNumSurfNames = LoadLumpArray(0x0f, &data->m_pSurfNames, 1, 1, "Surface names");
    data->m_nNumBvhNodes = LoadLumpArray(0x12, &data->m_pBvhNodes, 0x40, 0x40, "Collision BVH nodes");
    data->m_nNumBvhLeafData = LoadLumpSimple_140222AF0(0x13, &data->m_pBvhLeafData, "Collision BVH leaf data");
    data->m_nNumModels = LoadModels_140222C50(0x0e, &data->m_Models, "Submodels", data);

    {
        MapLump lump;
        MapLump_Load_14024C4A0(&lump, 0x7b);
        // The collision header is required by all supported map versions.
        assert(lump.m_pData && lump.m_nSize >= (g_BspVersion_1666EC6C4 < 0x2e ? 32u : 36u));
        const int* hdr = static_cast<const int*>(lump.m_pData);
        data->m_nC8 = (g_BspVersion_1666EC6C4 < 0x2e) ? hdr[7] : hdr[8];
        _WriteBarrier();
    }

    data->m_nCC = -1;
    BuildCollision_14020FF40(data);

    size_t modelBytes = static_cast<size_t>(static_cast<s64>(data->m_nNumModels)) * 8;
    data->m_pModelData = HunkAllocZeroed(modelBytes, 0x10);
    return true;
}
