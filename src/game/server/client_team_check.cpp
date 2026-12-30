#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Globals
{
    byte reserved[0x78];
    byte* edicts;
};
struct Player
{
    void** methods;
    byte pad[0x594 - 8];
    int team;
    byte reserved[0x6e39 - 0x598];
    bool enabled;
};
extern "C" Globals* g_Globals_14D4EC368;
extern "C" bool CheckPlayerTeam_140DC88E0(Player*, int);

static FORCEINLINE Player* PlayerAt(s16 index)
{
    if (index == -1)
        return nullptr;
    return *reinterpret_cast<Player**>(g_Globals_14D4EC368->edicts + s64(index) * 8 + 0x3c040);
}
}

// @decomp va=0x140d56c30 size=127 symbol=CheckClientTeam_140D56C30 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CheckClientTeam_140D56C30(void*, s16 index, int team)
{
    // Preserve the team argument across the player check.
    u32 requested;
    _addcarry_u32(0, team, 0, &requested);
    Player* entity = PlayerAt(index);
    if (!entity)
        return false;
    using IsPlayer = bool (*)(Player*);
    Player* player = reinterpret_cast<IsPlayer>(entity->methods[0x2e8 / 8])(entity) ? entity : nullptr;
    if (!player->enabled)
        return false;
    if (int(requested) == player->team)
        return true;
    return CheckPlayerTeam_140DC88E0(player, int(requested));
}
