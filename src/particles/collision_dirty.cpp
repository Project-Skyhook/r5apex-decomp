#include "tier0/platform.h"

namespace
{
struct EntitySmall
{
    byte pad[0x58];
    short dirtyIdx;
    byte reserved[0x230 - 0x5a];
    u32 eflags;
};

struct CollisionPropSmall
{
    byte pad[8];
    EntitySmall* owner;
    byte reserved[0x20];
    bool dirty;
};
extern "C" void CollisionProp_Update_140b75390(CollisionPropSmall*);
}

// @decomp va=0x140b749f0 symbol=CCollisionProperty_MarkDirty_140B749F0 status=cleaned name=CCollisionProperty::MarkDirty subsys=particles
extern "C" DECOMP_NOINLINE void CCollisionProperty_MarkDirty_140B749F0(CollisionPropSmall* self)
{
    EntitySmall* owner = self->owner;
    const int index = owner->dirtyIdx;
    const bool edict = (owner->dirtyIdx == -1) ? false : (index != 0);
    if (!edict && !(static_cast<byte>(owner->eflags >> 9) & 1))
        return;
    self->dirty = true;
    CollisionProp_Update_140b75390(self);
}
