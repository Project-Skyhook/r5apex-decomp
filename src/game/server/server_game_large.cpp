// Server CServerGameDLL slot activation flag reset handler.
#include "tier0/platform.h"
#include <utility>

struct ServerSlot
{
    u8 active;
    u8 remaining[0x283];
};

extern "C" ServerSlot g_ServerSlots_16952B2E0[100];

template<size_t... I>
static DECOMP_FORCEINLINE void ClearSlots(std::index_sequence<I...>)
{
    int unused[] = { (g_ServerSlots_16952B2E0[I].active = 0, 0)... };
}

// @decomp va=0x140d57320 symbol=CServerGameDLL_vfunc_49 status=cleaned name=CServerGameDLL::ClearServerSlots subsys=server_and_world
extern "C" DECOMP_NOINLINE void CServerGameDLL_vfunc_49(void*)
{
    ClearSlots(std::make_index_sequence<100>{});
}
