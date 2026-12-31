#include "client_leaf_system.h"
#include "tier0/index_bits.h"

// @decomp va=0x1405c8d00 symbol=DirtyList_Mark_1405C8D00 status=cleaned name=DirtyList_Mark subsys=client_entities
extern "C" DECOMP_NOINLINE void DirtyList_Mark_1405C8D00(void*, u16 handle)
{
    using namespace ClientLeaves;
    constexpr u32 dirtyFlag = 1u << 21;
    auto& entry = g_LeafSystem_16434FF20.renderables[IndexOps::ThroughSimd(handle)];
    if (!(entry.flags & dirtyFlag))
    {
        entry.flags |= dirtyFlag;
        const long index = _InterlockedExchangeAdd(&g_DirtyEdictCount_16447ABE8, 1);
        g_LeafSystem_16434FF20.dirty[index] = handle;
    }
}
