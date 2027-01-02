// @decomp-flags /d2SSAOptimizer-
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>
namespace
{
struct Edicts { byte pad[0x40]; short flags[65536]; };
struct Globals { byte pad[0x10]; float time; byte reserved[0x64]; Edicts* edicts; };
extern "C" Globals* gpGlobals_14D4EC368;
struct Player
{
    byte pad[0x58];
    short index;
    byte gap[0x1704 - 0x5a];
    int mode;
    float time;
    byte gap2[2];
    bool blocked;

    FORCEINLINE void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
    }
};
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" void UpdateState_140B55190(Player*, bool);
}

// @decomp va=0x140b54a10 symbol=DelayEnableWithSlowDeploy_140B54A10 status=cleaned name=DelayEnableWithSlowDeploy subsys=server_and_world
extern "C" DECOMP_NOINLINE void DelayEnableWithSlowDeploy_140B54A10(Player* self, float delay)
{
    if (delay < 0.f)
        return ScriptError_1408DDB70("DelayEnableWithSlowDeploy: Delay needs to be >= 0.0");
    if (self->blocked)
    {
        self->Changed();
        self->blocked = false;
    }
    bool sameTime = self->time == delay;
    if (self->mode != 0 || !sameTime)
    {
        if (self->mode != 0)
        {
            self->Changed();
            self->mode = 0;
        }
        if (delay != -1.f)
            delay += gpGlobals_14D4EC368->time;
        if (self->time != delay)
        {
            self->Changed();
            self->time = delay;
        }
        UpdateState_140B55190(self, false);
    }
}
