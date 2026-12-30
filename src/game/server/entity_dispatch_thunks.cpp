#include "tier0/platform.h"

extern "C" void UpdateServerEntities_140D63E20();
extern "C" void Input_140D8E5A0(void* entity);

// @decomp va=0x140d5edd0 size=5 symbol=CServerGameEnts_VFunc25 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void CServerGameEnts_VFunc25(void*)
{
    UpdateServerEntities_140D63E20();
}

// Deactivate shares the ForceOff handler.
// @decomp va=0x140d8e390 size=5 symbol=Input_140D8E390 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Input_140D8E390(void* entity)
{
    Input_140D8E5A0(entity);
}
