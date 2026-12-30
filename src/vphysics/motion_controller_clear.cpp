#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct PhysObj
{
    u8 pad00[0x70];
    void** controllers;
    u8 pad78[0x10];
    s32 numControllers;
};

struct MotionCtrl
{
    u8 pad00[0x10];
    PhysObj** objs;
    u8 pad18[0x10];
    s32 numObjs;
};
}

// @decomp va=0x140a899c0 size=175 status=cleaned symbol=C_PhysicsMotionController_ClearObjects_140A899C0
extern "C" DECOMP_NOINLINE void C_PhysicsMotionController_ClearObjects_140A899C0(MotionCtrl* self)
{
    for (s32 i = 0; i < self->numObjs; ++i)
    {
        PhysObj* objInput = self->objs[i];
        u64 objBits = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(objInput)));
        PhysObj* obj = reinterpret_cast<PhysObj*>(objBits);
        s32 idx = -1;
        for (s32 j = 0; j < obj->numControllers; ++j)
        {
            if (obj->controllers[j] == self)
            {
                idx = j;
                break;
            }
        }
        if (idx != -1 && obj->numControllers > 0)
        {
            if (idx != obj->numControllers - 1)
            {
                obj->controllers[idx] = obj->controllers[obj->numControllers - 1];
            }
            --obj->numControllers;
        }
    }
    self->numObjs = 0;
}
