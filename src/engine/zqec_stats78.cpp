// @decomp-ltcg
// Collect current and peak usage for small, medium and large heap allocations.

#include "tier0/platform.h"

struct PageBucket
{
    byte pad[20];
    int count;
    byte reserved[72];
};

struct PagePools
{
    byte pad[0x420];
    PageBucket buckets[34];
};

extern "C" DECOMP_NOINLINE void CountPagedBytes_14045F3C0(const PagePools* pools, s64* total, s64* __restrict unused)
{
    *unused = 0;
    s64 size = 0;
    for (unsigned i = 0; i < 34; ++i)
        size += pools->buckets[i].count << 16;
    *total = size;
}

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
    size_t peak;
    unsigned flags;
    char padding[4];
    char lock[24];
    Segment segment;
};
extern "C" __declspec(noreturn) void Fatal_1411BEAF0();

extern "C" size_t g_Magic_167F4F510;

struct Info { size_t values[10]; };
struct Stat { const char* name; int value; };

extern "C" {
extern Stat g_Stats_14D40B540[64];
extern int g_Count_14D40B950;
extern size_t g_SmallPeak_1696CC5B0, g_MediumPeak_1696CC5A8;
extern Heap *g_Medium_14D40B948, *g_Large_14D40B940;
void CountSmall_14045F9C0(char*, s64*, s64*);
Info* Report_1404697F0(Info*, Heap*);
}
static FORCEINLINE void Push(const char* name, size_t bytes)
{
    if (g_Count_14D40B950 < 64)
    {
        g_Stats_14D40B540[g_Count_14D40B950].name = name;
        g_Stats_14D40B540[g_Count_14D40B950].value = int(bytes);
        ++g_Count_14D40B950;
    }
}
static FORCEINLINE Heap* Validate(Heap* heap)
{
    if (heap->magic != g_Magic_167F4F510)
        Fatal_1411BEAF0();
    return heap;
}

// @decomp va=0x1404624d0 symbol=GetStats_1404624D0 status=cleaned name=GetStats_1404624D0 subsys=engine_core
extern "C" DECOMP_NOINLINE int GetStats_1404624D0(char* self, Stat** out)
{
    if (!out)
        return 0;
    s64 used, unused;
    CountSmall_14045F9C0(self + 16, &used, &unused);
    size_t bytes = used;
    CountPagedBytes_14045F3C0(reinterpret_cast<PagePools*>(self + 0x10e0), &used, &unused);
    bytes += used;
    g_SmallPeak_1696CC5B0 = g_SmallPeak_1696CC5B0 > bytes ? g_SmallPeak_1696CC5B0 : bytes;
    g_Count_14D40B950 = 0;
    Push("SBH_cur", bytes);
    Push("SBH_max", g_SmallPeak_1696CC5B0);
    Info info, snapshot;
    info = *Report_1404697F0(&snapshot, Validate(g_Medium_14D40B948));
    bytes = info.values[7];
    g_MediumPeak_1696CC5A8 = g_MediumPeak_1696CC5A8 > bytes ? g_MediumPeak_1696CC5A8 : bytes;
    Push("MBH_cur", bytes);
    Push("MBH_max", g_MediumPeak_1696CC5A8);
    info = *Report_1404697F0(&snapshot, Validate(g_Large_14D40B940));
    Heap* heap = g_Large_14D40B940;
    if (heap->magic != g_Magic_167F4F510)
        Fatal_1411BEAF0();
    size_t current = heap->footprint;
    size_t peak = heap->peak;
    Push("LBH_cur", current);
    Push("LBH_max", peak);
    Push("LBH_arena", info.values[0]);
    Push("LBH_free", info.values[8]);
    *out = g_Stats_14D40B540;
    return g_Count_14D40B950;
}

