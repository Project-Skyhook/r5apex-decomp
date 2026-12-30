#include "vscript/script_numeric.h"

using namespace ScriptNumeric;
namespace
{
struct Entity
{
    byte pad[0xd8];
    unsigned flags;
    byte gap[0x310 - 0xdc];
    unsigned parent;
};

struct Slot { Entity* entity; unsigned serial; byte reserved[36]; };
}
extern "C" Slot g_Entities_14241F1A8[];

// @decomp va=0x140d17480 size=183 symbol=SQ_EntityOrParentHasFlag80_140D17480 status=cleaned name=sub_140d17480 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_EntityOrParentHasFlag80_140D17480(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    auto entity = static_cast<Entity*>(receiver);
    int status = _mm_cvtsi128_si32(_mm_cvtsi32_si128(1));
    int result = 0;
    while (entity)
    {
        if (static_cast<u8>(entity->flags >> 7) & status)
        {
            result = status;
            break;
        }
        unsigned handle = entity->parent;
        if (handle == 0xffffffff)
            break;
        const Slot& slot = g_Entities_14241F1A8[u16(handle)];
        entity = slot.serial == handle >> 16 ? slot.entity : nullptr;
        _ReadWriteBarrier();
    }
    SQ_PushBool_141061CD0(vm, result);
    SharedState* shared = vm->shared;
    if (shared->hasError)
    {
        SQ_HandleError_141055B50(shared->errorHandler, vm);
        status = -1;
    }
    return status;
}
