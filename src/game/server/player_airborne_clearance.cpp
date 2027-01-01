// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>

namespace AirborneTrace
{
struct Surface
{
    const char* name;
    int props;
    int flags;
};

struct Trace
{
    __m128 start;
    __m128 end;
    __m128 plane;
    float fraction;
    int contents;
    struct
    {
        u8 displacement;
        u8 allSolid;
        u8 startSolid;
        u8 general;
    } flags;
    u32 reserved3c;
    Surface surface;
    float fractionLeftSolid;
    int contents2;
    u16 surfaceProps;
    u16 surfaceFlags;
    int physicsBone;
    void* entity;
    int hitbox;
    int hitgroup;
    struct { byte bytes[0x110]; } tail;
};

struct TraceFilter
{
    const void* methods;
    byte state[0xe0];
    const void* ignoredEntity;
};

struct Collider
{
    struct Methods
    {
        void* reserved[21];
        int (*collisionGroup)(Collider*);
    };
    const Methods* methods;
};

struct TraceEngine
{
    struct Methods
    {
        void* reserved[8];
        void (*traceWithHull)(TraceEngine*, Collider*, const Vector*, const Vector*, u32, TraceFilter*, Trace*);
    };
    const Methods* methods;
};

struct Globals
{
    byte reserved[16];
    float time;
    byte reserved14[100];
    volatile short* edictFlags;
};

static_assert(sizeof(Trace) == 0x180, "Trace layout");
static_assert(offsetof(Trace, flags) == 0x38, "Trace flags offset");
static_assert(offsetof(Trace, surface) == 0x40, "Trace surface offset");
static_assert(offsetof(Trace, tail) == 0x70, "Trace tail offset");
static_assert(sizeof(TraceFilter) == 0xf0, "Trace filter layout");
static_assert(offsetof(TraceFilter, ignoredEntity) == 0xe8, "Trace filter entity offset");
static_assert(offsetof(Globals, edictFlags) == 0x78, "Network edict flags offset");

extern "C" TraceEngine* g_TraceEngine_14D4EC380;
extern "C" Globals* g_Globals_14D4EC368;
extern "C" Surface g_DefaultSurface_14131BA60;
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" TraceFilter* InitTraceFilter_140C41730(TraceFilter*, void*, int);
extern "C" void ClearTraceFilter_140716530(TraceFilter*);
extern "C" bool TraceCollision_140C41F70(void*, const Vector*, const Vector*, u32, TraceFilter*, Trace*);

FORCEINLINE bool MarkChanged(s16 edict, Globals* globals)
{
    if (edict == -1)
        return false;
    _InterlockedOr16(globals->edictFlags + edict + 32, 0x200);
    return true;
}

FORCEINLINE void CopyFields(Trace& destination, const Trace& source)
{
    destination.start = source.start;
    destination.plane = source.plane;
    destination.end = source.end;
    destination.fraction = source.fraction;
    destination.contents = source.contents;
    destination.flags.displacement = source.flags.displacement;
    destination.flags.allSolid = source.flags.allSolid;
    destination.flags.startSolid = source.flags.startSolid;
    destination.flags.general = source.flags.general;
    destination.surface = source.surface;
    destination.fractionLeftSolid = source.fractionLeftSolid;
    destination.contents2 = source.contents2;
    destination.surfaceProps = source.surfaceProps;
    destination.surfaceFlags = source.surfaceFlags;
    destination.physicsBone = source.physicsBone;
    destination.entity = source.entity;
    destination.hitbox = source.hitbox;
    destination.hitgroup = source.hitgroup;
    destination.tail = source.tail;
}
}
#include "tier0/index_bits.h"
#include "game/server/entity_handle_lookup.h"

namespace
{
using namespace AirborneTrace;

struct AirbornePlayer
{
    byte reserved00[0x10];
    Collider* collider;
    byte reserved18[0x40];
    s16 edict;
    byte reserved5a[0x1d6];
    u32 entityFlags;
    byte reserved234[0x190];
    u32 groundHandle;
    byte reserved3c8[0x88];
    Vector origin;
    byte reserved45c[0x5618];
    u32 collisionMask;
    byte reserved5a78[0x490];
    const byte* parameters;
    byte reserved5f10[0x300];
    float clearStartTime;
    float lastGroundTime;
};

static_assert(offsetof(AirbornePlayer, clearStartTime) == 0x6210, "Clearance timestamp offset");
static_assert(offsetof(AirbornePlayer, collisionMask) == 0x5a74, "Trace mask offset");
static_assert(offsetof(AirbornePlayer, origin) == 0x450, "Origin offset");
static_assert(offsetof(AirbornePlayer, groundHandle) == 0x3c4, "Ground handle offset");

extern "C" const u32 g_TraceDepthOffset_142386268;
extern "C" const u32 g_RequiredClearanceTimeOffset_142385688;
extern "C" const byte g_IgnoreOtherFilter_1414EB548[];
extern "C" void CalcAbsolutePosition_140D00790(AirbornePlayer*);

FORCEINLINE bool HasGroundEntity(u32 handle)
{
    if (handle == ~0u)
        return false;
    const auto& entry = ServerHandles::g_EntInfoList_14241F1A8[static_cast<u16>(handle)];
    return entry.serial == (handle >> 16) && entry.entity;
}

FORCEINLINE void ResetClearStartTime(AirbornePlayer* player)
{
    if (player->clearStartTime != -1.0f)
    {
        const s16 edict = player->edict;
        if (edict != -1)
            MarkChanged(edict, g_Globals_14D4EC368);
        player->clearStartTime = -1.0f;
    }
}
}

// @decomp va=0x140be99c0 size=1131 symbol=CheckAirborneClearance_140BE99C0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CheckAirborneClearance_140BE99C0(AirbornePlayer* player)
{
    if (HasGroundEntity(player->groundHandle))
    {
        ResetClearStartTime(player);
        return false;
    }

    union { const byte* parameters; u64 addressBits; };
    parameters = player->parameters;
    const float depth = *reinterpret_cast<const float*>(parameters + g_TraceDepthOffset_142386268);
    if (depth <= 0.0f)
    {
        ResetClearStartTime(player);
        return false;
    }

    if (static_cast<u8>(player->entityFlags >> 11) & 1)
        CalcAbsolutePosition_140D00790(player);

    const Vector start = player->origin;
    const Vector end{start.x, start.y, start.z - depth};
    const u32 mask = IndexOps::ThroughSimd(player->collisionMask);
    Trace trace;
    Clear_14119FFD0(&trace, 0, sizeof(trace));
    trace.surface = g_DefaultSurface_14131BA60;
    trace.fraction = 1.0f;
    trace.fractionLeftSolid = 0.0f;

    TraceFilter filter;
    InitTraceFilter_140C41730(&filter, player, 8);
    filter.ignoredEntity = player;
    filter.methods = g_IgnoreOtherFilter_1414EB548;
    if (!TraceCollision_140C41F70(player, &start, &end, mask, &filter, &trace))
    {
        Trace alternative;
        TraceEngine* engine = g_TraceEngine_14D4EC380;
        engine->methods->traceWithHull(engine, player->collider, &start, &end, mask, &filter, &alternative);
        CopyFields(trace, alternative);
    }
    ClearTraceFilter_140716530(&filter);

    float startTime = player->clearStartTime;
    if (trace.fraction < 1.0f)
    {
        ResetClearStartTime(player);
        return false;
    }

    Globals* globals = g_Globals_14D4EC368;
    if (startTime < 0.0f && startTime != globals->time)
    {
        const s16 edict = player->edict;
        startTime = globals->time;
        if (MarkChanged(edict, globals))
        {
            startTime = globals->time;
            globals = g_Globals_14D4EC368;
        }
        player->clearStartTime = startTime;
    }
    const float finalTime = player->clearStartTime;
    const float startOfClearance = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(player->lastGroundTime), _mm_set_ss(finalTime)));
    const float required = *reinterpret_cast<const float*>(parameters + g_RequiredClearanceTimeOffset_142385688);
    return !(required > globals->time - startOfClearance);
}
