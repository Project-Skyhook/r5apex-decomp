#include "tier0/index_bits.h"

// @decomp va=0x1405a5ce0 symbol=Tex_AverageRGBA size=182 status=cleaned name=Tex_AverageRGBA subsys=physics
extern "C" DECOMP_NOINLINE void Tex_AverageRGBA(u8** pixels, s32 countInput)
{
    const int count = IndexOps::ThroughCarry(countInput);
    const s64 bound = countInput;
    int sum[4] = {0, 0, 0, 0};
    if (bound > 0)
    {
        s64 i = 0;
        do
        {
            auto* pixel = pixels[i++];
            sum[0] += pixel[0];
            sum[1] += pixel[1];
            sum[2] += pixel[2];
            sum[3] += pixel[3];
        } while (i < bound);
    }
    if (count <= 0)
        return;
    int r = sum[0] / count;
    int g = sum[1] / count;
    int b = sum[2] / count;
    int a = sum[3] / count;
    auto remaining = static_cast<u64>(static_cast<u32>(count));
    do
    {
        auto* pixel = *pixels++;
        pixel[0] = static_cast<u8>(r);
        pixel[1] = static_cast<u8>(g);
        pixel[2] = static_cast<u8>(b);
        pixel[3] = static_cast<u8>(a);
    } while (--remaining);
}
