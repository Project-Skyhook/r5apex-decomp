#include "tier0/platform.h"

namespace
{
struct Setting
{
    byte reserved[0x6c];
    int value;
};
struct PauseMessage
{
    const void* methods;
    int type;
    bool reliable;
    void* channel;
    byte reserved[8];
    byte paused;
};
struct Server
{
    byte reserved[8];
    int state;
};
struct Client
{
    byte reserved[0x16];
    const char name[256];
};
extern "C" bool g_AllowPause_14180A200;
extern "C" int g_PauseMode_14184500C;
extern "C" Setting* g_PauseSetting_1418415D8;
extern "C" Server g_Server_16073AE00;
extern "C" byte g_PauseMessageMethods_1413449D8[];
extern "C" bool g_PauseTogglePending_16073AEE8;
extern "C" Client* g_CommandClient_14B37D070;
extern "C" void BroadcastMessage_140312470(Server*, PauseMessage*, bool, bool);
extern "C" void PrintServerMessage_1403123A0(Server*, const char*, ...);
}

// @decomp va=0x14023cf10 symbol=SetServerPause_14023CF10 status=cleaned name=sub_14023cf10 subsys=engine_core
extern "C" DECOMP_NOINLINE void SetServerPause_14023CF10(byte paused)
{
    if (!g_AllowPause_14180A200)
        return;
    if (g_PauseMode_14184500C != 3 && !g_PauseSetting_1418415D8->value)
        return;
    int state = g_Server_16073AE00.state;
    if (state >= 2)
    {
        PauseMessage message;
        message.paused = paused;
        message.reliable = true;
        g_Server_16073AE00.state = (paused != 0) + 2;
        message.channel = nullptr;
        message.type = 2;
        message.methods = g_PauseMessageMethods_1413449D8;
        BroadcastMessage_140312470(&g_Server_16073AE00, &message, false, false);
        state = g_Server_16073AE00.state;
        g_PauseTogglePending_16073AEE8 = false;
    }
    const char* name = g_CommandClient_14B37D070 ? g_CommandClient_14B37D070->name : "(unknown)";
    const char* action = state == 3 ? "paused" : "unpaused";
    PrintServerMessage_1403123A0(&g_Server_16073AE00, "%s %s the game\n", name, action);
}
