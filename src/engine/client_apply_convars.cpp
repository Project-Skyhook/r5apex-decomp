#include "tier0/pointer_bits.h"
#include "tier1/convar_ref.h"

using namespace ConsoleVariable;

namespace
{
struct Change
{
    char name[0x104];
    char value[0x104];
};
struct Changes
{
    byte pad00[0x20];
    Change* entries;
    byte pad28[0x10];
    int count;
};
struct ClientState
{
    byte pad00[0x50];
    struct Session
    {
        byte pad00[0x1AB0];
        int mode;
    }* session;
    byte pad58[0x30];
    int signon;
};
extern "C" int g_UpdateLevel_16073AE08;
}

// @decomp va=0x14028c740 symbol=ClientState_ApplyConVars status=cleaned name=ClientState_ApplyConVars subsys=engine_core
extern "C" DECOMP_NOINLINE bool ClientState_ApplyConVars(ClientState* state, Changes* msg)
{
    if (state->signon < 2)
        return false;
    if (state->session->mode == 1)
        return true;

    msg = PointerOps::ThroughCarry(msg);
    for (int i = 0; i < msg->count; ++i)
    {
        auto& change = msg->entries[i];
        const char* value = change.value;
        ConVarRef ref(change.name);
        if (ref.object != static_cast<IConVar*>(&g_EmptyCvar_141F0A360) && g_UpdateLevel_16073AE08 < 2)
            ref.object->methods->SetString(ref.object, value);
    }
    return true;
}
