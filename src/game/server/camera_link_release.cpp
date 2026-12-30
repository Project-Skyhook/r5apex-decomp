// @decomp-ltcg
// @decomp-flags /d2SSAOptimizer-
#include "tier0/memalloc.h"
#include "game/server/render_link_list.h"

namespace
{
using namespace ServerRenderLinks;

static DECOMP_NOINLINE void UnlinkCameraNode(void*, RendNode* node)
{
    Unlink(node);
}

extern "C" void DestroyEntity_140CE49C0(void*);
extern "C" void FreeSized_1401B3280(void*, size_t);

extern "C" byte methods_141533EC8[];

}

// @decomp va=0x140d65890 size=198 symbol=DeleteCameraLink_140D65890 status=cleaned name=CInfoCameraLink::vfunc_1 subsys=server_and_world
extern "C" void* DeleteCameraLink_140D65890(void** self, u32 flags)
{
    *self = methods_141533EC8;
    for (RendNode* n = g_RendList_165c559c0.head; n; n = n->prev)
    {
        if (n->link == self)
        {
            UnlinkCameraNode(self, n);
            n->prev = g_RendList_165c559c0.freeHead;
            g_RendList_165c559c0.freeHead = n;
            break;
        }
    }
    DestroyEntity_140CE49C0(self);
    if (flags & 1)
    {
        if (!(flags & 4))
            MemAlloc_Get()->FreeImpl(self);
        else
            FreeSized_1401B3280(self, 0xb20);
    }
    return self;
}
