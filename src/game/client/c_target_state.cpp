#include "game/client/entity_root_parent.h"

namespace
{
struct SlotHandle
{
    u32 index;

    FORCEINLINE u32 Index() const
    {
        return index == ~0u ? 65535u : index & 65535u;
    }

    FORCEINLINE u8* Resolve() const
    {
        u32 id = index;
        if (id == ~0u)
            return nullptr;
        u32 slotIndex = Index();
        auto& slot = g_entList_141f33f58[slotIndex];
        return slot.serial == id >> 16 ? slot.ent : nullptr;
    }
};

static FORCEINLINE u8* ResolveTarget(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    return g_entList_141f33f58[u16(handle)].serial == (handle >> 16)
        ? g_entList_141f33f58[u16(handle)].ent : nullptr;
}

struct Owner
{
    byte pad[0x2998];
    SlotHandle target;
};
struct Target
{
    struct Methods
    {
        void* pad[0x4e0 / 8];
        bool (*IsValid)(Target*);
    }* methods;
    byte pad[0xa0c - 8];
    int state;
};
extern "C" void* TargetCheck_140A13FF0(void*);
}

// @decomp va=0x140869ea0 symbol=Target_CheckState1_140869EA0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE bool Target_CheckState1_140869EA0(Owner* self)
{
    auto* target = ResolveTarget(self->target.index);
    if (target && TargetCheck_140A13FF0(target))
    {
        // A successful target check requires the handle to remain valid.
        auto* entity = reinterpret_cast<Target*>(self->target.Resolve());
        if (entity->methods->IsValid(entity))
            return entity->state == 1;
    }
    return false;
}
