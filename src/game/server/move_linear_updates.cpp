// Server linear mover stop and speed update helpers.
// @decomp-flags /fp:precise
#include "tier0/platform.h"

#include <float.h>
#include <math.h>

namespace MoveLinear
{
struct Vector { float x, y, z; };
extern "C" void UseName_14103F630(u8*, const char*);
extern "C" void UseTarget_14103EAB0(u8*, const char*);
extern "C" void LinearMove_140E10670(u8*, const Vector*, float);
}
using namespace MoveLinear;

// @decomp va=0x140d53230 symbol=MoveLinear_Stop_140D53230 status=cleaned name=MoveLinear_Stop subsys=server_and_world
extern "C" DECOMP_NOINLINE void MoveLinear_Stop_140D53230(u8* entity)
{
    const char* start = *reinterpret_cast<const char**>(entity + 0xba0);
    const char*& current = *reinterpret_cast<const char**>(entity + 0xbb0);
    if (start && current == start)
        UseName_14103F630(entity, start);
    const char* stop = *reinterpret_cast<const char**>(entity + 0xba8);
    if (stop && current != stop)
    {
        current = stop;
        UseTarget_14103EAB0(entity, stop);
    }
    *reinterpret_cast<void**>(entity + 0x38) = nullptr;
}

// @decomp va=0x140d53930 symbol=MoveLinear_SetSpeed_140D53930 status=cleaned name=MoveLinear_SetSpeed subsys=server_and_world
extern "C" DECOMP_NOINLINE void MoveLinear_SetSpeed_140D53930(u8* entity, const u8* input)
{
    float speed = *reinterpret_cast<const int*>(input + 0x24) == 1
        ? *reinterpret_cast<const float*>(input + 0x10) : 0.0f;
    float& currentSpeed = *reinterpret_cast<float*>(entity + 0x484);
    currentSpeed = speed;
    const Vector& origin = *reinterpret_cast<Vector*>(entity + 0x554);
    const Vector& target = *reinterpret_cast<Vector*>(entity + 0xb64);
    float x = target.x - origin.x;
    float y = target.y - origin.y;
    float z = target.z - origin.z;
    if (x * x + y * y + z * z > FLT_EPSILON * FLT_EPSILON)
    {
        if (float(fabs(double(speed))) > FLT_EPSILON)
            LinearMove_140E10670(entity, &target, speed);
        else
        {
            currentSpeed = 1.0f;
            LinearMove_140E10670(entity, &origin, 1.0f);
        }
    }
}
