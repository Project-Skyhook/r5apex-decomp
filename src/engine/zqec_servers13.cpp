// Engine core: populates the server list from KeyValues configuration.
#include "tier0/platform.h"
#include <string.h>
#include <stdlib.h>
#include <intrin.h>

namespace
{
struct KeyValues
{
    byte header[40];
    byte type;
    byte reserved[7];
    KeyValues* next;
    KeyValues* first;
};

#pragma pack(push, 4)
struct Address
{
    int type;
    u64 data[2];
    u16 port;
};

#pragma pack(pop)
struct Server
{
    bool enabled;
    byte pad[3];
    Address address;
    int s2sPort;
    char key[45];
};
struct List
{
    bool active, busy;
    byte pad[10];
    bool pending;
    float start;
    byte reserved[4];
    bool ready;
    byte pad2[0xecb0 - 25];
    bool updating;
    int status;
    byte pad3[0xf514 - 0xecb8];
    Server servers[10];
    int count;
    bool connecting;
};
static_assert(sizeof(Server) == 80, "Server stride");
struct Setting
{
    byte pad[108];
    int value;
};
extern "C" Setting* g_Connect_141735178;
extern "C" u64 g_EmptyAddress_14D40E728[2];
extern "C" void Connect_1402476E0(List*);
extern "C" double Time_140466C00();
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" int GetInt_1404748F0(KeyValues*, const char*, int);
extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);
extern "C" bool ParseAddress_140479BF0(Address*, const char*, bool);

static FORCEINLINE KeyValues* Section(KeyValues* key)
{
    while (key && key->type)
        key = key->next;
    return key;
}

}

// @decomp va=0x140247ec0 symbol=ReadServerList_140247EC0 status=cleaned name=ReadServerList subsys=engine_core
extern "C" DECOMP_NOINLINE void ReadServerList_140247EC0(List* self, KeyValues* root)
{
    if (self->busy)
        return;
    int count = 0;
    KeyValues* key = Section(root ? root->first : nullptr);
    while (key)
    {
        auto* host = FindKey_1404744E0(key, "ip", false);
        auto* port = FindKey_1404744E0(key, "port", false);
        auto* s2s = FindKey_1404744E0(key, "s2sPort", false);
        auto* token = FindKey_1404744E0(key, "key", false);
        if (!host || !port || !s2s || !token)
        {
            key = Section(key ? key->next : nullptr);
            continue;
        }
        Server& server = self->servers[count];
        int number = GetInt_1404748F0(port, nullptr, 0);
        server.enabled = true;
        const char* text = GetString_140474AE0(token, nullptr, "");
        CopyText_1411BD6D0(server.key, text, 45);
        server.key[44] = 0;
        server.s2sPort = GetInt_1404748F0(s2s, nullptr, 0);
        Address& address = server.address;
        ParseAddress_140479BF0(&address, GetString_140474AE0(host, nullptr, ""), false);
        address.port = _rotl16(u16(number), 8);
        const u64* data = address.data;
        const u64* empty = g_EmptyAddress_14D40E728;
        bool valid;
        if (address.port && address.type)
        {
            u64 delta = empty[0] - data[0];
            if (!delta)
                delta = empty[1] - data[1];
            valid = delta != 0;
        }
        else
            valid = false;
        if (u16(number) ? valid : false)
        {
            if (++count >= 10)
                break;
        }
        key = Section(key ? key->next : nullptr);
    }
    self->count = count;
    if (count && g_Connect_141735178->value)
    {
        self->connecting = true;
        Connect_1402476E0(self);
    }
    else
    {
        self->status = 1;
        if (self->active)
        {
            self->busy = false;
            self->updating = false;
            self->ready = true;
            self->connecting = false;
            self->start = float(Time_140466C00());
            self->pending = false;
        }
    }
}
