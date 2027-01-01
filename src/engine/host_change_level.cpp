#include "tier0/index_bits.h"
#include <intrin.h>
#include <string.h>
#include <new>
extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int*);
extern "C" void _Init_thread_footer(int*);
// @decomp-ltcg
// @decomp-remove-flag /GT
// @decomp-flags /GA
#include "tier0/platform.h"

// The engine reserves the first 64 bytes of TLS before the static initialization epoch.
extern "C" __declspec(selectany) int _fltused = 0x9875;
extern "C" __declspec(selectany) unsigned long _tls_index = 0;
extern "C"
{
#pragma comment(linker, "/include:g_ThreadData")
#pragma section(".tlsdata", long, read, write)
#pragma section(".tlsdata$ZZZ", long, read, write)
    __declspec(selectany) __declspec(allocate(".tlsdata")) unsigned char g_ThreadData[0x40] = {};
#pragma comment(linker, "/alternatename:_Init_thread_epoch=g_ThreadEpoch")
    __declspec(selectany) __declspec(allocate(".tlsdata$ZZZ")) int g_ThreadEpoch = (-2147483647 - 1);
}


namespace
{
struct Base
{
    char data[0x40];
};

struct IConVar
{
    void* methods;
};

struct ConVar : Base, IConVar
{
    char data[0x10];
    const char* text;
    char padding[8];
    float number;
    int value;
};

struct CvarSystem
{
    using Find = ConVar* (*)(CvarSystem*, const char*);
    Find* methods;
};

extern "C" CvarSystem* g_Cvars_14D40B348;
extern "C" ConVar g_EmptyCvar_141F0A360;
extern "C" bool g_WarnMissing_1427D7D3F;

struct ConVarRef
{
    IConVar* object;
    ConVar* variable;

    explicit ConVarRef(const char* name)
    {
        ConVar* found = g_Cvars_14D40B348
            ? g_Cvars_14D40B348->methods[16](g_Cvars_14D40B348, name)
            : &g_EmptyCvar_141F0A360;
        object = found;
        if (!object)
        {
            auto* empty = static_cast<IConVar*>(&g_EmptyCvar_141F0A360);
            object = reinterpret_cast<IConVar*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(empty))));
        }
        // The console system exposes IConVar after the command base.
        variable = reinterpret_cast<ConVar*>(reinterpret_cast<uintptr_t>(object) - sizeof(Base));
        if (object == static_cast<IConVar*>(&g_EmptyCvar_141F0A360) && (g_Cvars_14D40B348 || g_WarnMissing_1427D7D3F))
            g_WarnMissing_1427D7D3F = false;
    }
};

static_assert(sizeof(Base) == 0x40 && offsetof(ConVar, text) == 0x58, "Console variable layout");

struct Object { void** methods; };
template<int Offset, class Ret, class... Args>
static FORCEINLINE Ret Call(Object* obj, Args... args)
{
    using Fn = Ret (*)(Object*, Args...);
    return reinterpret_cast<Fn>(obj->methods[Offset / 8])(obj, args...);
}
struct Key
{
    char pad[3];
    unsigned char low;
    char fields[0x26];
    unsigned short high;
};
extern "C" Key* g_Playlist_16705B9F0;
extern "C" Object g_CommandLine_141F07600, g_Names_141F105C0;
extern "C" bool g_HasCommandLine_167208B0D;
extern "C" int DetectGameMode_1402386B0(const char*, const char*);
static FORCEINLINE const char* Name(Key* key)
{
    if (!key)
        return "";
    return Call<0x20, const char*>(&g_Names_141F105C0, (key->high << 8) | key->low);
}
struct alignas(8) Client { byte data[0x4a4c0]; };
struct alignas(8) Server
{
    byte pad[8];
    int state, reserved, tick;
    byte rest[0x2d63600 - 20];
};
template<class T> FORCEINLINE T& Field(Client* c, int offset)
{
    return *reinterpret_cast<T*>(c->data + offset);
}
extern "C" {
extern Server g_Server_16073AE00;
extern Object *g_Host_14B37C3C0, *g_Files_14D40B2F0, *g_Level_141734EB8, *g_Render_14D40B378;
extern Object g_Events_141741310;
extern Object *g_Game_141732048, *g_Listener_14B383428;
extern bool g_Menu_14B37BF86, g_Dedicated_14B37D96B, g_Ready_163442368;
extern int g_Mode_14184500C;
extern float g_Time_141844FE0, g_Last_141844FF8;
extern const char* g_Map_141845028;
extern bool g_Loading_14C198A98, g_Valid_1634F1630, g_Failed_141718563;
extern void* g_Context_1634F1610;
extern int g_Status_163597658;
extern u64 g_Step_167110C28, g_Base_167110C20;
extern byte g_World_1634F1508[];
double Time_140466C00();
void FormatServerId_140238340();
void SetMap_14022A4A0(const char*);
void Prepare_14023BE30(const char*);
void Begin_14033BCB0();
void StripExtension_14047D030(const char*, char*, ptrdiff_t);
char* Append_1411C1A80(char*,const char*,size_t);
char* Copy_1411BD6D0(char*,const char*,size_t);
void ResetFake_140302FD0(Client*);
void CancelTransfer_140263A00(void*);
void UpdateHibernation_140312A90();
void SendLocalPing_140303A50(Client*);
void Flush_14025EF70(void*,bool);
void Clear_140261D10(void*,int);
void Queue_140274200(int);
int Compare_1411C3A50(const char*,const char*);
void MapPlaylist_1402383D0(const char*);
void ExecGameTypeConfiguration_140312BD0(Server*,const char*);
void Configure_140313AC0(Server*,bool,bool,int);
bool Spawn_140312D80(Server*,const char*,const char*);
void Activate_1403606E0();
void FlattenMapEntityLump_1402222D0(void*);
void SetPaused_1403102D0(Server*,bool);
bool RestartSignon_140309AE0();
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
        UpdateHibernation_140312A90();
}

// The host owns one client record per slot. Connected clients have a server
// and any assigned client ID indexes the server's listener table.
static FORCEINLINE void Inactivate(Client* c)
{
    if (Field<bool>(c, 0x5a0))
    {
        ResetFake_140302FD0(c);
        return;
    }
    int state = Field<int>(c, 0x3b0);
    if (state < 2)
        return;
    short id = Field<short>(c, 0x14);
    if (id != -1 && At<short>(0x2d07600, id) && state >= 3 && Field<Server*>(c, 0x370)->state >= 2)
        Call<0x20, void>(g_Listener_14B383428, id, "inactivate");
    CancelTransfer_140263A00(c->data + 0x487c0);
    Field<int>(c, 0x3c8) = -1;
    *reinterpret_cast<u64 __unaligned*>(c->data + 0x3cc) = 0;
    Field<int>(c, 0x3d4) = -1;
    Field<int>(c, 0x59c) = -1;
    Field<int>(c, 0x318) = 0;
    Field<int>(c, 0x334) = 0;
    Field<int>(c, 0x378) = 0;
    Field<short>(c, 0x37c) = 0;
    Field<int>(c, 0x380) = 0;
    Field<int>(c, 0x384) = -1;
    Field<byte>(c, 0x388) = 0;
    SetState(c, 9);
    if (void* channel = Field<void*>(c, 0x3a0))
    {
        Flush_14025EF70(channel, true);
        SendLocalPing_140303A50(c);
        Clear_140261D10(Field<void*>(c, 0x3a0), 0);
    }
    *reinterpret_cast<short __unaligned*>(c->data + 0x369) = 0;
    Field<byte>(c, 0x186a0) = 0;
    Field<byte>(c, 0x36b) = 0;
    byte* tail = c->data + 0x4a404;
    if (tail)
        memset(tail, 0, 16);
}
// Level names passed to the host are non-null and remain valid through server startup.
static FORCEINLINE void Path(const char* map, char* out)
{
    StripExtension_14047D030(map, out, 260);
    size_t length = strlen(out);
    size_t count = 4;
    if (length + 4 >= 260)
        count = 259 - length;
    if (count)
        Append_1411C1A80(out, ".bsp", count)[259] = 0;
}
}

// @decomp va=0x1402387b0 symbol=Host_ChangeLevel status=cleaned name=Host_ChangeLevel subsys=engine_core
extern "C" DECOMP_NOINLINE void Host_ChangeLevel(bool transition, const char* map, const char* landmark)
{
    Time_140466C00();
    if (g_Server_16073AE00.state < 2)
        return;
    if (!g_Menu_14B37BF86)
        FormatServerId_140238340();
    Call<0x440, void>(g_Host_14B37C3C0);
    if (!g_Dedicated_14B37D96B)
        SetMap_14022A4A0(map);
    // ConVarRef is trivially destructible. Only the initializing thread constructs it.
    static int guard;
    alignas(ConVarRef) static byte storage[sizeof(ConVarRef)];
    if (guard > static_cast<volatile int&>(_Init_thread_epoch))
    {
        _Init_thread_header(&guard);
        if (guard == -1)
        {
            new (storage) ConVarRef("mp_gamemode");
            _Init_thread_footer(&guard);
        }
    }
    ConVarRef& mode = *reinterpret_cast<ConVarRef*>(storage);

    const char* gameMode = mode.variable->text;
    if (map)
        Prepare_14023BE30(map);
    Call<0x138, void>(&g_Events_141741310, map, gameMode);
    Call<0xe0, void>(g_Files_14D40B2F0);
    Begin_14033BCB0();
    char path[260];
    Path(map, path);
    Call<0x70, void>(g_Level_141734EB8, path);
    char next[96], point[96], previous[96];
    Copy_1411BD6D0(next, map, 96);
    next[95] = 0;
    const char* spot;
    if (!landmark)
        spot = nullptr;
    else
    {
        Copy_1411BD6D0(point, landmark, 96);
        point[95] = 0;
        spot = point;
    }
    Call<0x290, void>(g_Render_14D40B378);
    Copy_1411BD6D0(previous, &At<char>(0x15), 96);
    previous[95] = 0;
    Call<0x40, void>(g_Game_141732048);
    for (int i = 0; i < At<int>(0x3bc); ++i)
        Inactivate(&At<Client>(0x400, i));
    Queue_140274200(1);
    At<bool>(0x14) = !Compare_1411C3A50(map, "mp_lobby");
    MapPlaylist_1402383D0(map);
    g_Mode_14184500C = DetectGameMode_1402386B0(Name(g_Playlist_16705B9F0), map);
    ExecGameTypeConfiguration_140312BD0(&g_Server_16073AE00, map);
    Configure_140313AC0(&g_Server_16073AE00, g_Mode_14184500C == 3, At<bool>(0x14), At<int>(0x3bc));
    Time_140466C00();
    g_Map_141845028 = map;
    int info = Call<0x10, int>(g_Game_141732048);
    if (!Spawn_140312D80(&g_Server_16073AE00, next, spot))
        return;
    if (unsigned(g_Mode_14184500C) - 1u <= 1 && !g_Loading_14C198A98)
        Activate_1403606E0();
    g_Last_141844FF8 = g_Time_141844FE0 = g_Server_16073AE00.tick * At<float>(0x3d0);
    FlattenMapEntityLump_1402222D0(g_World_1634F1508);
    if (transition)
    {
        if (!Call<0x18, bool>(g_Game_141732048, next,
                g_Valid_1634F1630 != IndexOps::ThroughCarry(byte(0)) ? g_Context_1634F1610 : nullptr,
                previous, spot, true, false, info))
            goto failed;
        SetPaused_1403102D0(&g_Server_16073AE00, true);
        g_Ready_163442368 = true;
    }
    else if (!Call<0x18, bool>(g_Game_141732048, next,
                g_Valid_1634F1630 != IndexOps::ThroughCarry(byte(0)) ? g_Context_1634F1610 : nullptr,
                static_cast<char*>(nullptr), static_cast<const char*>(nullptr), false, false, info))
    {
    failed:
        g_Loading_14C198A98 = false;
        g_Status_163597658 = 0;
        g_Failed_141718563 = true;
        g_Step_167110C28 = 0;
        g_Base_167110C20 = 0;
        return;
    }
    RestartSignon_140309AE0();
}
