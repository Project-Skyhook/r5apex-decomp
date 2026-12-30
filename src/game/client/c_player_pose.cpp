// @decomp-flags /Os
// @decomp-flags /fp:precise
#include "tier0/platform.h"

extern "C" float SetPoseParameter_1401D4800(void*, int, float, float*);
extern "C" void InvalidateBones_1407D7E40(u8*, int);

// @decomp va=0x1405fa340 symbol=SetClientPose_1405FA340 status=cleaned name=SetClientPose subsys=client_entities
extern "C" DECOMP_NOINLINE float SetClientPose_1405FA340(u8* self, void* header, int index, float value)
{
    if (header && index >= 0)
    {
        struct alignas(8) Adjustment { float value; } adjusted;
        value = SetPoseParameter_1401D4800(header, index, value, &adjusted.value);
        auto& pose = reinterpret_cast<float*>(self + 0xf34)[index];
        if (pose != adjusted.value)
        {
            pose = adjusted.value;
            InvalidateBones_1407D7E40(self, 8);
        }
    }
    return value;
}
