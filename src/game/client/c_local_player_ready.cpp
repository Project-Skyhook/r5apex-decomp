#include "game/client/entity_root_parent.h"
#include "game/shared/entity_handle.h"
#include "tier0/pointer_bits.h"

namespace
{
union LocalHandle
{
    u32 value;
    struct { u16 index, serial; };
};
extern "C" LocalHandle g_Local_1418751F8;
static FORCEINLINE u8* ResolveLocal()
{
    LocalHandle handle = g_Local_1418751F8;
    if (!EntityHandles::IsAssigned(handle.value))
        return nullptr;
    auto& entry = g_entList_141f33f58[handle.value & 0xffff];
    _ReadWriteBarrier();
    if (entry.serial == g_Local_1418751F8.serial)
        return entry.ent;
    return nullptr;
}

}

// @decomp va=0x14087bc90 size=104 status=cleaned symbol=IsLocalAndReady_14087BC90 subsys=client_entities
extern "C" DECOMP_NOINLINE bool IsLocalAndReady_14087BC90(u8* entity)
{
    if (!entity)
        return false;
    using Ready = bool (*)(void*);
    if (!reinterpret_cast<Ready>((*reinterpret_cast<void***>(entity))[0x518 / 8])(entity))
        return false;
    return entity == ResolveLocal();
}
