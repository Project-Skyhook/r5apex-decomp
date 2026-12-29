#include "tier0/platform.h"
#include <intrin.h>

namespace W8LeafB
{

// --- 0x14041b290 ---
struct BlendStateDesc
{
    u8 enabled;             // +0x00
    u8 pad01[3];
    u32 a04;                // +0x04
    u32 b08;                // +0x08
    u32 c0C;                // +0x0C
    u32 d10;                // +0x10
    u8 e14;                 // +0x14
    u8 pad15[3];
    u8 f18;                 // +0x18
    u8 pad19[3];
    u8 g1C;                 // +0x1C
};

extern "C" volatile u64 g_BlendKey_163fea320;
extern "C" u32 g_BlendFlag_163fea314;

// --- 0x140437a00 ---
static FORCEINLINE void Med3(u64* first, u64* mid, u64* last)
{
    if (*mid < *first)
    {
        u64 t = *mid;
        *mid = *first;
        *first = t;
    }
    if (*last < *mid)
    {
        u64 t = *last;
        *last = *mid;
        *mid = t;
        if (*mid < *first)
        {
            u64 t2 = *mid;
            *mid = *first;
            *first = t2;
        }
    }
}

// --- 0x1403d1900 ---
extern "C" u32 g_HashCount_1671fe3f0;
extern "C" u32 g_HashCap_1671fe3f4;
extern "C" u32* g_HashKeys_1671fe3f8;
extern "C" int* g_HashBuckets_1671fe400;
extern "C" u32 g_HashFree_1671fe408;
extern "C" u32 g_HashHigh_1671fe40c;
extern "C" u32 g_HashLastIdx_1671fe410;
extern "C" u32 g_HashLastBucket_1671fe414;
extern "C" u32 g_HashMask_1671fe418;

// --- 0x14043cca0 ---
struct LogEntry
{
    u64 key;
    u64 val;
};

struct LogBuf
{
    volatile long count;
    u32 pad04;
    LogEntry entries[1];
};

struct HashSlot20
{
    u64 key;                // +0x00
    u64 pad08;              // +0x08
    u64 val;                // +0x10
    u64 pad18;              // +0x18
};
static_assert(sizeof(HashSlot20) == 0x20, "HashSlot20 size");

struct RefPair
{
    u32 arrIdx;             // +0x00
    u32 byteOff;            // +0x04
};

struct FixupDesc
{
    u64 val;                // +0x00
    u8 pad08[0x30];
    u32 start38;            // +0x38
    u32 pad3C;
    u32 count40;            // +0x40
};

struct Lookup50
{
    u64 key;                // +0x00
    u8 pad08[0x48];
};
static_assert(sizeof(Lookup50) == 0x50, "Lookup50 size");

struct FrameCtx
{
    u8 pad00[0x578];
    u32 frame578;           // +0x578
    u32 pad57C;
    u32* remap580;          // +0x580
    u8** bases588;          // +0x588
    u8 pad590[0x38];
    Lookup50* lookup5C8;    // +0x5C8
    RefPair* refs5D0;       // +0x5D0
    u8 pad5D8[0x2A0];
    u32 lookupCount878;     // +0x878
};

struct GlobalTable
{
    u8 pad00[0x1000];
    HashSlot20 slots[0x40000]; // +0x1000 (size 0x800000)
    u8 pad801000[0x300090];
    u8 logPtrsB01090[1];       // +0xB01090 (stride 0xB8)
};

extern "C" GlobalTable g_Table_16723fb30;

} // namespace W8LeafB
using namespace W8LeafB;

// Ninther (for count > 40) or median-of-three pivot selection for u64 arrays.
// @decomp va=0x140437a00 symbol=GuessMedian_140437a00 status=cleaned name=GuessMedianU64 subsys=rendering
extern "C" DECOMP_NOINLINE void GuessMedian_140437a00(u64* first, u64* mid, u64* last)
{
    s64 count = last - first;
    if (count > 40)
    {
        s64 step = (count + 1) >> 3;
        s64 step2 = step * 2;
        Med3(first, first + step, first + step2);
        Med3(mid - step, mid, mid + step);
        Med3(last - step2, last - step, last);
        Med3(first + step, mid, last - step);
    }
    else
    {
        Med3(first, mid, last);
    }
}

