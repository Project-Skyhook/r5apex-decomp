// Server AI navigation state reset helper.
#include <intrin.h>
#include "tier0/platform.h"
#include <float.h>

namespace NavigationReset
{
struct Vector
{
    float x, y, z;

    FORCEINLINE void Copy(const Vector& source)
    {
        x = source.x;
        y = source.y;
        z = source.z;
    }
};
extern Vector invalid_141F06DE0;
struct Goal
{
    u8 reserved[8];
    Vector position;
    bool active;
    float distance;
    u8 data[12];
    float bounds[2];
    bool valid;
    float update;
};
struct Route
{
    u8 base[0x100];
    float time;
    Goal* goal;
};
struct Movement
{
    using Reset = void (*)(Movement*);
    Reset* methods;
};
struct Link { u8 base[40]; int id; };
struct Navigator
{
    u8 base[0x20];
    Movement* movement;
    Link* link;
    Route* route;
    u8 state[0x44];
    int mode;
    u8 reserved[0x1c];
    unsigned flags;
    Vector start, end;
    int target;
    u8 pad;
    bool moving;
    u8 gap[6];
    float interval;
    u8 options[0x2c];
    int current;
    float time;
    u8 unused[4];
    float nextTime;
    u8 unused2[4];
    float lastTime;
    u8 unused3[4];
    int last;
    u8 unused4[12];
    Vector position;
    float distance;
    u8 unused5[0x1c];
    int count;
    float lastUpdate;
};
}
using namespace NavigationReset;

// @decomp va=0x140f11410 symbol=AI_ResetNavigation_140F11410 status=cleaned name=AI_ResetNavigation subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_ResetNavigation_140F11410(Navigator* self)
{
    self->current = -1;
    self->time = -1;
    self->nextTime = -1;
    self->last = -1;
    self->lastTime = -1;
    self->moving = false;
    self->mode = 0;
    self->position.Copy(invalid_141F06DE0);
    self->distance = FLT_MAX;
    self->interval = -1;
    Route* route = self->route;
    Goal* goal = route->goal;
    route->time = -1;
    goal->update = -1;
    goal->active = false;
    goal->position.x = FLT_MAX;
    goal->position.y = FLT_MAX;
    goal->position.z = FLT_MAX;
    goal->distance = 0;
    goal->bounds[0] = FLT_MAX;
    goal->bounds[1] = FLT_MAX;
    goal->valid = false;
    self->movement->methods[10](self->movement);
    self->link->id = -1;
    self->count = 0;
    self->lastUpdate = -1;
    _ReadWriteBarrier();
    self->flags &= ~1u;
    self->start.Copy(invalid_141F06DE0);
    self->end.Copy(invalid_141F06DE0);
    self->target = -1;
}
