// Source Engine particles: maps a name string to its enum index case-insensitively.
#include "tier0/platform.h"

namespace AgW4nPartStrLookup
{
extern "C" const char* g_Names_14131AF80[2];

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
} // namespace AgW4nPartStrLookup

using namespace AgW4nPartStrLookup;

// @decomp va=0x140b51de0 size=262 status=cleaned symbol=Particle_FindNameIndex_140B51DE0 name=sub_140b51de0 subsys=particles
extern "C" DECOMP_NOINLINE int Particle_FindNameIndex_140B51DE0(const char* name)
{
    if (!name || !name[0])
        return 0;
    for (int i = 0; i < 2; ++i)
    {
        if (!Compare(g_Names_14131AF80[i], name))
            return i;
    }
    return 0;
}
