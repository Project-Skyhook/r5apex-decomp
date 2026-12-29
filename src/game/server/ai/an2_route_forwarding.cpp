// Server AI forward behavior method8 and find and set route.
#include "tier0/platform.h"

namespace
{
struct Interface
{
    using Method = u64 (*)(Interface*, u64, u64, u64, u64);
    const Method* methods;
};
struct NPC
{
    struct Methods
    {
        void* slots[411];
        int (*FindRoute)(NPC*, const void*);
    }* methods;
};
}
extern "C" bool SetRoute_140EDB3F0(NPC*, const void*, int);

// @decomp va=0x140edec80 symbol=ForwardBehaviorMethod8 status=cleaned name=ForwardBehaviorMethod8 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u64 ForwardBehaviorMethod8(byte* self, u64 arg1, u64 arg2, u64 arg3, u64 arg4)
{
    auto* implementation = *reinterpret_cast<Interface**>(self + 0x40);
    return implementation->methods[8](implementation, arg1, arg2, arg3, arg4);
}

// @decomp va=0x140edd320 symbol=FindAndSetRoute status=cleaned name=FindAndSetRoute subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool FindAndSetRoute(NPC* self, const void* goal)
{
    const int route = self->methods->FindRoute(self, goal);
    if (!route)
        return false;
    return SetRoute_140EDB3F0(self, goal, route);
}
