// Server AI in range.
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace
{
struct Vector
{
    float x, y, z;
};
struct Entity
{
    byte base[0x220];
    float contactUntil;
};
struct RangeSettings
{
    byte base[0x1c30];
    float goalRadius;
    byte rangeState[0x224c - 0x1c34];
    float minimumRange;
    float maximumRange;
};
struct Memory;
struct NPC
{
    byte base[0x5ba0];
    float distance;
    byte contactState[0x5cd0 - 0x5ba4];
    Memory* memory;
    byte settingsState[0x5ed8 - 0x5cd8];
    RangeSettings* range;
    byte pad[8];
    Vector goal;
    float waitUntil;
    byte navState[0x63f3 - 0x5ef8];
    bool allowGoal;
};
struct Globals
{
    byte pad[16];
    float time;
};
struct ConVar
{
    byte base[0x6c];
    int enabled;
};
}
extern "C" ConVar* g_AI_ContactGoalEnabled;
extern "C" Globals* g_AI_ContactGoalGlobals;
extern "C" bool AI_GetContactTime_140F031B0(Memory*, Entity*, float*);
extern "C" const Vector& GetGoalOrigin_140EA46A0(NPC*);
extern "C" bool BuildContactGoal_140EF4750(const Vector*, const Vector&, float, Vector*, float*);

// @decomp va=0x140ec8c30 symbol=InRange_140EC8C30 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool InRange_140EC8C30(NPC* self, Entity* target, const Vector* goal, float delay, bool force)
{
    if (g_AI_ContactGoalEnabled->enabled && self->allowGoal && self->range)
    {
        const float distance = self->distance;
        if (self->range->minimumRange > distance || distance > self->range->maximumRange)
            return false;

        const float now = g_AI_ContactGoalGlobals->time;
        if (!(now > target->contactUntil) || self->waitUntil > now)
            return false;

        float contactTime;
        if ((AI_GetContactTime_140F031B0(self->memory, target, &contactTime) || force) &&
            !(delay > g_AI_ContactGoalGlobals->time - contactTime))
        {
            const Vector& source = GetGoalOrigin_140EA46A0(self);
            Vector origin;
            const __m128d xy = _mm_load_sd(reinterpret_cast<const double*>(&source.x));
            memcpy(&origin.z, &source.z, sizeof(float));
            const RangeSettings* range = self->range;
            _mm_store_sd(reinterpret_cast<double*>(&origin.x), xy);
            Vector bounds;
            const bool result = BuildContactGoal_140EF4750(goal, origin, range->goalRadius, &bounds, &contactTime);
            if (result)
            {
                self->goal.x = goal->x;
                self->goal.y = goal->y;
                self->goal.z = goal->z;
            }
            return result;
        }
    }
    return false;
}
