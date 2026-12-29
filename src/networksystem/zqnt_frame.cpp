// @decomp-flags /fp:precise
// Runs a server frame tick, handling dedicated wait/select sleep and client/network updates.
#include "tier0/platform.h"

namespace
{
struct Var { byte pad[0x6c]; int value; };
struct Socket { byte pad[0x1c]; unsigned handle; };
struct SocketSet { unsigned count; size_t sockets[64]; };
struct Timeout { int seconds, micros; };
struct Client
{
    byte pad[0x3b0];
    int state;
    byte gap[0x5a6 - 0x3b4];
    bool closing;
    byte tail[0x4a4c0 - 0x5a7];
};
struct Game
{
    struct Methods
    {
        void* pad[5];
        void (*Frame)(Game*, bool);
    }* methods;
};

extern "C" {
extern bool g_Active_162C61208;
extern bool g_Wait_1634F13E0;
extern Var* g_Sleep_141841678;
extern Socket* g_Socket_160695908;
extern bool g_Timer_1696CC5B9;
extern int g_Tick_16073AE10;
extern int g_CurrentTick_141845010;
extern float g_Interval_16073B1D0;
extern float g_Time_141844FE0;
extern float g_FrameTime_141845000;
extern float g_TickTime_141740D60;
extern Var* g_Enabled_1418437B8;
extern bool g_Test_16073AEE9;
extern bool g_Paused_16073AEE8;
extern bool g_Option_16073AEEB;
extern int g_State_16073AE08;
extern int g_Count_16073B1BC;
extern Client g_Clients_16073B200[];
extern int g_Mode_14184500C;
extern Game* g_Game_141732048;
__declspec(dllimport) unsigned timeBeginPeriod(unsigned);
__declspec(dllimport) void Sleep(unsigned);
__declspec(dllimport) int select(int, SocketSet*, SocketSet*, SocketSet*, const Timeout*);
void Update_140208510();
bool Check_140309F20(bool, int);
void Service_14032A6F0();
void Advance_140248CE0();
bool GetServerData_1403044A0(Client*);
void Client_Disconnect_1403049C0(Client*, int, const char*, ...);
}
}

// @decomp va=0x140309cf0 symbol=ServerFrame_140309CF0 status=cleaned name=ServerFrame subsys=network
extern "C" DECOMP_NOINLINE void ServerFrame_140309CF0(bool update, bool simulate)
{
    if (g_Active_162C61208 && g_Wait_1634F13E0)
    {
        Var* sleepTime = g_Sleep_141841678;
        SocketSet set;
        set.count = 0;
        int delay = sleepTime->value;
        unsigned socket = g_Socket_160695908->handle;
        if (!socket)
        {
            if (!g_Timer_1696CC5B9)
            {
                g_Timer_1696CC5B9 = true;
                timeBeginPeriod(1);
            }
            Sleep(delay);
        }
        else
        {
            set.sockets[0] = socket;
            set.count = 1;
            Timeout timeout = {0, delay * 1000};
            select(socket + 1, &set, nullptr, nullptr, &timeout);
        }
        return;
    }
    g_CurrentTick_141845010 = g_Tick_16073AE10;
    g_Time_141844FE0 = g_Tick_16073AE10 * g_Interval_16073B1D0;
    g_FrameTime_141845000 = simulate ? g_TickTime_141740D60 : 0.f;
    if (update)
        Update_140208510();
    if (simulate && (g_Enabled_1418437B8->value || g_Test_16073AEE9 || g_Paused_16073AEE8) &&
        Check_140309F20(g_Option_16073AEEB, g_Tick_16073AE10) && g_State_16073AE08 >= 2)
    {
        Service_14032A6F0();
        Advance_140248CE0();
    }
    for (int i = 0; i < g_Count_16073B1BC; ++i)
    {
        Client* client = &g_Clients_16073B200[i];
        if (client->state < 2 || (g_Mode_14184500C != 1 && g_Mode_14184500C != 2))
            continue;
        if (client->state == 5)
            GetServerData_1403044A0(client);
        if (client->closing)
            Client_Disconnect_1403049C0(client, 2, "Connection closing");
    }
    g_Game_141732048->methods->Frame(g_Game_141732048, simulate);
}
