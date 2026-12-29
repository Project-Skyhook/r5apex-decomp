// Collect the active pack entries for background precaching.
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

namespace
{
struct Allocator
{
    void** methods;
    FORCEINLINE void* Alloc(size_t n)
    {
        return reinterpret_cast<void* (*)(Allocator*, size_t)>(methods[1])(this, n);
    }
    FORCEINLINE void Free(void* p)
    {
        reinterpret_cast<void (*)(Allocator*, void*)>(methods[5])(this, p);
    }
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* InitAllocator_140462930();
static FORCEINLINE Allocator* GetAllocator()
{
    auto* memory = g_Allocator_14D40B538;
    if (!memory)
        g_Allocator_14D40B538 = memory = InitAllocator_140462930();
    return memory;
}
struct Index
{
    unsigned value;
    static FORCEINLINE void* operator new[](size_t size) noexcept
    {
        return GetAllocator()->Alloc(size);
    }
};
struct Entry
{
    const char* dir;
    const char* name;
    const char* ext;
    byte gap[0x22];
    u16 dirLength, nameLength, extLength;
    byte flags;
    byte rest[15];
};
struct Pack
{
    int id;
    bool started;
    byte gap[0x233];
    int count;
    byte reserved[12];
    Entry* entries;
};
struct Lookup
{
    void* data;
    Entry* entry;
    void** cache;
    void* next;
};
struct Queue
{
    void (*job)();
    void* context;
    void* callback;
    u64 size;
    const char* name;
    u32 priority, batchSize, batchScale;
    byte active;
    byte pad[11];
    u64 limit;
    byte gap[56];
};
struct JobSystem
{
    u32 count, reserved, workers;
    byte pad[4];
    s64 active;
    byte gap[0x2d - 0x18];
    char next;
    byte reserved2[0x44c0 - 0x2e];
    Queue queues[64];
};
extern "C" JobSystem g_Jobs_167EDD940;
extern "C" void PrecacheTaskItem_1403997E0();
extern "C" bool Ready_140399EC0(Pack*);
extern "C" bool Help_14045BAC0(bool (*)(Pack*), Pack*, u64, u64);
extern "C" void HelpOrSleep_14045A1D0(bool (*)(Pack*), Pack*, u64, u64, void*, bool);
extern "C" void Reset_140399E10();
extern "C" bool Lookup_140399CE0(const char*, Lookup*);
extern "C" void JT_SetJobTypeAffinity(byte, u32, u32);
extern "C" const float One_1415BB7F4;
extern "C" __declspec(noalias) float Floor_141201848(float);
extern "C" int Submit_14045D0B0(byte, void*, void*, void*, u64, bool, unsigned);
extern "C" u32 g_Count_16710AA7C;
extern "C" Entry* g_Entries_167171090;
extern "C" Index* g_Indices_1671710A0;
extern "C" Pack* g_Pack_1671710A8;
extern "C" int g_Id_167170C80;
extern "C" byte g_Queue_14C198A99;
extern "C" bool g_Cancel_1671061C7;
extern "C" int g_Job_14171A9B0;
static_assert(sizeof(Queue) == 128, "Job queue size");
static_assert(sizeof(Entry) == 0x50, "Pack entry size");
}

// @decomp va=0x140399f80 symbol=Precache_140399F80 status=cleaned name=Pack_Precache subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Precache_140399F80(Pack* __restrict pack)
{
    if (!Help_14045BAC0(Ready_140399EC0, pack, ~u64(0), 0))
        HelpOrSleep_14045A1D0(Ready_140399EC0, pack, ~u64(0), 0, nullptr, true);
    Reset_140399E10();
    int count = pack->count;
    g_Count_16710AA7C = 0;
    g_Indices_1671710A0 = new Index[count];
    Entry* entry = pack->entries;
    g_Entries_167171090 = entry;
    for (unsigned i = 0; i < unsigned(count); ++i, ++entry)
    {
        char path[272];
        size_t dir = entry->dirLength;
        std::memcpy(path, entry->dir, dir);
        size_t name = entry->nameLength;
        path[dir] = '/';
        std::memcpy(path + dir + 1, entry->name, name);
        size_t ext = entry->extLength;
        u64 basename = dir + name;
        path[basename + 1] = '.';
        std::memcpy(path + basename + 2, entry->ext, ext);
        u64 length = _mm_cvtsi128_si64(_mm_cvtsi64_si128(ext + name + dir));
        path[length + 2] = 0;
        Lookup found;
        if ((entry->flags & 1) && Lookup_140399CE0(path, &found) && found.entry == entry && !*found.cache)
        {
            g_Indices_1671710A0[g_Count_16710AA7C].value = i;
            ++g_Count_16710AA7C;
        }
    }
    if (!g_Count_16710AA7C)
    {
        Index* indices = g_Indices_1671710A0;
        GetAllocator()->Free(indices);
        g_Indices_1671710A0 = nullptr;
        g_Entries_167171090 = nullptr;
        return;
    }
    g_Pack_1671710A8 = pack;
    g_Id_167170C80 = pack->id;
    if (!g_Queue_14C198A99)
    {
        unsigned id = byte(_InterlockedExchangeAdd8(&g_Jobs_167EDD940.next, 1));
        _InterlockedOr64(&g_Jobs_167EDD940.active, 1ULL << id);
        Queue& queue = g_Jobs_167EDD940.queues[u64(id)];
        queue.job = PrecacheTaskItem_1403997E0;
        queue.context = nullptr;
        queue.callback = nullptr;
        queue.name = "PrecacheTaskItem";
        g_Queue_14C198A99 = id;
        queue.priority = 1;
        queue.batchSize = 0;
        queue.batchScale = 0;
        queue.active = 0;
        queue.size = 0x20000;
        queue.limit = 0x400000;
        float workers = float(g_Jobs_167EDD940.workers);
        g_Jobs_167EDD940.queues[byte(id)].batchSize = 1;
        float one = One_1415BB7F4;
        float factor = (workers - one) * 10000000.f + one;
        float scale = Floor_141201848((one / factor) * 65536.0f);
        g_Jobs_167EDD940.queues[byte(id)].batchScale = unsigned(_mm_cvtss_f32(_mm_max_ss(_mm_set_ss(one), _mm_set_ss(scale))));
        JT_SetJobTypeAffinity(byte(id), 0xffffffc, 0xffffffc);
    }
    byte queue = g_Queue_14C198A99;
    g_Cancel_1671061C7 = false;
    pack->started = true;
    g_Job_14171A9B0 = Submit_14045D0B0(queue, nullptr, nullptr, nullptr, g_Count_16710AA7C, false, g_Jobs_167EDD940.queues[queue].batchSize);
}
