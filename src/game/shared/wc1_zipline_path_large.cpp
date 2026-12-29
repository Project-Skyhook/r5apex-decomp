// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: UsePrimaryPath implementation.
#include "tier0/platform.h"

namespace
{
struct Vector
{
    float x, y, z;
};
struct Zipline
{
    struct Methods
    {
        void* pad[8];
        const Vector& (*GetOrigin)(Zipline*);
        void* rest[147];
        bool (*HasPath)(Zipline*);
    }* methods;
    byte pad[0xd60];
    Vector points[16];
    int count;
    byte reserved[20];
    int altCount;
    Vector altPoints[16];
};
static_assert(offsetof(Zipline, altPoints) == 0xe44, "alternate path");
extern "C" Zipline* GetOtherEnd_140A13FF0(Zipline*);

static FORCEINLINE bool SamePoint(const Vector& a, const Vector& b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z;
}
}

// @decomp va=0x140a0eda0 symbol=UsePrimaryPath_140A0EDA0 status=cleaned name=UsePrimaryPath subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool UsePrimaryPath_140A0EDA0(Zipline* line)
{
    if (!line->count)
        return false;
    if (!SamePoint(line->methods->GetOrigin(line), line->points[0]))
        return false;
    const Vector& last = line->points[line->count - 1];
    Zipline* other = GetOtherEnd_140A13FF0(line);
    if (!other)
        return false;
    if (!SamePoint(other->methods->GetOrigin(other), last))
        return false;
    return true;
}
