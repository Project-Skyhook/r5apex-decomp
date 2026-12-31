// @decomp-flags /fp:precise
#include "tier0/pointer_bits.h"
#include "game/server/player_lookup.h"

namespace
{
struct NPC
{
    byte base[0x5a34];
    byte conditions[12];
    byte state[0x5b40 - 0x5a40];
    int settingsIndex;
    byte settings[0x5cf8 - 0x5b44];
    float lastHeavyPainTime;
    byte timers[0x5f18 - 0x5cfc];
    float lastReactTime;
};

struct Settings
{
    byte base[0x18dc];
    float flinchDelay;
    byte rest[0x1e10 - 0x18e0];
};

static_assert(offsetof(NPC, conditions) == 0x5a34, "NPC conditions offset");
static_assert(offsetof(NPC, lastReactTime) == 0x5f18, "NPC last reaction time offset");
static_assert(sizeof(Settings) == 0x1e10, "NPC settings size");

extern "C" Settings* g_Settings_165E4B850;

// @decomp va=0x140edc320 symbol=SelectSchedule_Flinch_140EDC320 status=cleaned name=SelectSchedule_Flinch subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectSchedule_Flinch_140EDC320(NPC* selfInput)
{
    NPC* self = PointerOps::ThroughSimd(selfInput);
    if (!(self->conditions[2] & 1))
        return 0;
    const float now = ServerPlayers::gpGlobals_14D4EC368->curtime;
    const float elapsed = now - self->lastHeavyPainTime;
    const float delay = g_Settings_165E4B850[self->settingsIndex].flinchDelay;
    if (!(elapsed >= delay))
        return 0;
    self->lastReactTime = now;
    return 26;
}

}
