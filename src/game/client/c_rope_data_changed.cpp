#include "tier0/platform.h"
#include <emmintrin.h>

namespace
{
struct Rope
{
    struct Methods
    {
        void* reserved[116];
        void (*ScheduleThink)(Rope*, float);
    }* methods;
};

struct RopeNetworkable
{
    byte reserved0[0xb38];
    byte flags;
    byte reserved1[3];
    int materialIndex;
    byte reserved2[0xb68 - 0xb40];
    unsigned pointCount;
    byte reserved3[4];
    float segmentLength;
    float segmentLengthSquared;
    u32 cachedFlags;
    byte reserved4[0xb90 - 0xb7c];
    float exponent;
    byte reserved5[4];
    float cachedScale;
    volatile float derivedScale;
    byte reserved6[0xe04 - 0xba0];
    volatile int ropeLength;
    byte reserved7[4];
    volatile u32 networkFlags;
    float scale;
    volatile int slack;
    byte reserved8[0xeb9 - 0xe18];
    byte dirty;
};

struct StringTable
{
    struct Methods
    {
        void* reserved0[4];
        int (*Count)(StringTable*);
        void* reserved1[5];
        const char* (*Lookup)(StringTable*, int);
    }* methods;
};

extern "C" StringTable* g_MaterialNames_14D413E38;
extern "C" void OnBaseDataChanged_14061DF10(RopeNetworkable*, int);
extern "C" float Pow_1411C57C0(float, float);
extern "C" char* Copy_1411BD6D0(char*, const char*, size_t);
extern "C" void InitRopeMaterial_1406C3AE0(Rope*, const char*);

static FORCEINLINE const char* GetRopeMaterial(int index)
{
    if (index != g_MaterialNames_14D413E38->methods->Count(g_MaterialNames_14D413E38) - 1)
    {
        const char* nameInput = g_MaterialNames_14D413E38->methods->Lookup(g_MaterialNames_14D413E38, index);
        const unsigned __int64 nameBits = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<unsigned __int64>(nameInput)));
        const char* name = reinterpret_cast<const char*>(nameBits);
        if (name)
            return name;
    }
    return "missing_rope_material";
}
}

// @decomp va=0x1406c3980 symbol=OnRopeDataChanged_1406C3980 status=cleaned name=C_RopeKeyframe::OnDataChanged subsys=client_entities
extern "C" DECOMP_NOINLINE void OnRopeDataChanged_1406C3980(RopeNetworkable* networkable, int updateType)
{
    OnBaseDataChanged_14061DF10(networkable, updateType);
    networkable->dirty |= 2;
    auto* rope = reinterpret_cast<Rope*>(reinterpret_cast<byte*>(networkable) - 0x18);
    const int nextThink = networkable->flags & 8 ? -1293 : -1;
    rope->methods->ScheduleThink(rope, static_cast<float>(nextThink));

    if (updateType != 1)
    {
        const float scale = networkable->scale;
        const float exponent = networkable->exponent;
        networkable->cachedScale = scale;
        networkable->derivedScale = Pow_1411C57C0(scale, exponent);
        networkable->cachedFlags = networkable->networkFlags;
        const auto lengthBits = (static_cast<unsigned>(networkable->ropeLength) - 100u) + static_cast<unsigned>(networkable->slack);
        const int length = static_cast<int>(lengthBits);
        const float ratio = static_cast<float>(length) / static_cast<float>(networkable->pointCount - 1);
        const float segmentLength = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(ratio), _mm_setzero_ps()));
        networkable->segmentLength = segmentLength;
        networkable->segmentLengthSquared = segmentLength * segmentLength;
    }
    else
    {
        const int index = networkable->materialIndex;
        const char* name = GetRopeMaterial(index);
        char buffer[512];
        Copy_1411BD6D0(buffer, name, sizeof(buffer));
        buffer[511] = 0;
        InitRopeMaterial_1406C3AE0(rope, buffer);
    }
}
