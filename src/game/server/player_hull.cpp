// @decomp-flags /fp:precise
#include "mathlib/vector.h"

namespace PlayerHull
{
struct Player
{
    byte pad[0x230];
    unsigned flags;
    byte pad1[0x354 - 0x234];
    byte group;
    byte pad2[0x450 - 0x355];
    Vector origin;
    byte pad3[0x554 - 0x45c];
    Vector local;
    byte pad4[0x5a74 - 0x560];
    int mask;
    byte pad5[0x6614 - 0x5a78];
    Vector mins, maxs;
};

struct alignas(16) Ray
{
    byte pad[0x50];
    void* transform;
    byte pad1[8];
    int group;
    int flags;
    byte tail[8];
};

struct Filter
{
    void* methods;
    int group;
    Player* skip;
    void* callback;
    int flags;
};

struct Trace
{
    byte pad[0x39];
    bool startSolid;
    byte tail[0x180 - 0x3a];
};

struct Scratch
{
    Vector step;
    alignas(16) Vector up;
    alignas(16) Filter filter;
    Vector original;
    Ray ray;
    Trace trace;
};

struct Engine
{
    struct Methods
    {
        void* pad[3];
        void (*TraceRay)(Engine*, Ray*, int, Filter*, Trace*);
    }* methods;
};

struct ConVar { byte pad[0x6c]; int enabled; };
extern "C" Engine* trace_14D4EC380;
extern "C" ConVar* debug_142394A18;
extern "C" byte filterTable_1414F5BE0[];
extern "C" void UpdateOrigin_140D00790(Player*);
extern "C" void InitRay_140229510(Ray*, const Vector*, const Vector*, const Vector*, const Vector*, const Vector*);
extern "C" void Particles_ApplyFade_140B37D60(Trace*, const Vector*);
extern "C" void InvalidatePhysics_140B5DFD0(Player*, int);
extern "C" void SetLocalOrigin_140D02180(Player*, const Vector*);
extern "C" void SetAbsOriginSimple_140D01340(Player*, const Vector*);

static FORCEINLINE const Vector& Origin(Player* player)
{
    if ((byte(player->flags >> 11) & 1) != 0)
        UpdateOrigin_140D00790(player);
    return player->origin;
}

template <bool up>
static FORCEINLINE bool TryOffset(Player* player, const Vector* mins, const Vector* maxs, Scratch& s)
{
    int i = 0;
    s.up.x = s.up.y = 0;
    s.up.z = 1.0f;
    do
    {
        int mask = player->mask;
        int group = player->group;
        const Vector& end = Origin(player);
        const Vector& start = Origin(player);
        s.ray.transform = nullptr;
        InitRay_140229510(&s.ray, &start, &end, mins, maxs, &s.up);
        s.ray.group = group;
        s.ray.flags = 0;
        s.filter.methods = filterTable_1414F5BE0;
        s.filter.group = 0;
        s.filter.skip = player;
        s.filter.flags = 8;
        s.filter.callback = nullptr;

        trace_14D4EC380->methods->TraceRay(trace_14D4EC380, &s.ray, mask, &s.filter, &s.trace);
        if (debug_142394A18->enabled)
            Particles_ApplyFade_140B37D60(&s.trace, &end);
        if (!s.trace.startSolid)
            return true;

        s.step = Origin(player);
        if (up)
            s.step.z += 1.0f;
        else
            s.step.z -= 1.0f;
        if (s.step.x != player->local.x || s.step.y != player->local.y || s.step.z != player->local.z)
        {
            InvalidatePhysics_140B5DFD0(player, 1);
            SetLocalOrigin_140D02180(player, &s.step);
        }
    } while (++i < 18);
    return false;
}
}
using namespace PlayerHull;

// @decomp va=0x140dbf200 size=897 symbol=FixPlayerHull_140DBF200 status=cleaned name=FixPlayerHull subsys=server_and_world
extern "C" DECOMP_NOINLINE void FixPlayerHull_140DBF200(Player* player)
{
    Scratch scratch;
    const Vector* mins = &player->mins;
    const Vector* maxs = &player->maxs;
    scratch.original = Origin(player);
    if (!TryOffset<true>(player, mins, maxs, scratch))
    {
        SetAbsOriginSimple_140D01340(player, &scratch.original);
        TryOffset<false>(player, mins, maxs, scratch);
    }
}
