// Network CVEngineServer client field accessor twin.
#include "tier0/platform.h"

namespace AgW2iNetTwins
{
struct ServerClient
{
    u8 pad00[0x358];
    s32 m_nField358;            // +0x358
    u8 pad35c[0x4a4c0 - 0x35c];
};
static_assert(sizeof(ServerClient) == 0x4a4c0, "ServerClient size");

extern "C" extern ServerClient g_ServerClients_16073b200[0x80]; // +0x358 = 0x16073b558

static FORCEINLINE ServerClient* GetClientByEdict(s16 edict)
{
    if (static_cast<u16>(edict - 1) >= 128)
        return nullptr;
    return &g_ServerClients_16073b200[edict - 1];
}
} // namespace AgW2iNetTwins

using namespace AgW2iNetTwins;

extern "C" {

// @decomp va=0x1403155d0 size=46 status=cleaned symbol=CVEngineServer_GetClientField_1403155D0
DECOMP_NOINLINE s32 CVEngineServer_GetClientField_1403155D0(void* /*self*/, s16 edict)
{
    return GetClientByEdict(edict)->m_nField358;
}

} // extern "C"
