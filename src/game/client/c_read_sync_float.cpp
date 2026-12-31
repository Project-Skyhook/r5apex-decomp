// @decomp-flags /fp:precise
// Reads a 32-bit float from a network message stream and notifies client sync state when changed.
#include "networksystem/message_reader.h"

namespace
{
struct Client
{
    struct Methods
    {
        void* slots[0x7d0 / 8];
        float (*GetServerTime)(Client*);
    }* methods;
};

extern "C" float g_SyncValue_141843340;
extern "C" float g_SyncCached_141843344;
extern "C" u64 g_SyncTimeA_141843348;
extern "C" u64 g_SyncTimeB_141843354;
extern "C" Client* g_Client_14D415040;
}

// @decomp va=0x140839820 symbol=ReadSyncFloat_140839820 status=cleaned name=ReadSyncFloat subsys=client_entities
extern "C" DECOMP_NOINLINE void ReadSyncFloat_140839820(MessageReader* reader)
{
    u32 bits = reader->Read(32);
    float value = *reinterpret_cast<const float*>(&bits);
    if (g_SyncCached_141843344 == value && g_SyncCached_141843344 == g_Client_14D415040->methods->GetServerTime(g_Client_14D415040))
        return;
    g_SyncValue_141843340 = value;
    g_SyncCached_141843344 = value;
    g_SyncTimeA_141843348 = 0;
    g_SyncTimeB_141843354 = 0;
}
