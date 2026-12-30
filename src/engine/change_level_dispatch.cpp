#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Clients;
struct Methods { void* pad[5]; int (*Current)(Clients*); };
struct Slot { byte reserved[0xa0]; int state; byte tail[0x34984]; };
struct Clients { Methods* methods; Slot slots[2]; };
extern "C" Clients g_Clients_14180A080;
extern "C" int g_ServerState_16073AE08;
extern "C" void ChangeLevel_14023CC00(void*);
extern "C" void RunCommand_14023C230(void*, int);
}

// @decomp va=0x14023cb00 symbol=Host_RequestChangeLevel status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void Host_RequestChangeLevel(void* command)
{
    if (g_ServerState_16073AE08 >= 2)
    {
        auto& clients = g_Clients_14180A080;
        int slot = clients.methods->Current(&clients);
        if (clients.slots[slot].state >= 2)
            return ChangeLevel_14023CC00(command);
    }
    RunCommand_14023C230(command, 0);
}
