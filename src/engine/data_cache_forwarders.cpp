// @decomp-flags /d2SSAOptimizer-
// Source Engine: Forwards CDataCacheSection::vfunc_6 with an inserted zero parameter.
#include "tier0/platform.h"

namespace
{
template<class... Args>
struct Interface
{
    using Method = u64 (*)(void*, Args...);
    Method* methods;
};
}

// @decomp va=0x1401f6250 symbol=Forward_1401F6250 status=cleaned name=CDataCacheSection::vfunc_6 subsys=engine_core
extern "C" DECOMP_NOINLINE u64 Forward_1401F6250(Interface<u64, u64, u64, int, u64>* self, u64 a, u64 b, u64 c, u64 d)
{
    return self->methods[0x98 / 8](self, a, b, c, 0, d);
}
