// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <stddef.h>
#include "tier0/pointer_bits.h"

namespace
{
extern "C" void Warning_1408DDB70(const char*, ...);
struct NetworkState
{
    struct Methods { void (*Changed)(NetworkState*, void*); }* methods;
    byte pad[0x40];
    u32 flags;
    byte gap[8];
    float scale;
};

struct Entity
{
    byte base[0xa60];
    NetworkState state;
};
static_assert(offsetof(Entity, state) == 0xa60, "Network state offset");
static_assert(offsetof(NetworkState, flags) == 0x48, "Flags offset");
static_assert(offsetof(NetworkState, scale) == 0x54, "Scale offset");
}

// @decomp va=0x140d091f0 symbol=Entity_SetScaleAB4_140D091F0 status=cleaned name=Entity_SetScale subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_SetScaleAB4_140D091F0(Entity* self, float scale)
{
    u32* pFlags = PointerOps::ThroughCarry(&self->state.flags);
    u32 next = *pFlags | 8u;
    if (*pFlags != next)
    {
        NetworkState* net = &self->state;
        net->methods->Changed(net, pFlags);
        *pFlags = next;
    }
    if (scale <= 0.0f || scale > 1.0f)
    {
        Warning_1408DDB70("scale(%f) is outside of valid interval (0, 1]", static_cast<double>(scale));
        return;
    }
    float* pScale = &PointerOps::ThroughCarry(self)->state.scale;
    if (*pScale != scale)
    {
        self = PointerOps::ThroughSimd(self);
        NetworkState* net = &self->state;
        net->methods->Changed(net, pScale);
        *pScale = scale;
    }
}
