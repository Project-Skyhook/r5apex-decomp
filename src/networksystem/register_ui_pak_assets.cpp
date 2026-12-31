#include "tier0/platform.h"
#include <intrin.h>
#include <utility>

namespace PakUiInit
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
    u8 pad4[0x0c];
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
    u8 pad0[0x3c0];
    AssetType font;      // +0x3c0 (0x16723fef0)
    u8 pad400[0xbc0];
    AssetType uimg;      // +0xfc0 (0x167240af0)
    u8 pad1000[0xc979c0];
    u8 jobIds[4];        // +0xc989c0
    u8 priorities[4];    // +0xc989c4
    u32 affinities[4];   // +0xc989c8
};

struct UiHashTable
{
    u32 count;       // +0x00 (0x14c05f298)
    u32 capacity;    // +0x04 (0x14c05f29c)
    void* entries;   // +0x08 (0x14c05f2a0)
    void* buckets;   // +0x10 (0x14c05f2a8)
    u64 field18;     // +0x18 (0x14c05f2b0)
    u64 field20;     // +0x20 (0x14c05f2b8)
    u32 mask;        // +0x28 (0x14c05f2c0)
    u32 pad2c;
    u8 lock[0x28];   // +0x30 (0x14c05f2c8)
};

extern "C" void* Memset_14119FFD0(void*, int, size_t);
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(void*);
extern "C" Allocator g_Allocator_14171C180;
extern "C" void Create_14043BF30();
extern "C" void Destroy_14043C0F0();
extern "C" void SlotCbA_14043C220();
extern "C" void SlotCbB_14043C270();
extern "C" void PakDispatchLoad_14043D200();
extern "C" void PakRegisterAsset_14043CAB0(
    u32 tag, u32 ver, const char* name, void* fnLoad,
    void* fnA, void* fnB, Pool* pool,
    u64 size, u64 header, u64 align, u32 flags, u32 affinity);

extern "C" void FontCb0_1402F3460();
extern "C" void FontCb1_1402F3860();
extern "C" void FontLoad_1402F3870();
extern "C" void UimgCb0_1402F3970();
extern "C" void UimgCb1_1402F39B0();
extern "C" void UimgLoad_1402F39C0();
extern "C" void UiLoad_1402F3CC0();

extern "C" UiHashTable g_UiHash_14C05F298;
extern "C" u8 g_UiHashEntries_14C03F298[];
extern "C" u8 g_UiHashBuckets_14C04F298[];
extern "C" SlotPool g_FontPool_1670F5970;
extern "C" SlotNode<0x30> g_FontSlots_1670F4C30[4];
extern "C" AssetType g_FontType_16723FEF0;
extern "C" SlotPool g_UimgPool_1670F4CF0;
extern "C" SlotNode<0x48> g_UimgSlots_1670F5060[30];
extern "C" AssetType g_UimgType_167240AF0;
extern "C" Pool g_UiPool_1670F4EA8;
extern "C" PakRegistry g_PakRegistry_16723FB30;
extern "C" JobSystem g_Jobs_167EDD940;
extern "C" u8 g_FontJobId_167ED847F;
extern "C" u8 g_UimgJobId_167ED84AF;

extern "C" u32 g_UiVer_14C01BB8C;
extern "C" u8 g_UiFlags_14C03F100[13];
extern "C" u8 g_UiBuf_14C05F2D0[0x100];
extern "C" u64 g_UiMasks_14C05F3D0[4];

template<size_t Stride, size_t... I>
static DECOMP_FORCEINLINE void LinkSlots(SlotNode<Stride>* slots, std::index_sequence<I...>)
{
    int unused[] = { (slots[I].next = static_cast<u32>(I + 1), 0)... };
    (void)unused;
}

static FORCEINLINE u8 GetOrCreatePakJob(u8 priority, u32 affinity)
{
    u32 slot = 0;
    for (;; ++slot)
    {
        if (g_PakRegistry_16723FB30.priorities[slot] == priority &&
            g_PakRegistry_16723FB30.affinities[slot] == affinity)
        {
            return g_PakRegistry_16723FB30.jobIds[slot];
        }
        if (g_PakRegistry_16723FB30.jobIds[slot] == 0)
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
            {
                _InterlockedOr64(&g_Jobs_167EDD940.affinities[i].maskA, mask);
                _InterlockedOr64(&g_Jobs_167EDD940.affinities[i].maskB, mask);
            }
            else
            {
                _InterlockedAnd64(&g_Jobs_167EDD940.affinities[i].maskA, invMask);
                _InterlockedAnd64(&g_Jobs_167EDD940.affinities[i].maskB, invMask);
            }
            ++i;
        } while (i < g_Jobs_167EDD940.workers);
    }

    g_PakRegistry_16723FB30.priorities[slot] = priority;
    g_PakRegistry_16723FB30.affinities[slot] = affinity;
    g_PakRegistry_16723FB30.jobIds[slot] = id;
    return id;
}

// @decomp va=0x1402f4010 symbol=RegisterUiPakAssets_1402F4010 status=cleaned name=RegisterUiPakAssets_1402F4010 subsys=network
extern "C" DECOMP_NOINLINE void RegisterUiPakAssets_1402F4010()
{
    g_UiHash_14C05F298.capacity = 0x2000;
    g_UiHash_14C05F298.count = 0;
    g_UiHash_14C05F298.entries = g_UiHashEntries_14C03F298;
    g_UiHash_14C05F298.buckets = g_UiHashBuckets_14C04F298;
    g_UiHash_14C05F298.mask = 0x3fff;
    Memset_14119FFD0(g_UiHashBuckets_14C04F298, -1, 0x10000);
    g_UiHash_14C05F298.field18 = 0;
    g_UiHash_14C05F298.field20 = 0;
    InitializeSRWLock(g_UiHash_14C05F298.lock);

    g_FontPool_1670F5970.callbackA = SlotCbA_14043C220;
    g_FontPool_1670F5970.callbackB = SlotCbB_14043C270;
    g_FontPool_1670F5970.head = 0;
    g_FontPool_1670F5970.mask = 3;
    g_FontPool_1670F5970.stride = 0x30;
    g_FontPool_1670F5970.capacity = 4;
    g_FontPool_1670F5970.slots = g_FontSlots_1670F4C30;
    g_FontPool_1670F5970.count = 0;
    LinkSlots(g_FontSlots_1670F4C30, std::make_index_sequence<4>{});

    g_PakRegistry_16723FB30.font.tag = 0x746e6f66;
    g_PakRegistry_16723FB30.font.version = 7;
    g_PakRegistry_16723FB30.font.name = "UI font atlas";
    g_PakRegistry_16723FB30.font.cb0 = FontCb0_1402F3460;
    g_PakRegistry_16723FB30.font.cb1 = FontCb1_1402F3860;
    g_PakRegistry_16723FB30.font.load = FontLoad_1402F3870;
    g_PakRegistry_16723FB30.font.pool = reinterpret_cast<Pool*>(&g_FontPool_1670F5970);
    g_PakRegistry_16723FB30.font.size = 0x28;
    g_PakRegistry_16723FB30.font.header = 0x30;
    g_PakRegistry_16723FB30.font.alignment = 8;
    g_PakRegistry_16723FB30.font.flags = 2;
    g_FontJobId_167ED847F = GetOrCreatePakJob(5, ~0u);

    g_UimgPool_1670F4CF0.callbackA = SlotCbA_14043C220;
    g_UimgPool_1670F4CF0.callbackB = SlotCbB_14043C270;
    g_UimgPool_1670F4CF0.head = 0;
    g_UimgPool_1670F4CF0.mask = 0x1d;
    g_UimgPool_1670F4CF0.stride = 0x48;
    g_UimgPool_1670F4CF0.capacity = 0x1e;
    g_UimgPool_1670F4CF0.slots = g_UimgSlots_1670F5060;
    g_UimgPool_1670F4CF0.count = 0;
    LinkSlots(g_UimgSlots_1670F5060, std::make_index_sequence<30>{});

    g_PakRegistry_16723FB30.uimg.tag = 0x676d6975;
    g_PakRegistry_16723FB30.uimg.version = 10;
    g_PakRegistry_16723FB30.uimg.name = "UI image atlas";
    g_PakRegistry_16723FB30.uimg.cb0 = UimgCb0_1402F3970;
    g_PakRegistry_16723FB30.uimg.cb1 = UimgCb1_1402F39B0;
    g_PakRegistry_16723FB30.uimg.load = UimgLoad_1402F39C0;
    g_PakRegistry_16723FB30.uimg.pool = reinterpret_cast<Pool*>(&g_UimgPool_1670F4CF0);
    g_PakRegistry_16723FB30.uimg.size = 0x40;
    g_PakRegistry_16723FB30.uimg.header = 0x48;
    g_PakRegistry_16723FB30.uimg.alignment = 8;
    g_PakRegistry_16723FB30.uimg.flags = 2;
    g_UimgJobId_167ED84AF = GetOrCreatePakJob(5, ~0u);

    unsigned long bit;
    g_UiPool_1670F4EA8.create = Create_14043BF30;
    g_UiPool_1670F4EA8.destroy = Destroy_14043C0F0;
    g_UiPool_1670F4EA8.capacity = 0x32;
    g_UiPool_1670F4EA8.stride = 0x78;
    g_UiPool_1670F4EA8.shift = _BitScanReverse(&bit, 8) ? bit : ~0u;
    g_UiPool_1670F4EA8.count = 0;
    g_UiPool_1670F4EA8.alignment = 8;
    g_UiPool_1670F4EA8.alignmentHi = 0;
    g_UiPool_1670F4EA8.data = g_Allocator_14171C180.Allocate(&g_Allocator_14171C180, 0x40, 8);
    g_UiPool_1670F4EA8.allocator = &g_Allocator_14171C180;

    PakRegisterAsset_14043CAB0(
        0x6975, 0x27, "UI",
        UiLoad_1402F3CC0, nullptr, nullptr,
        &g_UiPool_1670F4EA8, 0x68, 0x78, 8, 5, ~0u);

    g_UiVer_14C01BB8C = 0x22ef;
    for (int i = 0; i < 13; ++i)
        g_UiFlags_14C03F100[i] = 1;
    Memset_14119FFD0(g_UiBuf_14C05F2D0, 0, 0x100);
    for (int i = 0; i < 4; ++i)
        g_UiMasks_14C05F3D0[i] = 0x0505050505050505ULL;
}
}
