// Server trigger contains point.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace TriggerPoint
{
struct Vector
{
    float x, y, z;
};

#pragma pack(push, 4)
struct alignas(16) Ray
{
    Vector start;
    u32 startPadding;
    Vector delta;
    u32 deltaPadding;
    u32 offsetX;
    u64 offsetYZ;
    u32 offsetPadding;
    u32 extentX;
    u64 extentYZ;
    u64 extentPaddingAndAxisX;
    u32 axisY;
    volatile u64 axisZAndPadding;
    void* transform;
    u32 flags;
    volatile bool isRay;
    bool isSwept;
    u16 reserved;
    union
    {
        void* user;
        struct { u32 low, tail; };
    };
};
#pragma pack(pop)
static DECOMP_NOINLINE void InitLineRay_1401D1EB0(Ray* ray, const Vector* start, const Vector* end)
{
    const float x = ray->delta.x = end->x - start->x;
    const float y = ray->delta.y = end->y - start->y;
    const float z = ray->delta.z = end->z - start->z;
    ray->isSwept = x * x + y * y + z * z != 0.0f;
    ray->extentYZ = 0;
    ray->extentX = 0;
    ray->extentPaddingAndAxisX = 0;
    ray->axisY = 0;
    ray->axisZAndPadding = 0x3f800000;
    ray->transform = nullptr;
    ray->isRay = true;
    ray->flags = 0;
    ray->user = nullptr;
    ray->offsetYZ = 0;
    ray->offsetX = 0;
    ray->start.x = start->x;
    ray->start.y = start->y;
    ray->start.z = start->z;
    ray->startPadding = 0;
    ray->deltaPadding = 0;
    ray->offsetPadding = 0;
}

static FORCEINLINE bool Finite(float f)
{
    return (*reinterpret_cast<unsigned*>(&f) & 0x7f800000) != 0x7f800000;
}

static DECOMP_NOINLINE bool Valid_1401F9060(const Vector* pos)
{
    return Finite(pos->x) && Finite(pos->y) && Finite(pos->z);
}

struct Trace
{
    byte pad[0x34];
    int contents;
    byte rest[0x180 - 0x38];
};
struct Collision
{
    struct Methods
    {
        void* reserved[7];
        void (*Bounds)(Collision*, Vector*, Vector*);
    }* methods;
};
struct Trigger
{
    byte pad[0x10];
    Collision* collision;
    byte fields[0x350 - 0x18];
    unsigned flags;
};
struct EngineTrace
{
    struct Methods
    {
        void* reserved[2];
        void (*ClipRay)(EngineTrace*, Ray*, int, Collision*, Trace*);
    }* methods;
};
extern EngineTrace* engineTrace_14D4EC380;
extern "C" void Error_1408DDB70(const char*, ...);
}
using namespace TriggerPoint;

// @decomp va=0x140e27b00 symbol=TriggerContainsPoint_140E27B00 status=cleaned name=TriggerContainsPoint subsys=server_and_world
extern "C" DECOMP_NOINLINE bool TriggerContainsPoint_140E27B00(Trigger* self, const Vector* pos)
{
    if (!Valid_1401F9060(pos)
        || !(pos->x >= -65536.0f && pos->x <= 65536.0f
          && pos->y >= -65536.0f && pos->y <= 65536.0f
          && pos->z >= -65536.0f && pos->z <= 65536.0f))
    {
        Error_1408DDB70("Given point is out of bounds: <%f, %f, %f>", pos->x, pos->y, pos->z);
        return false;
    }
    if (static_cast<byte>(self->flags >> 7) & 1)
    {
        Vector mins, maxs;
        self->collision->methods->Bounds(self->collision, &mins, &maxs);
        if (pos->x > maxs.x || pos->x < mins.x
            || pos->y > maxs.y || pos->y < mins.y
            || pos->z > maxs.z || pos->z < mins.z)
            return false;
        return true;
    }
    Ray ray;
    ray.transform = nullptr;
    InitLineRay_1401D1EB0(&ray, pos, pos);
    Trace trace;
    constexpr int mask = 0x200420b;
    engineTrace_14D4EC380->methods->ClipRay(engineTrace_14D4EC380, &ray, mask, self->collision, &trace);
    return (trace.contents & mask) != 0;
}
