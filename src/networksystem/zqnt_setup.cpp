// Clears a client slot, loads userinfo KeyValues, sets name/datacenter, and notifies listeners.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void* slots[8];
        int (*InternName)(KeySystem*, int*, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_KeySystem_141F105C0;

struct KeyValues
{
    u32 keyName;
    u32 reserved;
    void* narrowValue;
    void* wideValue;
    void* data;
    u64 reserved2;
    u32 type;
    u32 reserved3;
    KeyValues* child;
    KeyValues* sibling;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE KeyValues(const char* name)
    {
        keyName &= 0xff000000u;
        reinterpret_cast<byte*>(&keyName)[3] = 0;
        type = 0;
        sibling = nullptr;
        child = nullptr;
        chain = nullptr;
        narrowValue = nullptr;
        wideValue = nullptr;
        data = nullptr;
        int foldedSymbol = -1;
        int symbol = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &foldedSymbol, name, true);
        keyName = (keyName & 0xff000000u) | (foldedSymbol & 0xffffff);
        reinterpret_cast<byte*>(&keyName)[3] = static_cast<byte>(symbol);
        reinterpret_cast<u16*>(&type)[1] = static_cast<u16>(symbol >> 8);
    }
};

struct Channel { byte pad[0x164]; bool active; };
struct Client
{
    byte pad[0x360];
    KeyValues* info;
    byte gap[0x3a0 - 0x368];
    Channel* channel;
    byte gap2[8];
    int state;
    byte gap3[0x3dc - 0x3b4];
    char datacenter[64];
    char platformName[16];
    byte gap4[0x5a0 - 0x42c];
    bool fake;
    byte gap5[0x48788 - 0x5a1];
    byte platform;
};
struct Events
{
    struct Methods
    {
        void* pad[11];
        void (*Signal)(Events*, int, int);
    }* methods;
};
struct Var { byte pad[0x6c]; int value; };
extern "C" Events g_Events_141741310;
extern "C" Var* g_Reject_1418430B8;
extern "C" const char* g_Platforms_141300FD0[];
extern "C" void Clear_140302FD0(Client*);
extern "C" void ApplyInfo_140306620(Client*, const void*);
extern "C" const char* GetClientUserInfoValue_140302F20(const Client*, const char*);
extern "C" char* Copy_1411BD6D0(char*, const char*, size_t);
extern "C" void SetName_140303740(Client*, const char*);
extern "C" int Format_14047CBE0(char*, ptrdiff_t, const char*, ...);
extern "C" void Notify_140312A90();
}

// @decomp va=0x1403047f0 symbol=SetupClient_1403047F0 status=cleaned name=SetupClient subsys=network
extern "C" DECOMP_NOINLINE bool SetupClient_1403047F0(Client* client, const char* name, Channel* channel, bool fake,
    const void* info, char* reason, int reasonSize)
{
    if (!fake)
        g_Events_141741310.methods->Signal(&g_Events_141741310, 14, 0);
    Clear_140302FD0(client);
    client->info = new KeyValues("userinfo");
    if (info)
    {
        ApplyInfo_140306620(client, info);
        const char* center = GetClientUserInfoValue_140302F20(client, "match_myDatacenter");
        Copy_1411BD6D0(client->datacenter, center, _mm_cvtsi128_si64(_mm_cvtsi64_si128(64)));
        client->datacenter[63] = 0;
        Copy_1411BD6D0(client->platformName, g_Platforms_141300FD0[client->platform], sizeof(client->platformName));
        client->platformName[15] = 0;
    }
    client = reinterpret_cast<Client*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(size_t(client))));
    SetName_140303740(client, name);
    if (g_Reject_1418430B8->value)
    {
        Format_14047CBE0(reason, reasonSize, "sv_rejectClientConnects is true\n");
        return false;
    }
    client->fake = fake;
    client->channel = channel;
    if (channel)
        channel->active = true;
    int old = client->state;
    client->state = 2;
    if (old < 2 && !client->fake)
        Notify_140312A90();
    return true;
}
