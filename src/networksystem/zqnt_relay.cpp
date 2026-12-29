// Network: looks up peer metadata in the net-relay table by peer ID.
#include "tier0/platform.h"

struct RelayPeer
{
    byte header[0xa0];
    u64 id;
    byte state[0x30];
};
static_assert(sizeof(RelayPeer) == 0xd8, "Relay peer layout");

extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void *);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void *);
extern "C" void *g_NetRelayLock_14C063640;
extern "C" int g_nNetRelayPeerCount_14C18A008;
extern "C" RelayPeer *g_pNetRelayPeers_14C18A018[2048];

// @decomp va=0x14034c100 symbol=NetRelay_FindPeerInfo status=cleaned name=NetRelay_FindPeerInfo subsys=network
extern "C" DECOMP_NOINLINE bool NetRelay_FindPeerInfo(u64 id, RelayPeer *out)
{
    AcquireSRWLockExclusive(&g_NetRelayLock_14C063640);
    for (int i = 0; i < g_nNetRelayPeerCount_14C18A008; ++i)
    {
        RelayPeer *peer = g_pNetRelayPeers_14C18A018[i];
        if (peer->id == id)
        {
            *out = *peer;
            ReleaseSRWLockExclusive(&g_NetRelayLock_14C063640);
            return true;
        }
    }
    ReleaseSRWLockExclusive(&g_NetRelayLock_14C063640);
    return false;
}
