#include "tier0/platform.h"
#include <intrin.h>

extern "C" void* DestroyEntity_1408A58F0(u8* self, unsigned flags);

// @decomp va=0x140903a24 symbol=Client_DestroyEntityFromInterface status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void* Client_DestroyEntityFromInterface(void* iface, unsigned flags)
{
    u64 address;
    _subborrow_u64(0, reinterpret_cast<u64>(iface), 0x18, &address);
    return DestroyEntity_1408A58F0(reinterpret_cast<u8*>(address), flags);
}
