// Server can push entity.
#include "tier0/platform.h"

namespace PushTrace
{
struct Vector { float x, y, z; };
struct Actor;
extern void CalcOrigin_140D00790(Actor*);
struct Actor
{
    void** methods;
    void* handle;
    void* collision;
    byte reserved[0x230 - 0x18];
    u32 flags;
    byte pad[0x3a4 - 0x234];
    int group;
    byte gap[0x450 - 0x3a8];
    Vector origin;

    FORCEINLINE const Vector& Origin()
    {
        if (byte(flags >> 11) & 1)
            CalcOrigin_140D00790(this);
        return origin;
    }
};
struct Trace
{
    byte pad[0x39];
    bool startSolid;
    byte rest[0x180 - 0x3a];
};
struct Filter
{
    void* methods;
    int flags;
    Actor* skip;
    void* callback;
    int group;
};
struct Engine { void** methods; };
extern byte g_Methods_141522538[];
extern Engine* g_Trace_14D4EC380;
extern bool Test_140C41F70(Actor*, const Vector&, const Vector&, int, Filter*, Trace*);
}
using namespace PushTrace;

// @decomp va=0x140d7e260 symbol=CanPushEntity status=cleaned name=CanPushEntity subsys=server_and_world
extern "C" bool CanPushEntity(void*, Actor* entity)
{
    Filter filter;
    filter.group = entity->group;
    filter.flags = 0;
    filter.methods = g_Methods_141522538;
    filter.callback = nullptr;
    filter.skip = entity;
    Trace fallback;
    Trace trace;
    const Vector& start = entity->Origin();
    const Vector& end = entity->Origin();
    using Mask = int (*)(Actor*);
    int mask = reinterpret_cast<Mask>(entity->methods[0x5d0 / 8])(entity);
    bool solid;
    if (!Test_140C41F70(entity, start, end, mask, &filter, &trace))
    {
        using Sweep = void (*)(Engine*, void*, const Vector&, const Vector&, int, Filter*, Trace*);
        reinterpret_cast<Sweep>(g_Trace_14D4EC380->methods[8])(g_Trace_14D4EC380, entity->collision,
            start, end, mask, &filter, &fallback);
        solid = fallback.startSolid;
    }
    else
        solid = trace.startSolid;
    return !solid;
}
