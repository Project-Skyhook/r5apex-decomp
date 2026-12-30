#include "tier0/platform.h"

namespace DynamicLinks
{
struct Link
{
    byte base[0xb28];
    int state;
};

extern "C" void UpdateDynamicLink_140EFABE0(Link*);

// @decomp va=0x140efa9e0 symbol=DynamicLink_Set_140EFA9E0 status=cleaned name=DynamicLink_Set subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void DynamicLink_Set_140EFA9E0(Link* link)
{
    if (link->state == 0)
    {
        link->state = 1;
        UpdateDynamicLink_140EFABE0(link);
    }
}

// @decomp va=0x140efaa00 symbol=DynamicLink_Clear_140EFAA00 status=cleaned name=DynamicLink_Clear subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void DynamicLink_Clear_140EFAA00(Link* link)
{
    if (link->state == 1)
    {
        link->state = 0;
        UpdateDynamicLink_140EFABE0(link);
    }
}
} // namespace DynamicLinks
