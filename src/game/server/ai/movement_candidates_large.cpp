// Server AI move target testing and nearest candidate selection helpers.
#include "tier0/platform.h"
#include <string.h>

namespace AIMoveTargets
{
struct Entity;
struct Entry { Entity* ptr; unsigned serial; byte pad[36]; };
extern Entry entries_14241F1A8[];
struct Handle
{
    unsigned value;
    Entity* get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = entries_14241F1A8[static_cast<unsigned short>(value)];
        return entry.serial == (value >> 16) ? entry.ptr : nullptr;
    }
};
struct Vector
{
    float x, y, z;
    float distanceSquared(const Vector& v) const
    {
        float dx = x - v.x, dy = y - v.y, dz = z - v.z;
        return dx * dx + dy * dy + dz * dz;
    }
};
struct Candidates { byte pad[0x14]; Handle first, second; };
extern void Update_140D00790(Entity*);
struct Entity
{
    byte pad[0x230];
    u32 flags;
    byte pad2[0x450 - 0x234];
    Vector origin;
    byte pad3[0x5b48 - 0x45c];
    Candidates* candidates;
    byte pad4[0x65c4 - 0x5b50];
    unsigned mask;

    const Vector& position()
    {
        if (byte(flags >> 11) & 1)
            Update_140D00790(this);
        return origin;
    }
};
struct Route { byte pad[0x68]; Handle target; };
struct Navigator
{
    void** methods;
    Entity* owner;
    byte pad[8];
    int mode;
    byte pad2[12];
    void* probe;
    byte pad3[16];
    Route* route;
};
struct Trace { int status; byte pad[60]; };
struct Globals { byte pad[16]; float time; };
extern void Probe_140F0A6F0(void*, int, const Vector&, const Vector&, unsigned, void*, float, int, Trace*);
}
using namespace AIMoveTargets;

// @decomp va=0x140f15ad0 symbol=AI_TestMove_140F15AD0 status=cleaned name=AI_TestMove subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool AI_TestMove_140F15AD0(Navigator* self, bool direct, bool check, const Vector& goal)
{
    int flags = check ? 0x214 : 0x14;
    if (!direct)
        flags |= 2;
    Trace trace;
    memset(&trace, 0, sizeof(trace));
    auto target = self->route->target.get();
    auto npc = self->owner;
    unsigned mask = npc->mask;
    Probe_140F0A6F0(self->probe, self->mode, npc->position(), goal, mask, target, 0, flags, &trace);
    return trace.status >= 0;
}

// @decomp va=0x140ebf470 symbol=AI_NearestCandidate_140EBF470 status=cleaned name=AI_NearestCandidate subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Entity* AI_NearestCandidate_140EBF470(Entity* self)
{
    auto a = self->candidates->first.get();
    auto b = self->candidates->second.get();
    if (!a)
        return b;
    if (!b)
        return a;
    const Vector& v = self->position();
    float da = a->position().distanceSquared(v);
    float db = b->position().distanceSquared(v);
    return da < db ? a : b;
}
