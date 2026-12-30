// Source Engine networksystem: initiates outbound client connection setup.
#include "tier0/platform.h"

namespace ClientConnect
{
struct Manager;
struct ManagerMethods
{
    void* pad[5];
    int (*slot)(Manager*);
    void* pad2[4];
    void (*connect)(Manager*, const char**);
};
struct Manager
{
    ManagerMethods* methods;
};
struct Client
{
    byte data[0x34a28];
};
struct Controller;
struct ControllerMethods
{
    void* pad[140];
    void (*update)(Controller*, int, int);
};
struct Controller
{
    ControllerMethods* methods;
};
struct Listener;
struct ListenerMethods
{
    void* pad[125];
    void (*changeState)(Listener*, bool);
};
struct Listener
{
    ListenerMethods* methods;
};
struct Engine;
struct EngineMethods
{
    void* pad[11];
    void (*transition)(Engine*, int, int);
    void* pad2[19];
    void (*reset)(Engine*);
};
struct Engine
{
    EngineMethods* methods;
};

extern "C" __declspec(dllimport) int __stdcall GetComputerNameA(char*, unsigned long*);
extern "C" const char* FindString_140436E40(const char*, const char*);
extern "C" void ResetClient_1402D4C90(Client*, int);
extern "C" void Refresh_140267B80();
extern "C" void Reset_14022A4A0(int);
extern "C" Manager g_Manager_14180A080;
extern "C" Manager g_ConnectionManager_14180A090;
extern "C" Client g_Clients_14180A090[];
extern "C" void (*g_Prepare_14C1DF330)();
extern "C" int g_LoadDepth_14B37CA24;
extern "C" Controller* g_Controller_14D40B320;
extern "C" int g_Mode_14B37C4E0;
extern "C" int g_State_141736120;
extern "C" Listener* g_Listener_14B37C3C0;
extern "C" int g_NextState_141736124;
extern "C" double g_Time_14C119C18;
extern "C" bool g_Blocked_14B37BF87;
extern "C" byte g_Loading_14B37C52C;
extern "C" Engine g_Engine_141741310;
extern "C" bool g_Pending_14B37D96B;
extern "C" bool g_Connecting_14B383391;

inline void ResetClient()
{
    int slot = g_Manager_14180A080.methods->slot(&g_Manager_14180A080);
    ResetClient_1402D4C90(&g_Clients_14180A090[slot], 0);
}
}
using namespace ClientConnect;

// @decomp va=0x1402be6f0 symbol=StartClientConnection_1402BE6F0 status=cleaned name=StartClientConnection subsys=network
extern "C" DECOMP_NOINLINE void StartClientConnection_1402BE6F0(const char** address)
{
    if (!**address)
        return;
    if (FindString_140436E40(*address, "localhost"))
        ResetClient();
    else
    {
        g_Prepare_14C1DF330();
        ++g_LoadDepth_14B37CA24;
        ResetClient();
        g_Controller_14D40B320->methods->update(g_Controller_14D40B320, 0, g_Mode_14B37C4E0);
        if (g_State_141736120 < 5 || g_State_141736120 > 7)
        {
            if (g_Listener_14B37C3C0)
                g_Listener_14B37C3C0->methods->changeState(g_Listener_14B37C3C0, true);
            g_NextState_141736124 = 5;
        }
        --g_LoadDepth_14B37CA24;
        g_Time_14C119C18 = 0.0;
        if (!g_Blocked_14B37BF87 && g_Loading_14B37C52C != 1)
        {
            g_Loading_14B37C52C = 1;
            Refresh_140267B80();
        }
        g_Engine_141741310.methods->reset(&g_Engine_141741310);
        if (!g_Pending_14B37D96B)
            Reset_14022A4A0(0);
        g_Engine_141741310.methods->transition(&g_Engine_141741310, 12, 0);
    }
    char host[16];
    unsigned long capacity = sizeof(host);
    if ((*address)[0] == '.' && !(*address)[1] && GetComputerNameA(host, &capacity))
        *address = host;
    g_ConnectionManager_14180A090.methods->connect(&g_ConnectionManager_14180A090, address);
    g_Connecting_14B383391 = false;
}
