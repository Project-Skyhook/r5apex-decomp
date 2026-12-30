#include "tier0/platform.h"

namespace
{
struct PlayerResource
{
    byte pad[0xa00];
    const char* names[2][129];
    byte data[0x2e44 - 0x1210];
    int connected[129];
};
extern "C" bool g_Override_167F507EC;
extern "C" int g_Connected_164201224[];
extern "C" PlayerResource* g_PlayerResource_14D414740;
extern "C" const char* GetLocalizedStr_68C2A0();
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" void UpdatePlayerName_14068D690(PlayerResource*, int);

template<int Mode>
static FORCEINLINE const char* Lookup(int index)
{
    PlayerResource* resource = g_PlayerResource_14D414740;
    bool connected = g_Override_167F507EC ? g_Connected_164201224[index] != 0 : resource->connected[index] != 0;
    if (!connected)
        return GetLocalizedStr_68C2A0();
    const char*& name = resource->names[Mode][index];
    const char* result;
    if (name)
    {
        result = *static_cast<const char* volatile*>(&name);
        if (Compare_140466D30(result, GetLocalizedStr_68C2A0()))
            goto done;
    }
    UpdatePlayerName_14068D690(resource, index);
    result = name;
done:
    if (!result)
        return GetLocalizedStr_68C2A0();
    return result;
}
}

// @decomp va=0x14068db80 symbol=PlayerName_14068DB80 status=cleaned name=GetPlayerName subsys=client_entities
extern "C" DECOMP_NOINLINE const char* PlayerName_14068DB80(void*, int index)
{
    return Lookup<0>(index);
}

// @decomp va=0x14068dc40 symbol=PlayerName_14068DC40 status=cleaned name=GetAlternatePlayerName subsys=client_entities
extern "C" DECOMP_NOINLINE const char* PlayerName_14068DC40(void*, int index)
{
    return Lookup<1>(index);
}
