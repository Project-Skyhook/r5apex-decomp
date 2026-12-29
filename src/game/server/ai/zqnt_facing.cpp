// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <xmmintrin.h>
#include <intrin.h>

namespace
{
struct Position { float x, y, z; };
struct Behavior
{
    byte prefix[0x4c];
    int state;
};
struct Actor
{
    byte beforeFlags[0x230];
    unsigned positionFlags;
    byte beforePosition[0x450 - 0x234];
    Position position;
    byte beforeBodyYaw[0x564 - 0x45c];
    float bodyYaw;
    byte beforeBehavior[0x5a08 - 0x568];
    Behavior* behavior;
    byte beforeProfile[0x5b40 - 0x5a10];
    int profile;
    byte beforeYaw[0x6680 - 0x5b44];
    float yaw;
    float nextTurn;
    byte beforeAssault[0x6728 - 0x6688];
    byte assault[0x64];
    float assaultYaw;
    byte beforeAssaultActive[0x67d8 - 0x6790];
    bool assaultActive;
};
struct Profile
{
    byte prefix[0x15c4];
    char turnEvent[0x50];
    float turnThreshold;
    byte suffix[0x1e10 - 0x1618];
};
struct Clock
{
    byte prefix[0x10];
    float time;
};
}
extern "C" Profile* g_aiProfiles_165E4B850;
extern "C" Clock* g_facingClock_14D4EC368;
extern "C" void UpdateEntityPosition_140D00790(Actor*);
extern "C" float DirectionInTurns_1402FE780(const __m128*);
extern "C" bool HasAssaultFacing_140EE1040(void*);
extern "C" float AngleDiff_14042FF30(float, float);
extern "C" void EmitTurnEvent_14103EAB0(Actor*, const char*);
extern "C" float ApproachAngle_14042FE50(float, float, float);

// @decomp va=0x140ec2e80 symbol=UpdateActorFacing status=cleaned name=UpdateActorFacing subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void UpdateActorFacing(Actor* actor, float elapsed, const Position* goal)
{
    if (static_cast<byte>(actor->positionFlags >> 11) & 1)
        UpdateEntityPosition_140D00790(actor);
    const float x = goal->x - actor->position.x;
    const float zero = _mm_cvtss_f32(_mm_setzero_ps());
    _ReadWriteBarrier();
    const float y = goal->y - actor->position.y;
    const float z = goal->z - actor->position.z;
    _ReadWriteBarrier();
    float yaw;
    if (x == zero && y == zero && z == zero)
        yaw = actor->bodyYaw;
    else if (y == zero && x == zero)
        yaw = zero;
    else
    {
        const __m128 direction = _mm_shuffle_ps(_mm_set_ss(y), _mm_set_ss(x), 0);
        yaw = DirectionInTurns_1402FE780(&direction) * 6.2831854820251465f * 57.2957763671875f;
        if (yaw < zero)
            yaw += 360.0f;
    }
    if (actor->behavior && actor->behavior->state == 1 && actor->assaultActive && HasAssaultFacing_140EE1040(actor->assault))
        yaw = actor->assaultYaw;
    const auto& profile = g_aiProfiles_165E4B850[actor->profile];
    const char* event = profile.turnEvent;
    if (event[0])
    {
        const float threshold = profile.turnThreshold;
        if (threshold > zero && g_facingClock_14D4EC368->time > actor->nextTurn && AngleDiff_14042FF30(yaw, actor->yaw) > threshold)
        {
            EmitTurnEvent_14103EAB0(actor, event);
            actor->nextTurn = _mm_cvtss_f32(_mm_set_ss(g_facingClock_14D4EC368->time + 0.5f));
        }
    }
    actor->yaw = ApproachAngle_14042FE50(yaw, _mm_cvtss_f32(_mm_set_ss(actor->yaw)), elapsed * 35.0f);
}
