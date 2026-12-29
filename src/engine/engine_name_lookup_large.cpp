// Source Engine: Searches the engine named-record table using case-insensitive comparison.
#include "tier0/platform.h"

namespace
{
struct Record { char name[192]; };
extern "C" Record g_Records_14B380100[];
extern "C" size_t g_Count_14B383398;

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

// @decomp va=0x140276500 symbol=FindNamedRecord_140276500 status=cleaned name=FindEngineNamedRecord subsys=engine_core
extern "C" DECOMP_NOINLINE Record* FindNamedRecord_140276500(const char* name)
{
    for (unsigned i = 0; i < g_Count_14B383398; ++i)
    {
        Record& row = g_Records_14B380100[i];
        if (!Compare(row.name, name))
            return &row;
    }
    return nullptr;
}
