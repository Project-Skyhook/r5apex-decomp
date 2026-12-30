#include "vscript/script_instance.h"

namespace
{
using namespace ScriptBinding;

struct HealResources
{
    float* nextTime;
    float* interval;
    u16* remaining;
    u16* ids;
    s16* names;
    u32* sources;
    u16* total;
};
static_assert(sizeof(HealResources) == 0x38, "Heal resource table layout");
using GetResources = u32 (*)(void*, HealResources*);

extern "C" const SQTypeTag g_entityTag_1423A29D0;
extern "C" void DevWarning_1408DDB70(const char*, ...);

static FORCEINLINE int RemainingHeals(void* entity, u32 handle)
{
    if (!entity)
    {
        DevWarning_1408DDB70("EntityHealResource_GetRemainingHeals: Invalid entity.");
        return 0;
    }

    HealResources resources;
    u32 count = (*reinterpret_cast<GetResources**>(entity))[0x478 / 8](entity, &resources);
    if ((handle >> 16) >= count)
        return 0;
    const size_t index = static_cast<size_t>(handle) >> 16;
    if (resources.ids[index] != static_cast<u16>(handle))
        return 0;
    return resources.remaining[index];
}
}

// @decomp va=0x140d124d0 symbol=SQ_GetRemainingHeals_140D124D0 status=cleaned name=EntityHealResource_GetRemainingHeals subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetRemainingHeals_140D124D0(VM* vm)
{
    const Value& arg = vm->args[2];
    int handle = arg.type == 0x05000002 ? arg.integer : int(arg.number);
    Value target = vm->args[1];
    void* entity = CastType(vm, &target, &g_entityTag_1423A29D0);
    int value = RemainingHeals(entity, handle);
    Value result;
    result.object = nullptr;
    result.tag = 0x05000002;
    result.integer = value;
    return Push(vm, result);
}
