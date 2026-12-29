// Server AI: returns the team name string for an NPC.
// @decomp-flags /Os
#include "decomp_types.h"

extern "C" const u8* g_AIRecords_165E4B850;

// @decomp va=0x140eb65f0 symbol=AI_GetTeamString_EB65F0 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE const char* AI_GetTeamString_EB65F0(const u8* self)
{
    const int index = *reinterpret_cast<const int*>(self + 0x5B40);
    const auto* record = reinterpret_cast<const char*>(g_AIRecords_165E4B850) + s64(index) * 0x1E10;
    const char* result = record + 0x818;
    if (!*result)
    {
        const int team = *reinterpret_cast<const int*>(self + 0x594);
        result = "";
        if (team == 2)
            result = record + 0x868;
        else if (team == 3)
            result = record + 0x8B8;
    }
    return result;
}
