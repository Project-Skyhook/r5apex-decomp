#include "tier0/platform.h"
#include <intrin.h>
#include <utility>

namespace GfxInitAssets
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

struct SlotPool
{
    void* callbackA;
    void* callbackB;
    u32 head;
    u32 mask;
    u32 stride;
    u32 capacity;
    void* slots;
    u32 count;
};

template<size_t Stride>
struct SlotNode
{
    u32 next;
    u8 data[Stride - 4];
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
    void* fn;
    void* ctx;
    void* cb;
    u64 stackSize;
    const char* name;
    u64 priority;
    u32 field30;
    u8 field34;
    u8 pad35[0x0b];
    u64 limit;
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
    u32 workers;
    u32 pad04;
    u32 mode;
    u32 pad0c;
    s64 active;
    u8 pad18[0x19];
    char next;
    u8 pad32[0x448e];
    JobQueue queues[64];
    u8 pad64c0[0x68c40];
    AffinityEntry affinities[1];
};

struct PakRegistry
{
    AssetType types[64];
    u8 pad1000[0xc979c0];
    u8 jobIds[4];        // +0xc989c0
    u8 priorities[4];    // +0xc989c4
    u32 affinities[4];   // +0xc989c8
};

struct HashTable
{
    u32 count;
    u32 capacity;
    void* entries;
    void* buckets;
    u64 field18;
    u64 field20;
    u32 mask;
    u32 pad2c;
    u8 lock[0x28];
};

extern "C" {
    void* AllocHlBuf_1403EF6E0(u32 size, u32 zero, u32 flags);
    void RefreshMaterials_1403B3720();
    void FinishLod_1403B38C0();
    void* Memset_14119FFD0(void*, int, size_t);
    void* __cdecl memset(void*, int, size_t);
    __declspec(dllimport) void __stdcall InitializeSRWLock(void*);
    __declspec(dllimport) void __stdcall InitializeConditionVariable(void*);
    __declspec(dllimport) void* __stdcall CreateThread(void*, size_t, void*, void*, u32, u32*);
    void PakRegisterAsset_14043CAB0(
        u32 tag, u32 ver, const char* name, void* fnLoad,
        void* fnA, void* fnB, Pool* pool,
        u64 size, u64 header, u64 align, u32 flags, u32 affinity);

    void Create_14043BF30();
    void Destroy_14043C0F0();
    void SlotCbA_14043C220();
    void SlotCbB_14043C270();
    void PakDispatchLoad_14043D200();

    void ShdsLoad_1403B48C0();
    void ShdsReplace_1403B48D0();
    void MatlLoad_1403B49E0();
    void MatlUnload_1403B4C30();
    void MatlReplace_1403B4D40();
    void ShdrLoad_1403ECD00();
    void ShdrPatch_1403ED040();
    void TxtrLoad_1403EDFE0();
    void TxtrUnload_1403EE420();
    void TxtrReplace_1403ED0C0();
    void RpskLoad_1403F4360();
    void HsysLoad_1403F8A40();
    void HsysUnload_1403F8A70();
    void HsysReplace_1403F8A80();
    void GfxWorkerThread_1403F0230();

    extern Allocator g_Allocator_14171C180;
    extern float g_GfxInitFloat_167171C4C;
    extern u8 g_GfxZeroBuf_167171D50[0x80];
    extern void* g_GfxBuf0_167173D60;
    extern void* g_GfxBuf1_167173D50;
    extern void* g_GfxBuf2_167173D68;
    extern u64 g_DataIds_167173D70[4];
    extern u64 g_GfxFlags_167174568;

    extern u8 g_HashEntries0_167223AF8[];
    extern u8 g_HashBuckets0_16722FAF8[];
    extern HashTable g_Hash0_16723FAF8;

    extern u8 g_HashEntries1_16721DAC0[];
    extern u8 g_HashBuckets1_167221AC0[];
    extern HashTable g_Hash1_167223AC0;

    extern Pool g_ShdsPool_167181418;
    extern SlotPool g_MatlPool_167181348;
    extern SlotNode<0x130> g_MatlSlots_1635C7990[0x7d00];
    extern Pool g_Mt4aPool_1671814C8;
    extern Pool g_ShdrPool_167181378;
    extern Pool g_TxtrPool_167181450;
    extern Pool g_TxlsPool_167181490;
    extern Pool g_TxanPool_1671813B0;
    extern SlotPool g_RpskPool_1671813E8;
    extern SlotNode<0xa0> g_RpskSlots_14C1DF460[50];
    extern SlotPool g_HsysPool_167181500;
    extern SlotNode<0xd8> g_HsysSlots_167181530[1];

    extern __declspec(align(16)) PakRegistry g_PakRegistry_16723FB30;
    extern JobSystem g_Jobs_167EDD940;

    extern u8 g_MatlJobId_167ED8486;
    extern u8 g_Mt4aJobId_167ED84A1;
    extern u8 g_TxtrJobId_167ED8482;
    extern u8 g_TxlsJobId_167ED8493;
    extern u8 g_TxanJobId_167ED848C;
    extern u8 g_RpskJobId_167ED84A2;
    extern u8 g_HsysJobId_167ED848A;

    extern void* g_GfxThread_14C1E13A0;
    extern u8 g_GfxLock_14C1E13A8[8];
    extern u8 g_GfxCond0_14C1E13B0[8];
    extern u8 g_GfxCond1_14C1E13B8[8];
    extern u64 g_GfxState0_14C1E13C0;
    extern u64 g_GfxState1_14C1E13C8;
    extern u64 g_GfxState2_14C1E13D0;
    extern u64 g_GfxState3_14C1E13D8;
    extern u8 g_GfxInitialized_14C1E13E0;
    extern u8 g_GfxFlag_14C1E13E1;
}

template<size_t Stride, size_t... I>
static DECOMP_FORCEINLINE void LinkSlots(SlotNode<Stride>* slots, std::index_sequence<I...>)
{
    int unused[] = { (slots[I].next = static_cast<u32>(I + 1), 0)... };
    (void)unused;
}

static FORCEINLINE void InitPool(Pool& p, u32 cap, u32 stride)
{
    unsigned long bit;
    p.create = Create_14043BF30;
    p.destroy = Destroy_14043C0F0;
    p.capacity = cap;
    p.stride = stride;
    p.shift = _BitScanReverse(&bit, 8) ? bit : ~0u;
    p.count = 0;
    p.alignment = 8;
    p.alignmentHi = 0;
    p.data = g_Allocator_14171C180.Allocate(&g_Allocator_14171C180, 0x40, 8);
    p.allocator = &g_Allocator_14171C180;
}

static FORCEINLINE u8 GetOrCreatePakJob(u8 priority, u32 affinity)
{
    u32 slot = 0;
    u8* jobIds = g_PakRegistry_16723FB30.jobIds;
    for (;; ++slot)
    {
        if (g_PakRegistry_16723FB30.priorities[slot] == priority &&
            g_PakRegistry_16723FB30.affinities[slot] == affinity)
        {
            return jobIds[slot];
        }
        if (jobIds[slot] == 0)
            break;
    }

    int id = static_cast<u8>(_InterlockedExchangeAdd8(&g_Jobs_167EDD940.next, 1));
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
    size_t i = 0;
    if (g_Jobs_167EDD940.workers > i)
    {
        s64 invMask = ~mask;
        do
        {
            if (affinity & (1u << i))
                _InterlockedOr64(&g_Jobs_167EDD940.affinities[i].maskA, mask);
            else
                _InterlockedAnd64(&g_Jobs_167EDD940.affinities[i].maskA, invMask);
            if (affinity & (1u << i))
                _InterlockedOr64(&g_Jobs_167EDD940.affinities[i].maskB, mask);
            else
                _InterlockedAnd64(&g_Jobs_167EDD940.affinities[i].maskB, invMask);
            ++i;
        } while (i < g_Jobs_167EDD940.workers);
    }

    g_PakRegistry_16723FB30.priorities[slot] = priority;
    g_PakRegistry_16723FB30.affinities[slot] = affinity;
    g_PakRegistry_16723FB30.jobIds[slot] = id;
    return id;
}

static FORCEINLINE void SetAsset(u32 tag, u32 ver, const char* name, void* cb0, void* cb1, void* load,
    Pool* pool, u32 size, u32 header, u32 align)
{
    unsigned index = (u64(tag * 0x1020601u) >> 24) & 63;
    AssetType& t = g_PakRegistry_16723FB30.types[index];
    t.tag = tag;
    t.version = ver;
    t.name = name;
    t.cb0 = cb0;
    t.cb1 = cb1;
    t.load = load;
    t.pool = pool;
    t.size = size;
    t.header = header;
    t.alignment = align;
    t.flags = 2;
}

// @decomp va=0x1403ee5c0 symbol=Gfx_InitAssets_1403EE5C0 status=cleaned name=Gfx_InitAssets subsys=rendering
extern "C" DECOMP_NOINLINE void Gfx_InitAssets_1403EE5C0()
{
    g_GfxInitFloat_167171C4C = 0.0f;
    g_GfxBuf0_167173D60 = AllocHlBuf_1403EF6E0(0x40, 0, 2);
    g_GfxBuf1_167173D50 = AllocHlBuf_1403EF6E0(0x110, 0, 2);
    RefreshMaterials_1403B3720();
    g_GfxBuf2_167173D68 = AllocHlBuf_1403EF6E0(0x60, 0, 2);
    FinishLod_1403B38C0();
    memset(g_DataIds_167173D70, 0, sizeof(g_DataIds_167173D70));
    g_GfxFlags_167174568 |= 0x8000000000000000ull;
    Memset_14119FFD0(g_GfxZeroBuf_167171D50, 0, 0x80);

    g_Hash0_16723FAF8.count = 0;
    g_Hash0_16723FAF8.capacity = 0x2000;
    g_Hash0_16723FAF8.entries = g_HashEntries0_167223AF8;
    g_Hash0_16723FAF8.buckets = g_HashBuckets0_16722FAF8;
    g_Hash0_16723FAF8.mask = 0x3fff;
    Memset_14119FFD0(g_HashBuckets0_16722FAF8, -1, 0x10000);
    g_Hash0_16723FAF8.field18 = 0;
    g_Hash0_16723FAF8.field20 = 0;
    InitializeSRWLock(g_Hash0_16723FAF8.lock);

    g_Hash1_167223AC0.count = 0;
    g_Hash1_167223AC0.capacity = 0x400;
    g_Hash1_167223AC0.entries = g_HashEntries1_16721DAC0;
    g_Hash1_167223AC0.buckets = g_HashBuckets1_167221AC0;
    g_Hash1_167223AC0.mask = 0x7ff;
    Memset_14119FFD0(g_HashBuckets1_167221AC0, -1, 0x2000);
    g_Hash1_167223AC0.field18 = 0;
    g_Hash1_167223AC0.field20 = 0;
    InitializeSRWLock(g_Hash1_167223AC0.lock);

    InitPool(g_ShdsPool_167181418, 0x64, 0x40);
    PakRegisterAsset_14043CAB0(0x73646873u, 11, "shader set", ShdsLoad_1403B48C0, nullptr, ShdsReplace_1403B48D0, &g_ShdsPool_167181418, 0x40, 0x40, 8, 5, 0xffffffcu);

    g_MatlPool_167181348.callbackA = SlotCbA_14043C220;
    g_MatlPool_167181348.callbackB = SlotCbB_14043C270;
    g_MatlPool_167181348.head = 0;
    g_MatlPool_167181348.mask = 0x7cff;
    g_MatlPool_167181348.stride = 0x130;
    g_MatlPool_167181348.capacity = 0x7d00;
    g_MatlPool_167181348.slots = g_MatlSlots_1635C7990;
    g_MatlPool_167181348.count = 0;
    SlotNode<0x130>* mp = g_MatlSlots_1635C7990;
    for (u32 i = 0; i < 0x7cff; ++i, ++mp)
        mp->next = i + 1;
    mp->next = 0x7d00;

    SetAsset(0x6c74616du, 15, "material", MatlLoad_1403B49E0, MatlUnload_1403B4C30, MatlReplace_1403B4D40, reinterpret_cast<Pool*>(&g_MatlPool_167181348), 0x100, 0x130, 0x10);
    g_MatlJobId_167ED8486 = GetOrCreatePakJob(5, 0xffffffcu);

    InitPool(g_Mt4aPool_1671814C8, 0x14, 0x50);
    u32 mode = g_Jobs_167EDD940.mode;
    SetAsset(0x6134746du, 3, "material for aspect", nullptr, nullptr, nullptr, &g_Mt4aPool_1671814C8, 0x50, 0x50, 8);
    g_Mt4aJobId_167ED84A1 = 0;

    InitPool(g_ShdrPool_167181378, 0x64, 0x20);
    PakRegisterAsset_14043CAB0(0x72646873u, 12, "shader", ShdrLoad_1403ECD00, ShdrPatch_1403ED040, nullptr, &g_ShdrPool_167181378, 0x20, 0x20, 8, 5, mode > 1 ? 0xffffff8u : 0xffffffcu);

    InitPool(g_TxtrPool_167181450, 0xc8, 0x178);
    SetAsset(0x72747874u, 8, "texture", TxtrLoad_1403EDFE0, TxtrUnload_1403EE420, TxtrReplace_1403ED0C0, &g_TxtrPool_167181450, 0x38, 0x178, 8);
    g_TxtrJobId_167ED8482 = GetOrCreatePakJob(5, 0xffffffcu);

    InitPool(g_TxlsPool_167181490, 0x10, 0x18);
    SetAsset(0x736c7874u, 1, "texture_list", nullptr, nullptr, nullptr, &g_TxlsPool_167181490, 0x18, 0x18, 8);
    g_TxlsJobId_167ED8493 = 0;

    InitPool(g_TxanPool_1671813B0, 0x20, 0x18);
    SetAsset(0x6e617874u, 1, "texture_anim", nullptr, nullptr, nullptr, &g_TxanPool_1671813B0, 0x18, 0x18, 8);
    g_TxanJobId_167ED848C = 0;

    g_RpskPool_1671813E8.callbackA = SlotCbA_14043C220;
    g_RpskPool_1671813E8.callbackB = SlotCbB_14043C270;
    g_RpskPool_1671813E8.head = 0;
    g_RpskPool_1671813E8.mask = 49;
    g_RpskPool_1671813E8.stride = 0xa0;
    g_RpskPool_1671813E8.capacity = 50;
    g_RpskPool_1671813E8.slots = g_RpskSlots_14C1DF460;
    g_RpskPool_1671813E8.count = 0;
    LinkSlots(g_RpskSlots_14C1DF460, std::make_index_sequence<50>{});
    SetAsset(0x6b737072u, 8, "particle_script", nullptr, nullptr, RpskLoad_1403F4360, reinterpret_cast<Pool*>(&g_RpskPool_1671813E8), 0x88, 0xa0, 8);
    g_RpskJobId_167ED84A2 = 0;

    g_HsysPool_167181500.callbackA = SlotCbA_14043C220;
    g_HsysPool_167181500.callbackB = SlotCbB_14043C270;
    g_HsysPool_167181500.head = 0;
    g_HsysPool_167181500.mask = 0;
    g_HsysPool_167181500.stride = 0xd8;
    g_HsysPool_167181500.capacity = 1;
    g_HsysPool_167181500.slots = g_HsysSlots_167181530;
    g_HsysPool_167181500.count = 0;
    LinkSlots(g_HsysSlots_167181530, std::make_index_sequence<1>{});
    g_PakRegistry_16723FB30.types[0x1a].name = "highlight_system";
    g_PakRegistry_16723FB30.types[0x1a].cb0 = HsysLoad_1403F8A40;
    g_PakRegistry_16723FB30.types[0x1a].cb1 = HsysUnload_1403F8A70;
    g_PakRegistry_16723FB30.types[0x1a].load = HsysReplace_1403F8A80;
    g_PakRegistry_16723FB30.types[0x1a].tag = 0x73797368u;
    g_PakRegistry_16723FB30.types[0x1a].version = 5;
    g_PakRegistry_16723FB30.types[0x1a].pool = reinterpret_cast<Pool*>(&g_HsysPool_167181500);
    g_PakRegistry_16723FB30.types[0x1a].size = 0xd0;
    g_PakRegistry_16723FB30.types[0x1a].header = 0xd8;
    g_PakRegistry_16723FB30.types[0x1a].alignment = 8;
    g_PakRegistry_16723FB30.types[0x1a].flags = 2;
    g_HsysJobId_167ED848A = GetOrCreatePakJob(5, 0xffffffcu);

    InitializeSRWLock(g_GfxLock_14C1E13A8);
    InitializeConditionVariable(g_GfxCond0_14C1E13B0);
    InitializeConditionVariable(g_GfxCond1_14C1E13B8);
    g_GfxState0_14C1E13C0 = 0;
    g_GfxState1_14C1E13C8 = 0;
    g_GfxState2_14C1E13D0 = 0;
    g_GfxState3_14C1E13D8 = 0;
    g_GfxFlag_14C1E13E1 = 0;
    g_GfxThread_14C1E13A0 = CreateThread(nullptr, 0, GfxWorkerThread_1403F0230, nullptr, 0, nullptr);
    g_GfxInitialized_14C1E13E0 = 1;
}
}
