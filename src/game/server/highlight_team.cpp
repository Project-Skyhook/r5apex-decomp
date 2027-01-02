#include "tier0/platform.h"
#include <cassert>

namespace
{
struct Entity
{
    byte reserved[0x21c];
    u32 highlightTeams;
};
}

// @decomp va=0x140b5adb0 symbol=Method_140B5ADB0 status=cleaned name=IsHighlightEnabledForTeam subsys=particles
extern "C" DECOMP_NOINLINE bool Method_140B5ADB0(const Entity* self, u32 team)
{
    assert(team < 32);
    // Team indices address the 32 bits of the visibility mask.
    const u32 mask = self->highlightTeams;
    return !mask || (mask & (1u << team)) != 0;
}
