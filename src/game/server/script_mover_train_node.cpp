#include "game/server/entity_slot_handle.h"

namespace
{
extern "C" const char* GetEntityName_140B61E30(u8*);
extern "C" void Warning_1408DDB70(const char*, ...);
}

// @decomp va=0x140c24f80 size=100 symbol=ScriptMover_GetTrainNode_140C24F80 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* ScriptMover_GetTrainNode_140C24F80(u8* self)
{
    s32 state = *reinterpret_cast<s32*>(self + 0x14dc);
    if (state == 4)
    {
        return reinterpret_cast<ServerHandles::SlotHandle*>(self + 0x1530)->Resolve<false>();
    }
    if (state != 0)
    {
        Warning_1408DDB70("Mover %s is not stopped or moving to a train node\n", GetEntityName_140B61E30(self));
        return nullptr;
    }
    return reinterpret_cast<ServerHandles::SlotHandle*>(self + 0x1544)->Resolve<false>();
}
