// Source Engine game/shared: GetZiplineEndpoints implementation.
#include "tier0/platform.h"

namespace
{
struct Vector
{
    float x, y, z;
    FORCEINLINE Vector& operator=(const Vector& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
struct Entity
{
    struct Methods
    {
        void* reserved[98];
        bool (*HasPath)(Entity*);
    }* methods;
    byte pad[0x230 - 8];
    unsigned flags;
    byte reserved[0x450 - 0x234];
    Vector origin;
};
struct Zipline : Entity
{
    byte pad2[0xe80 - sizeof(Entity)];
    Vector points[16];
    int count;
    byte extra[12];
    int restCount;
    Vector rest[16];
};
extern "C" bool UseCurrentPath_140FD2EE0(Zipline*);
extern "C" void CalcAbsolutePosition_140D00790(Entity*);

static FORCEINLINE const Vector& AbsOrigin(Entity* entity)
{
    if (byte(entity->flags >> 11) & 1)
        CalcAbsolutePosition_140D00790(entity);
    return entity->origin;
}
}

// @decomp va=0x140fd3ec0 symbol=GetZiplineEndpoints_140FD3EC0 status=cleaned name=GetZiplineEndpoints subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void GetZiplineEndpoints_140FD3EC0(Zipline* line, Entity* other, Vector& start, Vector& end)
{
    if (line->methods->HasPath(line))
    {
        if (UseCurrentPath_140FD2EE0(line))
        {
            const Vector& last = line->points[line->count - 1];
            start = line->points[0];
            end = last;
        }
        else
        {
            start = line->rest[0];
            end = line->rest[line->restCount - 1];
        }
    }
    else
    {
        start = AbsOrigin(line);
        end = AbsOrigin(other);
    }
}
