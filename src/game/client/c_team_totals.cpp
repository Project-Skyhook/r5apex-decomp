// @decomp-flags /d2SSAOptimizer-
#include "vscript/script_numeric.h"
#include "tier1/utlvector.h"
#include "tier0/pointer_bits.h"

namespace
{
using namespace ScriptNumeric;
struct Team
{
    byte padding[0xa14];
    int number;
    byte reserved[0xb38 - 0xa18];
    int scores[3];
};

static_assert(offsetof(Team, number) == 0xa14, "Team number offset");
static_assert(offsetof(Team, scores) == 0xb38, "Team score offset");

extern "C" CUtlVector<Team*> g_Teams_16447CB18;

static FORCEINLINE Team* FindTeam(s32 number)
{
    s32 i = 0;
    if (g_Teams_16447CB18.Count() <= 0)
        return nullptr;
    do
    {
        if (g_Teams_16447CB18[i]->number == number)
            return g_Teams_16447CB18[i];
    } while (++i < g_Teams_16447CB18.Count());
    return nullptr;
}

template<int Index>
static FORCEINLINE int GetTotal(VM* vm)
{
    vm = PointerOps::ThroughSimd(vm);
    u32 total = 0;
    for (int number = 2; number < 128; number += 3)
    {
        if (Team* team = FindTeam(number))
            total += team->scores[Index];
        if (Team* team = FindTeam(number + 1))
            total += team->scores[Index];
        if (Team* team = FindTeam(number + 2))
            total += team->scores[Index];
    }

    Value result;
    result.object = nullptr;
    result.tag = 0x05000002;
    result.integer = static_cast<s32>(total);
    return Push(vm, result);
}
}

// @decomp va=0x140845530 symbol=GetTeamTotal_140845530 status=cleaned name=GetTeamTotal2 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetTeamTotal_140845530(VM* vm)
{
    return GetTotal<2>(vm);
}

// @decomp va=0x140845810 symbol=GetTeamTotal_140845810 status=cleaned name=GetTeamTotal1 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetTeamTotal_140845810(VM* vm)
{
    return GetTotal<1>(vm);
}

// @decomp va=0x140845af0 symbol=GetTeamTotal_140845AF0 status=cleaned name=GetTeamTotal0 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetTeamTotal_140845AF0(VM* vm)
{
    return GetTotal<0>(vm);
}
