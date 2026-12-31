// Server train mover duration and position evaluation helpers.
// @decomp-flags /fp:precise
#include "game/server/entity_handle_lookup.h"
#include <math.h>

namespace ServerTrainMover
{
struct Mover
{
    u8 reserved[0x14dc];
    int mode;
    u8 pad14e0[0x50];
    u32 handle;
    u8 pad1534[4];
    float start;
    float end;
    float speed;
};

using ServerHandles::Entry;
using ServerHandles::g_EntInfoList_14241F1A8;

struct Globals
{
    u8 reserved[0x10];
    float time;
};

extern "C" Globals* g_globals_14D4EC368;
extern "C" bool g_override_169582EEC;
extern "C" float g_time_169582EE8;
extern "C" float g_scriptTime_14D4ED1E8;
extern "C" const char* DebugName_140B61E30(Mover*);
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" float Evaluate_140C26EA0(Mover*, float);

static FORCEINLINE bool HasNode(Mover* self)
{
    u32 handle = self->handle;
    if (handle == 0xffffffff)
        return false;
    const Entry& slot = g_EntInfoList_14241F1A8[static_cast<u16>(handle)];
    return slot.serial == handle >> 16 && slot.entity;
}
}

using namespace ServerTrainMover;

// @decomp va=0x140c24e10 symbol=TrainMoveDuration_140C24E10 status=cleaned name=TrainMoveDuration subsys=server_and_world
extern "C" DECOMP_NOINLINE float TrainMoveDuration_140C24E10(Mover* self)
{
    if (self->mode != 4)
    {
        ScriptError_1408DDB70("Mover %s is not moving to a train node\n", DebugName_140B61E30(self));
        return 0.0f;
    }
    if (!HasNode(self))
    {
        ScriptError_1408DDB70("Mover %s has no train node to move to anymore\n", DebugName_140B61E30(self));
        return 0.0f;
    }
    return float(fabs(double(self->end - self->start))) / self->speed;
}

// @decomp va=0x140c24eb0 symbol=EvaluateTrainMove_140C24EB0 status=cleaned name=EvaluateTrainMove subsys=server_and_world
extern "C" DECOMP_NOINLINE float EvaluateTrainMove_140C24EB0(Mover* self)
{
    if (self->mode != 4)
    {
        ScriptError_1408DDB70("Mover %s is not moving to a train node\n", DebugName_140B61E30(self));
        return 0.0f;
    }
    if (!HasNode(self))
    {
        ScriptError_1408DDB70("Mover %s has no train node to move to anymore\n", DebugName_140B61E30(self));
        return 0.0f;
    }
    if (g_override_169582EEC)
        return Evaluate_140C26EA0(self, g_time_169582EE8);
    float time = g_scriptTime_14D4ED1E8;
    if (!time)
        time = g_globals_14D4EC368->time;
    return Evaluate_140C26EA0(self, time);
}
