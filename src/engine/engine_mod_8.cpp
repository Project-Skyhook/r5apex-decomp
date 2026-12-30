// Consolidated Source Engine decompilation unit.
#include <cstring>
#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>
#include <windows.h>
#include <stdlib.h>
#include <malloc.h>
#include "tier1/utl_tree_clear.h"

// --- Merged from zqec_map28.cpp ---
namespace src_m0 {
// Loads map lump 35 records from the active BSP file handle into the global record vector.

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
} // namespace src_m0

// --- Merged from zqec_material.cpp ---
namespace src_m1 {
// Engine client: dispatches material system commands for the active material.

namespace
{
struct Material
{
    virtual const char *GetName() = 0;
};

struct MaterialSystem
{
    struct Methods
    {
        void *pad[92];
        void (*command92)(MaterialSystem *, const char *, bool);
        void *pad2[7];
        void (*command100)(MaterialSystem *, const char *);
    } *methods;
};
}

extern "C" Material *FindMaterial_14020B4A0();
extern "C" MaterialSystem *g_MaterialSystem_14D40B378;

// @decomp va=0x14020b400 symbol=MaterialCommand_14020B400 status=cleaned name=MaterialCommand_20B400 subsys=engine_core
extern "C" NOINLINE void MaterialCommand_14020B400()
{
    Material *material = FindMaterial_14020B4A0();
    if (material)
        g_MaterialSystem_14D40B378->methods->command100(g_MaterialSystem_14D40B378, material->GetName());
}

// @decomp va=0x14020b450 symbol=MaterialCommand_14020B450 status=cleaned name=MaterialCommand_20B450 subsys=engine_core
extern "C" NOINLINE void MaterialCommand_14020B450()
{
    Material *material = FindMaterial_14020B4A0();
    if (material)
        g_MaterialSystem_14D40B378->methods->command92(g_MaterialSystem_14D40B378, material->GetName(), true);
}
} // namespace src_m1

// --- Merged from zqec_mats34.cpp ---
namespace src_m2 {
// Queries model material pointers filtered by skin, bodygroup, and optional LOD level.

namespace
{
struct Material;
struct Mesh
{
    int material;
    byte pad[88];
};
struct Model
{
    byte pad[76];
    int count, offset;
    byte rest[52];
};
struct Part
{
    int name, count, base, offset;
};
struct Header
{
    byte pad[224];
    int skinCount, families, skins, partCount, parts;
    FORCEINLINE Part* GetPart(int index)
    {
        if (index >= partCount || index < 0)
            index = 0;
        return reinterpret_cast<Part*>(reinterpret_cast<byte*>(this) + parts) + index;
    }
};
struct Group
{
    int count;
    byte pad[12];
};
struct Level
{
    Group* groups;
    byte pad[8];
};
struct Detail
{
    void* pad;
    Level* levels;
};
struct Materials
{
    Material** list;
};
struct Models
{
    struct Methods
    {
        void* pad[13];
        Header* (*Get)(Models*, u16, bool);
        void* pad2[4];
        Detail* (*GetDetail)(Models*, u16);
        void* reserve;
        Materials* (*GetMaterials)(Models*, u16);
    }* methods;
};
extern "C" Models* g_Models_14D40B328;
}

// @decomp va=0x140457440 symbol=GetMaterials_140457440 status=cleaned name=Model_GetMaterials subsys=engine_core
extern "C" int GetMaterials_140457440(void*, u16 handle, int skin, int body, int lod, int limit, Material** out)
{
    int count = 0;
    Materials* materials = g_Models_14D40B328->methods->GetMaterials(g_Models_14D40B328, handle);
    if (!materials)
        return 0;
    Level* level = nullptr;
    if (lod >= 0)
    {
        Detail* detail = g_Models_14D40B328->methods->GetDetail(g_Models_14D40B328, handle);
        if (!detail)
            return 0;
        level = &detail->levels[lod];
    }
    Header* header = g_Models_14D40B328->methods->Get(g_Models_14D40B328, handle, false);
    Material** list = materials->list;
    if (skin >= header->families || skin < 0)
        skin = 0;
    short* table = reinterpret_cast<short*>(reinterpret_cast<byte*>(header) + header->skins) + skin * header->skinCount;
    for (int i = 0; i < header->partCount; ++i)
    {
        Part* part = header->GetPart(i);
        int index = (body / part->base) % part->count;
        Model* model = reinterpret_cast<Model*>(reinterpret_cast<byte*>(part) + part->offset) + index;
        for (int j = 0; j < model->count; ++j)
        {
            if (lod >= 0 && level->groups[j].count <= 0)
                continue;
            Mesh* mesh = reinterpret_cast<Mesh*>(reinterpret_cast<byte*>(model) + model->offset) + j;
            Material* material = list[table[mesh->material]];
            int n = 0;
            for (; n < count; ++n)
                if (out[n] == material)
                    break;
            if (n < count)
                continue;
            out[count++] = material;
            if (count >= limit)
                return count;
        }
    }
    return count;
}
} // namespace src_m2

// --- Merged from zqec_md45.cpp ---
namespace src_m3 {
#define F(x,y,z) ((z) ^ ((x) & ((y) ^ (z))))
#define G(x,y,z) ((y) ^ ((z) & ((x) ^ (y))))
#define H(x,y,z) ((x) ^ (y) ^ (z))
#define I(x,y,z) ((y) ^ ((x) | ~(z)))
#define STEP(f,a,b,c,d,x,t,s) a += f(b,c,d) + x + t; a = ((a << (s)) | (a >> (32 - (s)))) + b

// @decomp va=0x14046e150 symbol=MD5Transform_14046E150 status=cleaned name=MD5Transform subsys=engine_core
extern "C" void MD5Transform_14046E150(u32* state, const u32* block)
{
    u32 a = state[0], b = state[1], c = state[2], d = state[3];

    STEP(F, a, b, c, d, block[0], 0xd76aa478u, 7);
    STEP(F, d, a, b, c, block[1], 0xe8c7b756u, 12);
    STEP(F, c, d, a, b, block[2], 0x242070dbu, 17);
    STEP(F, b, c, d, a, block[3], 0xc1bdceeeu, 22);
    STEP(F, a, b, c, d, block[4], 0xf57c0fafu, 7);
    STEP(F, d, a, b, c, block[5], 0x4787c62au, 12);
    STEP(F, c, d, a, b, block[6], 0xa8304613u, 17);
    STEP(F, b, c, d, a, block[7], 0xfd469501u, 22);
    STEP(F, a, b, c, d, block[8], 0x698098d8u, 7);
    STEP(F, d, a, b, c, block[9], 0x8b44f7afu, 12);
    STEP(F, c, d, a, b, block[10], 0xffff5bb1u, 17);
    STEP(F, b, c, d, a, block[11], 0x895cd7beu, 22);
    STEP(F, a, b, c, d, block[12], 0x6b901122u, 7);
    STEP(F, d, a, b, c, block[13], 0xfd987193u, 12);
    STEP(F, c, d, a, b, block[14], 0xa679438eu, 17);
    STEP(F, b, c, d, a, block[15], 0x49b40821u, 22);

    STEP(G, a, b, c, d, block[1], 0xf61e2562u, 5);
    STEP(G, d, a, b, c, block[6], 0xc040b340u, 9);
    STEP(G, c, d, a, b, block[11], 0x265e5a51u, 14);
    STEP(G, b, c, d, a, block[0], 0xe9b6c7aau, 20);
    STEP(G, a, b, c, d, block[5], 0xd62f105du, 5);
    STEP(G, d, a, b, c, block[10], 0x02441453u, 9);
    STEP(G, c, d, a, b, block[15], 0xd8a1e681u, 14);
    STEP(G, b, c, d, a, block[4], 0xe7d3fbc8u, 20);
    STEP(G, a, b, c, d, block[9], 0x21e1cde6u, 5);
    STEP(G, d, a, b, c, block[14], 0xc33707d6u, 9);
    STEP(G, c, d, a, b, block[3], 0xf4d50d87u, 14);
    STEP(G, b, c, d, a, block[8], 0x455a14edu, 20);
    STEP(G, a, b, c, d, block[13], 0xa9e3e905u, 5);
    STEP(G, d, a, b, c, block[2], 0xfcefa3f8u, 9);
    STEP(G, c, d, a, b, block[7], 0x676f02d9u, 14);
    STEP(G, b, c, d, a, block[12], 0x8d2a4c8au, 20);

    STEP(H, a, b, c, d, block[5], 0xfffa3942u, 4);
    STEP(H, d, a, b, c, block[8], 0x8771f681u, 11);
    STEP(H, c, d, a, b, block[11], 0x6d9d6122u, 16);
    STEP(H, b, c, d, a, block[14], 0xfde5380cu, 23);
    STEP(H, a, b, c, d, block[1], 0xa4beea44u, 4);
    STEP(H, d, a, b, c, block[4], 0x4bdecfa9u, 11);
    STEP(H, c, d, a, b, block[7], 0xf6bb4b60u, 16);
    STEP(H, b, c, d, a, block[10], 0xbebfbc70u, 23);
    STEP(H, a, b, c, d, block[13], 0x289b7ec6u, 4);
    STEP(H, d, a, b, c, block[0], 0xeaa127fau, 11);
    STEP(H, c, d, a, b, block[3], 0xd4ef3085u, 16);
    STEP(H, b, c, d, a, block[6], 0x04881d05u, 23);
    STEP(H, a, b, c, d, block[9], 0xd9d4d039u, 4);
    STEP(H, d, a, b, c, block[12], 0xe6db99e5u, 11);
    STEP(H, c, d, a, b, block[15], 0x1fa27cf8u, 16);
    STEP(H, b, c, d, a, block[2], 0xc4ac5665u, 23);

    STEP(I, a, b, c, d, block[0], 0xf4292244u, 6);
    STEP(I, d, a, b, c, block[7], 0x432aff97u, 10);
    STEP(I, c, d, a, b, block[14], 0xab9423a7u, 15);
    STEP(I, b, c, d, a, block[5], 0xfc93a039u, 21);
    STEP(I, a, b, c, d, block[12], 0x655b59c3u, 6);
    STEP(I, d, a, b, c, block[3], 0x8f0ccc92u, 10);
    STEP(I, c, d, a, b, block[10], 0xffeff47du, 15);
    STEP(I, b, c, d, a, block[1], 0x85845dd1u, 21);
    STEP(I, a, b, c, d, block[8], 0x6fa87e4fu, 6);
    STEP(I, d, a, b, c, block[15], 0xfe2ce6e0u, 10);
    STEP(I, c, d, a, b, block[6], 0xa3014314u, 15);
    STEP(I, b, c, d, a, block[13], 0x4e0811a1u, 21);
    STEP(I, a, b, c, d, block[4], 0xf7537e82u, 6);
    STEP(I, d, a, b, c, block[11], 0xbd3af235u, 10);
    STEP(I, c, d, a, b, block[2], 0x2ad7d2bbu, 15);
    STEP(I, b, c, d, a, block[9], 0xeb86d391u, 21);

    state[0] += a;
    state[1] += b;
    state[2] += c;
    state[3] += d;
}

#undef STEP
#undef F
#undef G
#undef H
#undef I
} // namespace src_m3

// --- Merged from zqec_models35.cpp ---
namespace src_m4 {
// Reads model path entries from a buffer and loads each into the pool array with progress ticks.

namespace
{
struct Buffer
{
    char* data;
    s64 capacity, grow;
    s64 get, put;
    u8 error, flags;
    s64 limit, offset;
    bool (*overflow)(Buffer*, s64);
};
}

extern "C" bool CheckGet_14047E850(Buffer*, s64);
extern "C" s32 ParseSigned_1411ADE3C(const char*, char**, int);

static FORCEINLINE s64 PeekNumber(Buffer* b)
{
    s64 size = 128;
    if (b->get >= b->limit)
        return 0;
    if (b->get + size > b->limit)
        size = b->limit - b->get;
    if (!(b->error & 2))
    {
        CheckGet_14047E850(b, size);
        b->error &= ~2;
    }
    const s64 remaining = b->limit - b->get;
    return remaining >= size ? size : remaining;
}

template<class T, class R, R (*Parse)(const char*, char**, int)>
static FORCEINLINE bool ReadNumber(Buffer* b, T* out, char*& end)
{
    if (!PeekNumber(b))
    {
        *out = 0;
        return false;
    }
    u64 address;
    _addcarry_u64(0, b->get - b->offset, reinterpret_cast<u64>(b->data), &address);
    char* start = reinterpret_cast<char*>(address);
    end = start;
    *out = static_cast<T>(Parse(start, &end, 10));
    const s64 consumed = end - start;
    if (consumed == 0)
        return false;
    b->get += consumed;
    return true;
}

static FORCEINLINE bool CanRead(Buffer* b, ptrdiff_t size)
{
    if (b->error & 2)
        return false;
    if (b->limit < b->get + size)
    {
        b->error |= 2;
        return false;
    }
    if (b->get < b->offset || b->capacity < b->get - b->offset + size)
    {
        if (!b->overflow(b, size))
        {
            b->error |= 2;
            return false;
        }
    }
    return true;
}

static FORCEINLINE int ReadCount(Buffer* b, char*& end)
{
    if (!(b->flags & 1))
    {
        if (!CanRead(b, 4))
            return 0;
        int result = *reinterpret_cast<int*>(b->data + (b->get - b->offset));
        b->get += 4;
        return result;
    }
    int result;
    ReadNumber<s32, s32, ParseSigned_1411ADE3C>(b, &result, end);
    return result;
}

namespace
{
struct Pool { void* (*alloc)(Pool*, size_t, size_t); };
struct Progress
{
    struct Methods { void* pad[11]; void (*Tick)(Progress*, int, bool); }* methods;
};
struct Models
{
    struct Methods { void* pad[8]; void* (*Load)(Models*, const char*); }* methods;
};
}

extern "C" Pool g_Pool_14171C180;
extern "C" Progress g_Progress_141741310;
extern "C" Models g_Index_14173B210;

// @decomp va=0x14028ff40 symbol=ReadModels_14028FF40 status=cleaned name=Mod_ReadModels subsys=engine_core
extern "C" void** ReadModels_14028FF40(char* end, Buffer* b)
{
    int count = ReadCount(b, end);
    void** result = (void**)g_Pool_14171C180.alloc(&g_Pool_14171C180, count * sizeof(void*), 8);
    for (int i = 0; i < count; ++i)
    {
        if (!(i % 10))
            g_Progress_141741310.methods->Tick(&g_Progress_141741310, -1, false);
        char name[128];
        if (CanRead(b, sizeof(name)))
        {
            u64 address;
            _addcarry_u64(0, b->get - b->offset, reinterpret_cast<u64>(b->data), &address);
            memcpy(name, reinterpret_cast<char*>(address), 64);
            _mm_storeu_ps((float*)(name + 64), _mm_loadu_ps((const float*)(address + 64)));
            _mm_storeu_ps((float*)(name + 80), _mm_loadu_ps((const float*)(address + 80)));
            _mm_storeu_ps((float*)(name + 96), _mm_loadu_ps((const float*)(address + 96)));
            _mm_storeu_ps((float*)(name + 112), _mm_loadu_ps((const float*)(address + 112)));
            b->get += sizeof(name);
        }
        result[i] = g_Index_14173B210.methods->Load(&g_Index_14173B210, name);
    }
    return result;
}
} // namespace src_m4

// --- Merged from zqec_movie.cpp ---
namespace src_m5 {
// Engine movie playback: reads a CBik state value.

namespace
{
struct LockGuard
{
    CRITICAL_SECTION *lock;
    LockGuard(CRITICAL_SECTION *p) : lock(p) { EnterCriticalSection(lock); }
    ~LockGuard() { LeaveCriticalSection(lock); }
};

struct Movie
{
    byte pad[0xe4];
    int value;
    byte pad2[0xa8];
    CRITICAL_SECTION lock;
};

struct MovieEntry
{
    Movie *movie;
    u64 links;
};

struct MovieSystem
{
    void *vtable;
    MovieEntry *entries;
};
}

// @decomp va=0x1402b21b0 symbol=CBik_GetValue_1402B21B0 status=cleaned name=CBik::GetValue subsys=engine_core
extern "C" NOINLINE int CBik_GetValue_1402B21B0(MovieSystem *self, u16 index)
{
    if (index != 0xffff)
    {
        Movie *movie = self->entries[index].movie;
        LockGuard guard(&movie->lock);
        return movie->value;
    }
    return -1;
}
} // namespace src_m5

// --- Merged from zqec_names58.cpp ---
namespace src_m6 {
namespace
{
struct Buffer
{
    byte* data;
    s64 capacity, grow, get, put;
    byte error, flags;
    int tab;
    s64 maximum, offset;
    void (*read)();
    bool (*write)(Buffer*, int);
    unsigned state : 2;
};
struct FS
{
    struct Methods
    {
        void* pad[14];
        bool (*Read)(FS*, const char*, const char*, Buffer*, size_t, size_t, void*);
    }* methods;
};
struct Manager { void* pad; FS fs; };
struct Memory
{
    struct Methods
    {
        void* pad[5];
        void (*Free)(Memory*, void*);
    }* methods;
};
struct String
{
    char* data;
    s64 capacity, grow, length;
};
struct Message
{
    void* vtable;
    byte flags;
    char text[256];
    size_t length;
};
struct Node { int left, right, parent, color; String key; };
struct Tree
{
    bool (*less)(const String*, const String*);
    Node* nodes;
    s64 capacity, grow;
    int root;
};
extern "C"
{
extern Manager* g_Manager_14D40B390;
extern Memory* g_Memory_14D40B538;
void Read_1401F9930();
bool Write_14047F000(Buffer*, int);
Memory* Init_140462930();
s64 Next_14047E8C0(Buffer*, byte*, char*, s64);
void NormalizeCase_1411C1878(char*);
Message* StudioLog_CtorFormat(Message*, const char*, ...);
void Set_14047FA30(String*, const char*, size_t);
Node* Get_14026B570(Tree*, int);
void Insert_140269840(Tree*, String*);
}
template <class T> static FORCEINLINE void Free(T*& data)
{
    if (data)
    {
        if (!g_Memory_14D40B538)
            g_Memory_14D40B538 = Init_140462930();
        g_Memory_14D40B538->methods->Free(g_Memory_14D40B538, data);
    }
}
}

// @decomp va=0x14044d550 symbol=LoadNames_14044D550 status=cleaned name=sub_14044d550 subsys=engine_core
extern "C" DECOMP_NOINLINE void LoadNames_14044D550(Tree* self, const char* path)
{
    alignas(16) Buffer buffer;
    buffer.data = nullptr;
    buffer.capacity = 0;
    buffer.grow = 0;
    buffer.error = 0;
    buffer.flags = 1;
    buffer.get = 0;
    buffer.put = 0;
    buffer.tab = 0;
    buffer.offset = 0;
    buffer.maximum = 0;
    buffer.read = Read_1401F9930;
    buffer.write = Write_14047F000;
    buffer.state = 0;
    if (g_Manager_14D40B390->fs.methods->Read(&g_Manager_14D40B390->fs, path, "GAME", &buffer, 0, 0, nullptr))
    {
        byte breaks[256] = {};
        char name[260];
        while (Next_14047E8C0(&buffer, breaks, name, sizeof(name)) > 0)
        {
            NormalizeCase_1411C1878(name);
            for (char* ptr = name; *ptr; ++ptr)
                if (*ptr == '/' || *ptr == '\\')
                    *ptr = '/';
            String key;
            key.data = nullptr;
            key.capacity = 0;
            key.grow = 0;
            key.length = 0;
            if (*name == '"')
                Set_14047FA30(&key, name, strlen(name) + 1);
            else
            {
                Message message;
                const char* quoted = StudioLog_CtorFormat(&message, "\"%s\"", name)->text;
                Set_14047FA30(&key, quoted, quoted ? strlen(quoted) + 1 : 0);
            }
            int index = self->root;
            while (index != -1)
            {
                if (self->less(&key, &self->nodes[index].key))
                    index = Get_14026B570(self, index)->left;
                else if (self->less(&self->nodes[index].key, &key))
                    index = Get_14026B570(self, index)->right;
                else
                    break;
            }
            if (index == -1)
                Insert_140269840(self, &key);
            key.length = 0;
            if (key.grow >= 0)
                Free(key.data);
        }
    }
    if (buffer.grow >= 0)
        Free(buffer.data);
}
} // namespace src_m6

// --- Merged from zqec_net79.cpp ---
namespace src_m7 {
namespace
{
struct IPv6 { byte data[16]; };
struct Endpoint
{
    int type;
    IPv6 ip;
    u16 port;
    byte pad;
    bool flag;
};
struct Address
{
    u16 family, port;
    unsigned flow;
    IPv6 ip;
};
struct AddressInfo
{
    int flags, family, type, protocol;
    size_t length;
    char *name;
    Address *address;
    AddressInfo *next;
};
extern "C" {
int Format_14047CBE0(char*, int, const char*, ...);
char* CopyText_1411BD6D0(char*, const char*, size_t);
char* First_14119E744(char*, int);
char* Last_14119EA10(char*, int);
int Parse_1411ADD80(const char*);
__declspec(dllimport) int inet_pton(int, const char*, void*);
__declspec(dllimport) int getaddrinfo(const char*, const char*, const AddressInfo*, AddressInfo**);
__declspec(dllimport) void freeaddrinfo(AddressInfo*);
}
}

// @decomp va=0x140479bf0 symbol=ParseEndpoint_140479BF0 status=cleaned name=ParseEndpoint_140479BF0 subsys=engine_core
extern "C" DECOMP_NOINLINE bool ParseEndpoint_140479BF0(Endpoint* out, const char* text, bool resolve)
{
    memset(&out->ip, 0, sizeof(out->ip));
    out->port = 0;
    out->flag = false;
    out->type = 2;
    if (!text) return false;
    unsigned port = 0;
    char buffer[128];
    CopyText_1411BD6D0(buffer, text, sizeof(buffer));
    buffer[127] = 0;
    char* host = buffer;
    char* suffix = buffer;
    if (*host == '[')
    {
        ++host;
        suffix = First_14119E744(host, ']');
        if (suffix) *suffix++ = 0;
    }
    if (suffix)
    {
        char* colon = Last_14119EA10(suffix, ':');
        if (colon && First_14119E744(suffix, ':') == colon)
        {
            *colon = 0;
            port = Parse_1411ADD80(colon + 1);
        }
    }
    out->port = _rotl16(u16(port), 8);
    bool success = false;
    char* p = host;
    if (First_14119E744(host, ':'))
    {
        for (; *p; ++p)
            if (!((*p >= '0' && *p <= ':') || (*p >= 'A' && *p <= 'F') || (*p >= 'a' && *p <= 'f') || *p == '.'))
                break;
        if (!*p)
        {
            if (inet_pton(23, host, &out->ip) <= 0)
                goto lookup;
            goto found;
        }
    }
    {
        char* p = host;
        for (; *p; ++p)
            if (!((*p >= '0' && *p <= '9') || *p == '.'))
                break;
        if (!*p)
        {
            char mapped[128];
            Format_14047CBE0(mapped, 128, "::FFFF:%s", host);
            if (inet_pton(23, mapped, &out->ip) > 0)
                goto found;
        }
    }
lookup:
    if (resolve)
    {
        {
            AddressInfo* result = nullptr;
            AddressInfo hints = {};
            hints.family = 23;
            hints.flags = 0x900;
            if (getaddrinfo(host, nullptr, &hints, &result))
            {
                freeaddrinfo(result);
                return false;
            }
            out->ip = result->address->ip;
            freeaddrinfo(result);
        }
    found:
        success = true;
    }
    return success;
}
} // namespace src_m7

// --- Merged from zqec_node16.cpp ---
namespace src_m8 {
// Allocate a node in the engine index tree.

namespace
{
using Index = unsigned short;
struct Node
{
    Index left, right, parent, tag;
    int value[2];
};
struct Iterator
{
    Index index;
    Iterator(Index i) : index(i) {}
};
struct Tree
{
    void* compare;
    Node* memory;
    long long capacity;
    long long growSize;
    Index root, count, firstFree;
    Iterator last;
    Node* elements;

    bool Valid(const Iterator& it) const { return it.index < (Index)capacity; }
    Iterator Next(const Iterator& it) const
    {
        Index next = it.index + 1;
        return Valid(next) ? Iterator(next) : Iterator(0xffff);
    }
    Iterator First() const { return Valid(0) ? Iterator(0) : Iterator(0xffff); }
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual Node* Allocate(unsigned long long size) = 0;
    virtual void Reserved2() = 0;
    virtual Node* Reallocate(Node* memory, unsigned long long size) = 0;
};
}
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

static __forceinline void Grow(Tree& list)
{
    long long step = list.growSize;
    if (step < 0)
        return;
    long long requested = list.capacity + 1;
    long long capacity = list.capacity;
    if (step)
    {
        capacity = requested - 1;
        capacity -= capacity % step;
        unsigned __int64 result;
        _addcarry_u64(0, capacity, step, &result);
        capacity = result;
    }
    else
    {
        if (!capacity)
            capacity = 2;
        while (capacity < requested)
            capacity *= 2;
    }
    if ((Index)capacity < requested)
    {
        if (!(Index)capacity && requested <= 0xffff)
            --capacity;
        else
        {
            if ((Index)requested != requested)
                return;
            while ((Index)capacity < requested)
            {
                capacity = (_mm_cvtsi128_si64(_mm_cvtsi64_si128(requested)) + capacity) / 2;
            }
        }
    }

    Allocator* allocator = g_Allocator_14D40B538;
    list.capacity = capacity;
    if (list.memory)
    {
        Node* memory = list.memory;
        long long size = list.capacity;
        if (!allocator)
        {
            allocator = GetAllocator_140462930();
            size = list.capacity;
            memory = list.memory;
            g_Allocator_14D40B538 = allocator;
        }
        list.memory = allocator->Reallocate(memory, size * sizeof(Node));
    }
    else
    {
        unsigned long long size = list.capacity * sizeof(Node);
        if (!allocator)
            g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
        list.memory = allocator->Allocate(size);
    }
}

// @decomp va=0x1402242e0 symbol=NewTreeNode_1402242E0 status=cleaned name=NewTreeNode subsys=engine_core
extern "C" Index NewTreeNode_1402242E0(Tree* tree)
{
    Index index;
    if (tree->firstFree == 0xffff)
    {
        Iterator it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
        if (!tree->Valid(it))
        {
            Grow(*tree);
            it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
        }
        tree->last = it;
        index = tree->last.index;
    }
    else
    {
        index = tree->firstFree;
        tree->firstFree = tree->memory[tree->firstFree].right;
    }
    tree->elements = tree->memory;
    return index;
}
} // namespace src_m8

// --- Merged from zqec_options32.cpp ---
namespace src_m9 {
// Console command handler applying option flags to VGUI panels matching a name prefix.

struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc();
    return g_pMemAlloc_14D40B538;
}

namespace
{
using Handle = void*;
struct Panel
{
    struct Methods
    {
        Handle (*GetHandle)(Panel*);
        void* slots[23];
        const char* (*Name)(Panel*);
        void* slots2[52];
        void (*SetFirst)(Panel*, bool);
        void (*SetSecond)(Panel*, bool);
    }* methods;
};
struct Manager
{
    struct Methods
    {
        void* slots[33];
        int (*ChildCount)(Manager*, Handle);
        Handle (*Child)(Manager*, Handle, int);
        void* slots2[43];
        Panel* (*GetPanel)(Manager*, Handle, const char*);
    }* methods;
};
struct List
{
    Handle* data;
    s64 capacity, grow;
    int count;
};
extern "C" Manager* g_PanelManager_14D40B358;
extern "C" void FindPanels_1402850D0(List*, const char*);
struct Command
{
    int pad, count;
    byte bytes[0x408];
    const char* args[64];
    FORCEINLINE const char* Arg(int i) const
    {
        if (i >= count)
            return "";
        return args[i];
    }
};
}

// @decomp va=0x1402852b0 symbol=SetPanelOptions_1402852B0 status=cleaned name=VGui_SetPanelOptions subsys=engine_core
extern "C" void SetPanelOptions_1402852B0(const Command* cmd)
{
    if (cmd->count < 2)
        return;
    bool enabled = false;
    bool second = true;
    bool first = true;
    if (cmd->count == 5)
    {
        enabled = atoi(cmd->Arg(2)) != 0;
        second = atoi(cmd->Arg(3)) != 0;
        first = atoi(cmd->Arg(4)) != 0;
    }
    const char* name = cmd->Arg(1);
    if (!name || !*name)
        return;
    List list;
    list.data = nullptr;
    list.capacity = 0;
    list.grow = 0;
    list.count = 0;
    FindPanels_1402850D0(&list, name);
    if (list.count)
    {
        for (int i = 0; i < list.count; ++i)
        {
            Handle h = list.data[i];
            if (!h)
                continue;
            Panel* panel = g_PanelManager_14D40B358->methods->GetPanel(g_PanelManager_14D40B358, h, "ENGINE");
            if (!panel)
                continue;
            if (second)
                panel->methods->SetSecond(panel, enabled);
            if (first)
                panel->methods->SetFirst(panel, enabled);
        }
    }
    list.count = 0;
    if (list.grow >= 0)
    {
        if (list.data)
        {
            GetMemAlloc()->Free(list.data);
            list.data = nullptr;
        }
        list.capacity = 0;
    }
    if (list.grow >= 0 && list.data)
        GetMemAlloc()->Free(list.data);
}
} // namespace src_m9

// --- Merged from zqec_owners.cpp ---
namespace src_m10 {
// Engine core: destructors for heap-allocated owner objects.

namespace
{
struct Allocator
{
    struct Methods
    {
        void *pad[5];
        void (*Free)(Allocator *, void *);
    } *methods;
};

struct Owner
{
    void *vtable;
    void *data;
    int count;
};
extern "C" byte g_Vtable_141369C78[], g_Vtable_14136B480[], g_Vtable_14136B420[];
extern "C" Allocator *g_Allocator_14D40B538;
extern "C" Allocator *GetAllocator_140462930();
extern "C" void OpDelete_14117FCF0(void *, size_t);
extern "C" void Release_14045E030(Owner *);

static FORCEINLINE void Free(void *ptr)
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
    g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, ptr);
}
}

// @decomp va=0x14045d340 symbol=DeleteOwner_14045D340 status=cleaned name=DeleteOwner_45D340 subsys=engine_core
extern "C" NOINLINE Owner *DeleteOwner_14045D340(Owner *self, u32 flags)
{
    self->vtable = g_Vtable_141369C78;
    Release_14045E030(self);
    Free(self->data);
    if (flags & 1)
        OpDelete_14117FCF0(self, 0x830);
    return self;
}

// @decomp va=0x140464110 symbol=DeleteOwner_140464110 status=cleaned name=DeleteOwner_464110 subsys=engine_core
extern "C" NOINLINE Owner *DeleteOwner_140464110(Owner *self, u32 flags)
{
    self->vtable = g_Vtable_14136B480;
    Free(self->data);
    self->data = nullptr;
    self->count = 0;
    self->vtable = g_Vtable_14136B420;
    if (flags & 1)
        OpDelete_14117FCF0(self, 0x18);
    return self;
}
} // namespace src_m10

// --- Merged from zqec_packed85.cpp ---
namespace src_m11 {
namespace
{
struct Vertex { float position[3]; unsigned normal; };

extern "C" const __m128 g_mask_1672151E0;
extern "C" const __m128i g_bias_16073ADB0;
extern "C" const __m128 g_hi_141312BB0;
extern "C" const __m128 g_lo_141312B40;
extern "C" const __m128 g_scale_1413009E0;

static FORCEINLINE unsigned DecodeNormal(unsigned packed)
{
    unsigned i = (packed >> 29) & 3;
    unsigned u = (packed >> 19) & 511;
    unsigned w = (packed >> 10) & 511;
    unsigned j = (0x124u >> (2 * i + 2)) & 3;
    unsigned k = (0x124u >> (2 * i + 4)) & 3;
    float a = packed & 0x10000000 ? -255.f : 255.f;
    float b = float(u) - 256.f;
    float c = float(w) - 256.f;
    float inv = _mm_cvtss_f32(_mm_rsqrt_ps(_mm_set1_ps(b * b + 65025.f + c * c)));
    // The fourth lane is discarded when packing the three normal components.
    float v[4];
    v[i] = inv * a;
    v[j] = inv * b;
    v[k] = inv * c;
    __m128 n = _mm_andnot_ps(g_mask_1672151E0, _mm_loadu_ps(v));
    __m128 hi = g_hi_141312BB0;
    __m128 lo = g_lo_141312B40;
    n = _mm_min_ps(_mm_max_ps(n, lo), hi);
    __m128i bias = g_bias_16073ADB0;
    n = _mm_mul_ps(n, g_scale_1413009E0);
    __m128i q = _mm_add_epi32(_mm_cvtps_epi32(n), bias);
    unsigned z = _mm_cvtsi128_si32(_mm_shuffle_epi32(q, 0xfa)) & 1023;
    unsigned y = _mm_cvtsi128_si32(_mm_shuffle_epi32(q, 0x55)) & 1023;
    unsigned x = _mm_cvtsi128_si32(q) & 1023;
    return (((z << 10) | y) << 10) | x;
}
}

// @decomp va=0x140455960 symbol=Unpack_140455960 status=cleaned name=Unpack_140455960 subsys=engine_core
extern "C" void Unpack_140455960(Vertex* __restrict dst, size_t count, size_t stride,
                                const byte* positions, const byte* normals)
{
    for (size_t i = 0; i < count; ++i, ++dst, positions += stride, normals += stride)
    {
        float* out = dst->position;
        // The packed position stores 21 bits for X and Y and 22 bits for Z.
        u64 p = *reinterpret_cast<const u64*>(positions);
        float rawX = _mm_cvtss_f32(_mm_set1_ps(float(unsigned(p & 0x1fffff))));
        float rawY = _mm_cvtss_f32(_mm_set1_ps(float(unsigned((p >> 21) & 0x1fffff))));
        float rawZ = _mm_cvtss_f32(_mm_set1_ps(float(unsigned(p >> 42))));
        unsigned packed = *reinterpret_cast<const unsigned*>(normals);
        float scaledX = rawX * 0.0009765625f;
        float scaledY = rawY * 0.0009765625f;
        float scaledZ = rawZ * 0.0009765625f;
        float x = scaledX - 1024.f;
        float y = scaledY - 1024.f;
        float z = scaledZ - 2048.f;
        out[0] = x;
        out[1] = y;
        out[2] = z;
        dst->normal = DecodeNormal(packed);
    }
}
} // namespace src_m11

// --- Merged from zqec_panels32.cpp ---
namespace src_m12 {
// Recursively collects VGUI popup panels whose names match a given prefix.

namespace
{
using Handle = void*;
struct Surface
{
    struct Methods
    {
        void* slots[9];
        Handle (*Root)(Surface*);
        void* slots2[94];
        int (*Count)(Surface*);
        Handle (*Popup)(Surface*, int);
    }* methods;
};
struct Panel
{
    struct Methods
    {
        Handle (*GetHandle)(Panel*);
        void* slots[23];
        const char* (*Name)(Panel*);
    }* methods;
};
struct Manager
{
    struct Methods
    {
        void* slots[33];
        int (*ChildCount)(Manager*, Handle);
        Handle (*Child)(Manager*, Handle, int);
        void* slots2[43];
        Panel* (*GetPanel)(Manager*, Handle, const char*);
    }* methods;
};
struct List
{
    Handle* data;
    s64 capacity, grow;
    int count;
};
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" Manager* g_PanelManager_14D40B358;
extern "C" char g_Module_167F4FAF0[];
extern "C" void UtlVec8_AddToTail(List*);

static FORCEINLINE bool StartsWith(const char* text, const char* prefix, s64 n)
{
    while (n > 0)
    {
        char c = *text;
        --n;
        if (c != *prefix)
            return false;
        if (!c)
            break;
        ++text;
        ++prefix;
    }
    return true;
}
}

// @decomp va=0x140284f70 symbol=FindChildren_140284F70 status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void FindChildren_140284F70(List* list, Handle root, const char* prefix)
{
    Panel* panel = g_PanelManager_14D40B358->methods->GetPanel(g_PanelManager_14D40B358, root, "ENGINE");
    if (!panel)
        return;
    s64 n = strlen(prefix);
    if (StartsWith(panel->methods->Name(panel), prefix, n))
    {
        Handle item = panel->methods->GetHandle(panel);
        int index = list->count;
        UtlVec8_AddToTail(list);
        list->data[index] = item;
    }
    Manager* manager = g_PanelManager_14D40B358;
    int count = manager ? manager->methods->ChildCount(manager, panel->methods->GetHandle(panel)) : 0;
    manager = g_PanelManager_14D40B358;
    for (int j = 0; j < count; )
    {
        Panel* child = manager->methods->GetPanel(manager,
            manager->methods->Child(manager, panel->methods->GetHandle(panel), j), g_Module_167F4FAF0);
        FindChildren_140284F70(list, child->methods->GetHandle(child), prefix);
        if (++j >= count)
            break;
        manager = g_PanelManager_14D40B358;
    }
}

// @decomp va=0x1402850d0 symbol=FindPanels_1402850D0 status=cleaned name=VGui_FindPanels subsys=engine_core
extern "C" void FindPanels_1402850D0(List* list, const char* prefix)
{
    Handle root = g_Surface_14D40B3B0->methods->Root(g_Surface_14D40B3B0);
    for (int i = g_Surface_14D40B3B0->methods->Count(g_Surface_14D40B3B0) - 1; i >= 0; --i)
    {
        Handle popup = g_Surface_14D40B3B0->methods->Popup(g_Surface_14D40B3B0, i);
        if (!popup || root == popup)
            continue;
        Panel* panel = g_PanelManager_14D40B358->methods->GetPanel(g_PanelManager_14D40B358, popup, "ENGINE");
        if (!panel)
            continue;
        s64 n = strlen(prefix);
        if (StartsWith(panel->methods->Name(panel), prefix, n))
        {
            Handle item = panel->methods->GetHandle(panel);
            int index = list->count;
            UtlVec8_AddToTail(list);
            list->data[index] = item;
        }
        Manager* manager = g_PanelManager_14D40B358;
        int count = manager ? manager->methods->ChildCount(manager, panel->methods->GetHandle(panel)) : 0;
        manager = g_PanelManager_14D40B358;
        for (int j = 0; j < count; )
        {
            Panel* child = manager->methods->GetPanel(manager,
                manager->methods->Child(manager, panel->methods->GetHandle(panel), j), g_Module_167F4FAF0);
            FindChildren_140284F70(list, child->methods->GetHandle(child), prefix);
            if (++j >= count)
                break;
            manager = g_PanelManager_14D40B358;
        }
    }
    FindChildren_140284F70(list, root, prefix);
}
} // namespace src_m12

// --- Merged from zqec_param81.cpp ---
namespace src_m13 {
namespace
{
struct CommandLine
{
    struct Methods
    {
        void* reserved[5];
        void (*Remove)(CommandLine*, const char*);
    } *methods;
    char* text;
};
struct Allocator
{
    struct Methods
    {
        void* reserved;
        char* (*Alloc)(Allocator*, size_t);
        void* gap[3];
        void (*Free)(Allocator*, void*);
    } *methods;
};
extern "C" {
extern byte g_CommandLock_1641E4400[];
extern Allocator* g_Allocator_14D40B538;
Allocator* Create_140462930();
__declspec(dllimport) void EnterCriticalSection(void*);
__declspec(dllimport) void LeaveCriticalSection(void*);
const char* Find_14119E744(const char*, int);
void Rebuild_14045DF30(CommandLine*);
}
static FORCEINLINE Allocator* GetAllocator()
{
    Allocator* heap = g_Allocator_14D40B538;
    if (!heap)
        g_Allocator_14D40B538 = heap = Create_140462930();
    return heap;
}
static FORCEINLINE char* NewBuffer(size_t size)
{
    Allocator* heap = GetAllocator();
    return heap->methods->Alloc(heap, size);
}
}

// @decomp va=0x14045dab0 symbol=AppendParameter_14045DAB0 status=cleaned name=AppendParameter_14045DAB0 subsys=engine_core
extern "C" DECOMP_NOINLINE void AppendParameter_14045DAB0(CommandLine* self, const char* name, const char* value)
{
    EnterCriticalSection(g_CommandLock_1641E4400);
    value = reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(value))));
    bool quote = false;
    size_t length = strlen(name);
    if (value)
    {
        quote = Find_14119E744(value, ' ') != nullptr;
        if (quote) length += 2;
        length += strlen(value) + 1;
    }
    ++length;
    if (!self->text)
    {
        self->text = NewBuffer(length + 2);
        strcpy(self->text, "* ");
        strcat(self->text, name);
        if (value)
        {
            strcat(self->text, " ");
            if (quote) strcat(self->text, "\"");
            strcat(self->text, value);
            if (quote) strcat(self->text, "\"");
        }
    }
    else
    {
        self->methods->Remove(self, name);
        size_t previous = strlen(self->text);
        size_t total = previous + length;
        size_t capacity = total + 2;
        char* buffer = NewBuffer(capacity);
        memset(buffer, 0, capacity);
        strcpy(buffer, self->text);
        strcat(buffer, " ");
        strcat(buffer, name);
        if (value)
        {
            strcat(buffer, " ");
            if (quote) strcat(buffer, "\"");
            strcat(buffer, value);
            if (quote) strcat(buffer, "\"");
        }
        char* old = self->text;
        Allocator* heap = GetAllocator();
        heap->methods->Free(heap, old);
        self->text = buffer;
    }
    Rebuild_14045DF30(self);
    LeaveCriticalSection(g_CommandLock_1641E4400);
}
} // namespace src_m13

// --- Merged from zqec_playlist19.cpp ---
namespace src_m14 {
// Engine core: parses playlist override entries and marks the playlist state dirty.

static const u32 g_BitMasks_141314490[] = {
    0x0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff,
    0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x7fff, 0xffff,
    0x1ffff, 0x3ffff, 0x7ffff, 0xfffff, 0x1fffff, 0x3fffff, 0x7fffff, 0xffffff,
    0x1ffffff, 0x3ffffff, 0x7ffffff, 0xfffffff, 0x1fffffff, 0x3fffffff, 0x7fffffff, 0xffffffff
};

struct MessageReader
{
    void* vtable;
    bool overflow;
    byte reserved[7];
    s64 bitCount;
    int byteCount, reserved2;
    u32 word;
    int available;
    const u32* next;
    const u32* end;
    const u32* start;

    FORCEINLINE s64 Position() const
    {
        if (!start) return 0;
        s64 bits = 8 * ((byteCount & 3) + (next - start) * 4 - 4) + (32 - available);
        return bits < bitCount ? bits : bitCount;
    }

    FORCEINLINE void Grab(bool immediate)
    {
        if (next == end)
        {
            available = 1;
            word = 0;
            ++next;
            if (immediate) overflow = true;
        }
        else if (next > end)
        {
            if (!overflow) overflow = true;
            word = 0;
        }
        else
            word = *next++;
    }

    FORCEINLINE u32 Read(int bits)
    {
        if (available >= bits)
        {
            u32 result = word & g_BitMasks_141314490[bits];
            available -= bits;
            if (available)
                word >>= bits;
            else
            {
                available = 32;
                Grab(false);
            }
            return result;
        }
        else
        {
            u32 result = word;
            bits -= available;
            Grab(true);
            if (overflow)
                return 0;
            result |= (word & g_BitMasks_141314490[bits]) << available;
            available = 32 - bits;
            word >>= bits;
            return result;
        }
    }
};


struct PlaylistMessage
{
    byte header[40];
    MessageReader reader;
};
struct PlaylistOverride
{
    char name[128];
    char value[64];
};
extern "C" PlaylistOverride g_Overrides_14B380100[64];
extern "C" bool g_PlaylistDirty_14B3800D5;
extern "C" size_t g_OverrideCount_14B383398;
extern "C" void Error_140464C60(const char*, ...);
extern "C" void ReadBits_14047A470(MessageReader*, void*, int);

// @decomp va=0x140276910 symbol=ReadPlaylistOverrides_140276910 status=cleaned name=ReadPlaylistOverrides subsys=engine_core
extern "C" void ReadPlaylistOverrides_140276910(PlaylistMessage* message)
{
    MessageReader& reader = message->reader;
    unsigned count = (byte)reader.Read(8);
    if (count > 64)
        Error_140464C60("Received invalid playlist override count from server: %d", count);
    for (unsigned i = 0; i < count; ++i)
    {
        PlaylistOverride& entry = g_Overrides_14B380100[i];
        unsigned nameLength = (byte)reader.Read(8);
        if (nameLength >= sizeof(entry.name))
            Error_140464C60("Received invalid playlist override name length: %d", nameLength);
        if (nameLength)
            ReadBits_14047A470(&reader, entry.name, nameLength * 8);
        entry.name[nameLength] = 0;
        unsigned valueLength = (byte)reader.Read(8);
        if (valueLength >= sizeof(entry.value))
            Error_140464C60("Received invalid playlist override value length: %d", valueLength);
        if (valueLength)
            ReadBits_14047A470(&reader, entry.value, valueLength * 8);
        entry.value[valueLength] = 0;
    }
    g_OverrideCount_14B383398 = count;
    g_PlaylistDirty_14B3800D5 = false;
}
} // namespace src_m14

// --- Merged from zqec_playlist57.cpp ---
namespace src_m15 {
namespace
{
struct Buffer
{
    byte* data;
    s64 capacity, grow, get, put;
    byte error, flags;
    int tab;
    s64 maximum, offset;
    void (*read)();
    bool (*write)(Buffer*, int);
    unsigned state : 2;
};
struct Cmd
{
    struct Methods { void* pad[4]; const char* (*Check)(Cmd*, const char*, const char**); }* methods;
};
struct FS
{
    struct Methods
    {
        void* pad[6];
        u64 (*Size)(FS*, const char*, const char*);
        void* pad2[7];
        bool (*Read)(FS*, const char*, const char*, Buffer*, u64, u64, void*);
    }* methods;
};
struct Manager { void* pad; FS fs; };
struct Memory
{
    struct Methods
    {
        void* pad;
        byte* (*Alloc)(Memory*, size_t);
        void* pad2[3];
        void (*Free)(Memory*, void*);
    }* methods;
};
extern "C"
{
extern Cmd g_Command_141F07600;
extern bool g_Ready_167208B0D;
extern Manager* g_Manager_14171A598;
extern Memory* g_Memory_14D40B538;
extern byte* g_Playlist_16705BA30;
extern u32 g_Length_16705B98C;
void Read_1401F9930();
bool Write_14047F000(Buffer*, int);
Memory* Init_140462930();
void SetExternal_140480C50(Buffer*, byte*, size_t);
}
}

// @decomp va=0x140277a20 symbol=LoadPlaylist_140277A20 status=cleaned name=LoadPlaylist subsys=engine_core
extern "C" DECOMP_NOINLINE bool LoadPlaylist_140277A20()
{
    const char* argument = nullptr;
    Cmd* command = &g_Command_141F07600;
    if (!g_Ready_167208B0D)
        command = nullptr;
    const char* filename = "playlists_r5.txt";
    if (command->methods->Check(command, "-playlistFile", &argument) && argument)
        filename = argument;

    alignas(16) Buffer buffer;
    buffer.data = nullptr;
    buffer.capacity = 0;
    buffer.grow = 0;
    buffer.error = 0;
    buffer.flags = 0;
    buffer.get = 0;
    buffer.put = 0;
    buffer.tab = 0;
    buffer.offset = 0;
    buffer.maximum = 0;
    buffer.read = Read_1401F9930;
    buffer.write = Write_14047F000;
    buffer.state = 0;
    u64 length = g_Manager_14171A598->fs.methods->Size(&g_Manager_14171A598->fs, filename, "GAME");
    g_Length_16705B98C = u32(length) + 1;
    if (g_Playlist_16705BA30)
    {
        if (!g_Memory_14D40B538)
            g_Memory_14D40B538 = Init_140462930();
        g_Memory_14D40B538->methods->Free(g_Memory_14D40B538, g_Playlist_16705BA30);
    }
    size_t size = g_Length_16705B98C;
    if (!g_Memory_14D40B538)
        g_Memory_14D40B538 = Init_140462930();
    g_Playlist_16705BA30 = g_Memory_14D40B538->methods->Alloc(g_Memory_14D40B538, size);
    SetExternal_140480C50(&buffer, g_Playlist_16705BA30, g_Length_16705B98C);
    buffer.get = 0;
    buffer.put = 0;
    buffer.tab = 0;
    buffer.error = 0;
    buffer.flags = 0;
    buffer.offset = 0;
    buffer.maximum = -1;
    if (buffer.capacity < 1 && !buffer.write(&buffer, 1))
    {
        byte error;
        _addcarry_u8(0, buffer.error | 1, 0, &error);
        buffer.error = error & ~1;
    }
    else
        buffer.data[-buffer.offset] = 0;
    buffer.maximum = 0;
    bool ok;
    if (g_Manager_14171A598->fs.methods->Read(&g_Manager_14171A598->fs, filename, "GAME", &buffer, g_Length_16705B98C, 0, nullptr))
    {
        g_Playlist_16705BA30[u32(length)] = 0;
        ok = true;
    }
    else
        ok = false;
    if (buffer.grow >= 0 && buffer.data)
    {
        if (!g_Memory_14D40B538)
            g_Memory_14D40B538 = Init_140462930();
        g_Memory_14D40B538->methods->Free(g_Memory_14D40B538, buffer.data);
    }
    return ok;
}
} // namespace src_m15

// --- Merged from zqec_pool46.cpp ---
namespace src_m16 {
namespace
{
struct Node { Node* next; };
struct Page { byte pad[40], head[16], other[8]; };
template<int Count>
struct Pool
{
    byte pad[0x48];
    Page pages[Count];
    byte* base;
};
struct Bucket
{
    byte pad[16];
    u64 header, chain;
    byte* volatile current;
    byte* end;
    unsigned blockSize, count;
};
extern "C" __declspec(dllimport) Node* __stdcall InterlockedFlushSList(void*);
extern "C" __declspec(dllimport) Node* __stdcall InterlockedPopEntrySList(void*);
extern "C" __declspec(dllimport) Node* __stdcall InterlockedPushEntrySList(void*, Node*);
extern "C" __declspec(dllimport) u16 __stdcall QueryDepthSList(void*);
extern "C" Pool<15360>* GetPool_14045F0E0();
extern "C" Pool<512>* GetPool_14045F1B0();
extern "C" int Compare_140461120(const void*, const void*);
extern "C" int Compare_140461180(const void*, const void*);

template<int Size, class Lookup, class Compare>
static FORCEINLINE bool RemovePages(Bucket* bucket, byte** pages, int count, bool sort, Lookup lookup, Compare compare)
{
    byte** ends = (byte**)_alloca((sizeof(byte*) * count + 15) & ~size_t(15));
    size_t unused = 0;
    for (int i = 0; i < count; ++i)
    {
        ends[i] = pages[i] + Size;
        if (bucket->current >= pages[i] && bucket->current < ends[i])
        {
            unused = (ends[i] - bucket->current) / bucket->blockSize;
            _InterlockedExchangePointer((void* volatile*)&bucket->current, nullptr);
        }
    }
    void* headList = &bucket->header;
    int expected = (Size / bucket->blockSize) * count - int(unused);
    int removed = 0;
    if (sort && bucket->count - count != 1)
    {
        auto* pool = lookup();
        byte* base = pool->base;
        Node* node = InterlockedFlushSList(headList);
        int total = 0;
        int* order = (int*)_alloca((sizeof(int) * bucket->count + 15) & ~size_t(15));
        while (node)
        {
            Node* next = node->next;
            int i;
            for (i = 0; i < count; ++i)
            {
                if ((byte*)node >= pages[i] && (byte*)node < ends[i])
                {
                    ++removed;
                    goto advance;
                }
            }
            {
                ptrdiff_t page = int(((byte*)node - base) / Size);
                void* list = pool->pages[page].head;
                if (!QueryDepthSList(list))
                    order[total++] = int(page);
                InterlockedPushEntrySList(list, node);
            }
        advance:
            node = next;
        }
        if (total > 1)
            qsort(order, total, sizeof(int), compare);
        for (int i = 0; i < total; ++i)
        {
            while (Node* n = InterlockedPopEntrySList(pool->pages[order[i]].head))
                InterlockedPushEntrySList(headList, n);
        }
    }
    else
    {
        Node* head = (Node*)(bucket->chain & ~15ull);
        Node** link = &head;
        while (*link && removed != expected)
        {
            Node* node = *link;
            int i;
            for (i = 0; i < count; ++i)
            {
                if ((byte*)node >= pages[i] && (byte*)node < ends[i])
                {
                    *link = node->next;
                    ++removed;
                    break;
                }
            }
            if (i == count)
                link = &node->next;
        }
        if ((u64)head & 15)
            __debugbreak();
        bucket->chain = (bucket->chain & 15) | ((u64)head & ~15ull);
        if ((bucket->chain & ~15ull) != (u64)head)
            __debugbreak();
    }
    return expected == removed;
}
}

// @decomp va=0x140460a40 symbol=RemovePages_140460A40 status=cleaned name=sub_140460a40 subsys=engine_core
extern "C" bool RemovePages_140460A40(Bucket* bucket, byte** pages, int count, bool sort)
{
    return RemovePages<16384>(bucket, pages, count, sort, GetPool_14045F0E0, Compare_140461120);
}

// @decomp va=0x140460db0 symbol=RemovePages_140460DB0 status=cleaned name=sub_140460db0 subsys=engine_core
extern "C" bool RemovePages_140460DB0(Bucket* bucket, byte** pages, int count, bool sort)
{
    return RemovePages<65536>(bucket, pages, count, sort, GetPool_14045F1B0, Compare_140461180);
}
} // namespace src_m16

// --- Merged from zqec_pools25.cpp ---
namespace src_m17 {
// Engine core: initializes fixed-size engine memory pools from configured limits.

struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

struct Setting
{
    byte pad[0x6c];
    unsigned value;
};

struct Pool
{
    unsigned first, last, stride, count;
    byte* base;
    unsigned used, reserved, mask, capacity;
};

extern "C" Pool g_Pool_1662EC5B8;
extern "C" byte* g_Buffer_1660AD138;
extern "C" Setting* g_Limit_1417309E8;
extern "C" Pool g_Pool_1662EC658;
extern "C" byte* g_Buffer_1662EC688;
extern "C" Setting* g_Limit_141732968;
extern "C" Pool g_Pool_1662EC628;
extern "C" byte* g_Buffer_1662E25A8;
extern "C" Setting* g_Limit_141731DA8;
extern "C" Pool g_Pool_1662EC5F8;
extern "C" byte* g_Buffer_1662E25A0;
extern "C" Setting* g_Limit_141730788;
extern "C" Pool g_Pool_1666EC690;
extern "C" byte* g_Buffer_14B37BCA0;
extern "C" Setting* g_Limit_141732238;
extern "C" byte g_State_15FA87840[0xBD01F8];

template<unsigned Size>
static FORCEINLINE void InitPool(Pool& pool, byte*& buffer, Setting*& setting)
{
    if (buffer)
        GetMemAlloc()->Free(buffer);
    pool.capacity = setting->value * 3;
    size_t bytes = size_t(pool.capacity) * Size;
    buffer = static_cast<byte*>(GetMemAlloc()->Alloc(bytes));
    byte* p = buffer;
    unsigned count = pool.capacity;
    unsigned last = count - 1;
    unsigned long bit;
    unsigned bits = _BitScanReverse(&bit, last) ? bit + 1 : 0;
    pool.first = 0;
    pool.last = last;
    pool.mask = (1u << (bits + 1)) - 1;
    pool.stride = Size;
    pool.count = count;
    pool.base = p;
    pool.used = 0;
    for (unsigned i = 0; i < last; ++i)
    {
        *reinterpret_cast<unsigned*>(p) = i + 1;
        p += Size;
    }
    *reinterpret_cast<unsigned*>(p) = count;
}

// @decomp va=0x140202960 symbol=InitPools_140202960 status=cleaned name=InitPools subsys=engine_core
extern "C" void InitPools_140202960()
{
    InitPool<0x1A0>(g_Pool_1662EC5B8, g_Buffer_1660AD138, g_Limit_1417309E8);
    InitPool<0x98>(g_Pool_1662EC658, g_Buffer_1662EC688, g_Limit_141732968);
    InitPool<0x14>(g_Pool_1662EC628, g_Buffer_1662E25A8, g_Limit_141731DA8);
    InitPool<0x28>(g_Pool_1662EC5F8, g_Buffer_1662E25A0, g_Limit_141730788);
    InitPool<0xCC>(g_Pool_1666EC690, g_Buffer_14B37BCA0, g_Limit_141732238);
    memset(g_State_15FA87840, 0, sizeof(g_State_15FA87840));
}
} // namespace src_m17

// --- Merged from zqec_post9.cpp ---
namespace src_m18 {
// Engine core: performs post-shutdown cleanup and resource list output.

namespace
{
struct Registry
{
    struct Methods
    {
        void* reserved[11];
        void (*Remove)(Registry*, int);
    }* methods;
};
struct CommandLine
{
    struct Methods
    {
        void* reserved[4];
        const char* (*Find)(CommandLine*, const char*, const char*);
    }* methods;
};
struct FileSystem
{
    struct Methods
    {
        void* reserved[54];
        void (*Detach)(FileSystem*, void(*)());
    }* methods;
};
struct Service
{
    struct Methods
    {
        void* reserved;
        void (*Shutdown)(Service*);
    }* methods;
};
struct String
{
    const char* data;
    byte reserved[16];
    size_t length;
    FORCEINLINE const char* Get() const { return length ? data : ""; }
};
struct Path
{
    byte header[9];
    char text[279];
};
extern "C"
{
    extern bool g_Record_141F06E30;
    extern bool g_Ready_167208B0D;
    extern CommandLine g_Command_141F07600;
    extern FileSystem* g_Files_14D40B390;
    extern String g_Folder_141F06F70;
    extern String g_Root_141F06F90;
    extern byte g_List_141F06F38[];
    extern Service g_Service_141F06FB0;
    extern Registry* g_Registry_14D40B348;
    extern bool g_Registered_14D40BB0A;
    extern int g_Index_14171C19C;
    void Shutdown_1402BAEC0();
    void FileCallback_14044ACB0();
    Path* StudioLog_CtorFormat(Path*, const char*, ...);
    void SaveList_14044D810(const char*);
    void ClearList_14026A680(void*);
}
}

// @decomp va=0x14044b6e0 symbol=PostShutdown_14044B6E0 status=cleaned name=CSourceAppSystemGroup::PostShutdown subsys=engine_core
extern "C" DECOMP_NOINLINE void PostShutdown_14044B6E0(void*)
{
    Shutdown_1402BAEC0();
    if (g_Record_141F06E30)
    {
        g_Record_141F06E30 = false;
        CommandLine* cmd = &g_Command_141F07600;
        if (!g_Ready_167208B0D)
            cmd = nullptr;
        if (cmd->methods->Find(cmd, "-makereslists", nullptr))
            g_Files_14D40B390->methods->Detach(g_Files_14D40B390, FileCallback_14044ACB0);

        Path path;
        SaveList_14044D810(StudioLog_CtorFormat(&path, "%s\\%s\\%s", g_Root_141F06F90.Get(), g_Folder_141F06F70.Get(), "all.lst")->text);
        SaveList_14044D810(StudioLog_CtorFormat(&path, "%s\\%s\\%s", g_Root_141F06F90.Get(), g_Folder_141F06F70.Get(), "engine.lst")->text);
        ClearList_14026A680(g_List_141F06F38);
    }
    g_Service_141F06FB0.methods->Shutdown(&g_Service_141F06FB0);
    if (g_Registry_14D40B348 && g_Registered_14D40BB0A)
    {
        g_Registry_14D40B348->methods->Remove(g_Registry_14D40B348, g_Index_14171C19C);
        g_Index_14171C19C = -1;
        g_Registered_14D40BB0A = false;
    }
}
} // namespace src_m18

// --- Merged from zqec_prepend73.cpp ---
namespace src_m19 {
struct Segment
{
    char* base;
    size_t size;
    Segment* next;
    unsigned flags;
};

struct Chunk
{
    size_t prevSize, head;
    Chunk *next, *prev, *child[2], *parent;
    unsigned index;
};

struct Heap
{
    unsigned smallMap, treeMap;
    size_t victimSize, topSize;
    void* least;
    Chunk* victim;
    Chunk* top;
    size_t trim;
    size_t checks, magic;
    Chunk* bins[66];
    Chunk* trees[32];
    size_t footprint;
    char control[40];
    Segment segment;
};
extern "C" __declspec(noreturn) void Fatal_1411BEAF0();

extern "C" const size_t g_Magic_167F4F510;
static FORCEINLINE Chunk* Offset(Chunk* p, size_t bytes)
{
    return reinterpret_cast<Chunk*>(reinterpret_cast<char*>(p) + bytes);
}
static FORCEINLINE Chunk* Align(char* base)
{
    size_t low = size_t(base) & 15;
    return reinterpret_cast<Chunk*>(base + (low == 0 ? 0 : (-low & 15)));
}

// @decomp va=0x140469bb0 symbol=PrependAlloc_140469BB0 status=cleaned name=sub_140469bb0 subsys=engine_core
extern "C" void* PrependAlloc_140469BB0(Heap* heap, char* base, char* previous, size_t size)
{
    Chunk* result = Align(base);
    Chunk* old = Align(previous);
    Chunk* best = Offset(result, size);
    size_t length = reinterpret_cast<char*>(old) - reinterpret_cast<char*>(result) - size;
    size_t cookie = g_Magic_167F4F510 ^ size_t(heap);
    result->head = size | 3;
    best->prevSize = cookie;
    if (old == heap->top)
    {
        heap->topSize += length;
        heap->top = best;
        best->head = heap->topSize | 1;
    }
    else if (old == heap->victim)
    {
        heap->victimSize += length;
        size_t victimSize = heap->victimSize;
        heap->victim = best;
        best->head = victimSize | 1;
        Offset(best, victimSize)->prevSize = victimSize;
    }
    else
    {
        if (!(old->head & 2))
        {
            size_t oldSize = old->head & ~size_t(7);
            if ((oldSize >> 3) < 32)
            {
                unsigned index = unsigned(oldSize >> 3);
                Chunk* first = old->next;
                Chunk* last = old->prev;
                if (first == last)
                    heap->smallMap &= ~(1u << index);
                else
                {
                    Chunk* header = reinterpret_cast<Chunk*>(&heap->bins[index << 1]);
                    if ((first == header || first >= heap->least) && (last == header || last >= heap->least))
                    {
                        first->prev = last;
                        last->next = first;
                    }
                    else
                        Fatal_1411BEAF0();
                }
            }
            else
            {
                // Unlink the neighboring chunk from its size class.
                Chunk* parent = old->parent;
                Chunk* replacement = old->prev;
                if (replacement != old)
                {
                    Chunk* next = old->next;
                    if (next < heap->least)
                        Fatal_1411BEAF0();
                    next->prev = replacement;
                    replacement->next = next;
                }
                else
                {
                    Chunk** link;
                    if ((replacement = *(link = &old->child[1])) || (replacement = *(link = &old->child[0])))
                    {
                        Chunk** sub;
                        Chunk* leaf;
                        while ((leaf = *(sub = &replacement->child[1])) || (leaf = *(sub = &replacement->child[0])))
                        {
                            link = sub;
                            replacement = leaf;
                        }
                        if (link >= heap->least)
                            *link = nullptr;
                        else
                            Fatal_1411BEAF0();
                    }
                }
                if (parent)
                {
                    Chunk** root = &heap->trees[old->index];
                    if (old == *root)
                    {
                        *root = replacement;
                        if (!replacement)
                            heap->treeMap &= ~(1u << old->index);
                    }
                    else if (parent >= heap->least)
                    {
                        if (parent->child[0] == old)
                            parent->child[0] = replacement;
                        else
                            parent->child[1] = replacement;
                    }
                    else
                        Fatal_1411BEAF0();
                    if (replacement)
                    {
                        if (replacement >= heap->least)
                        {
                            replacement->parent = parent;
                            if (Chunk* left = old->child[0])
                            {
                                if (left < heap->least)
                                    Fatal_1411BEAF0();
                                replacement->child[0] = left;
                                left->parent = replacement;
                            }
                            if (Chunk* right = old->child[1])
                            {
                                if (right < heap->least)
                                    Fatal_1411BEAF0();
                                replacement->child[1] = right;
                                right->parent = replacement;
                            }
                        }
                        else
                            Fatal_1411BEAF0();
                    }
                }
            }
            old = Offset(old, oldSize);
            length += oldSize;
        }
        old->head &= ~size_t(1);
        best->head = length | 1;
        Offset(best, length)->prevSize = length;
        if ((length >> 3) < 32)
        {
            unsigned index = unsigned(length >> 3);
            Chunk* header = reinterpret_cast<Chunk*>(&heap->bins[index << 1]);
            Chunk* first = header;
            if (!(heap->smallMap & (1u << index)))
                heap->smallMap |= 1u << index;
            else
            {
                first = header->next;
                if (first >= heap->least)
                    goto insert;
                Fatal_1411BEAF0();
            }
        insert:
            header->next = best;
            first->prev = best;
            best->prev = header;
            best->next = first;
        }
        else
        {
            unsigned bin;
            size_t scaled = length >> 8;
            if (!scaled)
                bin = 0;
            else if (scaled > 65535)
                bin = 31;
            else
            {
                unsigned long bit;
                _BitScanReverse(&bit, unsigned(scaled));
                bin = 2 * bit + ((length >> (bit + 7)) & 1);
            }
            Chunk** root = &heap->trees[bin];
            best->index = bin;
            best->child[0] = best->child[1] = nullptr;
            if (!(heap->treeMap & (1u << bin)))
            {
                heap->treeMap |= 1u << bin;
                *root = best;
                best->parent = reinterpret_cast<Chunk*>(root);
                best->next = best->prev = best;
            }
            else
            {
                Chunk* node = *root;
                size_t bits = length << (bin == 31 ? 0 : size_t(63) - ((bin >> 1) + 6));
                for (;;)
                {
                    if ((node->head & ~size_t(7)) != length)
                    {
                        Chunk** child = &node->child[bits >> 63];
                        bits <<= 1;
                        if (*child)
                            node = *child;
                        else if (child >= heap->least)
                        {
                            *child = best;
                            best->parent = node;
                            best->next = best->prev = best;
                            break;
                        }
                        else
                            Fatal_1411BEAF0();
                    }
                    else
                    {
                        if (node >= heap->least && node->next >= heap->least)
                        {
                            Chunk* first = node->next;
                            node->next = first->prev = best;
                            best->prev = node;
                            best->parent = nullptr;
                            best->next = first;
                            break;
                        }
                        Fatal_1411BEAF0();
                    }
                }
            }
        }
    }
    return &result->next;
}
} // namespace src_m19

// --- Merged from zqec_process10.cpp ---
namespace src_m20 {
// Engine core: processes queued work items synchronously or in parallel.

namespace
{
struct Processor
{
    struct Methods
    {
        void (*Process)(Processor*, int);
        bool (*Next)(Processor*, int*);
        void (*Begin)(Processor*);
    }* methods;
};
extern "C"
{
    extern volatile long g_Index_1641E4898;
    extern volatile long g_Started_1641E489C;
    extern volatile long g_Active_1641E447C;
    extern volatile long g_Ended_1641E49D0;
    extern volatile long g_Pending_1641E4934;
    extern volatile long g_Cursor_1641E4890;
    extern bool g_Complete_14D40BAD5;
    extern int g_Count_14171C178;
    extern int* g_Status_14D40BAF0;
    extern int g_JobCount_14D40BAF8;
    extern int g_Threads_14171C170;
    extern Processor* volatile g_Processor_14D40BB00;
    void Worker_1404671C0();
    void Worker_1404672C0();
    void* Launch_140462E00(void(*)(), int, int);
    void Prepare_140467380();
    void Finish_140467410();
    void Wait_140462F70(void*);
}

FORCEINLINE long Reset(volatile long& value, long initial = 0)
{
    _InterlockedExchange(&value, initial);
    return value;
}

FORCEINLINE void ResetCounters()
{
    Reset(g_Index_1641E4898);
    Reset(g_Started_1641E489C);
    Reset(g_Active_1641E447C);
    Reset(g_Ended_1641E49D0);
    g_Complete_14D40BAD5 = false;
    Reset(g_Cursor_1641E4890, Reset(g_Pending_1641E4934));
    memset(g_Status_14D40BAF0, 0, g_Count_14171C178 * sizeof(int));
}
}

// @decomp va=0x140467d50 symbol=ProcessItems_140467D50 status=cleaned name=ProcessItems subsys=engine_core
extern "C" DECOMP_NOINLINE void ProcessItems_140467D50(bool parallel)
{
    ResetCounters();
    while (_InterlockedExchangeAdd(&g_Index_1641E4898, 1) < g_Count_14171C178)
        g_Processor_14D40BB00->methods->Process(g_Processor_14D40BB00, g_Index_1641E4898);

    void* job = Launch_140462E00(Worker_1404671C0, g_JobCount_14D40BAF8, parallel ? g_Threads_14171C170 : 0);
    Prepare_140467380();
    Finish_140467410();
    Wait_140462F70(job);
}
} // namespace src_m20

// --- Merged from zqec_purge16.cpp ---
namespace src_m21 {
// Engine core: purges a 16-bit indexed engine tree.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

using namespace UtlTree;
extern "C" RBNode<u16, 16>* Links_1402244B0(CUtlRBTree<u16, 16>*, u16);
}

// @decomp va=0x140223880 symbol=PurgeTree_140223880 status=cleaned name=PurgeEngineTree16 subsys=engine_core
extern "C" DECOMP_NOINLINE void PurgeTree_140223880(CUtlRBTree<u16, 16>* tree)
{
    RemoveAll<u16, u16, 16, Links_1402244B0>(tree);
    tree->m_FirstFree = 0xffff;
    const auto grow = *reinterpret_cast<s64*>(reinterpret_cast<byte*>(tree) + 0x18);
    if (grow >= 0)
    {
        if (tree->m_pElements)
        {
            auto *allocator = g_pMemAlloc_14D40B538;
            auto *data = tree->m_pElements;
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc_140462930();
                data = tree->m_pElements;
                g_pMemAlloc_14D40B538 = allocator;
            }
            allocator->methods->Free(allocator, data);
            tree->m_pElements = nullptr;
        }
        *reinterpret_cast<s64*>(&tree->m_nNumAllocated) = 0;
    }
    tree->m_LastAlloc = 0xffff;
}
} // namespace src_m21

// --- Merged from zqec_query.cpp ---
namespace src_m22 {
// Engine client: queries client interface state.

namespace
{
struct Context
{
    struct Methods
    {
        void *pad;
        void (*Release)(Context *);
        void *pad2[26];
        void (*SetLightingState)(Context *, void *);
        void (*ResetLightingState)(Context *);
        void *pad3[105];
        void (*Apply)(Context *, void *, void *);
        int (*Query)(Context *);
    } *methods;
};

struct System
{
    struct Methods
    {
        void *pad[126];
        Context *(*GetContext)(System *);
    } *methods;
};
}

extern "C" System *g_MaterialSystem_14D40B378;

// @decomp va=0x140201c80 symbol=ClientQuery_140201C80 status=cleaned name=CEngineClient::Query subsys=engine_core
extern "C" NOINLINE int ClientQuery_140201C80(void *)
{
    Context *ctx = g_MaterialSystem_14D40B378->methods->GetContext(g_MaterialSystem_14D40B378);
    ctx = reinterpret_cast<Context *>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(ctx))));
    int result = ctx->methods->Query(ctx);
    ctx = reinterpret_cast<Context *>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(ctx))));
    ctx->methods->Release(ctx);
    return result;
}
} // namespace src_m22

// --- Merged from zqec_queue.cpp ---
namespace src_m23 {
// Engine studio render context: queues commands onto the render command buffer.

struct CommandBuffer
{
    void *pad;
    byte *data;
    u32 writePosition;
};

extern "C" int (*IsQueued_14C1DF2F8)();
extern "C" CommandBuffer *(*BeginCommand_14C1DF318)(void (*)(CommandBuffer *), u32, u32);
extern "C" void (*EndCommand_14C1DF328)(u32);
extern "C" void ReadCommand_140223ED0(CommandBuffer *);
extern "C" void ReadCommand_140458BC0(CommandBuffer *);
extern "C" void Execute_1401B3280(void *, int);
extern "C" void Execute_140450BE0(void *, void *, int, void *, int);
extern "C" byte g_Context_1641E4330[];

// @decomp va=0x140458520 symbol=QueueStudioCommand_140458520 status=cleaned name=CStudioRenderContext::vfunc_32 subsys=engine_core
extern "C" NOINLINE void QueueStudioCommand_140458520(void *, int index)
{
    if (IsQueued_14C1DF2F8())
    {
        struct Command
        {
            void (*execute)(void *, int);
            void *context;
            int index, pad;
        };
        CommandBuffer *buffer = BeginCommand_14C1DF318(ReadCommand_140223ED0, sizeof(Command), 7);
        Command *cmd = reinterpret_cast<Command *>(buffer->data + buffer->writePosition);
        memset(cmd, 0, sizeof(*cmd));
        cmd->execute = Execute_1401B3280;
        cmd->context = g_Context_1641E4330;
        cmd->index = index;
        EndCommand_14C1DF328(sizeof(Command));
    }
}

// @decomp va=0x140458430 symbol=QueueStudioCommand_140458430 status=cleaned name=CStudioRenderContext::vfunc_26 subsys=engine_core
extern "C" NOINLINE void QueueStudioCommand_140458430(void *, void *a, int i, void *b, int j)
{
    struct Command
    {
        void (*execute)(void *, void *, int, void *, int);
        void *context;
        void *a;
        int i, pad;
        void *b;
        int j, pad2;
    };
    CommandBuffer *buffer = BeginCommand_14C1DF318(ReadCommand_140458BC0, sizeof(Command), 7);
    Command *cmd = reinterpret_cast<Command *>(buffer->data + buffer->writePosition);
    memset(cmd, 0, sizeof(*cmd));
    cmd->execute = Execute_140450BE0;
    cmd->context = g_Context_1641E4330;
    cmd->a = a;
    cmd->i = i;
    cmd->b = b;
    cmd->j = j;
    EndCommand_14C1DF328(sizeof(Command));
}

extern "C" void ExecuteObjectCommand_140458C70(CommandBuffer *);
extern "C" void Execute_1404510A0(void *, int, void *, void *, void *, int, int);

// @decomp va=0x140458780 symbol=QueueStudioCommand_140458780 status=cleaned name=CStudioRenderContext::vfunc_34 subsys=engine_core
extern "C" NOINLINE void QueueStudioCommand_140458780(void *, int index, void *a, void *b, void *c, int first, int count)
{
    if (!IsQueued_14C1DF2F8())
    {
        Execute_1404510A0(g_Context_1641E4330, index, a, b, c, first, count);
        return;
    }

    struct Command
    {
        void (*execute)(void *, int, void *, void *, void *, int, int);
        void *context;
        int index;
        void *a, *b, *c;
        int first, count;
    };
    CommandBuffer *buffer = BeginCommand_14C1DF318(ExecuteObjectCommand_140458C70, sizeof(Command), 7);
    Command *cmd = reinterpret_cast<Command *>(buffer->data + buffer->writePosition);
    memset(cmd, 0, sizeof(*cmd));
    cmd->execute = Execute_1404510A0;
    cmd->context = g_Context_1641E4330;
    cmd->index = index;
    cmd->a = a;
    cmd->b = b;
    cmd->c = c;
    cmd->first = first;
    cmd->count = count;
    EndCommand_14C1DF328(sizeof(Command));
}

extern "C" void ReadCommand_1402A0370(CommandBuffer *);
extern "C" void Execute_14044FC50(void *);

// @decomp va=0x1404584c0 symbol=QueueStudioCommand_1404584C0 status=cleaned name=CStudioRenderContext::vfunc_31 subsys=engine_core
extern "C" NOINLINE void QueueStudioCommand_1404584C0(void *)
{
    if (!IsQueued_14C1DF2F8())
    {
        Execute_14044FC50(g_Context_1641E4330);
        return;
    }

    struct Command
    {
        void (*execute)(void *);
        void *context;
    };
    CommandBuffer *buffer = BeginCommand_14C1DF318(ReadCommand_1402A0370, sizeof(Command), 7);
    Command *cmd = reinterpret_cast<Command *>(buffer->data + buffer->writePosition);
    cmd->execute = Execute_14044FC50;
    cmd->context = g_Context_1641E4330;
    EndCommand_14C1DF328(sizeof(Command));
}
} // namespace src_m23
