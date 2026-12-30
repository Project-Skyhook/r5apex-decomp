// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace TrackPather
{
struct Vector
{
    float x, y, z;
    FORCEINLINE Vector& operator=(const Vector& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }
};
struct Entity
{
    byte base[0x230];
    unsigned flags;
    byte pad[0x450 - 0x234];
    Vector origin;
    byte reserved[0x6650 - 0x45c];
    Vector desired, goal;
    int current, destination, last, nearest;
    byte path[0x66a4 - 0x6678];
    float updateTime;
    bool forcedMove, patrolling, patrolBreakable, leading;
    float threshold, avoidDistance, tolerance;
    Vector start, spline;
    bool movingForward, chooseFarthest;
    float farthestDistance, maxSpeed, pathDistance, leadDistance;
    Vector direction, point;
    int pauseState;
    byte onArrived[40];
    float destinationSpeed;
};
struct Globals { byte pad[16]; float time; };
extern "C" Globals* g_Globals_14D4EC368;
extern "C" void CalcAbsolutePosition_140D00790(Entity*);
}
using namespace TrackPather;

// @decomp va=0x140cad950 size=276 symbol=InitTrackPather_140CAD950 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void InitTrackPather_140CAD950(Entity* p, float tolerance, float threshold, float avoidDistance)
{
    Globals* globals = g_Globals_14D4EC368;
    p->tolerance = tolerance;
    p->threshold = threshold;
    p->avoidDistance = avoidDistance;
    p->current = -1;
    p->destination = -1;
    p->last = -1;
    p->nearest = -1;
    p->leading = false;
    auto dirty = static_cast<byte>(p->flags >> 11) & 1;
    float now = globals->time;
    p->updateTime = now;
    p->forcedMove = false;
    p->patrolling = false;
    p->patrolBreakable = false;
    p->leadDistance = 0.0f;
    p->movingForward = true;
    if (dirty)
        CalcAbsolutePosition_140D00790(p);
    p->start = p->spline = p->desired = p->origin;
    p->chooseFarthest = true;
    p->farthestDistance = 1.0e10f;
    p->maxSpeed = 0.0f;
    p->pauseState = 0;
    p->destinationSpeed = 0.0f;
}
