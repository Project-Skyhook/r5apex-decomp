// @decomp-flags /fp:precise
#include "game/client/c_status_effects.h"
#include "vscript/script_numeric.h"
#include <intrin.h>

namespace
{
using namespace ClientStatusEffects;
using namespace ScriptNumeric;
struct Globals { byte pad[0x28]; float time; };
extern "C" Globals* g_Globals_14171F448;
extern "C" byte g_Tag_141F30CF0;
extern "C" Entity* CastEntity_141056980(VM*, Value*, void*);
extern "C" void PushBool_141061CD0(VM*, int);

static FORCEINLINE bool IsPaused(Entity* entity, int id)
{
    if (!entity)
    {
        ReportError_1408DDB70("%s passed = null ent", "StatusEffect_IsPaused");
        return false;
    }
    if (id == -1)
    {
        return false;
    }
    Effects list;
    if (!list.Get(entity) || (id & 1))
        return false;
    float now = g_Globals_14171F448->time;
    for (size_t i = 0; i < list.timedCount; ++i)
    {
        Timed& timed = list.timed[i];
        if ((!(now > timed.end) || timed.remaining > 0) && u32(id) == timed.id)
            return list.timed[int(i)].remaining > 0;
    }
    return false;
}

}

// @decomp va=0x1408faa80 symbol=Script_StatusEffect_IsPaused_1408FAA80 status=cleaned name=Script_StatusEffect_IsPaused subsys=client_entities
extern "C" DECOMP_NOINLINE int Script_StatusEffect_IsPaused_1408FAA80(VM* vm)
{
    const Value& index = vm->args[2];
    int id = index.type == 0x05000002 ? index.integer : int(index.number);
    Value arg = vm->args[1];
    Entity* entity = CastEntity_141056980(vm, &arg, &g_Tag_141F30CF0);
    PushBool_141061CD0(vm, IsPaused(entity, id));
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 1;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}
