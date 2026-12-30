#include "tier0/platform.h"
#include "game/client/entity_root_parent.h"

namespace
{
struct Owner
{
    byte reserved[0x3adc];
    u32 handle;
};
struct Target
{
    struct Methods
    {
        void* reserved[0x598 / 8];
        bool (*Ready)(Target*);
    }* methods;
    byte reserved[0x1a0c - 8];
    volatile u32 flags;
};

static FORCEINLINE Target* Resolve(u32 handle)
{
    if (handle == 0xffffffffu)
        return nullptr;
    if (g_entList_141f33f58[u16(handle)].serial != (handle >> 16))
        return nullptr;
    return reinterpret_cast<Target*>(g_entList_141f33f58[u16(handle)].ent);
}
}

// @decomp va=0x140869300 symbol=CheckTarget_140869300 status=cleaned name=CheckTarget subsys=client_entities
extern "C" DECOMP_NOINLINE bool CheckTarget_140869300(Owner* self)
{
    auto* target = Resolve(self->handle);
    if (!target || !target->methods->Ready(target))
        return false;
    u32 flag = target->flags >> 11;
    if (!(flag & 1))
        return false;
    _ReadWriteBarrier();
    return true;
}
