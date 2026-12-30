#include "tier0/platform.h"

class CServerGameClients;
struct ServerClass;
extern "C" CServerGameClients g_ServerGameClients_14239E698;
extern "C" ServerClass g_SoundDispatchClass_165C562D0;

// @decomp va=0x140d5ede0 symbol=GetServerGameClients_140D5EDE0 status=cleaned name=GetServerGameClients subsys=server_and_world
extern "C" DECOMP_NOINLINE CServerGameClients* GetServerGameClients_140D5EDE0()
{
    return &g_ServerGameClients_14239E698;
}

// @decomp va=0x140e216d0 symbol=GetSoundDispatchClass_140E216D0 status=cleaned name=CTESoundDispatch::GetServerClass subsys=server_and_world
extern "C" DECOMP_NOINLINE ServerClass* GetSoundDispatchClass_140E216D0(const void*)
{
    return &g_SoundDispatchClass_165C562D0;
}
