// Server entity scaled radial proximity checks.
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <math.h>

struct Position { float x, y, z; };
extern "C" void Update_140D00790(u8*);

// @decomp va=0x140cb5d20 symbol=WithinScaledRadius_140CB5D20 status=cleaned name=WithinScaledRadius subsys=server_and_world
extern "C" DECOMP_NOINLINE bool WithinScaledRadius_140CB5D20(u8* entity, const Position* point)
{
    using Read = float (*)(u8*);
    float radius = (*reinterpret_cast<Read**>(entity))[0xb48 / 8](entity) * 2.0f;
    float height = (*reinterpret_cast<Read**>(entity))[0xb50 / 8](entity);
    if (u8(*reinterpret_cast<u32*>(entity + 0x230) >> 11) & 1)
        Update_140D00790(entity);
    Position& origin = *reinterpret_cast<Position*>(entity + 0x450);
    if (float(fabs(double(origin.z - point->z))) <= height)
    {
        float x = origin.x - point->x;
        float y = origin.y - point->y;
        if (x * x + y * y <= radius * radius)
            return true;
    }
    return false;
}

// @decomp va=0x140cb5de0 symbol=WithinScaledRadius_140CB5DE0 status=cleaned name=WithinScaledRadius subsys=server_and_world
extern "C" DECOMP_NOINLINE bool WithinScaledRadius_140CB5DE0(u8* entity, const Position* point)
{
    using Read = float (*)(u8*);
    float radius = (*reinterpret_cast<Read**>(entity))[0xb48 / 8](entity) * 0.75f;
    float height = (*reinterpret_cast<Read**>(entity))[0xb50 / 8](entity);
    if (u8(*reinterpret_cast<u32*>(entity + 0x230) >> 11) & 1)
        Update_140D00790(entity);
    Position& origin = *reinterpret_cast<Position*>(entity + 0x450);
    if (float(fabs(double(origin.z - point->z))) <= height)
    {
        float x = origin.x - point->x;
        float y = origin.y - point->y;
        if (x * x + y * y <= radius * radius)
            return true;
    }
    return false;
}
