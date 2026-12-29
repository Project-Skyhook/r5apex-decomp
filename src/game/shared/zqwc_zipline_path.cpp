// Shared movement: selects whether a zipline uses its primary path.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
struct Vector
{
    float x, y, z;
};
struct Zipline
{
    byte pad[0x230];
    unsigned flags;
    byte gap[0x450 - 0x234];
    Vector origin;
    byte reserved[0xe80 - 0x45c];
    Vector points[16];
    int count;
};
extern "C" void UpdateOrigin_140D00790(Zipline*);
extern "C" const Vector& GetOrigin_140B38600(Zipline*);
extern "C" Zipline* GetOtherEnd_140FD89F0(Zipline*);

static FORCEINLINE bool SamePoint(const Vector& a, const Vector& b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z;
}
}

// @decomp va=0x140fd2ee0 symbol=UsePrimaryPath_140FD2EE0 status=cleaned name=UsePrimaryPath subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool UsePrimaryPath_140FD2EE0(Zipline* line)
{
    if (!line->count)
        return false;
    if (byte(line->flags >> 11) & 1)
        UpdateOrigin_140D00790(line);
    if (!SamePoint(line->origin, line->points[0]))
        return false;
    const Vector& last = line->points[line->count - 1];
    Zipline* other = GetOtherEnd_140FD89F0(line);
    if (!other)
        return false;
    if (!SamePoint(GetOrigin_140B38600(other), last))
        return false;
    return true;
}
