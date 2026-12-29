#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entity helpers: C_ClientRagdoll slot, shared update, and service query.
// ---------------------------------------------------------------------------

extern "C" void ClientEntity_Update_1405FA4F0(void*);
extern "C" void ClientEntity_Update_1407D76A0(void*);
extern "C" void ClientEntity_Update_14061F810(void*);
extern "C" void ClientEntity_Update_140620060(void*);
extern "C" void*** g_scriptService_14D415040;

// @decomp va=0x1405eb3d0 symbol=C_ClientRagdoll_vfunc_64 status=cleaned name=C_ClientRagdoll::vfunc_64 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_ClientRagdoll_vfunc_64(void* entity)
{
    ClientEntity_Update_1405FA4F0(entity);
    ClientEntity_Update_1407D76A0(entity);
}

// @decomp va=0x140623760 symbol=ClientEntity_SharedUpdate_140623760 status=cleaned name=ClientEntity_SharedUpdate subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientEntity_SharedUpdate_140623760(void* entity)
{
    ClientEntity_Update_14061F810(entity);
    ClientEntity_Update_140620060(entity);
}

// @decomp va=0x14067b3c0 symbol=ClientService_QueryB8 status=cleaned name=ClientService_QueryB8 subsys=client_entities
extern "C" DECOMP_NOINLINE u64 ClientService_QueryB8()
{
    using Query = u64 (*)(void*);
    return reinterpret_cast<Query>((*g_scriptService_14D415040)[0xb8 / sizeof(void*)])(g_scriptService_14D415040);
}
