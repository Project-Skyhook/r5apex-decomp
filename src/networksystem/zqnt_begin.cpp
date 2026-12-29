// @decomp-flags /fp:precise
// Starts client signon state transitions and broadcasts initial pause/signon messages.
#include "tier0/platform.h"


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
