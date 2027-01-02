#include <cassert>
#include "tier0/platform.h"
#include <intrin.h>

namespace PakModelsInit
{
struct Allocator
{
    void* (*Allocate)(Allocator*, size_t, size_t);
};

struct Pool
{
    void* create;
    void* destroy;
    u32 capacity;
    u32 stride;
    u32 shift;
    u32 count;
    u32 alignment;
    u32 alignmentHi;
    void* data;
    Allocator* allocator;
};

struct AssetType
{
    u32 tag;
    u32 version;
    const char* name;
    void* cb0;
    void* cb1;
    void* load;
    Pool* pool;
    u32 size;
    u32 header;
    u32 alignment;
    u32 flags;
};

struct JobQueue
{
    void* fn;        // +0x00
    void* ctx;       // +0x08
    void* cb;        // +0x10
    u64 stackSize;   // +0x18
    const char* name;// +0x20
    u64 priority;    // +0x28
    u32 field30;     // +0x30
    u8 field34;      // +0x34
    u8 pad35[0x0b];
    u64 limit;       // +0x40
    u8 pad48[0x38];
};

struct AffinityEntry
{
    s64 maskA;
    s64 maskB;
    u8 pad10[0x30];
};

struct JobSystem
{
    u32 workers;                 // +0x00
    u8 pad4[0x0c];
    s64 active;                  // +0x10
    u8 pad18[0x19];
    char next;                   // +0x31
    u8 pad32[0x448e];
    JobQueue queues[64];         // +0x44c0 (0x167ee1e00)
    u8 pad64c0[0x68c40];
    AffinityEntry affinities[32]; // +0x6f100 (0x167f4ca40)
};

struct PakRegistry
{
    u8 pad0[0x640];
    AssetType aseq;      // +0x640 (0x167240170)
    u8 pad680[0x2c0];
    AssetType arig;      // +0x940 (0x167240470)
    u8 pad980[0xc98040];
    u8 jobIds[4];        // +0xc989c0
    u8 priorities[4];    // +0xc989c4
    u32 affinities[4];   // +0xc989c8
};

extern "C" Allocator g_Allocator_14171C180;
extern "C" void Create_14043BF30();
extern "C" void Destroy_14043C0F0();
extern "C" void PakDispatchLoad_14043D200();
extern "C" void PakRegisterAsset_14043CAB0(
    u32 tag, u32 ver, const char* name, void* fnLoad,
    void* fnA, void* fnB, Pool* pool,
    u64 size, u64 header, u64 align, u32 flags, u32 affinity);

extern "C" void RmdlLoad_1401E3CF0();
extern "C" void RmdlCbA_1401E40E0();
extern "C" void RmdlCbB_1401E42C0();
extern "C" void ArigCb0_1401B3280();
extern "C" void ArigLoad_1401E4A40();
extern "C" void AseqLoad_1401E4BD0();

extern "C" Pool g_RmdlPool_1660AD0A8;
extern "C" Pool g_ArigPool_1660AD060;
extern "C" Pool g_AseqPool_1660AD0E8;
extern "C" PakRegistry g_PakRegistry_16723FB30;
extern "C" JobSystem g_Jobs_167EDD940;
extern "C" u8 g_ArigJobId_167ED8495;
extern "C" u8 g_AseqJobId_167ED8489;

static FORCEINLINE void InitPool(Pool& p, u32 capacity, u32 stride)
{
    unsigned long bit;
    p.create = Create_14043BF30;
    p.destroy = Destroy_14043C0F0;
    p.capacity = capacity;
    p.stride = stride;
    p.shift = _BitScanReverse(&bit, 8) ? bit : ~0u;
    p.count = 0;
    p.alignment = 8;
    p.alignmentHi = 0;
    p.data = g_Allocator_14171C180.Allocate(&g_Allocator_14171C180, 0x40, 8);
    p.allocator = &g_Allocator_14171C180;
}

static FORCEINLINE int GetOrCreatePakJob(u8 priority, u32 affinity)
{
    u32 slot = 0;
    for (;; ++slot)
    {
        assert(slot < 4);
        if (g_PakRegistry_16723FB30.priorities[slot] == priority &&
            g_PakRegistry_16723FB30.affinities[slot] == affinity)
        {
            return g_PakRegistry_16723FB30.jobIds[slot];
        }
        if (g_PakRegistry_16723FB30.jobIds[slot] == 0)
            break;
    }

    int id = static_cast<u8>(_InterlockedExchangeAdd8(&g_Jobs_167EDD940.next, 1));
    assert(id < 64 && g_Jobs_167EDD940.workers <= 32);
    _InterlockedOr64(&g_Jobs_167EDD940.active, 1ULL << id);
    JobQueue& q = g_Jobs_167EDD940.queues[id];
    q.fn = PakDispatchLoad_14043D200;
    q.ctx = nullptr;
    q.cb = nullptr;
    q.priority = priority;
    q.field30 = 0;
    q.field34 = 0;
    q.stackSize = 0x20000;
    q.name = "PakDispatchLoad";
    q.limit = 0x400000;

    s64 mask = static_cast<s64>(1ULL << static_cast<u8>(id));
    for (size_t i = 0; i < g_Jobs_167EDD940.workers; ++i)
    {
        if (affinity & (1ULL << i))
            _InterlockedOr64(&g_Jobs_167EDD940.affinities[i].maskA, mask);
        else
            _InterlockedAnd64(&g_Jobs_167EDD940.affinities[i].maskA, ~mask);
        if (affinity & (1ULL << i))
            _InterlockedOr64(&g_Jobs_167EDD940.affinities[i].maskB, mask);
        else
            _InterlockedAnd64(&g_Jobs_167EDD940.affinities[i].maskB, ~mask);
    }

    g_PakRegistry_16723FB30.priorities[slot] = priority;
    g_PakRegistry_16723FB30.affinities[slot] = affinity;
    g_PakRegistry_16723FB30.jobIds[slot] = id;
    return id;
}

// @decomp va=0x1401e51c0 symbol=RegisterModelPakAssets_1401E51C0 status=cleaned name=RegisterModelPakAssets_1401E51C0 subsys=engine_core
extern "C" DECOMP_NOINLINE void RegisterModelPakAssets_1401E51C0()
{
    InitPool(g_RmdlPool_1660AD0A8, 0xc8, 0x78);
    PakRegisterAsset_14043CAB0(
        0x5f6c646d, 10, "rmdl",
        RmdlLoad_1401E3CF0, RmdlCbA_1401E40E0, RmdlCbB_1401E42C0,
        &g_RmdlPool_1660AD0A8, 0x78, 0x78, 8, 0, 0xffffffc);

    InitPool(g_ArigPool_1660AD060, 0x0a, 0x28);
    g_PakRegistry_16723FB30.arig.tag = 0x67697261;
    g_PakRegistry_16723FB30.arig.version = 4;
    g_PakRegistry_16723FB30.arig.name = "arig";
    g_PakRegistry_16723FB30.arig.cb0 = ArigCb0_1401B3280;
    g_PakRegistry_16723FB30.arig.cb1 = nullptr;
    g_PakRegistry_16723FB30.arig.load = ArigLoad_1401E4A40;
    g_PakRegistry_16723FB30.arig.pool = &g_ArigPool_1660AD060;
    g_PakRegistry_16723FB30.arig.size = 0x28;
    g_PakRegistry_16723FB30.arig.header = 0x28;
    g_PakRegistry_16723FB30.arig.alignment = 8;
    g_PakRegistry_16723FB30.arig.flags = 2;
    g_ArigJobId_167ED8495 = GetOrCreatePakJob(5, 0xffffffc);

    InitPool(g_AseqPool_1660AD0E8, 0x64, 0x30);
    g_PakRegistry_16723FB30.aseq.tag = 0x71657361;
    g_PakRegistry_16723FB30.aseq.version = 7;
    g_PakRegistry_16723FB30.aseq.name = "aseq";
    g_PakRegistry_16723FB30.aseq.cb0 = ArigCb0_1401B3280;
    g_PakRegistry_16723FB30.aseq.cb1 = nullptr;
    g_PakRegistry_16723FB30.aseq.load = AseqLoad_1401E4BD0;
    g_PakRegistry_16723FB30.aseq.pool = &g_AseqPool_1660AD0E8;
    g_PakRegistry_16723FB30.aseq.size = 0x30;
    g_PakRegistry_16723FB30.aseq.header = 0x30;
    g_PakRegistry_16723FB30.aseq.alignment = 8;
    g_PakRegistry_16723FB30.aseq.flags = 2;
    g_AseqJobId_167ED8489 = GetOrCreatePakJob(5, 0xffffffc);
}
}
