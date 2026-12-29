// Source Engine: Looks up an active network channel by socket and remote address.
#include "tier0/platform.h"

#include <string.h>
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

namespace
{
#pragma pack(push, 4)
struct Address
{
    int type;
    u64 ip[2];
    u16 port;
    byte pad, scope;

    FORCEINLINE bool Equals(const Address& other) const
    {
        if (other.type != type || scope != other.scope)
            return false;
        if (type == 1)
            return true;
        return type == 2 && port == other.port && !memcmp(ip, other.ip, 16);
    }
};
#pragma pack(pop)


struct Channel
{
    byte pad[0xd0];
    int socket;
    byte padD4[0x1ab0 - 0xd4];
    Address remote;
};
extern "C" byte g_Lock_160697C60[];
extern "C" Channel** g_Channels_160697C40;
extern "C" int g_Count_160697C58;
}

// @decomp va=0x140264920 symbol=FindChannel_140264920 status=cleaned name=FindChannel subsys=engine_core
extern "C" DECOMP_NOINLINE Channel* FindChannel_140264920(int socket, const Address* address)
{
    EnterCriticalSection(g_Lock_160697C60);
    Channel* found;
    int count = g_Count_160697C58;
    for (int i = 0; i < count; ++i)
    {
        Channel* c = g_Channels_160697C40[i];
        if (socket == c->socket && address->Equals(c->remote))
        {
            found = c;
            goto done;
        }
    }
    found = nullptr;
done:
    LeaveCriticalSection(g_Lock_160697C60);
    return found;
}
