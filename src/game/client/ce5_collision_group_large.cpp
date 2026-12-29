#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: C_ParticleSystemQuery::vfunc_20 (GetCollisionGroup).
// ---------------------------------------------------------------------------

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
extern "C" const CollisionGroup g_CollisionGroups_141722900[4];

// @decomp va=0x14083f7f0 symbol=GetCollisionGroup_14083F7F0 status=cleaned name=C_ParticleSystemQuery::vfunc_20 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetCollisionGroup_14083F7F0(void*, const char* name)
{
    for (unsigned i = 0; i < 4; ++i)
    {
        if (!Compare(g_CollisionGroups_141722900[i].name, name))
            return g_CollisionGroups_141722900[i].id;
    }
    return 0;
}
