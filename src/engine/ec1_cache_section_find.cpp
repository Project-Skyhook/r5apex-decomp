// Source Engine engine: FindCacheSectionIndex implementation.
#include "tier0/platform.h"

namespace CacheSections
{
struct Section
{
    struct Methods
    {
        void* reserved[2];
        const char* (*GetName)(Section*);
    }* methods;
};
struct Manager
{
    byte reserved[0xe0];
    Section** sections;
    byte storage[16];
    int count;
};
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
using namespace CacheSections;

// @decomp va=0x1401f83c0 symbol=FindCacheSectionIndex_1401F83C0 status=cleaned name=FindCacheSectionIndex subsys=engine_core
extern "C" DECOMP_NOINLINE int FindCacheSectionIndex_1401F83C0(const Manager* manager, const char* name)
{
    for (int index = 0; index < manager->count; ++index)
    {
        Section* section = manager->sections[index];
        if (!Compare(section->methods->GetName(section), name))
            return index;
    }
    return -1;
}
