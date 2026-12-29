// @decomp-flags /GA
#include "tier0/platform.h"

namespace W10PerfStats
{

struct PerfBucket
{
    double m_dInterval;   // +0x00
    double m_dLastTime;   // +0x08
    double m_dMaxVal;     // +0x10
    bool   m_bReady;      // +0x18
    u8     pad19[0x07];
    double m_dReadyVal;   // +0x20
};
static_assert(sizeof(PerfBucket) == 0x28, "PerfBucket must be 0x28 bytes");

struct PerfRing
{
    u32   m_nHead;        // +0x00
    u32   m_nCount;       // +0x04
    float m_Samples[1024]; // +0x08
};
static_assert(sizeof(PerfRing) == 0x1008, "PerfRing must be 0x1008 bytes");

struct PerfState
{
    double     m_dPeakA;      // +0x00
    double     m_dPeakB;      // +0x08
    PerfBucket m_Buckets[4];  // +0x10..0xaf
    PerfRing   m_Rings[4];    // +0xb0..0x40cf
};

extern "C" float     g_flSampleA_14C1DB0AC;
extern "C" float     g_flSampleB_14C1DB0A4;
extern "C" PerfState g_PerfState_167174590;
extern "C" double    GetTime_140466C00();

FORCEINLINE void UpdateBucket(PerfBucket& b, double val)
{
    if (val > b.m_dMaxVal)
        b.m_dMaxVal = val;
    double deadline = b.m_dInterval + b.m_dLastTime;
    if (GetTime_140466C00() > deadline)
    {
        b.m_dReadyVal = b.m_dMaxVal;
        b.m_bReady = true;
        b.m_dLastTime = GetTime_140466C00();
        b.m_dMaxVal = 0.0;
    }
}

FORCEINLINE void FlushBucketToRing(PerfBucket& b, PerfRing& r)
{
    if (b.m_bReady)
    {
        double v = b.m_dReadyVal;
        b.m_dReadyVal = 0.0;
        b.m_bReady = false;
        r.m_nHead = (r.m_nHead + 1) & 0x3ffu;
        r.m_Samples[r.m_nHead] = (float)v;
        r.m_nCount = r.m_nCount + 1 < 1024 ? r.m_nCount + 1 : 1024;
    }
}

} // namespace W10PerfStats

using namespace W10PerfStats;

// Updates peak values, 4 windowed max-value PerfBuckets, and 1024-sample PerfRing history buffers.
// @decomp va=0x1403c6850 symbol=UpdatePerfHistory_1403C6850 status=cleaned name=UpdatePerfHistory subsys=rendering
extern "C" DECOMP_NOINLINE void UpdatePerfHistory_1403C6850()
{
    double valA = (double)g_flSampleA_14C1DB0AC;
    if (valA > g_PerfState_167174590.m_dPeakA)
        g_PerfState_167174590.m_dPeakA = valA;

    double valB = (double)g_flSampleB_14C1DB0A4;
    if (valB > g_PerfState_167174590.m_dPeakB)
        g_PerfState_167174590.m_dPeakB = valB;

    UpdateBucket(g_PerfState_167174590.m_Buckets[0], valA);
    UpdateBucket(g_PerfState_167174590.m_Buckets[1], valA);
    UpdateBucket(g_PerfState_167174590.m_Buckets[2], valB);
    UpdateBucket(g_PerfState_167174590.m_Buckets[3], valB);

    FlushBucketToRing(g_PerfState_167174590.m_Buckets[0], g_PerfState_167174590.m_Rings[0]);
    FlushBucketToRing(g_PerfState_167174590.m_Buckets[1], g_PerfState_167174590.m_Rings[1]);
    FlushBucketToRing(g_PerfState_167174590.m_Buckets[2], g_PerfState_167174590.m_Rings[2]);
    FlushBucketToRing(g_PerfState_167174590.m_Buckets[3], g_PerfState_167174590.m_Rings[3]);
}
