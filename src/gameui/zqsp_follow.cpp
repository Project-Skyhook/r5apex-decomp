#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct Vector
{
    float x, y, z;
};
struct Entity
{
    void** methods;
    int handle;
};
struct Panel
{
    byte pad[0x120];
    s64 parent;
};
struct Element;
struct Owner
{
    byte pad[0xfa30];
    Element** items;
    byte gap[16];
    int count;

    FORCEINLINE void Remove(Element* item)
    {
        for (int i = 0; i < count; ++i)
        {
            if (items[i] == item)
            {
                if (i != -1 && count > 0)
                {
                    if (i != count - 1)
                        items[i] = items[count - 1];
                    --count;
                }
                return;
            }
        }
    }
};
struct Element
{
    byte pad[0x28];
    Panel* panel;
    byte reserved[8];
    Owner* owner;
    byte gap[0xa8 - 0x40];
    int flags, mode;
    byte extra[0x110 - 0xb0];
    Vector position;
    bool valid;
    byte unknown[0x138 - 0x11d];
    int handle;
    Vector offset;
    float x, y;
};
extern "C" Object* Interface_14D40B3C0;
extern "C" Object* Manager_14D40B358;
extern "C" char Module_167F4FAF0[];
extern "C" void Track_14097B5C0(Owner*, Element*);
}

// @decomp va=0x140983ab0 symbol=FollowPanel_140983AB0 status=cleaned name=FollowPanel subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void FollowPanel_140983AB0(Element* self, Entity* entity, const Vector& offset,
                                                      float x, float y, int mode)
{
    if (!entity)
    {
        self->owner->Remove(self);
        self->flags &= ~1;
        return;
    }

    self->handle = entity->handle;
    self->offset.x = offset.x;
    self->offset.y = offset.y;
    self->offset.z = offset.z;
    static_cast<volatile Element*>(self)->x = x;
    self->y = y;
    const Vector& origin = Call<0x40, const Vector&>(entity);
    self->position.x = origin.x;
    self->position.y = origin.y;
    self->position.z = origin.z;
    _WriteBarrier();
    self->position.x += self->offset.x;
    _ReadWriteBarrier();
    self->position.y += static_cast<volatile Element*>(self)->offset.y;
    _ReadWriteBarrier();
    self->position.z += self->offset.z;
    _WriteBarrier();
    self->valid = true;
    s64 parent = self->panel->parent;
    void* panel = parent != -1 ? Call<0x98, void*>(Interface_14D40B3C0, parent) : nullptr;
    if (!panel || !Call<0x270, void*>(Manager_14D40B358, panel, Module_167F4FAF0))
    {
        Track_14097B5C0(self->owner, self);
        self->flags |= 1;
        self->mode = mode;
    }
}
