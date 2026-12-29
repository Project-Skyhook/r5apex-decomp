#include "vscript/script_numeric.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: GetTeamStat.
// ---------------------------------------------------------------------------

using namespace ScriptNumeric;

namespace
{
struct Team
{
    struct Methods
    {
        void* reserved[0x718 / 8];
        int (*GetStat)(Team*);
    }* methods;
    byte padding[0xa14 - 8];
    int number;
};
extern "C" Team** g_Teams_16447CB18;
extern "C" int g_TeamCount_16447CB30;

static FORCEINLINE Team* FindTeam(int number)
{
    for (int i = 0; i < g_TeamCount_16447CB30; ++i)
    {
        if (g_Teams_16447CB18[i]->number == number)
            return g_Teams_16447CB18[i];
    }
    return nullptr;
}
}

// @decomp va=0x1407ac8b0 symbol=GetTeamStat_1407AC8B0 status=cleaned name=GetTeamStat subsys=client_entities
extern "C" DECOMP_NOINLINE int GetTeamStat_1407AC8B0(VM* vm)
{
    const Value& arg = vm->args[1];
    Team* team = FindTeam(arg.type == 0x05000002 ? arg.integer : int(arg.number));
    int value = team ? team->methods->GetStat(team) : 0;
    Value result;
    result.object = nullptr;
    result.integer = value;
    result.tag = 0x05000002;
    return Push(vm, result);
}
