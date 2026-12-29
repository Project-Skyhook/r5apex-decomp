// Loads map lump 35 records from the active BSP file handle into the global record vector.
#include <cstring>
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Record { int id, flags, offset, size; };
struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

static VectorAllocator* g_pMemAlloc_14D40B538;
extern "C" VectorAllocator* CreateGlobalMemAlloc();

static FORCEINLINE VectorAllocator* VectorAllocatorInstance()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc();
    return g_pMemAlloc_14D40B538;
}

template <size_t ElemSize>
struct TailStorage
{
    Record* m_pMemory;           // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = m_nAllocationCount + num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (Record*)VectorAllocatorInstance()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (Record*)VectorAllocatorInstance()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct TailVector
{
    TailStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                                      // +0x18

    FORCEINLINE void ReserveTail(s32 elem, s32 num)
    {
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity(_mm_cvtsi128_si64(_mm_cvtsi64_si128(need)));
    }

};

struct MapLump
{
    int fileOffset, size, version, reserved;
};
struct BaseFileSystem
{
    struct Methods
    {
        void* reserved[4];
        void (*Seek)(BaseFileSystem*, void*, ptrdiff_t, int);
    }* methods;
};
struct FileSystem
{
    struct Methods
    {
        void* reserved[60];
        void (*Read)(FileSystem*, void*, size_t, size_t, void*);
    }* methods;
    BaseFileSystem base;
};
extern "C" unsigned g_LastMapLump_1666EC6CC;
extern "C" MapLump g_MapLumps_1666EC6D0[];
extern "C" char g_MapPath_1666ED300[];
extern "C" char g_LoadedMap_1666ED030[260];
extern "C" void* g_MapFile_14B37CA58;
extern "C" FileSystem* g_FileSystem_14171A598;
extern "C" void HostError_140295820(const char*, ...);
extern "C" char* Copy_1411BD6D0(char*, const char*, size_t);
static TailVector<16> g_Records_160697CA8;
}

// @decomp va=0x140252cc0 symbol=LoadMapRecords_140252CC0 status=cleaned name=Mod_LoadMapRecords subsys=engine_core
extern "C" void LoadMapRecords_140252CC0()
{
    MapLump* lump = g_LastMapLump_1666EC6CC >= 35 ? &g_MapLumps_1666EC6D0[35] : nullptr;
    auto& records = g_Records_160697CA8;
    records.m_Size = 0;
    Copy_1411BD6D0(g_LoadedMap_1666ED030, g_MapPath_1666ED300, 260);
    g_LoadedMap_1666ED030[259] = 0;
    if (!lump->size)
        return;
    void* file = g_MapFile_14B37CA58;
    if (!file)
        HostError_140295820("Can't load map from invalid handle!!!");
    g_FileSystem_14171A598->base.methods->Seek(&g_FileSystem_14171A598->base, file, lump->fileOffset, 0);
    int count;
    g_FileSystem_14171A598->methods->Read(g_FileSystem_14171A598, &count, 4, 4, file);
    // The map format is expected to supply one game lump entry here.
    Record temp[1];
    size_t bytes = count * sizeof(Record);
    g_FileSystem_14171A598->methods->Read(g_FileSystem_14171A598, temp, bytes, bytes, file);
    for (int i = 0; i < count; ++i)
    {
        int index = records.m_Size;
        records.ReserveTail(index, 1);
        Record* data = records.m_Memory.m_pMemory;
        ++records.m_Size;
        data[index] = temp[i];
    }
}
