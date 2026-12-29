// Server linear mover position setter.
// @decomp-flags /fp:precise
#include "tier0/platform.h"

#include <xmmintrin.h>

namespace MoveLinearPosition
{
struct Vector { float x, y, z; };
extern "C" void UseName_14103F630(u8*, const char*);
extern "C" void UseTarget_14103EAB0(u8*, const char*);
extern "C" void LinearMove_140E10670(u8*, const Vector*, float);
}
using namespace MoveLinearPosition;

// @decomp va=0x140d53790 symbol=MoveLinear_SetPosition_140D53790 status=cleaned name=MoveLinear_SetPosition subsys=server_and_world
extern "C" DECOMP_NOINLINE void MoveLinear_SetPosition_140D53790(u8* entity, const u8* input)
{
    float fraction = *reinterpret_cast<const int*>(input + 0x24) == 1
        ? *reinterpret_cast<const float*>(input + 0x10) : 0.0f;
    const Vector& start = *reinterpret_cast<Vector*>(entity + 0xb20);
    const Vector& end = *reinterpret_cast<Vector*>(entity + 0xb2c);
    const Vector& origin = *reinterpret_cast<Vector*>(entity + 0x554);
    Vector delta = { end.x - start.x, end.y - start.y, end.z - start.z };
    Vector target = {
        delta.x * fraction + start.x,
        delta.y * fraction + start.y,
        delta.z * fraction + start.z
    };
    float x = target.x - origin.x;
    float y = target.y - origin.y;
    float z = target.z - origin.z;
    if (_mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x * x + y * y + z * z))) > 0.001)
    {
        Vector destination = target;
        float speed = *reinterpret_cast<float*>(entity + 0x484);
        if (speed != 0.0f)
        {
            const char* name = *reinterpret_cast<const char**>(entity + 0xba0);
            if (name)
            {
                const char*& current = *reinterpret_cast<const char**>(entity + 0xbb0);
                if (current == name)
                {
                    const char* alternate = *reinterpret_cast<const char**>(entity + 0xba8);
                    UseName_14103F630(entity, alternate ? alternate : "");
                }
                else
                {
                    current = name;
                    UseTarget_14103EAB0(entity, name);
                }
            }
            LinearMove_140E10670(entity, &destination, speed);
            *reinterpret_cast<void**>(entity + 0x38) = nullptr;
        }
    }
}
