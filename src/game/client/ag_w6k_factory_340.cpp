// @decomp-ltcg
// Client entity factory with LTCG callee stack reservation.
#include "tier0/platform.h"

namespace AgW6kFactory340
{
struct IMemAlloc
{
    virtual void Reserved0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};

static IMemAlloc* g_pMemAlloc; // 0x14d40b538
static volatile u64 g_sink;

extern "C" IMemAlloc* CreateAllocator_140462930();

static DECOMP_NOINLINE void* sub_140925400(void* p, s32, s32, s32, s32)
{
    if (p)
        g_sink = reinterpret_cast<u64>(p);
    return p;
}

extern "C" __declspec(dllexport) void* __keep_ag_w6k_factory_340(void* p)
{
    return sub_140925400(p, 0, 0, 0, 0);
}

static FORCEINLINE void* Allocate(size_t n)
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateAllocator_140462930();
    return g_pMemAlloc->Alloc(n);
}
} // namespace AgW6kFactory340

using namespace AgW6kFactory340;

// @decomp va=0x1409253b0 symbol=sub_1409253b0 status=cleaned name=sub_1409253b0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* sub_1409253b0()
{
    void* storage = Allocate(0x340);
    return storage ? sub_140925400(storage, 0, 0, 0, 0) : nullptr;
}
