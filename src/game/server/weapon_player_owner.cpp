// @decomp-flags /d2SSAOptimizer-
#include "game/server/entity_handle_lookup.h"

namespace
{
struct Entity;

template<bool Parent>
static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    auto& slot = ServerHandles::g_EntInfoList_14241F1A8[u16(handle)];
    Entity* result = slot.serial == (handle >> 16) ? reinterpret_cast<Entity*>(slot.entity) : nullptr;
    if (Parent)
        _ReadBarrier();
    return result;
}

struct Entity
{
    struct Methods
    {
        void* reserved[0x2e8 / 8];
        bool (*IsPlayer)(Entity*);
    }* methods;
    byte pad08[0xd8 - 8];
    u32 flags;
    byte padDC[0x310 - 0xdc];
    u32 parent;
    byte pad314[0xb1c - 0x314];
    int state;
    byte padB20[0xe54 - 0xb20];
    u32 owner;
};
}

// @decomp va=0x140fd2940 size=256 symbol=FindPlayerOwner_140FD2940 status=cleaned subsys=weapons_and_combat
extern "C" Entity* FindPlayerOwner_140FD2940(Entity* self)
{
    if (self->state == 1)
    {
        for (Entity* p = Resolve<true>(self->parent); p; p = Resolve<true>(p->parent))
        {
            if (u8(p->flags >> 7) & 1)
                return nullptr;
        }

        Entity* owner = Resolve<false>(self->owner);
        if (owner)
        {
            bool valid = owner->methods->IsPlayer(owner);
            return !valid ? nullptr : owner;
        }
        return nullptr;
    }
    return nullptr;
}
