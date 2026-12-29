// Source Engine: Looks up a combat record index by case-insensitive name.
#include "tier0/platform.h"

namespace
{
struct Record { char name[0x118]; };
extern "C" Record g_Records_1696683F0[];
extern "C" int g_Count_14D4ED1EC;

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

// @decomp va=0x140fbde60 symbol=FindCombatName_140FBDE60 status=cleaned name=FindCombatName subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int FindCombatName_140FBDE60(const char* name)
{
    if (*name)
    {
        for (int i = 0; i < g_Count_14D4ED1EC; ++i)
        {
            if (!Compare(name, g_Records_1696683F0[i].name))
                return i;
        }
    }
    return 0;
}
