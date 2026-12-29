// Source Engine vgui: CSchemeManager::IsDefaultSchemeLoaded implementation.
#include "tier0/platform.h"

namespace VGuiSchemes
{
struct Scheme
{
    struct Methods
    {
        void* reserved[6];
        const char* (*GetName)(Scheme*);
    }* methods;
};
struct Manager
{
    void** methods;
    Scheme** schemes;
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
using namespace VGuiSchemes;

// @decomp va=0x1405234f0 symbol=FindSchemeIndex_1405234F0 status=cleaned name=CSchemeManager::IsDefaultSchemeLoaded subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int FindSchemeIndex_1405234F0(const Manager* manager, const char* name)
{
    for (int index = 1; index < manager->count; ++index)
    {
        Scheme* scheme = manager->schemes[index];
        if (!Compare(name, scheme->methods->GetName(scheme)))
            return index;
    }
    return 1;
}
