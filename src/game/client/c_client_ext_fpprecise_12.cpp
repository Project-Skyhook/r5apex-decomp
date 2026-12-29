// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from ce5_view_punch_140807080_large.cpp ---
namespace src_u0 {
// ---------------------------------------------------------------------------
// Source Engine client entities: ViewPunch.
// ---------------------------------------------------------------------------

namespace ClientViewPunch
{
struct RandomStream
{
    virtual void SetSeed(int) = 0;
    virtual void Reserved() = 0;
    virtual float RandomFloat(float, float) = 0;
};
struct Vector { float x,y,z; };
struct Player
{
    byte data[0x20b0];
    Vector velocity, angles, localVelocity;
    byte pad[0x2240 - 0x20d4];
    byte* settings;
};
extern "C" RandomStream* g_Random_14D415020;
extern "C" int g_Seed_14171FB20;
extern "C" int SharedSeed_140C40FC0(int, int, int);
extern "C" bool g_Predicting_1423312E8;
extern "C" bool g_FirstPrediction_1423312F8;
extern "C" byte g_Effects_141F06DE0[];
extern "C" void Play_1409A68F0(const char*, void*, int);
extern "C" Vector g_ZeroAngles_167215070;

static FORCEINLINE float Sample(int key)
{
    RandomStream* stream = g_Random_14D415020;
    stream->SetSeed(SharedSeed_140C40FC0(g_Seed_14171FB20, key, 0));
    return stream->RandomFloat(-.5f, .5f);
}

static FORCEINLINE void Apply(Player* player, Vector value)
{
    player->velocity.x += value.x * 20.f;
    player->velocity.y += value.y * 20.f;
    player->velocity.z += value.z * 20.f;
    player->localVelocity.x += value.x * .2f * 20.f;
    player->localVelocity.y += value.y * .2f * 20.f;
    player->localVelocity.z += value.z * .2f * 20.f;
    player->angles.x += g_ZeroAngles_167215070.x;
    player->angles.y += g_ZeroAngles_167215070.y;
    player->angles.z += g_ZeroAngles_167215070.z;
}

extern "C" u32 g_EffectOffset_142387660;

// @decomp va=0x140807080 symbol=ViewPunch_140807080 status=cleaned name=ViewPunch subsys=client_entities
extern "C" DECOMP_NOINLINE void ViewPunch_140807080(Player* player)
{
    float x = Sample(0x76704A58);
    float y = Sample(0x76704A59);
    float z = Sample(0x76704A5A);
    Apply(player, {2.f + x, 0.f + y, .9f + z * .5f});
    _ReadWriteBarrier();
    const char* effect = *reinterpret_cast<const char**>(player->settings + g_EffectOffset_142387660);
    if ((!g_Predicting_1423312E8 || g_FirstPrediction_1423312F8) && *effect)
        Play_1409A68F0(effect, g_Effects_141F06DE0, 0);
}
}
} // namespace src_u0

// --- Merged from ce5_view_punch_1408082f0_large.cpp ---
namespace src_u1 {
// ---------------------------------------------------------------------------
// Source Engine client entities: ViewPunch.
// ---------------------------------------------------------------------------

namespace ClientViewPunch
{
struct RandomStream
{
    virtual void SetSeed(int) = 0;
    virtual void Reserved() = 0;
    virtual float RandomFloat(float, float) = 0;
};
struct Vector { float x,y,z; };
struct Player
{
    byte data[0x20b0];
    Vector velocity, angles, localVelocity;
    byte pad[0x2240 - 0x20d4];
    byte* settings;
};
extern "C" RandomStream* g_Random_14D415020;
extern "C" int g_Seed_14171FB20;
extern "C" int SharedSeed_140C40FC0(int, int, int);
extern "C" bool g_Predicting_1423312E8;
extern "C" bool g_FirstPrediction_1423312F8;
extern "C" byte g_Effects_141F06DE0[];
extern "C" void Play_1409A68F0(const char*, void*, int);
extern "C" Vector g_ZeroAngles_167215070;

static FORCEINLINE float Sample(int key)
{
    RandomStream* stream = g_Random_14D415020;
    stream->SetSeed(SharedSeed_140C40FC0(g_Seed_14171FB20, key, 0));
    return stream->RandomFloat(-.5f, .5f);
}

static FORCEINLINE void Apply(Player* player, Vector value)
{
    player->velocity.x += value.x * 20.f;
    player->velocity.y += value.y * 20.f;
    player->velocity.z += value.z * 20.f;
    player->localVelocity.x += value.x * .2f * 20.f;
    player->localVelocity.y += value.y * .2f * 20.f;
    player->localVelocity.z += value.z * .2f * 20.f;
    player->angles.x += g_ZeroAngles_167215070.x;
    player->angles.y += g_ZeroAngles_167215070.y;
    player->angles.z += g_ZeroAngles_167215070.z;
}

extern "C" u32 g_EffectOffset_142386788;

// @decomp va=0x1408082f0 symbol=ViewPunch_1408082F0 status=cleaned name=ViewPunch subsys=client_entities
extern "C" DECOMP_NOINLINE void ViewPunch_1408082F0(Player* player)
{
    float x = Sample(0x76704A58);
    float y = Sample(0x76704A59);
    float z = Sample(0x76704A5A);
    Apply(player, {10.f + x * 3.f, 0.f + y * 10.f, 0.f + z * 10.f});
    _ReadWriteBarrier();
    const char* effect = *reinterpret_cast<const char**>(player->settings + g_EffectOffset_142386788);
    if ((!g_Predicting_1423312E8 || g_FirstPrediction_1423312F8) && *effect)
        Play_1409A68F0(effect, g_Effects_141F06DE0, 0);
}
}
} // namespace src_u1

// --- Merged from ce6_cosine_ease.cpp ---
namespace src_u2 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CosineEase.
// ---------------------------------------------------------------------------

// @decomp va=0x1408cc620 symbol=CosineEase status=cleaned name=CosineEase subsys=client_entities
extern "C" DECOMP_NOINLINE float CosineEase(float fraction)
{
    __m128 scaled = _mm_set1_ps(fraction * 3.1415927410125732f);
    __m128 angle = _mm_add_ps(_mm_shuffle_ps(scaled, scaled, 0), _mm_set_ss(1.5707963705062866f));
    __m128i quadrant = _mm_cvtps_epi32(_mm_mul_ps(_mm_set1_ps(0.6366197466850281f), angle));
    __m128 quadrantFloat = _mm_cvtepi32_ps(quadrant);
    __m128i parity = _mm_and_si128(_mm_set1_epi32(1), quadrant);
    __m128i sign = _mm_and_si128(_mm_set1_epi32(2), quadrant);
    __m128 selectSine = _mm_castsi128_ps(_mm_cmpeq_epi32(parity, _mm_setzero_si128()));
    sign = _mm_slli_epi32(sign, 30);

    angle = _mm_sub_ps(angle, _mm_mul_ps(_mm_set1_ps(1.57080078125f), quadrantFloat));
    angle = _mm_sub_ps(angle, _mm_mul_ps(_mm_set1_ps(-4.453584551811218e-6f), quadrantFloat));
    angle = _mm_sub_ps(angle, _mm_mul_ps(_mm_set1_ps(-8.705515197604541e-10f), quadrantFloat));
    __m128 square = _mm_mul_ps(angle, angle);

    __m128 cosine = _mm_mul_ps(_mm_set1_ps(2.468598904670216e-5f), square);
    cosine = _mm_add_ps(cosine, _mm_set1_ps(-0.0013888815883547068f));
    cosine = _mm_add_ps(_mm_mul_ps(cosine, square), _mm_set1_ps(0.0416666604578495f));
    cosine = _mm_add_ps(_mm_mul_ps(cosine, square), _mm_set1_ps(-0.5f));
    cosine = _mm_add_ps(_mm_mul_ps(cosine, square), _mm_set1_ps(1.0f));
    cosine = _mm_andnot_ps(selectSine, cosine);

    __m128 sine = _mm_mul_ps(_mm_set1_ps(-0.0001958646171260625f), square);
    sine = _mm_add_ps(sine, _mm_set1_ps(0.008332686498761177f));
    sine = _mm_add_ps(_mm_mul_ps(sine, square), _mm_set1_ps(-0.16666662693023682f));
    sine = _mm_add_ps(_mm_mul_ps(sine, _mm_mul_ps(square, angle)), angle);
    sine = _mm_and_ps(sine, selectSine);

    __m128 value = _mm_xor_ps(_mm_or_ps(cosine, sine), _mm_castsi128_ps(sign));
    return (1.0f - _mm_cvtss_f32(value)) * 0.5f;
}
} // namespace src_u2

// --- Merged from ce6_cvar_slider_apply.cpp ---
namespace src_u3 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CCvarSlider::vfunc_269 (CvarSlider_ApplyChanges).
// ---------------------------------------------------------------------------

namespace
{
struct ConVarBase
{
    byte data[0x40];
};

struct IConVar
{
    struct Methods
    {
        void* reserved[2];
        void (*SetFloat)(IConVar*, float);
    }* methods;
};

struct ConVar : ConVarBase, IConVar {};

struct CvarSystem
{
    using Find = ConVar* (*)(CvarSystem*, const char*);
    Find* methods;
};

extern "C" CvarSystem* g_Cvars_14D40B348;
extern "C" ConVar g_EmptyCvar_141F0A360;
extern "C" bool g_WarnMissing_1427D7D3F;

struct Slider
{
    struct Methods
    {
        void* reserved[240];
        int (*GetValue)(Slider*);
    }* methods;
    byte pad[0x2f5];
    bool useStoredValue;
    bool updateEnabled;
    byte reserved;
    float current;
    int rawValue;
    int padding;
    float storedValue;
    char cvarName[64];
    bool modified;
};
}

// @decomp va=0x1409230f0 symbol=CvarSlider_ApplyChanges status=cleaned name=CCvarSlider::vfunc_269 subsys=client_entities
extern "C" DECOMP_NOINLINE void CvarSlider_ApplyChanges(Slider* slider)
{
    if (slider->modified || !slider->updateEnabled)
        return;
    const int raw = slider->methods->GetValue(slider);
    slider->rawValue = raw;
    slider->current = slider->useStoredValue ? slider->storedValue
        : _mm_cvtss_f32(_mm_cvtepi32_ps(_mm_cvtsi32_si128(raw))) / 100.0f;

    ConVar* found = g_Cvars_14D40B348
        ? g_Cvars_14D40B348->methods[16](g_Cvars_14D40B348, slider->cvarName)
        : &g_EmptyCvar_141F0A360;
    IConVar* var = found;
    if (!var)
        var = &g_EmptyCvar_141F0A360;
    if (var == static_cast<IConVar*>(&g_EmptyCvar_141F0A360) && (g_Cvars_14D40B348 || g_WarnMissing_1427D7D3F))
        g_WarnMissing_1427D7D3F = false;
    var->methods->SetFloat(var, slider->current);
}
} // namespace src_u3
