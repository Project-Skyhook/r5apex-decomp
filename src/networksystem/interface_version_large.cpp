// Source Engine networksystem: FindInterfaceVersion implementation.
#include "tier0/platform.h"

namespace InterfaceLookup
{
struct Entry
{
    const char* name;
    const char* version;
};

struct List
{
    Entry* data;
    size_t capacity;
    s64 growSize;
    int count;
};

extern "C" void Warning_140464C60(const char*, ...);

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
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

static FORCEINLINE int CompareName(const char* left, const char* right)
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
using namespace InterfaceLookup;

// @decomp va=0x140344fe0 symbol=FindInterfaceVersion_140344FE0 status=cleaned name=FindInterfaceVersion subsys=network
extern "C" DECOMP_NOINLINE bool FindInterfaceVersion_140344FE0(void*, const List* list, const char* name, const char* version)
{
    for (int i = 0; i < list->count; ++i)
    {
        if (!CompareName(list->data[i].name, name))
        {
            const char* existing = list->data[i].version;
            if (Compare_140466D30(existing, version))
                Warning_140464C60("Game and client .dlls requesting different versions '%s' vs. '%s' from '%s'\n", existing, version, name);
            return true;
        }
    }
    return false;
}
