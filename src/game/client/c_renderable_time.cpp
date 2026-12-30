// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ClientRenderable
{
    byte reserved[0x18];
    u16 handle;
    byte reserved1[0x94 - 0x1a];
    float lastTime;
};

struct RenderableSlot
{
    byte reserved[4];
    unsigned flags;
    byte reserved2[8];
};

struct RenderableRegistry
{
    byte reserved[0x2c40];
    RenderableSlot slots[65536];
    byte reserved2[0x126cc8 - 0x102c40];
    u16 dirty[8192];
};

extern "C" RenderableRegistry g_RenderableRegistry_16434FF20;
extern "C" long g_DirtyRenderableCount_16447ABE8;
}

// @decomp va=0x14072cad0 symbol=SetRenderableTime_14072CAD0 status=matched name=sub_14072cad0 subsys=client_entities
extern "C" DECOMP_NOINLINE void SetRenderableTime_14072CAD0(ClientRenderable* renderable, float time)
{
    if (renderable->lastTime == time)
        return;
    const u16 handle = renderable->handle;
    renderable->lastTime = time;
    if (handle == 0xffff)
        return;
    auto& registry = g_RenderableRegistry_16434FF20;
    auto& slot = registry.slots[handle];
    unsigned flags = slot.flags;
    if (flags & 0x200000)
        return;
    slot.flags = flags | 0x200000;
    const long index = _InterlockedExchangeAdd(&g_DirtyRenderableCount_16447ABE8, 1);
    registry.dirty[index] = handle;
}
