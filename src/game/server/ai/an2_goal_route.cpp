// Server AI select goal route schedule.
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <math.h>

namespace
{
struct Vector
{
    float x, y, z;
};
struct NPC
{
    struct Methods
    {
        void* slots[411];
        int (*FindRoute)(NPC*, const Vector&);
        void* more[14];
        const Vector& (*GetGoal)(NPC*);
    }* methods;
    byte pad[0x230 - 8];
    unsigned flags;
    byte positionState[0x450 - 0x234];
    Vector position;
    byte scheduleState[0x5a34 - 0x45c];
    unsigned conditions;
    byte settingsState[0x5b40 - 0x5a38];
    int settings;
    byte rangeState[0x5ba0 - 0x5b44];
    float distance;
};
struct Settings
{
    byte pad[0xbc4];
    float minDistance;
    byte reserved[0x1e10 - 0xbc8];
};
}

extern "C" Settings* g_Settings_165E4B850;
extern "C" void CalcAbsolutePosition_140D00790(NPC*);
extern "C" bool SetRoute_140EDB3F0(NPC*, const Vector&, int);
extern "C" bool CheckRoute_140EDD150(NPC*, int, int);

// @decomp va=0x140eda810 symbol=SelectGoalRouteSchedule status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectGoalRouteSchedule(NPC* self)
{
    if (!(static_cast<byte>(self->conditions >> 6) & 1) || self->distance > 5000.0f)
        return 0;

    const Vector goal = self->methods->GetGoal(self);
    if (static_cast<byte>(self->flags >> 11) & 1)
        CalcAbsolutePosition_140D00790(self);
    if (float(fabs(double(goal.z - self->position.z))) > 64.0f)
        return 0;

    const float minDistance = g_Settings_165E4B850[self->settings].minDistance;
    if (minDistance * 2.0f >= self->distance)
        return 0;
    const int route = self->methods->FindRoute(self, goal);
    if (!route || !SetRoute_140EDB3F0(self, goal, route))
        return 0;
    return CheckRoute_140EDD150(self, 1, 1) ? 24 : 0;
}

