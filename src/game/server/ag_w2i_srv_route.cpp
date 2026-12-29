// Server entity route lookup and forwarding helper.
#include "tier0/platform.h"

namespace AgW2iSrvRoute
{
struct NPC
{
    struct Methods
    {
        void* pad[0xcd8 / 8];
        int (*FindRoute)(NPC*, const void*);
    };
    Methods* methods;
};

extern "C" bool SetRoute_140edb3f0(NPC*, const void*, int);
} // namespace AgW2iSrvRoute

using namespace AgW2iSrvRoute;

extern "C" {

// @decomp va=0x140d2aa80 size=71 status=cleaned symbol=FindAndSetRoute_140D2AA80
DECOMP_NOINLINE bool FindAndSetRoute_140D2AA80(u8* self, const void* goal)
{
    NPC* npc = reinterpret_cast<NPC*>(self - 0x5968);
    const int route = npc->methods->FindRoute(npc, goal);
    if (!route)
        return false;
    return SetRoute_140edb3f0(npc, goal, route);
}

} // extern "C"
