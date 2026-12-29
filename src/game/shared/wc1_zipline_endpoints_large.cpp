// Source Engine game/shared: Zipline_GetEndpoints implementation.
#include "tier0/platform.h"

namespace
{
struct Vector
{
    float x, y, z;

    FORCEINLINE Vector& operator=(const Vector& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }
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
extern "C" bool UsePrimaryPath_140A0EDA0(Zipline*);
}

// @decomp va=0x140a0f5f0 symbol=Zipline_GetEndpoints_140A0F5F0 status=cleaned name=Zipline_GetEndpoints subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Zipline_GetEndpoints_140A0F5F0(Zipline* line, Zipline* other, Vector* start, Vector* end)
{
    if (line->methods->HasPath(line))
    {
        if (UsePrimaryPath_140A0EDA0(line))
        {
            const Vector& last = line->points[line->count - 1];
            *start = line->points[0];
            *end = last;
        }
        else
        {
            *start = line->altPoints[0];
            *end = line->altPoints[line->altCount - 1];
        }
    }
    else
    {
        *start = line->methods->GetOrigin(line);
        *end = other->methods->GetOrigin(other);
    }
}
