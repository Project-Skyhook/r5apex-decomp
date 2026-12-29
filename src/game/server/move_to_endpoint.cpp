// Server linear mover endpoint movement helpers.
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace ServerMovement
{
struct Vector { float x, y, z; };
extern "C" void UseName_14103F630(u8*, const char*);
extern "C" void UseTarget_14103EAB0(u8*, const char*);
extern "C" void LinearMove_140E10670(u8*, const Vector*, float);
}
using namespace ServerMovement;

// @decomp va=0x140d535d0 symbol=MoveToEndpoint_140D535D0 status=cleaned name=MoveToEndpoint subsys=server_and_world
extern "C" DECOMP_NOINLINE void MoveToEndpoint_140D535D0(u8* entity)
{
    const Vector& target = *reinterpret_cast<Vector*>(entity + 0xb2c);
    const Vector& origin = *reinterpret_cast<Vector*>(entity + 0x554);
    if (target.x != origin.x || target.y != origin.y || target.z != origin.z)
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

// @decomp va=0x140d536b0 symbol=MoveToEndpoint_140D536B0 status=cleaned name=MoveToEndpoint subsys=server_and_world
extern "C" DECOMP_NOINLINE void MoveToEndpoint_140D536B0(u8* entity)
{
    const Vector& target = *reinterpret_cast<Vector*>(entity + 0xb20);
    const Vector& origin = *reinterpret_cast<Vector*>(entity + 0x554);
    if (target.x != origin.x || target.y != origin.y || target.z != origin.z)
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
