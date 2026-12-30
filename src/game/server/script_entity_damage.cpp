#include "game/server/script_damage_dispatch.h"

// @decomp va=0x140bb4bc0 symbol=DispatchEntityDamage_140BB4BC0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void DispatchEntityDamage_140BB4BC0(void* context, void* entity, void* info)
{
    DamageEvent::Dispatch(context, entity, info);
}
