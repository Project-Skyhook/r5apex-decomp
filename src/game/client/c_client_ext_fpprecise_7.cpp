// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <math.h>
#include <emmintrin.h>
#include <pmmintrin.h>
#include <intrin.h>
#include <xmmintrin.h>

// --- Merged from ce3_temp_bounce_large.cpp ---
namespace src_u0 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CTempEnts::vfunc_10 (PlayTempEntityBounceSound).
// ---------------------------------------------------------------------------

namespace
{
struct LocalTempEntity
{
    struct Methods
    {
        void* reserved0[8];
        const void* (*GetOrigin)(LocalTempEntity*);
        void* reserved1[79];
        int (*GetTeam)(LocalTempEntity*);
    }* methods;
    byte reserved0[0x133c - sizeof(void*)];
    int hitSound;
    byte reserved1[0x1398 - 0x1340];
    float verticalSpeed;
};

struct RandomStream
{
    struct Methods
    {
        void* reserved[3];
        int (*RandomInt)(RandomStream*, int, int);
    }* methods;
};

extern "C" RandomStream* g_RandomStream_14D415020;
extern "C" void Warn_1408DDB70(const char*, ...);
extern "C" void EmitTeamSound_1409A7380(int, const void*, const char*);
}

// @decomp va=0x1406d6310 symbol=PlayTempEntityBounceSound status=cleaned name=CTempEnts::vfunc_10 subsys=client_entities
extern "C" DECOMP_NOINLINE void PlayTempEntityBounceSound(void*, LocalTempEntity* entity)
{
    const char* sound;
    int roll;
    switch (entity->hitSound)
    {
    case 1: sound = "Bounce.Glass"; break;
    case 2: sound = "Bounce.Metal"; break;
    case 4: sound = "Bounce.Flesh"; break;
    case 8: sound = "Bounce.Wood"; break;
    case 16: sound = "Bounce.Shrapnel"; break;
    case 128: sound = "Bounce.ShotgunShell"; goto shell;
    case 32: sound = "Bounce.Shell";
    shell:
        if (static_cast<int>(static_cast<float>(fabs(static_cast<double>(entity->verticalSpeed)))) >= 200)
            goto emit;
        roll = 3;
        goto randomize;
    case 64: sound = "Bounce.Concrete"; break;
    default: return;
    }
    roll = 5;
randomize:
    if (g_RandomStream_14D415020->methods->RandomInt(g_RandomStream_14D415020, 0, roll))
        return;
emit:
    const void* origin = entity->methods->GetOrigin(entity);
    const int team = entity->methods->GetTeam(entity);
    if (!*sound)
        return Warn_1408DDB70("%s: Sound name was empty string!\n", "EmitTeamSoundAtPositionForLocalPlayer");
    EmitTeamSound_1409A7380(team, origin, sound);
}
} // namespace src_u0

// --- Merged from ce3_update_prediction_large.cpp ---
namespace src_u1 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CPrediction::UpdatePrediction.
// ---------------------------------------------------------------------------

namespace
{
struct ClientGlobals
{
    byte reserved0[0x28];
    float frameTime;
    byte reserved1[0x58 - 0x2c];
};

struct Engine
{
    struct Methods
    {
        void* reserved[246];
        bool (*IsPlayingDemo)(Engine*);
    }* methods;
};

struct Prediction
{
    struct Methods
    {
        void* reserved[29];
        void (*UpdateSlot)(Prediction*, int, bool, bool, int, int, int);
    }* methods;
    byte reserved0[0xba - sizeof(void*)];
    bool playingDemo;
    int tick;
    byte reserved1[0x420 - 0xc0];
    ClientGlobals savedGlobals;
    byte reserved2[0x4a8 - 0x478];
    bool hasUpdated;
};

extern "C" Engine* g_Engine_14D415040;
extern "C" ClientGlobals* g_ClientGlobals_14171F448;
}

// @decomp va=0x14071afd0 symbol=UpdatePrediction status=cleaned name=CPrediction::UpdatePrediction subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdatePrediction(Prediction* prediction, bool valid, int tick, bool receivedWorld,
                                               int firstCommand, int lastCommand, int commandCount)
{
    prediction->playingDemo = g_Engine_14D415040->methods->IsPlayingDemo(g_Engine_14D415040);
    auto* globals = g_ClientGlobals_14171F448;
    prediction->tick = tick;
    prediction->savedGlobals = *globals;
    prediction->methods->UpdateSlot(prediction, 0, valid, receivedWorld, firstCommand, lastCommand, commandCount);
    globals = g_ClientGlobals_14171F448;
    prediction->hasUpdated = true;
    const float frameTime = globals->frameTime;
    *globals = prediction->savedGlobals;
    if (frameTime != 0.0f)
        globals->frameTime = frameTime;
}
} // namespace src_u1

// --- Merged from ce3_vector_easeout_large.cpp ---
namespace src_u2 {
// ---------------------------------------------------------------------------
// Source Engine client entities: EaseOut.
// ---------------------------------------------------------------------------

namespace
{
struct Vector { float x, y, z; };

static __forceinline __m128 FastSinCos(float x)
{
    const float kHalfPi = 1.5707963705062866f;
    __m128 vx = _mm_set1_ps(x);
    vx = _mm_add_ps(vx, _mm_set_ss(kHalfPi));

    __m128 v2oPi = _mm_set1_ps(0.6366197466850281f);
    __m128i j = _mm_cvtps_epi32(_mm_mul_ps(v2oPi, vx));
    __m128 fj = _mm_cvtepi32_ps(j);

    __m128i one = _mm_set1_epi32(1);
    __m128i two = _mm_set1_epi32(2);
    __m128i odd = _mm_cmpeq_epi32(_mm_and_si128(j, one), _mm_setzero_si128());
    __m128i sign = _mm_slli_epi32(_mm_and_si128(j, two), 30);

    vx = _mm_sub_ps(vx, _mm_mul_ps(_mm_set1_ps(1.57080078125f), fj));
    vx = _mm_sub_ps(vx, _mm_mul_ps(_mm_set1_ps(-4.453584551811218e-06f), fj));
    vx = _mm_sub_ps(vx, _mm_mul_ps(_mm_set1_ps(-8.705515197604541e-10f), fj));

    __m128 x2 = _mm_mul_ps(vx, vx);
    __m128 c = _mm_set1_ps(2.468598904670216e-05f);
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(-0.0013888815883547068f));
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(0.0416666604578495f));
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(-0.5f));
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(1.0f));

    __m128 s = _mm_set1_ps(-0.0001958646171260625f);
    s = _mm_add_ps(_mm_mul_ps(s, x2), _mm_set1_ps(0.008332686498761177f));
    s = _mm_add_ps(_mm_mul_ps(s, x2), _mm_set1_ps(-0.16666662693023682f));
    s = _mm_add_ps(_mm_mul_ps(s, _mm_mul_ps(x2, vx)), vx);

    __m128 fmask = _mm_castsi128_ps(odd);
    __m128 res = _mm_or_ps(_mm_andnot_ps(fmask, c), _mm_and_ps(s, fmask));
    return _mm_xor_ps(res, _mm_castsi128_ps(sign));
}

}

// @decomp va=0x1406b4ec0 symbol=EaseOut_1406B4EC0 status=cleaned name=EaseOut subsys=client_entities
extern "C" DECOMP_NOINLINE Vector EaseOut_1406B4EC0(const Vector& start, const Vector& delta, float time, float duration)
{
    __m128 sc = FastSinCos((time / duration) * 1.57079637f);
    float s = _mm_cvtss_f32(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(sc), 0x55)));
    Vector out = {s * delta.x + start.x, s * delta.y + start.y, s * delta.z + start.z};
    return out;
}
} // namespace src_u2

// --- Merged from ce4_beam_subdivision.cpp ---
namespace src_u3 {
// ---------------------------------------------------------------------------
// Source Engine client entities: Beam_SubdivideNoise.
// ---------------------------------------------------------------------------

namespace
{
struct RandomStream;
extern "C" RandomStream g_BeamRandomStream_141809528;
extern "C" int RandomStream_Generate_14059FFD0(RandomStream*);
}

// @decomp va=0x140769120 symbol=Beam_SubdivideNoise_140769120 status=cleaned name=Beam_SubdivideNoise subsys=client_entities
extern "C" DECOMP_NOINLINE void Beam_SubdivideNoise_140769120(float* samples, int intervals, float scale)
{
    while (intervals >= 2)
    {
        const int midpoint = intervals >> 1;
        const int random = RandomStream_Generate_14059FFD0(&g_BeamRandomStream_141809528);
        const float fraction = float(random) * 4.656612873077393e-10f;
        const float capped = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(fraction), _mm_set_ss(0.9999998807907104f)));
        const float displacement = (capped + capped - 1.0f) * scale;
        samples[midpoint] = float((samples[intervals] + samples[0]) * 0.5 + displacement);
        if (midpoint <= 1)
            return;

        scale = float(scale * 0.5);
        Beam_SubdivideNoise_140769120(samples + midpoint, midpoint, scale);
        intervals = midpoint;
    }
}
} // namespace src_u3

// --- Merged from ce4_create_legacy_endpoint_beam.cpp ---
namespace src_u4 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CViewRenderBeams::vfunc_9 (CreateLegacyEndpointBeam).
// ---------------------------------------------------------------------------

namespace
{
struct Entity;
struct EntitySlot
{
    struct Networkable
    {
        struct Methods
        {
            void* slots[6];
            Entity* (*GetBaseEntity)(Networkable*);
        }* methods;
    };

    void* entity;
    Networkable* networkable;
    byte reserved[0x10];
};

struct Vec3
{
    float x, y, z;
};

struct BeamInfo
{
    int type;
    Entity* startEntity;
    int startAttachment;
    Entity* endEntity;
    int endAttachment;
    Vec3 start;
    Vec3 end;
    int modelIndex;
    const char* modelName;
    int haloIndex;
    const char* haloName;
    float haloScale;
    float life;
    float width;
    float endWidth;
    float fadeLength;
    float amplitude;
    float brightness;
    float speed;
    int startFrame;
    float frameRate;
    Vec3 color;
    bool renderable;
    int segments;
    unsigned flags;
    Vec3 center;
    float startRadius;
    float endRadius;
};

struct Beam;
struct ViewRenderBeams
{
    struct Methods
    {
        void* prefix[8];
        Beam* (*CreateEntities)(ViewRenderBeams*, BeamInfo*);
        void* reservedBeforeEndpoint;
        Beam* (*CreateEndpoints)(ViewRenderBeams*, BeamInfo*);

    }* methods;
};

extern "C" EntitySlot g_EntitySlots_141F33F50[];
extern "C" const Vec3 g_ZeroVector_167215060;

static FORCEINLINE Entity* GetEntity(int index)
{
    auto* networkable = g_EntitySlots_141F33F50[index & 0xfff].networkable;
    return networkable ? networkable->methods->GetBaseEntity(networkable) : nullptr;
}
}

// @decomp va=0x14076aa80 symbol=CreateLegacyEndpointBeam_14076AA80 status=cleaned name=CViewRenderBeams::vfunc_9 subsys=client_entities
extern "C" DECOMP_NOINLINE void CreateLegacyEndpointBeam_14076AA80(
    ViewRenderBeams* renderer, int start, const Vec3* startPosition, int end,
    const Vec3* endPosition, int modelIndex, int haloIndex, float haloScale,
    float life, float width, float endWidth, float fadeLength, float amplitude,
    float brightness, float speed, int frame, float frameRate, float r, float g, float b)
{
    BeamInfo info;
    info.segments = -1;
    info.type = 0;
    info.modelName = nullptr;
    info.haloName = nullptr;
    info.modelIndex = -1;
    info.haloIndex = -1;
    info.renderable = true;
    info.flags = 0;
    if (start <= 0)
    {
        info.startEntity = nullptr;
        const auto* position = startPosition ? startPosition : &g_ZeroVector_167215060;
        info.start.x = position->x;
        info.start.y = position->y;
        info.start.z = position->z;
    }
    else
    {
        info.startEntity = GetEntity(start);
        info.startAttachment = (start >> 12) & 0xf;
        if (!info.startEntity)
            return;
    }

    if (end <= 0)
    {
        info.endEntity = nullptr;
        const auto* position = endPosition ? endPosition : &g_ZeroVector_167215060;
        info.end.x = position->x;
        info.end.y = position->y;
        info.end.z = position->z;
    }
    else
    {
        info.endEntity = GetEntity(end);
        info.endAttachment = (end >> 12) & 0xf;
        if (!info.endEntity)
            return;
    }

    info.haloScale = haloScale;
    info.life = life;
    info.width = width;
    info.endWidth = endWidth;
    info.fadeLength = fadeLength;
    info.amplitude = amplitude;
    info.brightness = brightness;
    info.speed = speed;
    info.modelIndex = modelIndex;
    info.haloIndex = haloIndex;
    info.startFrame = frame;
    info.frameRate = frameRate;
    info.color.x = r;
    info.color.y = g;
    info.color.z = b;
    renderer->methods->CreateEndpoints(renderer, &info);
}
} // namespace src_u4

// --- Merged from ce4_happy_hour_status.cpp ---
namespace src_u5 {
// ---------------------------------------------------------------------------
// Source Engine client entities: GetHappyHourStatus.
// ---------------------------------------------------------------------------

namespace
{
struct Engine
{
    struct Methods
    {
        void* reservedBeforeLocalize[0xa18 / 8];
        bool (*Localize)(Engine*, const char*, const char* const*, int, char*, int, void*);
        void* reservedBeforeTimes[(0xcc8 - 0xa20) / 8];
        float (*GetHappyHourStart)(Engine*);
        float (*GetHappyHourEnd)(Engine*);
    }* methods;
};

extern "C" Engine* g_Engine_14D415040;
extern "C" char g_HappyHourStatus_16A2CAD20[256];
extern "C" const char g_EmptyString_141324120[];
extern "C" double Plat_FloatTime_140466C00();
extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);

FORCEINLINE int RoundToInt(float value)
{
    return _mm_cvtss_si32(_mm_set_ss(value));
}
}

// @decomp va=0x14078c480 symbol=GetHappyHourStatus_14078C480 status=cleaned name=GetHappyHourStatus subsys=client_entities
extern "C" DECOMP_NOINLINE const char* GetHappyHourStatus_14078C480()
{
    auto* engine = g_Engine_14D415040;
    const int startSeconds = static_cast<int>(engine->methods->GetHappyHourStart(engine));
    engine = g_Engine_14D415040;
    const int endSeconds = static_cast<int>(engine->methods->GetHappyHourEnd(engine));
    const float startTime = static_cast<float>(startSeconds);
    const float now = static_cast<float>(Plat_FloatTime_140466C00());
    const char* key;
    int units;
    if (now > startTime)
    {
        const float remaining = static_cast<float>(endSeconds) - now;
        const int minutes = RoundToInt(remaining / 60.0f);
        const int hours = RoundToInt(remaining / 3600.0f);
        if (hours > 1)
        {
            key = "#COMMUNITY_HAPPYHOUR_STATUS_ENDINGIN_HOURS";
            units = hours;
        }
        else if (minutes > 90)
        {
            key = "#COMMUNITY_HAPPYHOUR_STATUS_ENDINGIN_HOURS";
            units = 2;
        }
        else if (remaining > 90.0f)
        {
            key = "#COMMUNITY_HAPPYHOUR_STATUS_ENDINGIN_MINS";
            units = minutes;
        }
        else
        {
            key = "#COMMUNITY_HAPPYHOUR_STATUS_ENDINGIN_SECS";
            units = RoundToInt(remaining);
        }
    }
    else
    {
        const float remaining = startTime - now;
        const int minutes = RoundToInt(remaining / 60.0f);
        const int hours = RoundToInt(remaining / 3600.0f);
        if (hours > 1)
        {
            key = "#COMMUNITY_HAPPYHOUR_STATUS_STARTINGIN_HOURS";
            units = hours;
        }
        else if (minutes > 90)
        {
            key = "#COMMUNITY_HAPPYHOUR_STATUS_STARTINGIN_HOURS";
            units = 2;
        }
        else if (remaining > 90.0f)
        {
            key = "#COMMUNITY_HAPPYHOUR_STATUS_STARTINGIN_MINS";
            units = minutes;
        }
        else
        {
            key = "#COMMUNITY_HAPPYHOUR_STATUS_STARTINGIN_SECS";
            units = RoundToInt(remaining);
        }
    }

    if (units < 0)
        return g_EmptyString_141324120;

    char amount[32];
    Format_14047CBE0(amount, sizeof(amount), "%i", units);
    const char* argument = amount;
    engine = g_Engine_14D415040;
    if (engine->methods->Localize(engine, key, &argument, 1,
        g_HappyHourStatus_16A2CAD20, sizeof(g_HappyHourStatus_16A2CAD20), nullptr))
    {
        return g_HappyHourStatus_16A2CAD20;
    }
    return g_EmptyString_141324120;
}
} // namespace src_u5
