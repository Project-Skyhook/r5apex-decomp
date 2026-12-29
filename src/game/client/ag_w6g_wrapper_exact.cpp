// Client vector-copy dispatch thunk.
#include "tier0/platform.h"

namespace
{
struct Vector_wr
{
    f32 x, y, z;
};

extern "C" void sub_1408ed2e0(void* a, void* b, void* c, const Vector_wr* v);
} // namespace

// @decomp va=0x1408b3500 size=48 status=cleaned symbol=Wrapper_8b3500
extern "C" DECOMP_NOINLINE void* Wrapper_8b3500(void* a, void* b, void* c)
{
    Vector_wr tmp;
    Vector_wr copy = tmp;
    sub_1408ed2e0(a, b, c, &copy);
    return a;
}
