// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>
#include <random>
#include <math.h>

// --- Merged from zq2e_static_prop_jobs.cpp ---
namespace src_m0 {
namespace
{
using Callback = void (*)();
struct JobType
{
    Callback run;
    void* data;
    void* context;
    u64 stack;
    const char* label;
    u64 flags;
    unsigned count;
    bool serial;
    byte pad[11];
    u64 budget;
    byte tail[56];
};

struct CommandLine
{
    int (**methods)(CommandLine*, const char*);
};
extern "C"
{
    extern CommandLine g_CommandLine_141F07600;
    extern bool g_CommandLineReady_167208B0D;
    extern volatile char g_TypeCount_167EDD977;
    extern volatile __int64 g_TypeMask_167EDD950;
    extern JobType g_JobTypes_167EE1E00[];
    extern byte g_GatherProps_14B383390;
    extern byte g_SecondPass_14B383394;
    extern byte g_ShadowPass_14B383395;
    struct JobSystem
    {
        byte data[0x44ec];
        struct Limits
        {
            unsigned minimum, maximum;
            byte rest[120];
        } limits[64];
    };
    extern JobSystem g_Jobs_167EDD940;
    extern unsigned g_Threads_167EDD948;
    void GatherLegacy_14029BEF0();
    void ShadowLegacy_14029C740();
    void Gather_14029CE40();
    void Shadow_14029D780();
    void FirstPass_140291780();
    float Floor_141201848(float);
}

FORCEINLINE byte RegisterJob(Callback run, const char* label)
{
    unsigned id = byte(_InterlockedExchangeAdd8(&g_TypeCount_167EDD977, 1));
    _InterlockedOr64(&g_TypeMask_167EDD950, 1ull << id);
    JobType& type = g_JobTypes_167EE1E00[id];
    type.run = run;
    type.data = nullptr;
    type.context = nullptr;
    type.flags = 11;
    type.count = 0;
    type.serial = false;
    type.stack = 0x20000;
    type.label = label;
    type.budget = 0x400000;
    return byte(id);
}
}

// @decomp va=0x14028fb80 symbol=RegisterStaticPropJobs status=cleaned name=RegisterStaticPropJobs subsys=engine_core
extern "C" DECOMP_NOINLINE bool RegisterStaticPropJobs()
{
    CommandLine* cmd = &g_CommandLine_141F07600;
    if (!g_CommandLineReady_167208B0D)
        cmd = nullptr;
    if (cmd->methods[11](cmd, "-force_old_gather_props"))
    {
        g_SecondPass_14B383394 = RegisterJob(GatherLegacy_14029BEF0, "Gather static props second pass");
        g_ShadowPass_14B383395 = RegisterJob(ShadowLegacy_14029C740, "Gather static props second pass use shadow lod");
    }
    else
    {
        g_SecondPass_14B383394 = RegisterJob(Gather_14029CE40, "Gather static props second pass");
        g_ShadowPass_14B383395 = RegisterJob(Shadow_14029D780, "Gather static props second pass use shadow lod");
    }

    byte id = RegisterJob(FirstPass_140291780, "Gather static props");
    unsigned threads = g_Threads_167EDD948;

    size_t slot = _mm_cvtsi128_si32(_mm_cvtsi32_si128(id));
    g_GatherProps_14B383390 = byte(slot);
    g_Jobs_167EDD940.limits[slot].minimum = 8;
    float scale = 1.0f / ((float(threads) - 1.0f) * 2.25f + 1.0f);
    float count = Floor_141201848(scale * 65536.0f);
    g_Jobs_167EDD940.limits[slot].maximum = unsigned(_mm_cvtss_f32(_mm_max_ss(_mm_set_ss(1.0f), _mm_set_ss(count))));
    return true;
}
} // namespace src_m0

// --- Merged from zqec_hex44.cpp ---
namespace src_m1 {
extern "C" float Floor_141201848(float);

static FORCEINLINE unsigned Noise(u64 key)
{
    unsigned hash = _rotl(unsigned(key) * 0xcc9e2d51u, 15) * 0x1b873593u;
    hash = _rotl(hash, 13) * 5 + 0xe6546b64u;
    hash ^= _rotl(unsigned(key >> 32) * 0xcc9e2d51u, 15) * 0x1b873593u;
    hash = _rotl(hash, 13) * 5 + 0xe6546b64u;
    hash ^= 8;
    hash ^= hash >> 16;
    hash *= 0x85ebca6bu;
    hash ^= hash >> 13;
    hash *= 0xc2b2ae35u;
    return (hash ^ (hash >> 16)) & 1023;
}

namespace
{
struct HexCell { float center[2]; };

static FORCEINLINE float CellEdge(const float* point, float time, HexCell& cell)
{
    float zoom = time * 0.25f + 0.1f;
    float x = (point[0] - 13.f) * zoom + 0.33f;
    float y = ((point[1] - time * 16.f) * zoom - 0.25f) * 1.1547005f;
    x -= y * 0.5f;
    int a = int(Floor_141201848(x));
    int b = int(Floor_141201848(y));
    x -= a;
    y -= b;

    float edge;
    switch (((a - b) % 3 + 3) % 3)
    {
    case 0:
        edge = x + y;
        if (edge > 1.f)
        {
            ++a;
            ++b;
            edge = 2.f - edge;
        }
        break;
    case 1:
        ++b;
        edge = x + y < 1.f ? 1.f - y : x;
        break;
    case 2:
        ++a;
        edge = x + y < 1.f ? 1.f - x : y;
        break;
    default:
        return 0.f;
    }
    cell.center[0] = a + 0.5f * b;
    cell.center[1] = 0.8660254f * b;
    return edge;
}
}

// @decomp va=0x1402b3cb0 symbol=ChromaHex_1402B3CB0 status=cleaned name=sub_1402b3cb0 subsys=engine_core
extern "C" float ChromaHex_1402B3CB0(const float* point, float time)
{
    HexCell cell;
    float edge = CellEdge(point, time, cell);
    u64 key;
    memcpy(&key, cell.center, sizeof(key));
    float progress = time * 1.15f - Noise(key) * (0.15f / 1024.f);
    progress = _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(progress), _mm_setzero_ps()), _mm_set_ss(1.f)));
    float size;
    if (progress < 0.15f)
        size = progress / 0.15f;
    else if (progress < 0.65f)
        size = 1.f - ((progress - 0.15f) * 2.f) * 0.25f;
    else
        size = (1.f - progress) * 0.75f / 0.35f;
    return edge < size * 0.85f ? 1.f : 0.f;
}
} // namespace src_m1

// --- Merged from zqec_mt44.cpp ---
namespace src_m2 {
// @decomp va=0x1401f10a0 symbol=??$generate_canonical@N$0DF@V?$mersenne_twister_engine@_K$0EA@$0BDI@$0JM@$0BP@$0?EKPNJAKFFGJJOGBH@$0BN@$0FFFFFFFFFFFFFFFF@$0BB@$0HBNGHPPPONKGAAAA@$0CF@$0?IBBCAAAAAAAAA@$0CL@$0FIFBPECNEMJFHPCN@@std@@@std@@YANAEAV?$mersenne_twister_engine@_K$0EA@$0BDI@$0JM@$0BP@$0?EKPNJAKFFGJJOGBH@$0BN@$0FFFFFFFFFFFFFFFF@$0BB@$0HBNGHPPPONKGAAAA@$0CF@$0?IBBCAAAAAAAAA@$0CL@$0FIFBPECNEMJFHPCN@@0@@Z status=cleaned name=std::generate_canonical subsys=engine_core
template double std::generate_canonical<double, 53, std::mt19937_64>(std::mt19937_64&);
} // namespace src_m2

// --- Merged from zqec_near70.cpp ---
namespace src_m3 {
struct Vector
{
    float x, y, z;
};

struct Source
{
    unsigned flags;
    Vector center;
    float radius;
    byte pad[60];
};

struct Result
{
    byte pad[76];
    unsigned packed;
};

struct Candidate
{
    unsigned index;
    float distance;
};

extern "C" unsigned g_Active_14B37BD20;
extern "C" Source g_Sources_16073A2C0[];

static FORCEINLINE void InsertCandidate(Candidate* candidates, unsigned& count, unsigned index, float d)
{
    candidates[count].index = index;
    candidates[count].distance = d;
    if (count < 4)
    {
        ++count;
        return;
    }
    for (size_t i = 1; i < 5; ++i)
    {
        if (candidates[i].distance >= candidates[i - 1].distance)
            continue;
        Candidate item = candidates[i];
        size_t j = i;
        do
        {
            candidates[j] = candidates[j - 1];
            --j;
        } while (j && candidates[j - 1].distance > item.distance);
        candidates[j] = item;
    }
}

// @decomp va=0x1402434e0 symbol=SelectNearest_1402434E0 status=cleaned name=sub_1402434e0 subsys=engine_core
extern "C" void SelectNearest_1402434E0(const Vector* origin, float radius, Result* result, unsigned required, unsigned excluded)
{
    Candidate candidates[5];
    unsigned count = 0;
    unsigned mask = g_Active_14B37BD20;
    while (mask)
    {
        unsigned long index;
        _BitScanForward(&index, mask);
        mask &= ~(1u << index);
        const Source& source = g_Sources_16073A2C0[int(index)];
        if ((source.flags & excluded) || (source.flags & required) != required)
            continue;
        float dx = source.center.x - origin->x;
        float dy = source.center.y - origin->y;
        float dz = source.center.z - origin->z;
        float d = dx * dx + dy * dy + dz * dz;
        float range = radius + source.radius;
        if (d > range * range)
            continue;
        InsertCandidate(candidates, count, index, d);
    }
    unsigned packed = 0;
    for (unsigned i = 0; i < count; ++i)
        packed = (packed << 8) | candidates[i].index | 0x80;
    result->packed = packed;
}

// @decomp va=0x140201630 symbol=SelectContainingSources_140201630 status=cleaned subsys=engine_core
extern "C" void SelectContainingSources_140201630(const Vector* origin, Result* result)
{
    Candidate candidates[5];
    unsigned count = 0;
    unsigned mask = g_Active_14B37BD20;
    while (mask)
    {
        unsigned long index;
        _BitScanForward(&index, mask);
        mask &= ~(1u << index);
        float dx = g_Sources_16073A2C0[int(index)].center.x - origin->x;
        float dy = g_Sources_16073A2C0[int(index)].center.y - origin->y;
        float dz = g_Sources_16073A2C0[int(index)].center.z - origin->z;
        float d = dx * dx + dy * dy + dz * dz;
        float range = g_Sources_16073A2C0[int(index)].radius;
        if (d > range * range)
            continue;
        InsertCandidate(candidates, count, index, d);
    }
    unsigned packed = 0;
    for (unsigned i = 0; i < count; ++i)
        packed = (packed << 8) | candidates[i].index | 0x80;
    result->packed = packed;
}
} // namespace src_m3

// --- Merged from zqec_rad43.cpp ---
namespace src_m4 {
extern "C" float Sqrt_141203A58(float);
extern "C" float Atan2_1412003A4(float, float);
extern "C" float Floor_141201848(float);

static FORCEINLINE unsigned Noise(unsigned key)
{
    unsigned hash = _rotl(key * 0xcc9e2d51u, 15) * 0x1b873593u;
    hash = _rotl(hash, 13) * 5 + 0xe6546b64u;
    hash ^= 4;
    hash ^= hash >> 16;
    hash *= 0x85ebca6bu;
    hash ^= hash >> 13;
    hash *= 0xc2b2ae35u;
    return (hash ^ (hash >> 16)) & 1023;
}

// @decomp va=0x1402b49c0 symbol=ChromaRadialNoise_1402B49C0 status=cleaned name=sub_1402b49c0 subsys=engine_core
extern "C" float ChromaRadialNoise_1402B49C0(const float* point, float time)
{
    float x = point[0] - 10.0f;
    float y = (point[1] - 12.0f) * 2.0f;
    float distance = Sqrt_141203A58(x * x + y * y) / 15.f;
    float radius = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(distance)));
    float angle = Atan2_1412003A4(y, x) * 5.0f;
    radius = radius * 2.5f - time * 10.0f;
    int ring = int(Floor_141201848(radius));
    if (ring & 1)
        angle += 0.5f;
    angle += Noise(ring) * 0.3f / 1024.0f;
    int sector = int(Floor_141201848(angle));
    float dy = Noise((unsigned(sector) << 10) | ring) * 0.2f / 1024.0f - 0.1f;
    float dx = Noise((unsigned(ring) << 10) | sector) * 0.2f / 1024.0f - 0.1f;
    if (float(fabs(double(dx + angle - sector - 0.5f))) > 0.2f)
        return 0.0f;
    if (float(fabs(double(dy + radius - ring - 0.5f))) > 0.4f)
        return 0.0f;
    return 1.0f;
}
} // namespace src_m4
