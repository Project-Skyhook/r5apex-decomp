#include <cassert>
#include "tier0/platform.h"

namespace
{
struct RenderSlot
{
    void* renderable;
    u64 flags;
};
struct ClientRenderList
{
    u8 pad00[0x2038];
    u64 active[128];
    u8 pad2438[0x400];
    u64 shadows[128];
    RenderSlot slots[8192];
};
extern "C" ClientRenderList g_RenderList_16434FF20;
}

// @decomp va=0x140693ad0 symbol=SetClientShadowMode_140693AD0 status=cleaned name=SetClientShadowMode subsys=client_entities
extern "C" DECOMP_NOINLINE void SetClientShadowMode_140693AD0(u8* self, bool enabled)
{
    self[0x1302] = enabled;
    const size_t slot = *reinterpret_cast<u16*>(self + 0x742);
    assert(slot < 8192);
    const int bit = slot & 63;
    const size_t word = slot >> 6;
    auto& list = g_RenderList_16434FF20;
    using HasShadow = bool (*)(void*);
    const bool shadowFlag = ((list.active[word] >> bit) & 1) &&
        (*reinterpret_cast<HasShadow**>(list.slots[slot].renderable))[0x118 / 8](list.slots[slot].renderable);
    u64 shadow = shadowFlag;
    const u64 mask = 1ULL << bit;
    shadow *= mask;
    list.shadows[word] = (list.shadows[word] & ~mask) | shadow;
}
