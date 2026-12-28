// @decomp-flags /d2ssa-sdsu-trees- /std:c++20
#include "tier0/platform.h"

namespace NetClient
{
struct Client
{
    u8 pad[8];
    int slot;
    u16 userId;
};
struct Message15 { u8 base[0x20]; int a, b, c, d; };
struct Message18 { u8 base[0x20]; char text[256]; bool flag; };
struct Message14 { u8 base[0x20]; char first[128]; char second[128]; };
struct Server;
struct Methods
{
    void* reserved[41];
    void (*onMessage15)(Server*, u16, int, int, int, int);
    void* gap[13];
    void (*onMessage18)(Server*, int, const char*, bool);
};
struct Server { Methods* methods; };
extern Server* g_server_141732048;
extern int g_state_16073AE08;
extern bool g_enabled_16073AE14;
extern bool g_active_1666ED406;
extern "C" void SubmitPair_140276600(const char*, const char*);

struct Command { u8 reserved[4]; int count; u8 gap[0x410]; const char* argument1; };
extern const char g_empty_141324120[];
extern "C" int Atoi_1411ADD80(const char*);
extern "C" void ApplyId_140326610(int);
extern "C" void ApplyId_140326940(int);

struct Pending { int field; u8 pad[0x174]; int state; u8 gap[0x83]; bool active; };
extern Pending g_pending_1418604C0;
extern "C" void ProcessPending_140333E20(Pending*, int);
}
using namespace NetClient;

// @decomp va=0x140306780 symbol=Client_HandleMessage15_306780 status=cleaned name=CClient::vfunc_15 subsys=network
extern "C" DECOMP_NOINLINE bool Client_HandleMessage15_306780(Client* client, Message15* msg)
{
    Server* server = g_server_141732048;
    server->methods->onMessage15(server, client->userId, msg->a, msg->b, msg->c, msg->d);
    return true;
}

// @decomp va=0x140306c20 symbol=Client_HandleMessage18_306C20 status=cleaned name=CClient::vfunc_18 subsys=network
extern "C" DECOMP_NOINLINE bool Client_HandleMessage18_306C20(Client* client, Message18* msg)
{
    Server* server = g_server_141732048;
    server->methods->onMessage18(server, client->slot + 1, msg->text, msg->flag);
    return true;
}

// @decomp va=0x140306c50 symbol=Client_HandleMessage14_306C50 status=cleaned name=CClient::vfunc_14 subsys=network
extern "C" DECOMP_NOINLINE bool Client_HandleMessage14_306C50(Client*, Message14* msg)
{
    if (g_state_16073AE08 >= 2) [[unlikely]]
    {
        if (g_enabled_16073AE14 && g_active_1666ED406)
        {
            SubmitPair_140276600(msg->first, msg->second);
            return true;
        }
    }
    return false;
}

// @decomp va=0x140326900 symbol=Net_ApplyCommandId_326900 status=cleaned name=sub_140326900 subsys=network
extern "C" DECOMP_NOINLINE void Net_ApplyCommandId_326900(Command* cmd)
{
    int count = static_cast<volatile int&>(cmd->count);
    if (count >= 1)
    {
        int id = Atoi_1411ADD80(count <= 1 ? g_empty_141324120 : cmd->argument1);
        if (id)
            ApplyId_140326610(id);
    }
}

// @decomp va=0x140326bf0 symbol=Net_ApplyCommandId_326BF0 status=cleaned name=sub_140326bf0 subsys=network
extern "C" DECOMP_NOINLINE void Net_ApplyCommandId_326BF0(Command* cmd)
{
    int count = static_cast<volatile int&>(cmd->count);
    if (count >= 1)
    {
        int id = Atoi_1411ADD80(count <= 1 ? g_empty_141324120 : cmd->argument1);
        if (id)
            ApplyId_140326940(id);
    }
}

// @decomp va=0x140334130 symbol=Net_ProcessPending_334130 status=cleaned name=sub_140334130 subsys=network
extern "C" DECOMP_NOINLINE bool Net_ProcessPending_334130()
{
    if (g_pending_1418604C0.state) [[unlikely]]
    {
        if (g_pending_1418604C0.active)
        {
            ProcessPending_140333E20(&g_pending_1418604C0, 0);
            g_pending_1418604C0.field = 0;
            return true;
        }
    }
    return false;
}

namespace NetClient
{
static FORCEINLINE int Lower(int c)
{
    return c >= 'A' && c <= 'Z' ? c + 32 : c;
}

static DECOMP_NOINLINE int CompareNames_140466D30(const u8* lhs, const u8* rhs)
{
    for (;;)
    {
        int a = *lhs++, b = *rhs++;
        if (a != b)
        {
            if (!b)
                return a;
            a = Lower(a);
            b = Lower(b);
            if (a != b)
                return a - b;
        }
        if (!a)
            return 0;
    }
}
extern u8 g_mapName_16073AE15[];
extern int g_mapVersion_16073AEBC;
}

// @decomp va=0x140313d70 symbol=EngineServer_LookupMap_313D70 status=cleaned name=CVEngineServer::vfunc_2 subsys=network
extern "C" DECOMP_NOINLINE bool EngineServer_LookupMap_313D70(void*, const u8* name, int* version)
{
    if (!CompareNames_140466D30(name, g_mapName_16073AE15))
    {
        *version = g_mapVersion_16073AEBC;
        return true;
    }
    return false;
}
