// @decomp-flags /fp:strict
// @decomp-remove-flag /fp:fast
// Source Engine: Entity surrounding bounds cache and origin shift helpers.
#include "tier0/platform.h"

namespace
{
struct BoundsVec
{
    f32 x;
    f32 y;
    f32 z;
};

struct BoundsEntity
{
    struct Methods
    {
        void* slots[8];
        const BoundsVec& (*Origin)(BoundsEntity*);
    }* methods;
};

struct CollisionBounds
{
    void* methods;
    BoundsEntity* owner;
    u8 pad[0x27];
    bool dirty;
    u8 pad2[0x28];
    BoundsVec cachedMins;
    BoundsVec cachedMaxs;
};

struct ShiftEntity
{
    struct Vtbl
    {
        void* pad0[42];
        void (*ShiftOrigin)(ShiftEntity*, const BoundsVec* delta, s32 mode);
        void* pad1[24];
        s32 (*GetChildren)(ShiftEntity*, ShiftEntity** out, s32 maxCount);
    }* vtbl;
    u8 pad08[0x138];
    BoundsVec origin;
    u8 pad14c[0x306];
    u8 moveType;
};

extern "C" void ComputeSurroundingBounds_1407F0EE0(CollisionBounds*, BoundsVec&, BoundsVec&);
extern "C" BoundsVec g_vec3Origin_167215060;
extern "C" void Ent_PreShiftOrigin_140620060(ShiftEntity* self);
extern "C" void Ent_SetAbsOrigin_14061EF30(ShiftEntity* self, const BoundsVec* pos);
}

// Updates and caches world-space surrounding bounds relative to the entity origin.
// @decomp va=0x1407f1400 symbol=WorldSpaceSurroundingBounds_1407F1400 status=cleaned name=sub_1407f1400 subsys=animation
extern "C" DECOMP_NOINLINE void WorldSpaceSurroundingBounds_1407F1400(
    CollisionBounds* c, BoundsVec& mins, BoundsVec& maxs)
{
    const BoundsVec& origin = c->owner->methods->Origin(c->owner);
    if (c->dirty)
    {
        c->dirty = false;
        ComputeSurroundingBounds_1407F0EE0(c, mins, maxs);
        c->cachedMins.x = mins.x - origin.x;
        c->cachedMins.y = mins.y - origin.y;
        c->cachedMins.z = mins.z - origin.z;
        c->cachedMaxs.x = maxs.x - origin.x;
        c->cachedMaxs.y = maxs.y - origin.y;
        c->cachedMaxs.z = maxs.z - origin.z;
    }
    else
    {
        mins.x = static_cast<const volatile f32&>(origin.x) + c->cachedMins.x;
        mins.y = c->cachedMins.y + origin.y;
        mins.z = c->cachedMins.z + origin.z;
        maxs.x = static_cast<const volatile f32&>(origin.x) + c->cachedMaxs.x;
        maxs.y = c->cachedMaxs.y + origin.y;
        maxs.z = c->cachedMaxs.z + origin.z;
    }
}

// Shifts an entity's absolute origin or propagates the delta to attached children.
// @decomp va=0x1407d88c0 symbol=Ent_ShiftOrigin_1407D88C0 status=cleaned name=sub_1407d88c0 subsys=animation
extern "C" DECOMP_NOINLINE void Ent_ShiftOrigin_1407D88C0(ShiftEntity* self, const BoundsVec* delta)
{
    ShiftEntity* children[1024];
    if (g_vec3Origin_167215060.x == delta->x
        && g_vec3Origin_167215060.y == delta->y
        && g_vec3Origin_167215060.z == delta->z)
        return;

    if (self->moveType == 7)
    {
        s32 count = self->vtbl->GetChildren(self, children, 1024);
        for (s32 i = 0; i < count; ++i)
            children[i]->vtbl->ShiftOrigin(children[i], delta, 0);
        return;
    }

    Ent_PreShiftOrigin_140620060(self);
    BoundsVec next;
    f32 dx = delta->x;
    next.x = dx + self->origin.x;
    next.z = self->origin.z + delta->z;
    next.y = self->origin.y + delta->y;
    Ent_SetAbsOrigin_14061EF30(self, &next);
}
