#include "tier0/platform.h"

namespace
{
extern "C" int g_PartyEnabled_141851260;
extern "C" int g_Status_1418510E8;
extern "C" byte g_PartyActive_1418512E7;
extern "C" byte g_PartyPending_1418512E6;
extern "C" void UpdatePartyPlaylist_140332070(const char*);
extern "C" void UpdatePartyServerInfo_1403326E0(const char*, u16, const char*, int, int);
struct Listener
{
    struct Methods
    {
        void* reserved[16];
        void (*Notify)(Listener*, int);
    }* methods;
};
extern "C" Listener* g_PartyListener_141872B18;

static FORCEINLINE void Refresh(const char* playlist)
{
    if (!g_PartyEnabled_141851260 || g_Status_1418510E8 != 1 ||
        !g_PartyActive_1418512E7 || g_PartyPending_1418512E6)
    {
        UpdatePartyPlaylist_140332070(playlist);
        UpdatePartyServerInfo_1403326E0("", 0, "", 0, 6);
    }
}
}

// @decomp va=0x1402475d0 symbol=Party_RefreshIfNeeded status=cleaned name=sub_1402475d0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Party_RefreshIfNeeded(const char* playlist)
{
    Refresh(playlist);
}

// @decomp va=0x140247630 symbol=Party_RefreshAndNotify status=cleaned name=sub_140247630 subsys=engine_core
extern "C" DECOMP_NOINLINE void Party_RefreshAndNotify(const char* playlist)
{
    Refresh(playlist);
    g_PartyListener_141872B18->methods->Notify(g_PartyListener_141872B18, 1);
}
