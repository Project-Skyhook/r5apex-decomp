#include "game/server/entity_handle_lookup.h"

namespace
{
struct Handle
{
    u32 value;

    u8* Get() const
    {
        if (value == ~0u)
            return nullptr;
        auto& slot = ServerHandles::g_EntInfoList_14241F1A8[u16(value)];
        return slot.serial == value >> 16 ? slot.entity : nullptr;
    }
};

struct Selection
{
    u8 reserved[0x18];
    u8* entity;
    int mode;
};

static FORCEINLINE bool IsPlayer(u8* entity)
{
    using Check = bool(*)(u8*);
    return (*reinterpret_cast<Check**>(entity))[0x2e8 / 8](entity);
}

static FORCEINLINE bool HasPlayerOwner(u8* const& entity)
{
    using Get = void*(*)(u8*);
    if (!(*reinterpret_cast<Get**>(entity))[0x298 / 8](entity))
        return false;
    auto& owner = *reinterpret_cast<Handle*>(entity + 0x3a0);
    return owner.Get() && IsPlayer(owner.Get());
}
}

// @decomp va=0x140bcf770 symbol=SetSelectionEntity_140BCF770 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetSelectionEntity_140BCF770(Selection* self, u8* entity)
{
    self->entity = entity;
    if (IsPlayer(entity) || HasPlayerOwner(self->entity))
    {
        self->mode = 8;
        return;
    }
    using Check = bool(*)(u8*);
    self->mode = (*reinterpret_cast<Check**>(self->entity))[0x230 / 8](self->entity) ? 9 : 0;
}

namespace
{
struct Point
{
    float x, y, z;
    void Copy(const Point& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
    }
};

struct Goal
{
    u8 reserved[0x50];
    Point local;
    Handle parent;
    u8 pad[12];
    Point world;
};
extern "C" Point* World_140C1C060(Point*, u8*, const Point&);
}

// @decomp va=0x140ee0210 symbol=AI_UpdateGoalPosition_140EE0210 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Point* AI_UpdateGoalPosition_140EE0210(Goal* self)
{
    if (self->parent.Get())
    {
        Point temp;
        self->world.Copy(*World_140C1C060(&temp, self->parent.Get(), self->local));
    }
    else
    {
        self->world.Copy(self->local);
    }
    return &self->world;
}
