#include <intrin.h>
#include <string.h>
#include <new>
extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int*);
extern "C" void _Init_thread_footer(int*);
// @decomp-ltcg
// @decomp-remove-flag /GT
// @decomp-flags /GA /fp:precise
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
        variable = reinterpret_cast<ConVar*>(reinterpret_cast<byte*>(object) - sizeof(Base));
        if (object == static_cast<IConVar*>(&g_EmptyCvar_141F0A360) && (g_Cvars_14D40B348 || g_WarnMissing_1427D7D3F))
            g_WarnMissing_1427D7D3F = false;
    }
};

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
extern "C" Object g_Names_141F105C0;
extern "C" int ApplyMap_1402386B0(const char*, const char*);
static FORCEINLINE const char* Name(Key* key)
{
    if (!key)
        return "";
    return Call<0x20, const char*>(&g_Names_141F105C0, (key->high << 8) | key->low);
}
struct Server
{
    byte pad[8];
    int state, socketIndex, tick;
    byte rest[0x2d63600 - 20];
};
extern "C" {
extern Server g_Server_16073AE00;
extern Object *g_Host_14B37C3C0, *g_Level_141734EB8, *g_Render_14D40B378;
extern Object g_Events_141741310;
extern Object *g_Game_141732048;
extern bool g_Menu_14B37BF86, g_Dedicated_14B37D96B;
extern int g_Mode_14184500C;
extern float g_Time_141844FE0, g_Last_141844FF8;
extern const char* g_Map_141845028;
extern bool g_Loading_14C198A98, g_Valid_1634F1630, g_Failed_141718563;
extern void* g_Context_1634F1610;
extern int g_Status_163597658;
extern u64 g_Step_167110C28, g_Base_167110C20;
extern byte g_World_1634F1508[];
void Reset_140238340();
void SetMap_14022A4A0(const char*);
void Prepare_14023BE30(const char*);
void StripExtension_14047D030(const char*,char*,int);
char* Append_1411C1A80(char*,const char*,size_t);
char* Copy_1411BD6D0(char*,const char*,size_t);
int Compare_1411C3A50(const char*,const char*);
void MapPlaylist_1402383D0(const char*);
void Setup_140312BD0(Server*,const char*);
void Configure_140313AC0(Server*,bool,bool,int);
bool Spawn_140312D80(Server*,const char*,const char*);
void Activate_1403606E0();
void Init_1402222D0(void*);
bool Restart_140309AE0();
}
template<class T> FORCEINLINE T& At(int offset, int i = 0)
{
    return reinterpret_cast<T*>(reinterpret_cast<byte*>(&g_Server_16073AE00) + offset)[i];
}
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
struct Socket
{
    int port;
    bool open;
    int descriptor, pending, flags;
};
extern "C" {
extern double g_Timeout_14C119C18;
extern int g_MapFlags_141734EA8, g_GameFlags_141739178;
extern Object* g_Title_141739188;
extern bool g_Reset_1606865E5, g_Started_141736384, g_Offline_14B37BF87, g_Enabled_14B37C52C;
extern bool g_Active_141736389, g_Load_1634DE41B, g_Demo_162C61208;
extern char g_ClientMap_1606866C0[64], g_Prefix_160686680[64];
extern int g_LastError_14B37C6F4, g_SplitCount_141740D64;
extern Socket* g_Sockets_160695908;
extern int g_SocketCount_160695920;
extern byte g_Lock_15FA75EB8[], g_Commands_15FA82B10[];
void Extract_14047CF50(const char*,char*,int);
void Lower_1411C1878(char*);
int Format_14047CBE0(char*,int,const char*,...);
void Enable_140267B80();
void Mount_140341700(const char*,const char*,bool);
void Refresh_1403420B0(bool);
void AppendCommand_14046EDF0(void*,const char*,int,int);
__declspec(dllimport) int closesocket(u64);
__declspec(dllimport) int WSAGetLastError();
__declspec(dllimport) void EnterCriticalSection(void*);
__declspec(dllimport) void LeaveCriticalSection(void*);
extern byte g_ListFlag_14173EAE0;
extern int g_ListCount_14173EB00;
extern void* g_ListMgr_14173EAD0;

}

// @decomp va=0x14025e1e0 symbol=MgrList_SetFlag_14025E1E0 linkage=internal status=cleaned name=LockStringTables subsys=engine_core
static DECOMP_NOINLINE byte MgrList_SetFlag_14025E1E0(void* self, byte val)
{
    (void)self;
    byte prev = g_ListFlag_14173EAE0;
    g_ListFlag_14173EAE0 = val;
    for (int i = 0; i < g_ListCount_14173EB00; ++i)
    {
        void* item = ((void* (*)(void*, int))(*(void***)&g_ListMgr_14173EAD0)[0x20 / 8])(&g_ListMgr_14173EAD0, i);
        ((void (*)(void*, byte))(*(void***)item)[0xb8 / 8])(item, val);
    }
    return prev;
}
extern "C"
{
    __declspec(dllimport) int QueryPerformanceCounter(s64*);
    __declspec(dllimport) int QueryPerformanceFrequency(s64*);
    extern bool g_TimeReady_16721506D;
    extern s64 g_Frequency_167EDD938;
    extern s64 g_TicksPerMs_167EDD930;
    extern s64 g_BaseCounter_167F4F4C0;
    extern bool g_FixedStep_14D40BAD6;
    extern double g_Time_14D40BAE8;
}


static FORCEINLINE void BeginTime(s64& counter)
{
    if (!g_TimeReady_16721506D)
    {
        g_TimeReady_16721506D = true;
        QueryPerformanceFrequency(&g_Frequency_167EDD938);
        g_TicksPerMs_167EDD930 = g_Frequency_167EDD938 / 1000;
        QueryPerformanceCounter(&g_BaseCounter_167F4F4C0);
    }
    if (g_FixedStep_14D40BAD6)
        g_Time_14D40BAE8 += 1.0 / 66.0;
    else
    {
        QueryPerformanceCounter(&counter);
    }
}
static FORCEINLINE const char* Text(Object* var, int flags)
{
    if (flags & 0x1000)
        return "FCVAR_NEVER_AS_STRING";
    const char* text = reinterpret_cast<ConVar*>(var)->text;
    return text ? text : "";
}
static FORCEINLINE int Port()
{
    const int index = g_Server_16073AE00.socketIndex;
    if (index >= 0 && index < g_SocketCount_160695920)
        return g_Sockets_160695908[index].port;
    return 0;
}
}

// The caller reserves a fifth argument slot. Its incoming contents are unused.
// @decomp va=0x140238da0 symbol=Host_NewGame status=cleaned name=Host_NewGame subsys=engine_core
extern "C" DECOMP_NOINLINE bool Host_NewGame(const char* map, int, bool load, bool split, s64 clockScratch)
{
    if (g_Timeout_14C119C18 != 0.0)
        return false;
    Call<0x440, void>(g_Host_14B37C3C0);
    if (!g_Menu_14B37BF86)
        Reset_140238340();
    char scratch[512], path[260], old[260];
    Path(map, path);
    Copy_1411BD6D0(old, Text(g_Level_141734EB8, g_MapFlags_141734EA8), 260);
    old[259] = 0;
    Call<0x70, void>(g_Level_141734EB8, path);
    At<bool>(0x14) = !Compare_1411C3A50(map, "mp_lobby");
    MapPlaylist_1402383D0(map);
    g_Mode_14184500C = ApplyMap_1402386B0(Name(g_Playlist_16705B9F0), map);
    Setup_140312BD0(&g_Server_16073AE00, map);
    Configure_140313AC0(&g_Server_16073AE00, g_Mode_14184500C == 3, At<bool>(0x14), At<int>(0x3bc));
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
    if (!g_Dedicated_14B37D96B)
        SetMap_14022A4A0(map);
    Call<0x290, void>(g_Render_14D40B378);
    g_Reset_1606865E5 = false;
    Copy_1411BD6D0(g_ClientMap_1606866C0, map, 64);
    g_ClientMap_1606866C0[63] = 0;
    {
        char* name = scratch;
        if (map)
            Extract_14047CF50(map, name, 260);
        else
            name[0] = 0;
        Lower_1411C1878(name);
        Format_14047CBE0(g_Prefix_160686680, 64, "%s:  ", name);
    }
    Object* game = g_Game_141732048;
    if (game)
    {
        Call<8, void>(game);
        game = g_Game_141732048;
    }
    g_Started_141736384 = true;
    if (!g_Offline_14B37BF87 && g_Enabled_14B37C52C != true)
    {
        g_Enabled_14B37C52C = true;
        Enable_140267B80();
        game = g_Game_141732048;
    }
    int index = g_Server_16073AE00.socketIndex;
    int handle = g_Sockets_160695908[index].pending;
    if (handle)
    {
        if (closesocket(handle) == -1)
            g_LastError_14B37C6F4 = WSAGetLastError();
        if (index >= 0 && g_Sockets_160695908[index].pending == handle)
        {
            g_Sockets_160695908[index].pending = 0;
            _ReadBarrier();
            g_Sockets_160695908[index].open = false;
        }
        game = g_Game_141732048;
    }
    if (!*Text(g_Title_141739188, g_GameFlags_141739178))
        Call<0x70, void>(g_Title_141739188, Call<0x78, const char*>(game));
    BeginTime(clockScratch);
    g_Active_141736389 = false;
    {
        char* vpk = scratch;
        Format_14047CBE0(vpk, 260, "vpk/client_%s.bsp", map);
        Mount_140341700(vpk, map, true);
        Refresh_1403420B0(true);
    }
    g_Map_141845028 = map;
    int info = Call<0x10, int>(g_Game_141732048);
    if (!Spawn_140312D80(&g_Server_16073AE00, map, nullptr))
    {
        g_Active_141736389 = true;
        return false;
    }
    if (unsigned(g_Mode_14184500C - 1) <= 1)
        Activate_1403606E0();
    g_Last_141844FF8 = g_Time_141844FE0 = g_Server_16073AE00.tick * At<float>(0x3d0);
    g_Load_1634DE41B = load;
    Call<0x58, void>(&g_Events_141741310, 9, 0);
    byte previous = MgrList_SetFlag_14025E1E0(nullptr, 0);
    Init_1402222D0(g_World_1634F1508);
    if (!Call<0x18, bool>(g_Game_141732048, map, g_Valid_1634F1630 ? g_Context_1634F1610 : nullptr, nullptr, nullptr, false, load, info))
    {
        if (unsigned(g_Mode_14184500C - 1) <= 1)
        {
            g_Loading_14C198A98 = false;
            g_Status_163597658 = 0;
            g_Failed_141718563 = true;
            g_Step_167110C28 = 0;
            g_Base_167110C20 = 0;
        }
        return false;
    }
    MgrList_SetFlag_14025E1E0(nullptr, previous);
    if (!Restart_140309AE0())
        return false;
    if (!g_Demo_162C61208)
    {
        char* command = scratch;
        if (split && g_SplitCount_141740D64 > 1)
            Format_14047CBE0(command, 512, "connect_splitscreen localhost:%d %d", u16(Port()), g_SplitCount_141740D64);
        else
            Format_14047CBE0(command, 512, "connect localhost:%d", u16(Port()));
        EnterCriticalSection(g_Lock_15FA75EB8);
        AppendCommand_14046EDF0(g_Commands_15FA82B10, command, 0, -1);
        LeaveCriticalSection(g_Lock_15FA75EB8);
    }
    return true;
}

namespace
{
struct PlayerInfo
{
    char name[256];
    char tag[16];
    char identifier[64];
    int playerId;
    byte fake;
    byte reserved[3];
};

struct UserInfoClient
{
    byte pad[0x416];
    char name[256];
    byte pad2[0x7b0 - 0x516];
    int signonState;
    byte pad3[0x830 - 0x7b4];
    int playerId;
    char identifier[64];
    char tag[16];
    byte pad4[0x9a0 - 0x884];
    byte fake;
    byte pad5[0x4a4c0 - 0x9a1];
};

struct StringTable
{
    struct Methods
    {
        void* slots[14];
        void (*SetUserData)(StringTable*, int, int, const void*);
    }* methods;
};
struct UserInfoServer
{
    byte pad[0xd8];
    StringTable* table;
};

extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);

template<size_t N>
static FORCEINLINE void Copy(char (&out)[N], const char* src)
{
    CopyText_1411BD6D0(out, src, N);
    out[N - 1] = 0;
}

static FORCEINLINE bool GetPlayerInfo(UserInfoClient* const& client, PlayerInfo* info)
{
    memset(info, 0, sizeof(*info));
    if (client->signonState < 2)
        return false;
    Copy(info->name, client->name);
    Copy(info->tag, client->tag);
    Copy(info->identifier, client->identifier);
    info->playerId = client->playerId;
    info->fake = client->fake;
    return true;
}
}

// @decomp va=0x14030f540 symbol=UpdateUserInfo_14030F540 status=cleaned name=UpdateUserInfo subsys=network
extern "C" DECOMP_NOINLINE void UpdateUserInfo_14030F540(UserInfoServer* server, int index)
{
    if (!server->table)
        return;
    u8 locked = MgrList_SetFlag_14025E1E0(server, false);
    PlayerInfo info;
    if (GetPlayerInfo(reinterpret_cast<UserInfoClient*>(server) + index, &info))
        server->table->methods->SetUserData(server->table, index, sizeof(info), &info);
    else
        server->table->methods->SetUserData(server->table, index, 0, nullptr);
    MgrList_SetFlag_14025E1E0(server, locked);
}
