// @decomp-flags /fp:precise
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from zqnt_begin.cpp ---
namespace src_m0 {
// Starts client signon state transitions and broadcasts initial pause/signon messages.


namespace
{
struct Client { byte data[0x4a4c0]; };
struct Server
{
    byte pad[8];
    int state, reserved, tick;
    byte rest[0x2d63600 - 20];
};
template<class T> FORCEINLINE T& Field(Client* c, int offset)
{
    return *reinterpret_cast<T*>(c->data + offset);
}
struct Interface { void** methods; };
struct Message
{
    void* methods;
    int group;
    bool reliable;
    void* channel;
    void* handler;
};
struct Pause : Message { bool paused; };
struct Tick : Message
{
    int tick, hostTick;
    float frame, deviation;
    bool flag;
    byte percent;
    int sequence;
};
extern "C" {
extern Server g_Server_16073AE00;
extern bool g_Ready_163442368;
extern byte g_PauseMethods_1413449D8[];
extern byte g_TickMethods_1413446C0[];
extern Interface* g_Reset_14B37DE78;
extern Interface* g_Listener_14B383428;
extern Interface* g_Game_141732048;
extern float g_Deviation_14B37D084;
extern float g_Frame_14B37C514;
extern float g_Percent_162C61230;
extern int g_Mode_14184500C;
extern float g_Time_141844FE0;
extern float g_Last_141844FF8;
void BroadcastMessage_140312470(Server*, Message*, bool, bool);
bool RecordMessage_140302BC0(Client*, Message*, bool, bool, bool);
void Notify_140312A90();
void Signon_140303A50(Client*);
void RemoveClient_14030F540(Server*, int);
char* Copy_1411BD6D0(char*, const char*, size_t);
bool GetServerData_1403044A0(Client*);
}
template<class T> FORCEINLINE T& At(int offset, int i = 0)
{
    return reinterpret_cast<T*>(reinterpret_cast<byte*>(&g_Server_16073AE00) + offset)[i];
}
static FORCEINLINE void SetState(Client* client, int state)
{
    int old = Field<int>(client, 0x3b0);
    Field<int>(client, 0x3b0) = state;
    if (old < 2 && !Field<bool>(client, 0x5a0))
        Notify_140312A90();
}
}

// @decomp va=0x140303d30 symbol=BeginClientSignon_140303D30 status=cleaned name=BeginClientSignon subsys=network
extern "C" DECOMP_NOINLINE void BeginClientSignon_140303D30(Client* c)
{
    if (g_Ready_163442368)
    {
        if (g_Server_16073AE00.state >= 2)
        {
            g_Server_16073AE00.state = 2;
            Pause pause;
            pause.methods = g_PauseMethods_1413449D8;
            pause.reliable = true;
            pause.channel = nullptr;
            pause.paused = false;
            pause.group = 2;
            BroadcastMessage_140312470(&g_Server_16073AE00, &pause, false, false);
            At<bool>(0xe8) = false;
        }
    }
    else
    {
        ((void (*)(Interface*, unsigned short))g_Reset_14B37DE78->methods[2])(g_Reset_14B37DE78, Field<unsigned short>(c, 0x14));
        int i = Field<short>(c, 0x14);
        At<unsigned short>(0x2d07600, i) &= 0xfe7e;
        At<short>(0x2d0f600, i) = 0;
        At<u64>(0x2d43600, i) = 0;
        At<u64>(0x2d23600, i) = 0;
        At<byte>(0x2d1f600, i) = 255;
    }
    short id = Field<volatile short>(c, 0x14);
    float deviation = g_Deviation_14B37D084;
    Field<short>(c, 0x4a420) = id;
    Server* server = Field<Server*>(c, 0x370);
    float time = g_Server_16073AE00.tick * At<float>(0x3d0);
    ++Field<int>(c, 0x4a4a8);
    Field<float>(c, 0x330) = time;
    int serverTick = server->tick;
    Tick tick;
    tick.methods = g_TickMethods_1413446C0;
    tick.group = 0;
    tick.channel = nullptr;
    tick.reliable = false;
    tick.tick = serverTick;
    tick.hostTick = serverTick;
    tick.frame = g_Frame_14B37C514;
    tick.deviation = deviation;
    tick.flag = false;
    tick.percent = byte(int(g_Percent_162C61230 * 100.f));
    tick.sequence = Field<int>(c, 0x318);
    RecordMessage_140302BC0(c, &tick, false, true, false);
    if (g_Mode_14184500C == 3)
    {
        SetState(c, 6);
        Signon_140303A50(c);
    }
    else
        SetState(c, 5);
    RemoveClient_14030F540(Field<Server*>(c, 0x370), Field<int>(c, 0x10));
    const char* name;
    if (!g_Ready_163442368 || Field<bool>(c, 0x5a0))
    {
        name = &Field<char>(c, 0x16);
        g_Last_141844FF8 = g_Time_141844FE0 = g_Server_16073AE00.tick * At<float>(0x3d0);
        ((void (*)(Interface*, unsigned short, const char*))g_Listener_14B383428->methods[5])(g_Listener_14B383428, Field<unsigned short>(c, 0x14), name);
    }
    else name = &Field<char>(c, 0x16);
    char text[256];
    Copy_1411BD6D0(text, name, 256);
    text[255] = 0;
    for (ptrdiff_t i = 0; i < 256 && text[i]; ++i)
        if (text[i] == '%')
            text[i] = ' ';
    ((void (*)(Interface*, unsigned short, const char*))g_Listener_14B383428->methods[11])(g_Listener_14B383428, Field<unsigned short>(c, 0x14), text);
    ((void (*)(Interface*, unsigned short, byte, u64))g_Listener_14B383428->methods[12])(g_Listener_14B383428, Field<unsigned short>(c, 0x14), Field<byte>(c, 0x48788), Field<u64>(c, 0x48780));
    ((void (*)(Interface*, unsigned short, int, byte*, byte*, byte, float, byte*))g_Game_141732048->methods[56])(g_Game_141732048,
        Field<unsigned short>(c, 0x14), Field<int>(c, 0x430), c->data + 0x474, c->data + 0x434, Field<byte>(c, 0x484), Field<float>(c, 0x32c), c->data + 0x485);
    if (Field<bool>(c, 0x5a0))
        GetServerData_1403044A0(c);
}
} // namespace src_m0

// --- Merged from zqnt_clip.cpp ---
namespace src_m1 {
// Clips a line segment against an axis-aligned bounding box with tolerance, returning hit interval info.

namespace
{
struct Interval
{
    float enter, leave;
    int side;
    bool inside;
};
static FORCEINLINE float Sign(float f)
{
    return _mm_cvtss_f32(_mm_or_ps(_mm_and_ps(_mm_set_ss(f), _mm_set_ss(-0.f)), _mm_set_ss(1.f)));
}
}

// @decomp va=0x1403194c0 symbol=ClipBox_1403194C0 status=cleaned name=ClipBox subsys=network
extern "C" DECOMP_NOINLINE bool ClipBox_1403194C0(const float* start, const float* delta, const float* mins, const float* maxs, float tolerance, Interval* hit)
{
    float enter = 0, enterScale = 1, leave = 1, leaveScale = 1;
    hit->side = -1;
    hit->inside = true;
    for (size_t i = 0; i < 3; ++i)
    {
        float lo = mins[int(i)] - start[int(i)];
        float hi = maxs[int(i)] - start[int(i)];
        float d = delta[int(i)];
        if (!d)
        {
            if (Sign(lo) == Sign(hi))
                return false;
            continue;
        }
        lo -= tolerance;
        hi += tolerance;
        if (d > 0)
        {
            if (lo * enterScale > d * enter)
            {
                enter = lo;
                enterScale = d;
                hit->side = int(i);
                hit->inside = false;
            }
            if (d * leave > hi * leaveScale)
            {
                leave = hi;
                leaveScale = d;
            }
        }
        else
        {
            if (d * enter > hi * enterScale)
            {
                enter = -hi;
                enterScale = -d;
                hit->side = int(i) + 3;
                hit->inside = false;
            }
            if (lo * leaveScale > d * leave)
            {
                leave = -lo;
                leaveScale = -d;
            }
        }
    }
    if (leaveScale * enter > enterScale * leave)
        return false;
    hit->enter = enter / enterScale;
    hit->leave = leave / leaveScale;
    return true;
}
} // namespace src_m1

// --- Merged from zqnt_frame.cpp ---
namespace src_m2 {
// Runs a server frame tick, handling dedicated wait/select sleep and client/network updates.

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
} // namespace src_m2
