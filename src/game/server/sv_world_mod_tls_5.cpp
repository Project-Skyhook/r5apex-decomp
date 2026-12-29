#include <intrin.h>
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
    ConVar* parent;
    char data[0x18];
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
            object = static_cast<IConVar*>(&g_EmptyCvar_141F0A360);
        variable = static_cast<ConVar*>(object);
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
    byte pad[3];
    u8 low;
    byte fields[0x14];
    int number;
    byte reserved[0xc];
    u8 type;
    u16 high;
};
struct Message { byte header[9]; char text[0x10f]; };
extern "C" {
extern Object g_Names_141F105C0, *g_Engine_14D4EC388;
extern ConVar *g_Slots_14231D798, *g_Coop_14D4EC390;
int Compare_140466D30(const char*, const char*);
const char* String_140474AE0(Key*, const char*, const char*);
int Integer_1404748F0(Key*, const char*, int);
Key* Find_140D59270(Key*, const char*);
Key* FindKey_1404744E0(Key*, const char*, bool);
void Rename_140475310(Key*, const char*);
int Parse_1411ADD80(const char*);
Message* Format_140222110(Message*, const char*, ...);
}
static FORCEINLINE const char* Name(Key* key)
{
    return Call<0x20, const char*>(&g_Names_141F105C0, (key->high << 8) | key->low);
}
static FORCEINLINE void SetSlots(Key* key, int count)
{
    if (Key* slots = FindKey_1404744E0(key, "members/numSlots", true))
    {
        slots->number = count;
        slots->type = 2;
    }
}
}

// @decomp va=0x140d59300 symbol=ExecGameType_140D59300 status=cleaned name=ExecGameTypeCfg subsys=server_and_world
extern "C" DECOMP_NOINLINE void ExecGameType_140D59300(void*, Key* key)
{
    if (!key)
        return;
    bool prepared = false;
    if (!Compare_140466D30(Name(key), "::ExecGameTypeCfg"))
    {
        if (!g_Engine_14D4EC388)
            return;
        const char* map = String_140474AE0(key, "map/mapname", "");
        if (!map || !*map)
            return;
        Key* command = Call<0x30, Key*>(g_Engine_14D4EC388);
        if (!command || Find_140D59270(command, "changelevel"))
            return;
        if (Find_140D59270(command, "map_background"))
        {
            Call<0x80, void>(reinterpret_cast<Object*>(g_Slots_14231D798), 1);
            static ConVarRef coop("coop");
            if (coop.object != static_cast<IConVar*>(&g_EmptyCvar_141F0A360))
                Call<8, void>(reinterpret_cast<Object*>(coop.object), 0);
            SetSlots(key, 1);
            return;
        }
        prepared = true;
        if (Find_140D59270(command, "reserved"))
        {
            SetSlots(key, g_Slots_14231D798->value);
            return;
        }
        Rename_140475310(key, "R5");
        const char* players = Call<0x2e0, const char*>(g_Engine_14D4EC388, "max_players");
        int count = Parse_1411ADD80(players ? players : "");
        if (!count)
            count = 6;
        if (Find_140D59270(command, "*sp"))
            count = 1;
        SetSlots(key, count);
    }
    if (Compare_140466D30(Name(key), "R5"))
        return;
    if (int slots = Integer_1404748F0(key, "members/numSlots", 0))
        Call<0x80, void>(reinterpret_cast<Object*>(g_Slots_14231D798), slots);
    const char* level = String_140474AE0(key, "game/map", "");
    if (!level || !*level || prepared)
        return;
    if (g_Coop_14D4EC390 && g_Coop_14D4EC390->parent->value)
        Call<8, void>(reinterpret_cast<Object*>(&g_Coop_14D4EC390->methods), 0);
    static ConVarRef disable("map_wants_save_disable");
    Call<8, void>(reinterpret_cast<Object*>(disable.object), 0);
    Message command;
    if (const char* save = String_140474AE0(key, "game/save", nullptr))
    {
        Call<0xb8, void>(g_Engine_14D4EC388, "maxplayers 1\n");
        Message* msg = Format_140222110(&command, "%s %s\n", "load", save);
        Call<0xb8, void>(g_Engine_14D4EC388, msg->text);
        Call<0xc8, void>(g_Engine_14D4EC388);
    }
    else
    {
        const char* action = String_140474AE0(key, "map/mapcommand", "map");
        Message* msg = Format_140222110(&command, "%s %s reserved\n", action, level);
        Call<0xb8, void>(g_Engine_14D4EC388, msg->text);
    }
}

