// Source Engine: Checks whether a logging channel carries the Console tag.
#include "tier0/platform.h"

namespace
{
struct Tag { const char* name; Tag* next; };
struct Channel { byte pad[0x30]; Tag* tags; };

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

// @decomp va=0x1404637d0 symbol=HasConsoleTag_1404637D0 status=cleaned name=HasConsoleTag subsys=engine_core
extern "C" DECOMP_NOINLINE bool HasConsoleTag_1404637D0(const Channel* channel)
{
    for (Tag* tag = channel->tags; tag; tag = tag->next)
    {
        if (!Compare(tag->name, "Console"))
            return true;
    }
    return false;
}
