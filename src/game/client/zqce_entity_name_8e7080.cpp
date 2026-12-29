// Client lookup helpers resolving entity names.
#include "tier0/platform.h"

namespace ClientEntityNames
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
using namespace ClientEntityNames;

extern "C" const char** g_names_164C7C978;


// @decomp va=0x1408e7080 symbol=FindEntityNameIndex_1408E7080 status=cleaned name=sub_1408e7080 subsys=client_entities
extern "C" DECOMP_NOINLINE bool FindEntityNameIndex_1408E7080(const char* name, const byte* entity, u32* result)
{
    u32 count = *reinterpret_cast<const u32*>(entity + 0x4538);
    for (u32 i = 0; i < count; ++i)
    {
        auto index = *reinterpret_cast<const short*>(entity + 0x2438 + 8ull * i);
        if (!Compare(g_names_164C7C978[index], name))
        {
            *result = i;
            return true;
        }
    }
    return false;
}
