// Server AI find active navigation area.
#include "tier0/platform.h"

namespace
{
struct Position
{
    float x, y, z;
};
struct NavigationWorld
{
    byte prefix[0x30];
    byte mesh[0x60];
    byte query[1];
};
struct NPC
{
    byte base[0x15f4];
    int navigationIndex;
    byte state[0x5c38 - 0x15f8];
    NavigationWorld* world;
};
}
extern "C" const Position* GetNavigationStart_140E900E0(NPC*, Position*);
extern "C" unsigned FindNavigationArea_140EF9380(void*, void*, int, int, const Position*, Position*, unsigned*);

// @decomp va=0x140ef9530 symbol=FindActiveNavigationArea status=cleaned name=FindActiveNavigationArea subsys=ai_and_nav
extern "C" DECOMP_NOINLINE unsigned FindActiveNavigationArea(NPC* self, int options, Position* end)
{
    Position start;
    const Position* position = GetNavigationStart_140E900E0(self, &start);
    NavigationWorld* world = self->world;
    const int navigationIndex = self->navigationIndex;
    unsigned result = 0;
    const unsigned status = FindNavigationArea_140EF9380(world->mesh, world->query, navigationIndex, options, position, end, &result);
    return status & 0x80ffffffu ? 0 : result;
}

