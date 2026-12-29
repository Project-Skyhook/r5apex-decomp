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
extern "C" Object g_CommandLine_141F07600, g_Names_141F105C0;
extern "C" bool g_HasCommandLine_167208B0D;
extern "C" void SetPlaylist_1402790C0(const char*);
extern "C" void ApplyMap_1402386B0(const char*, const char*);
extern "C" void Solo_1402792B0();
extern "C" Key* Mode_140279430(Key*, int);
extern "C" bool PlaylistForMap(const char*, char*, int, char*, int);

extern "C" {
// The map lookup uses two fixed-size buffers.
static DECOMP_NOINLINE bool PlaylistForMap_14027A030(const char* map, char* playlist, int capacity, char* mode, int modeCapacity)
{
    return PlaylistForMap(map, playlist, capacity, mode, modeCapacity);
}
}

static FORCEINLINE const char* Name(Key* key)
{
    if (!key)
        return "";
    return Call<0x20, const char*>(&g_Names_141F105C0, (key->high << 8) | key->low);
}
static FORCEINLINE const char* ModeName(Key* key)
{
    return key ? Call<0x20, const char*>(&g_Names_141F105C0, (key->high << 8) | key->low) : "";
}
static FORCEINLINE bool Multiplayer(const char* map)
{
    const char* prefix = "mp_";
    u64 pos = 0;
    while (prefix[pos])
    {
        if (map[pos] != prefix[pos])
            return false;
        ++pos;
    }
    return pos != 0;
}
}

// @decomp va=0x1402383d0 symbol=MapPlaylist_1402383D0 status=cleaned name=MapPlaylist subsys=engine_core
extern "C" DECOMP_NOINLINE void MapPlaylist_1402383D0(const char* map)
{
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

    const char* previous = Name(g_Playlist_16705B9F0);
    Object* cmd = !g_HasCommandLine_167208B0D ? nullptr : &g_CommandLine_141F07600;
    if (Call<0x58, int>(cmd, "-playlistfrommap"))
    {
        char playlist[32] = {}, game[32] = {};
        if (PlaylistForMap_14027A030(map, playlist, 32, game, 32) && *playlist && *game)
        {
            if (strlen(playlist) >= 1)
                SetPlaylist_1402790C0(playlist);
            Call<0x18, void>(reinterpret_cast<Object*>(mode.object), game);
            return;
        }
    }
    ApplyMap_1402386B0(Name(g_Playlist_16705B9F0), map);
    if (Multiplayer(map))
    {
        if (!strcmp(previous, "solo"))
            Solo_1402792B0();
        else if (!strcmp(mode.variable->text, "solo"))
            Solo_1402792B0();
    }
    else
    {
        SetPlaylist_1402790C0("solo");
        Call<0x18, void>(reinterpret_cast<Object*>(mode.object), ModeName(Mode_140279430(g_Playlist_16705B9F0, 0)));
    }
}
