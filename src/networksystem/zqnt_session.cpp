// Clears and initializes network session state from mode, name, and local identifier parameters.
#include "tier0/platform.h"
#include <string.h>
namespace
{
struct Session { byte pad[0x3cd]; bool ready; };
struct ConVar
{
    struct Methods
    {
        void* pad[16];
        void (*SetInt)(ConVar*, int);
    }* methods;
    byte pad[0x30];
    int flags;
    byte gap[12];
    ConVar* parent;
    byte reserved[8];
    const char* text;
};
struct State
{
    int phase;
    byte status;
    byte pad[3];
    u64 id;
    byte gap[0x110 - 0x10];
    int mode;
    byte gap2[0x134 - 0x114];
    char map[64];
    float time;
    byte gap3[0x1fe - 0x178];
    bool enabled, pending;
    byte gap4[2];
    bool complete;
    byte gap5[0xee14 - 0x203];
    int generation, revision;
    byte gap6[0xefe0 - 0xee1c];
    int count;
    char local[64], name[64];
    byte tail[0xf3d0 - 0xf064];
};
static_assert(sizeof(State) == 0xf3d0, "State size");
extern "C" State g_State_1418510E8;
extern "C" Session* g_Session_141845ED8;
extern "C" ConVar g_Owner_141840550;
extern "C" ConVar* g_Setting_14173E758;
extern "C" int g_Available_141846E40;
extern "C" char g_Map_14C198A40[];
extern "C" int Count_140331F50(const char*);
extern "C" u64 ParseNumber_1411ADDDC(const char*, char**, int);
extern "C" char* Copy_1411BD6D0(char*, const char*, size_t);

static FORCEINLINE void CopyName(char* dest, const char* source)
{
    Copy_1411BD6D0(dest, source, 64);
    dest[63] = 0;
}
}

// @decomp va=0x140333150 symbol=InitSessionState_140333150 status=cleaned name=InitSessionState subsys=network
extern "C" DECOMP_NOINLINE bool InitSessionState_140333150(const char* name, int mode, const char* local)
{
    State& state = g_State_1418510E8;
    memset(&state, 0, sizeof(state));
    if (mode && (!g_Session_141845ED8 || !g_Session_141845ED8->ready))
        return false;
    state.mode = mode;
    if (mode == 2)
    {
        if (!*name)
            return false;
        state.count = Count_140331F50(name);
        if (state.count < 2)
            return false;
    }
    else
        state.count = 3;
    const char* owner = g_Owner_141840550.flags & 0x1000 ? "FCVAR_NEVER_AS_STRING" :
        (g_Owner_141840550.parent->text ? g_Owner_141840550.parent->text : "");
    state.id = ParseNumber_1411ADDDC(owner, nullptr, 0);
    state.time = 0;
    state.status = 2;
    if (!mode)
        CopyName(state.local, local);
    else
    {
        if (!g_Available_141846E40 || !*g_Map_14C198A40)
            return false;
        CopyName(state.map, g_Map_14C198A40);
        CopyName(state.name, name);
    }
    CopyName(state.name, name);
    ++state.generation;
    ++state.revision;
    state.phase = 0;
    state.enabled = true;
    state.pending = true;
    state.complete = false;
    g_Setting_14173E758->methods->SetInt(g_Setting_14173E758, 0);
    return true;
}
