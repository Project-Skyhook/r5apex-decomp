#include "networksystem/message_reader.h"

namespace
{
struct RemoteCallState
{
    byte pad[0x328];
    u32 checksum;
    bool received;
};

struct Client
{
    struct Methods
    {
        void* slots[18];
        void (*Disconnect)(Client*, const char*);
    }* methods;
};

extern "C" int g_Stage_1656057D8;
extern "C" u32 g_Crc_1656057E0;
extern "C" Client* g_Client_14D415040;
}

// @decomp va=0x14099d990 symbol=ReadRemoteCallChecksum_14099D990 status=cleaned name=ReadRemoteCallChecksum subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void ReadRemoteCallChecksum_14099D990(RemoteCallState* state, MessageReader* reader)
{
    const u32 checksum = reader->Read(32);
    state->checksum = checksum;
    state->received = true;
    if (g_Stage_1656057D8 == 4 && checksum != g_Crc_1656057E0)
        g_Client_14D415040->methods->Disconnect(g_Client_14D415040, "#DISCONNECT_OUT_OF_SYNC_REMOTE_CALL_CHECKSUM");
}
