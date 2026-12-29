// Server AI check configured navigation limit.
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct NPC
{
    struct Methods
    {
        void* slots[0xd90 / 8];
        bool (*CheckNavigationLimit)(NPC*, const void*, const void*, const void*, float, float, float);
    }* methods;
    byte base[0x15f4 - 8];
    int navigationIndex;
};
struct NavigationLimits
{
    byte base[0x2c];
    float low;
    float threshold;
    float high;
    byte tail[8];
};
}
extern const NavigationLimits g_navigationLimits[];

// @decomp va=0x140ec3930 symbol=CheckConfiguredNavigationLimit status=cleaned name=CheckConfiguredNavigationLimit subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CheckConfiguredNavigationLimit(NPC* self, const void* first, const void* second, const void* third)
{
    const int navigationIndex = self->navigationIndex;
    const float threshold = g_navigationLimits[navigationIndex].threshold;
    if (threshold > 0.0f)
    {
        const float high = g_navigationLimits[navigationIndex].high;
        const float low = g_navigationLimits[navigationIndex].low;
        if (self->methods->CheckNavigationLimit(self, first, second, third, low, high, threshold))
            return true;
    }
    return false;
}

