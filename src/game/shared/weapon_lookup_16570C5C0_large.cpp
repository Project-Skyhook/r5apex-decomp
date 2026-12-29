// Source Engine: Finds a client weapon definition index by case-insensitive name.
#include "tier0/platform.h"

namespace
{
struct Record { char name[0x1ac8]; };
extern "C" Record* g_Weapons_16570C5C0;
extern "C" int g_Count_16570C5D8;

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

// @decomp va=0x1409c6ce0 symbol=FindWeaponIndex_1409C6CE0 status=cleaned name=FindClientWeaponIndex subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int FindWeaponIndex_1409C6CE0(const char* name)
{
    for (int i = 0; i < g_Count_16570C5D8; ++i)
    {
        if (!Compare(name, g_Weapons_16570C5C0[i].name))
            return i;
    }
    return -1;
}
