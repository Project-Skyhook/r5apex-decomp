// Source Engine: Maps a weapon type string to its enum index case-insensitively.
#include "tier0/platform.h"

namespace
{
extern "C" const char* g_Types_14131FE60[20];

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

// @decomp va=0x140f82e70 symbol=FindWeaponType_140F82E70 status=cleaned name=FindWeaponType subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int FindWeaponType_140F82E70(const char* name)
{
    for (int i = 0; i < 20; ++i)
    {
        if (!Compare(name, g_Types_14131FE60[i]))
            return i;
    }
    return 19;
}
