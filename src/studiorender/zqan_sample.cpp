// Animation: stores an animation sample value.
#include "decomp_types.h"

struct AnimSample_7D4970
{
    int first;
    int second;
    float fraction;
};

// @decomp va=0x1407d4970 symbol=Anim_StoreSample_7D4970 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE void Anim_StoreSample_7D4970(u8* self, const AnimSample_7D4970* sample)
{
    auto& result = *reinterpret_cast<AnimSample_7D4970*>(self + 0x3BC);
    if (self[0x506])
    {
        const auto& current = *reinterpret_cast<const AnimSample_7D4970*>(self + 0x14C);
        result.first = current.first;
        result.second = current.second;
        result.fraction = current.fraction;
        return;
    }

    self[0x506] = 1;
    result.first = sample->first;
    result.second = sample->second;
    result.fraction = sample->fraction;
}
