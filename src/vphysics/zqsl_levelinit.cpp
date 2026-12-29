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
    ConVar* parent;
    const char* initial;
    char data[0x10];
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
struct Target { char pad[0x521]; char name[1]; };
struct Brush
{
    char core[0x18];
    Object network;
    char fields[0xa08 - 0x20];
    Target* target;
    const char* name;
    int key;
};
struct Less { bool operator()(Brush* a, Brush* b) const { return a->key > b->key; } };
struct Entry
{
    char pad[0xac0];
    int id;
};
struct State
{
    u64 start, end;
    int size, capacity;
    void* data;
    int count;
};
struct Event { const char* level; int unused, type; };
extern "C" {
struct Systems { Object** values; u64 pad[2]; int count; };
extern Systems g_Systems_142319240;
extern State g_State_16447CB68;
extern char g_Storage_14171C180[];
extern ConVar *g_Mode_1422D9238, *g_Bloom_1422E2BA8, *g_Light_1422E1368, *g_Color_1422DBCA8;
extern bool g_Loading_14D415272;
struct Brushes { Brush* values[50]; s64 count; };
extern Brushes g_List_16434D9F0;
extern Target* g_Targets_16434FD00[];
extern int g_TargetCount_16434FE90;
extern Entry** g_Entries_16447CA10;
extern int g_EntryCount_16447CA28, g_Next_14171FB28;
extern Object *g_Engine_14D415040, g_Command_1422E39C0, *g_Manager_14D4151F0;
extern void* g_LevelEvent_141720088;
void Init_1403CC600(Object*);
void Update_1405BBF50();
void Prepare_1405BC2F0();
void Start_1406C7BE0();
void Sort_1406B45B0(Brush**, Brush**, s64, Less);
void Set_14071D7E0(void*);
const char* LevelName_1408B1A70();
void FireEvent_141055BF0(Object*, void*, Event*, int, void*, void*);
}

static FORCEINLINE void Reset(ConVar* var)
{
    Call<0x18, void>(reinterpret_cast<Object*>(&var->methods), var->initial);
}
static FORCEINLINE Target* Find(const char* name)
{
    if (name)
    {
        s64 count = g_TargetCount_16434FE90;
        for (s64 i = 0; i < count; ++i)
        {
            Target* target = g_Targets_16434FD00[i];
            if (!strcmp(target->name, name))
                return target;
        }
    }
    return nullptr;
}
}

// @decomp va=0x1405bbbb0 symbol=LevelInitPostEntity_1405BBBB0 status=cleaned name=LevelInitPostEntity subsys=physics
extern "C" DECOMP_NOINLINE void LevelInitPostEntity_1405BBBB0(void*)
{
    int count = g_Systems_142319240.count;
    for (int i = 0; i < count; ++i)
    {
        auto system = reinterpret_cast<u64>(g_Systems_142319240.values[i]);
        Init_1403CC600(reinterpret_cast<Object*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(system))));
    }

    g_State_16447CB68.start = 0;
    g_State_16447CB68.end = 0;
    g_State_16447CB68.size = 4;
    g_State_16447CB68.capacity = 1024;
    g_State_16447CB68.data = g_Storage_14171C180;
    g_State_16447CB68.count = 0;

    // ConVarRef is trivially destructible. Only the initializing thread constructs it.
    static int guard;
    alignas(ConVarRef) static byte storage[sizeof(ConVarRef)];
    if (guard > static_cast<volatile int&>(_Init_thread_epoch))
    {
        _Init_thread_header(&guard);
        if (guard == -1)
        {
            new (storage) ConVarRef("mat_autoexposure_force_value");
            _Init_thread_footer(&guard);
        }
    }
    ConVarRef& exposure = *reinterpret_cast<ConVarRef*>(storage);
    Reset(g_Mode_1422D9238);
    Reset(exposure.variable->parent);
    Reset(g_Bloom_1422E2BA8);
    Reset(g_Light_1422E1368);
    Reset(g_Color_1422DBCA8);
    g_Loading_14D415272 = false;
    Update_1405BBF50();
    Prepare_1405BC2F0();
    Start_1406C7BE0();
    for (s64 i = static_cast<int>(g_List_16434D9F0.count); i > 0; )
    {
        Brush* brush = g_List_16434D9F0.values[--i];
        Target* target = Find(brush->name);
        if (target)
            brush->target = target;
        else
        {
            Call<0x10, void>(&brush->network);
            if (g_List_16434D9F0.count > 0)
            {
                if (i != g_List_16434D9F0.count - 1)
                    g_List_16434D9F0.values[i] = g_List_16434D9F0.values[g_List_16434D9F0.count - 1];
                --g_List_16434D9F0.count;
            }
        }
    }
    Brush** end = g_List_16434D9F0.values + g_List_16434D9F0.count;
    Less less;
    Sort_1406B45B0(g_List_16434D9F0.values, end, end - g_List_16434D9F0.values, less);
    g_Next_14171FB28 = 0;
    int entries = g_EntryCount_16447CA28;
    for (int i = 0; i < entries; ++i)
        if (g_Next_14171FB28 == g_Entries_16447CA10[i]->id)
            ++g_Next_14171FB28;
    Set_14071D7E0(Call<0x690, void*>(g_Engine_14D415040));
    Call<0x38, void>(&g_Command_1422E39C0);
    if (void* event = g_LevelEvent_141720088)
    {
        Event arg;
        const char* level = LevelName_1408B1A70();
        arg.type = 0x220000;
        arg.level = level;
        FireEvent_141055BF0(g_Manager_14D4151F0, event, &arg, 1, nullptr, nullptr);
    }
}
