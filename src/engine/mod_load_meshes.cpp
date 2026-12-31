// @decomp-ltcg
// Engine core: loads BSP material sort and mesh lumps into world render buffers.
#include "tier0/pointer_bits.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct IMemAlloc
{
    virtual void v0() = 0;
    virtual void* AllocImpl(size_t size) = 0;
    virtual void v2() = 0;
    virtual void* ReallocImpl(void* ptr, size_t size) = 0;
    virtual void v4() = 0;
    virtual void FreeImpl(void* ptr) = 0;
};

struct IMaterialVtbl
{
    void* pad00[0x60 / 8];
    void (*IncrementReferenceCount)(void*); // +0x60
    void* pad68[0x40 / 8];
    bool (*IsTranslucent)(void*);           // +0xa8
    void* padB0[0x18 / 8];
    bool (*IsAlphaTested)(void*);           // +0xc8
    void* padD0[0x28 / 8];
    bool (*NeedsFlagB)(void*);              // +0xf8
    void* pad100[0x88 / 8];
    bool (*NeedsFlagA)(void*);              // +0x188
    void* pad190[0x108 / 8];
    void (*Refresh)(void*);                 // +0x298
};

struct IMaterial
{
    IMaterialVtbl* vtbl;
};

struct IMaterialSystemVtbl
{
    void* pad00[0x338 / 8];
    IMaterial* (*FindMaterial)(void*, const char*, u8, u32, bool, const char*); // +0x338
};

struct IMaterialSystem
{
    IMaterialSystemVtbl* vtbl;
};

struct EngineVGuiVtbl
{
    void* pad00[0x58 / 8];
    void (*Flush)(void*, int, int); // +0x58
};

struct EngineVGui
{
    EngineVGuiVtbl* vtbl;
};

struct LumpAllocator
{
    void* (*Allocate)(LumpAllocator*, size_t, size_t);
};

struct LumpAllocation
{
    void* data;
    size_t size;
    size_t alignment;
};

struct SortLumpEntry
{
    u16 texDataIdx;
    u16 lightmapPageIdx;
    u16 pad04;
    u16 vertexOffset;
    u32 indexStart;
};
static_assert(sizeof(SortLumpEntry) == 0x0c, "SortLumpEntry size");

struct MeshLumpEntry
{
    u32 triStart;
    u16 triCount;
    u16 field06;
    u16 field08;
    byte pad0A;
    u8 field0B;
    byte pad0C[0x0a];
    u16 sortIdx;
    u32 flags;
};
static_assert(sizeof(MeshLumpEntry) == 0x1c, "MeshLumpEntry size");

struct MaterialSort
{
    IMaterial* material;
    u16 lightmapHeaderIdx;
    u16 field0A;
    u32 indexStart;
    u32 vertexOffset;
    u32 alphaType;
    u32 flags;
    u32 sortKey;
};
static_assert(sizeof(MaterialSort) == 0x20, "MaterialSort size");

struct WorldMesh
{
    u32 flags;
    u32 triStart;
    u16 triCount;
    u16 field0A;
    u16 field0C;
    u16 sortIdx;
    IMaterial* material;
};
static_assert(sizeof(WorldMesh) == 0x18, "WorldMesh size");

struct WorldRenderData
{
    byte pad00[0x60];
    u32* texDataStringTable;
    const char* texDataStringData;
    byte pad70[0x04];
    s32 meshCount;
    WorldMesh* meshes;
    byte pad80[0x20];
    u16* meshIndexData;
    u64* meshBitsetA;
    u64* meshBitsetB;
    MaterialSort* materialSorts;
    s32 materialSortCount;
};

struct SortRecord
{
    u32 key;
    u16 lightmapHeaderIdx;
    u16 field06;
};
static_assert(sizeof(SortRecord) == 0x08, "SortRecord size");

struct SortLess
{
    u16 unused;
};

extern "C" IMemAlloc* g_Allocator_14D40B538;
extern "C" IMemAlloc* g_AllocatorInstance_16A27E000;
extern "C" volatile long g_AllocatorLock_16721507C;
extern "C" bool g_TimerSet_1696CC5B9;
extern "C" byte g_AllocatorStorage_167F4D240[];
extern "C" IMemAlloc* CreateAllocator_140462930();
extern "C" IMemAlloc* ConstructAllocator_140461980(void*);
extern "C" unsigned (*g_TimeBeginPeriod_141296DE0)(unsigned);
extern "C" void (*g_Sleep_1412968F8)(unsigned);

extern "C" u32 g_AllocationCount_16705B9E8;
extern "C" LumpAllocation g_Allocations_167043860[];
extern "C" char g_MapName_1666ED300[];
extern "C" WorldRenderData* g_LoadMapRenderData_14B37CA50;
extern "C" EngineVGui g_EngineVGui_141741310;
extern "C" IMaterialSystem* g_MaterialSystem_14D40B378;
extern "C" LumpAllocator g_LumpAllocator_14171C180;

extern "C" void Host_Error_14022FAB0(const char*, ...);
extern "C" char* FormatTemp_140210860(const char*, ...);
extern "C" void* AllocateLumpMemory_14024CBD0(int, int);
extern "C" char* CopyName_1411BD6D0(char*, const char*, size_t);
extern "C" void FixSlashes_1411C2BB4(char*);
extern "C" void* CopyMem_14119E100(void*, const void*, size_t);
extern "C" void SortRecords_14026AE40(SortRecord*, SortRecord*, ptrdiff_t, u8);

struct MapLoadHelper
{
    s32 size, fileOffset, version;
    void* ownedBuffer;
    const void* data;
    void* reserved;
    s32 readSize;
    bool loaded, external, externalValid;
    s32 index;
    byte reserved38[0x108];

    FORCEINLINE ~MapLoadHelper()
    {
        if (ownedBuffer)
        {
            IMemAlloc* allocator = g_Allocator_14D40B538;
            if (!allocator)
            {
                if (_InterlockedCompareExchange(&g_AllocatorLock_16721507C, 1, 0) != 0)
                {
                    allocator = g_AllocatorInstance_16A27E000;
                    while (!allocator)
                    {
                        if (!g_TimerSet_1696CC5B9)
                        {
                            g_TimerSet_1696CC5B9 = true;
                            g_TimeBeginPeriod_141296DE0(1);
                        }
                        g_Sleep_1412968F8(0);
                        allocator = g_AllocatorInstance_16A27E000;
                    }
                }
                else
                {
                    allocator = ConstructAllocator_140461980(g_AllocatorStorage_167F4D240);
                    g_AllocatorInstance_16A27E000 = allocator;
                }
                g_Allocator_14D40B538 = allocator;
            }
            allocator->FreeImpl(ownedBuffer);
        }
    }
};
static_assert(sizeof(MapLoadHelper) == 0x140, "MapLoadHelper size");

extern "C" MapLoadHelper* InitMapLoadHelper_14024C4A0(MapLoadHelper*, int);

static FORCEINLINE void* AllocTrackedLump(size_t bytes)
{
    u32 idx = g_AllocationCount_16705B9E8++;
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    void* ptr = g_Allocator_14D40B538->AllocImpl(bytes);
    auto& rec = g_Allocations_167043860[idx];
    rec.size = bytes;
    rec.alignment = 16;
    rec.data = ptr;
    return ptr;
}

static FORCEINLINE void* AllocTrackedZeroedLump(size_t bytes)
{
    u32 idx = g_AllocationCount_16705B9E8++;
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    void* ptr = g_Allocator_14D40B538->AllocImpl(bytes);
    memset(ptr, 0, bytes);
    auto& rec = g_Allocations_167043860[idx];
    rec.size = bytes;
    rec.alignment = 16;
    rec.data = ptr;
    return ptr;
}
}

// @decomp va=0x14024cc80 symbol=Mod_LoadMeshesAndMaterialSorts_14024CC80 status=cleaned name=Mod_LoadMeshesAndMaterialSorts subsys=engine_core
extern "C" DECOMP_NOINLINE void Mod_LoadMeshesAndMaterialSorts_14024CC80(u16 less, SortRecord** outRecords)
{
    MapLoadHelper sortLump;
    InitMapLoadHelper_14024C4A0(PointerOps::ThroughSimd(&sortLump), 0x52);

    MapLoadHelper meshLump;
    InitMapLoadHelper_14024C4A0(PointerOps::ThroughSimd(&meshLump), _mm_cvtsi128_si32(_mm_cvtsi32_si128(0x50)));

    size_t sortCount = static_cast<size_t>(sortLump.size) / sizeof(SortLumpEntry);
    if (static_cast<size_t>(sortLump.size) % sizeof(SortLumpEntry) != 0)
        Host_Error_14022FAB0("Mod_LoadMeshesAndMaterialSorts: funny sort lump size in %s", g_MapName_1666ED300);

    size_t meshCount = static_cast<size_t>(meshLump.size) / sizeof(MeshLumpEntry);
    if (static_cast<size_t>(meshLump.size) % sizeof(MeshLumpEntry) != 0)
        Host_Error_14022FAB0("Mod_LoadMeshesAndMaterialSorts: funny mesh lump size in %s", g_MapName_1666ED300);

    FormatTemp_140210860("%s [%s]", g_MapName_1666ED300, "mesh");
    MaterialSort* sorts = static_cast<MaterialSort*>(
        AllocateLumpMemory_14024CBD0(static_cast<int>(sortCount * sizeof(MaterialSort) + 8), 8));

    WorldRenderData* world = g_LoadMapRenderData_14B37CA50;
    world->materialSorts = sorts;
    world->materialSortCount = static_cast<s32>(sortCount);

    char path[0x400];
    s64 pos = static_cast<s64>(strlen(g_MapName_1666ED300)) - 1;
    for (;;)
    {
        if (pos <= 0)
        {
            CopyName_1411BD6D0(path, g_MapName_1666ED300, sizeof(path));
            path[sizeof(path) - 1] = '\0';
            break;
        }
        u8 ch = static_cast<u8>(g_MapName_1666ED300[pos]);
        if (ch == '.' || ch == '/' || ch == '\\')
        {
            if (pos > 0 && ch != '\\' && ch != '/' && pos < static_cast<s64>(sizeof(path)))
            {
                s64 n = (pos < static_cast<s64>(sizeof(path) - 1)) ? pos : static_cast<s64>(sizeof(path) - 1);
                CopyMem_14119E100(path, g_MapName_1666ED300, static_cast<size_t>(n));
                path[n] = '\0';
                break;
            }
            CopyName_1411BD6D0(path, g_MapName_1666ED300, sizeof(path));
            path[sizeof(path) - 1] = '\0';
            break;
        }
        --pos;
    }

    FixSlashes_1411C2BB4(path);
    path[strlen(path)] = '/';

    u64 matBits[0x80];
    memset(matBits, 0, static_cast<size_t>((static_cast<s32>(sortCount) + 63) >> 6) * sizeof(u64));

    const SortLumpEntry* sortSrc = static_cast<const SortLumpEntry*>(sortLump.data);
    for (s32 i = 0; i < static_cast<s32>(sortCount); ++i)
    {
        const char* matName = world->texDataStringData + world->texDataStringTable[sortSrc[i].texDataIdx];
        g_EngineVGui_141741310.vtbl->Flush(&g_EngineVGui_141741310, -1, 0);
        IMaterial* mat = g_MaterialSystem_14D40B378->vtbl->FindMaterial(g_MaterialSystem_14D40B378, matName, 7, 2, true, nullptr);
        if (mat)
        {
            mat->vtbl->IncrementReferenceCount(mat);
            mat->vtbl->Refresh(mat);
        }

        MaterialSort& dst = sorts[i];
        dst.material = mat;
        dst.lightmapHeaderIdx = sortSrc[i].lightmapPageIdx;
        dst.field0A = 0xffff;
        dst.indexStart = sortSrc[i].indexStart;
        dst.vertexOffset = sortSrc[i].vertexOffset;
        dst.alphaType = 4;

        u32 f0 = mat->vtbl->NeedsFlagA(mat) ? 1u : 0u;
        u32 f1 = sorts[i].material->vtbl->IsAlphaTested(sorts[i].material) ? 4u : 0u;
        u32 flags = f1 | f0;
        u32 f2 = sorts[i].material->vtbl->IsTranslucent(sorts[i].material) ? 2u : 0u;
        dst.sortKey = 0xffffffffu;
        dst.flags = flags | f2;

        if (sorts[i].material->vtbl->NeedsFlagB(sorts[i].material))
            matBits[static_cast<u32>(i) >> 6] |= (1ull << (static_cast<u32>(i) & 0x3f));
    }

    FormatTemp_140210860("%s [%s]", g_MapName_1666ED300, "mesh");
    WorldMesh* meshes = static_cast<WorldMesh*>(
        AllocateLumpMemory_14024CBD0(static_cast<int>(meshCount * sizeof(WorldMesh) + 8), 8));

    size_t idxBytes = static_cast<size_t>(static_cast<s32>(meshCount)) * sizeof(u16);
    u16* idxData = static_cast<u16*>(AllocTrackedLump(idxBytes));
    memset(idxData, 0xffff, idxBytes);

    u32 slotA = g_AllocationCount_16705B9E8;
    size_t bitBytes = static_cast<size_t>((static_cast<s32>(meshCount) + 63) >> 6) * sizeof(u64);
    g_AllocationCount_16705B9E8 = slotA + 1;
    world->meshIndexData = idxData;
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    u64* bitsA = static_cast<u64*>(g_Allocator_14D40B538->AllocImpl(bitBytes));
    memset(bitsA, 0, bitBytes);
    g_Allocations_167043860[slotA].size = bitBytes;
    g_Allocations_167043860[slotA].alignment = 16;
    g_Allocations_167043860[slotA].data = bitsA;

    u32 slotB = g_AllocationCount_16705B9E8;
    world->meshBitsetA = bitsA;
    g_AllocationCount_16705B9E8 = slotB + 1;
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    u64* bitsB = static_cast<u64*>(g_Allocator_14D40B538->AllocImpl(bitBytes));
    memset(bitsB, 0, bitBytes);
    g_Allocations_167043860[slotB].size = bitBytes;
    g_Allocations_167043860[slotB].alignment = 16;
    g_Allocations_167043860[slotB].data = bitsB;
    world->meshBitsetB = bitsB;

    world->meshes = meshes;
    world->meshCount = static_cast<s32>(meshCount);

    SortRecord* recs = static_cast<SortRecord*>(
        g_LumpAllocator_14171C180.Allocate(&g_LumpAllocator_14171C180, static_cast<size_t>(static_cast<s32>(meshCount) + 1) * sizeof(SortRecord), 4));
    *outRecords = recs;
    SortRecord* cur = recs;

    const MeshLumpEntry* meshSrc = static_cast<const MeshLumpEntry*>(meshLump.data);
    for (s32 i = 0; i < static_cast<s32>(meshCount); ++i)
    {
        const MeshLumpEntry& src = meshSrc[i];
        WorldMesh& dst = meshes[i];
        MaterialSort& sort = sorts[src.sortIdx];
        dst.flags = 0;
        dst.triStart = src.triStart;
        dst.field0A = src.field06;
        dst.triCount = (src.triCount + 1) & 0xfffeu;
        dst.field0C = src.field08;
        dst.sortIdx = src.sortIdx;

        dst.material = sort.material;

        if (src.flags & (1u << 10))
            dst.flags |= 1u;
        if (src.flags & (1u << 3))
            dst.flags |= 0x10u;
        if (src.flags & (1u << 9))
            dst.flags |= 2u;

        u32 sortIdx = src.sortIdx;
        if (matBits[sortIdx >> 6] & (1ull << (sortIdx & 0x3f)))
        {
            u64* b = world->meshBitsetB;
            u32 idx = static_cast<u32>(i);
            b[idx >> 6] |= (1ull << (idx & 0x3f));
        }

        if (src.flags & (1u << 20))
            dst.flags |= 0x40u;
        if (src.flags & (1u << 21))
            dst.flags |= 0x20u;
        if (!(dst.flags & 0x60u))
            dst.flags |= 0x40u;

        u32 alphaType = sort.alphaType;
        if (alphaType == 4)
        {
            u32 f = dst.flags;
            alphaType = (f ^ ((~f >> 1) & 1u)) & 3u;
            sort.alphaType = alphaType;
            sort.sortKey = ((alphaType | (sort.flags << 4)) << 24) | sort.indexStart;
        }

        if (cur)
        {
            cur->key = (sort.indexStart + src.field08 + src.field06) | (alphaType << 28);
            cur->field06 = (src.field0B < 0x40) ? src.field0B : 0xffffu;
            cur->lightmapHeaderIdx = world->materialSorts[src.sortIdx].lightmapHeaderIdx;
            ++cur;
        }
    }

    SortRecords_14026AE40(recs, cur, cur - recs, static_cast<u8>(less));
    cur->key = 0xffffffffu;
    *reinterpret_cast<u32*>(&cur->lightmapHeaderIdx) = 0xfffffffeu;
}
