// Engine core: tears down an engine object and destroys its owned member.
#include "tier0/platform.h"

extern "C" byte g_Vtable_14136BC08[];
extern "C" void DestroyMember_140480D40(void *);
extern "C" void OpDelete_14117FCF0(void *, size_t);

// @decomp va=0x140470db0 symbol=DeleteObject_140470DB0 status=cleaned name=DeleteObject subsys=engine_core
extern "C" NOINLINE void *DeleteObject_140470DB0(u64 *self, u32 flags)
{
    self[0] = reinterpret_cast<u64>(g_Vtable_14136BC08);
    DestroyMember_140480D40(self + 3);
    if (flags & 1)
        OpDelete_14117FCF0(self, 0x80);
    return self;
}
