// Particles/physics: resolves a collision group entry.
#include "tier0/platform.h"

namespace CollisionGroups
{
static FORCEINLINE int Compare(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}
}
using namespace CollisionGroups;

struct CollisionGroup
{
    const char* name;
    int id;
};
extern "C" const CollisionGroup g_CollisionGroups_141725AF0[4];

// @decomp va=0x140bc0ef0 symbol=GetCollisionGroup_140BC0EF0 status=cleaned name=GetCollisionGroup subsys=particles
extern "C" DECOMP_NOINLINE int GetCollisionGroup_140BC0EF0(void*, const char* name)
{
    for (unsigned i = 0; i < 4; ++i)
    {
        if (!Compare(g_CollisionGroups_141725AF0[i].name, name))
            return g_CollisionGroups_141725AF0[i].id;
    }
    return 0;
}
