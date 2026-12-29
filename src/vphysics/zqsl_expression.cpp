#include "tier0/platform.h"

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
            object = static_cast<IConVar*>(&g_EmptyCvar_141F0A360);
        variable = static_cast<ConVar*>(object);
        if (object == static_cast<IConVar*>(&g_EmptyCvar_141F0A360) && (g_Cvars_14D40B348 || g_WarnMissing_1427D7D3F))
            g_WarnMissing_1427D7D3F = false;
    }
};

struct Expression { byte pad[12]; bool value; byte gap[3]; };
struct Tree { void* compare; Expression* nodes; byte pad[0x20]; };
struct System
{
    struct Methods
    {
        void* reserved[3];
        int (*FindSymbol)(System*, const char*, bool);
    }* methods;
    byte pad[0xf8];
    Tree tree;
    byte lock[40];
};
extern "C"
{
    __declspec(dllimport) void EnterCriticalSection(void*);
    __declspec(dllimport) void LeaveCriticalSection(void*);
    u16 Lookup_14059DC60(Tree*, const int*);
    const char* Language_140465220();
    int Compare_140466D30(const char*, const char*);
}

struct Guard
{
    void* lock;
    explicit Guard(void* p) : lock(p) { EnterCriticalSection(lock); }
    ~Guard() { LeaveCriticalSection(lock); }
};

static FORCEINLINE bool HasPrefix(const char* text)
{
    size_t left = 5;
    const char* prefix = "CVAR_";
    const char* name = text;
    do
    {
        int a = *name++;
        int b = *prefix++;
        --left;
        if (a != b)
        {
            if (a >= 'a' && a <= 'z') a -= 32;
            if (b >= 'a' && b <= 'z') b -= 32;
            if (a != b) return false;
        }
        if (!a) break;
    } while (left);
    return true;
}
}

// @decomp va=0x14059d920 symbol=ExpressionSymbol_14059D920 status=cleaned name=CKeyValuesSystem::GetKeyValuesExpressionSymbol subsys=physics
extern "C" DECOMP_NOINLINE bool ExpressionSymbol_14059D920(System* system, const char* symbol)
{
    if (!symbol)
        return false;
    const char* name = *symbol == '$' ? symbol + 1 : symbol;
    int key = system->methods->FindSymbol(system, name, false);
    if (key != -1)
    {
        Guard scope(system->lock);
        u16 index = Lookup_14059DC60(&system->tree, &key);
        if (index != 0xffff)
        {
            bool value = system->tree.nodes[index].value;
            return value;
        }
    }
    if (!Compare_140466D30(name, "GAMECONSOLESPLITSCREEN") ||
        !Compare_140466D30(name, "GAMECONSOLEGUEST"))
        return false;
    if (!Compare_140466D30(name, "ENGLISH") ||
        !Compare_140466D30(name, "JAPANESE") ||
        !Compare_140466D30(name, "GERMAN") ||
        !Compare_140466D30(name, "FRENCH") ||
        !Compare_140466D30(name, "SPANISH") ||
        !Compare_140466D30(name, "ITALIAN") ||
        !Compare_140466D30(name, "KOREAN") ||
        !Compare_140466D30(name, "TCHINESE") ||
        !Compare_140466D30(name, "PORTUGUESE") ||
        !Compare_140466D30(name, "SCHINESE") ||
        !Compare_140466D30(name, "POLISH") ||
        !Compare_140466D30(name, "RUSSIAN") ||
        !Compare_140466D30(name, "TURKISH"))
    {
        const char* language = Language_140465220();
        if (!language || !*language)
            language = "english";
        return !Compare_140466D30(name, language);
    }
    if (HasPrefix(name))
    {
        ConVarRef ref(name + 5);
        if (ref.object != static_cast<IConVar*>(&g_EmptyCvar_141F0A360))
            return ref.variable->value != 0;
    }
    return false;
}
