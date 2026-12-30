#include <intrin.h>
// Server AI check navigation area connectivity.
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
    byte state[0x5b40 - 0x15f8];
    int settings;
    byte pad[0x5c38 - 0x5b44];
    NavigationWorld* world;
};

extern "C" unsigned FindNavigationArea_140EF9380(void*, void*, int, int, const Position*, Position*, unsigned*);

struct Hull { byte pad[0x38]; int meshIndex; byte tail[4]; };
struct Settings { byte pad[0x10d8]; int flags; byte tail[0x1e10 - 0x10dc]; };
extern "C" Hull g_Hulls_1427C2860[];
extern "C" void* g_Meshes_14D4ECF00[];
extern "C" Settings* g_Settings_165E4B850;
extern "C" unsigned GetArea_140CDE7F0(NPC*, int);
extern "C" bool CheckAreas_140F448E0(void*, unsigned, unsigned, int);
}

// @decomp va=0x140ef9b70 size=223 symbol=CheckNavigationArea_140EF9B70 status=cleaned name=CheckNavigationArea subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CheckNavigationArea_140EF9B70(NPC* self, const Position* start, int options)
{
    const int queryOptions = _mm_cvtsi128_si32(_mm_cvtsi32_si128(options));

    void* mesh = g_Meshes_14D4ECF00[g_Hulls_1427C2860[self->navigationIndex].meshIndex];
    unsigned area = GetArea_140CDE7F0(self, self->navigationIndex);
    if (!area)
        return false;

    NavigationWorld* world = self->world;
    Position end;
    unsigned result = 0;
    const unsigned status = FindNavigationArea_140EF9380(world->mesh, world->query, self->navigationIndex, queryOptions, start, &end, &result);
    if ((status & 0x80ffffffu) || !result)
        return false;

    return CheckAreas_140F448E0(mesh, area, result, g_Settings_165E4B850[self->settings].flags);
}
