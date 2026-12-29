// Server AI set navigation alert time.
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <float.h>

namespace
{
struct TargetTime
{
    byte base[0x5c];
    float time;
};
struct NPC
{
    byte base[0x5f4c];
    float alertUntil;
    float suppressUntil;
};
struct Globals
{
    byte pad[16];
    float time;
};
}
extern "C" Globals* g_AI_AlertGlobals;
extern "C" const TargetTime* GetTargetTime_140EA3DD0(NPC*);

// @decomp va=0x140ec0930 symbol=SetNavigationAlertTime status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetNavigationAlertTime(NPC* self, int state)
{
    self->suppressUntil = g_AI_AlertGlobals->time + 2.0f;
    const TargetTime* target = GetTargetTime_140EA3DD0(self);
    const Globals* globals = g_AI_AlertGlobals;
    if (target && target->time != FLT_MAX && globals->time - target->time > 2.0f)
        return;
    if (state >= 2)
        self->alertUntil = globals->time + 4.0f;
}
