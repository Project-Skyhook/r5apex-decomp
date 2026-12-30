#include "tier0/pointer_bits.h"
// @decomp-ltcg
// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <intrin.h>
namespace
{
struct ParticleCollection;
extern "C" void SetControlPoint_1405A8B20(ParticleCollection*, int, const Vector*);
}

static FORCEINLINE float Remap(float speed, float minIn, float maxIn, float minOut, float maxOut)
{
    float value;
    if (minIn == maxIn)
        value = speed - maxIn >= 0.0f ? maxOut : minOut;
    else
    {
        float t = (speed - minIn) / (maxIn - minIn);
        t = _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(t), _mm_setzero_ps()), _mm_set_ss(1.0f)));
        value = (maxOut - minOut) * t + minOut;
    }
    return value;
}

namespace
{
struct RemapVolume
{
    byte prefix[0x70];
    int input;
    float inMin, inMax;
    int output;
    float outMin, outMax;
};

struct ParticleQuery
{
    void** vtable;

    void GetBounds(ParticleCollection* particles, int point, Vector* mins, Vector* maxs, Vector* origin)
    {
        using Fn = void (*)(ParticleQuery*, ParticleCollection*, int, Vector*, Vector*, Vector*);
        reinterpret_cast<Fn>(vtable[0xC0 / 8])(this, particles, point, mins, maxs, origin);
    }

    void DrawBounds(Vector* origin, Vector* mins, Vector* maxs)
    {
        using Fn = void (*)(ParticleQuery*, Vector*, Vector*, Vector*, int, int, int, int, bool, float);
        reinterpret_cast<Fn>(vtable[0x150 / 8])(this, origin, mins, maxs, 255, 128, 0, 25, false, 0.05f);
    }
};

struct ParticleManager
{
    byte pad[0x1a0];
    ParticleQuery* query;
};

struct DebugSetting
{
    byte pad[0x6c];
    int enabled;
};

extern "C" ParticleManager* g_ParticleManager_14D4E6D68;
extern "C" DebugSetting* g_DebugBounds_142347D38;
extern "C" float Powf_1411C57C0(float base, float exponent);
}

// @decomp va=0x140ad2420 symbol=RemapBoundsVolume_140AD2420 status=cleaned name=RemapBoundsVolume subsys=particles
extern "C" DECOMP_NOINLINE void RemapBoundsVolume_140AD2420(const RemapVolume* op, ParticleCollection* self)
{
    if (PointerOps::ThroughCarry(op)->output < 0)
        return;

    Vector mins, maxs;
    Vector origin;
    g_ParticleManager_14D4E6D68->query->GetBounds(self, op->input, &mins, &maxs, &origin);
    if (g_DebugBounds_142347D38->enabled)
        g_ParticleManager_14D4E6D68->query->DrawBounds(&origin, &mins, &maxs);

    float volume = (maxs.y - mins.y) * (maxs.x - mins.x) * (maxs.z - mins.z);
    float scale = Powf_1411C57C0(volume, 1.0f / 3.0f);
    Vector value = { Remap(scale, op->inMin, op->inMax, op->outMin, op->outMax), 0.0f, 0.0f };
    SetControlPoint_1405A8B20(self, op->output, &value);
}
