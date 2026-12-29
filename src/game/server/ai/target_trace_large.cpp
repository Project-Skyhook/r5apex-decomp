// Server AI target visibility trace check.
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace AIAim
{
struct Vector { float x, y, z; };
struct Entity;
extern void Update_140D00790(Entity*);

struct Entity
{
    void** methods;
    byte pad[0x230 - 8];
    u32 flags;
    byte pad2[0x450 - 0x234];
    Vector origin;
    byte pad3[0x56c - 0x45c];
    Vector offset;
    byte pad4[0x5a34 - 0x578];
    unsigned conditions[2];
    byte pad5[0x63fd - 0x5a3c];
    byte mode;

    const Vector& position()
    {
        if (byte(flags >> 11) & 1)
            Update_140D00790(this);
        return origin;
    }
};
struct Trace
{
    byte pad[0x30];
    float fraction;
    byte tail[0x14c];
};
extern bool CanCheck_140E8F650(Entity*, bool);
extern bool Trace_140E93A70(Entity*, const Vector&, const Vector&, byte, bool, Trace*);
}
using namespace AIAim;

// @decomp va=0x140e8f510 symbol=AI_TestTargetTrace_140E8F510 status=cleaned name=AI_TestTargetTrace subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool AI_TestTargetTrace_140E8F510(Entity* self, Entity* target)
{
    if (!(byte(self->conditions[1] >> 15) & 1))
    {
        if (byte(self->conditions[0] >> 13) & 1)
            return false;
        if (byte(self->conditions[0] >> 6) & 1)
            return false;
    }
    if (!CanCheck_140E8F650(self, false))
        return false;
    using GetPoint = const Vector& (*)(Entity*);
    Vector point = reinterpret_cast<GetPoint>(self->methods[427])(self);
    byte mode = self->mode;
    Vector end{point.x + target->offset.x, point.y + target->offset.y, point.z + target->offset.z};
    Trace trace;
    if (!Trace_140E93A70(self, self->position(), end, mode, false, &trace) && 0.5f > trace.fraction)
        return false;
    self->conditions[0] |= 0x4000;
    self->conditions[1] |= 0x1000;
    return true;
}
