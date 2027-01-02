#include <cstring>
#include "tier0/platform.h"

struct EntryBlock
{
    u64 head;
    float values[16];

    FORCEINLINE void Clear()
    {
        head = 0;
        memset(values, 0, sizeof(values));
    }
};

struct ServerEntryState
{
    byte header[0x48];
    EntryBlock blocks[2];
    ServerEntryState();
};
extern "C" void ResetServerEntries_140C3C300(ServerEntryState*);

// @decomp va=0x140c3bd90 symbol=??0ServerEntryState@@QEAA@XZ status=cleaned subsys=server_and_world
DECOMP_NOINLINE ServerEntryState::ServerEntryState()
{
    blocks[0].Clear();
    blocks[1].Clear();
    ResetServerEntries_140C3C300(this);
}
