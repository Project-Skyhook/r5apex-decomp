#include "tier0/memalloc.h"
#include <intrin.h>
extern "C" char g_EnginePostMaterialProxyTable_141422978;
#pragma pack(push, 2)
struct EnginePostMaterialProxy
{
    void* vtbl;
    u64 pad08;
    u64 q10;
    u64 q18;
    u64 q20;
    s16 w28;
    s32 d2A;
    s16 w2E;
    u64 pad30;
};
#pragma pack(pop)
static_assert(sizeof(EnginePostMaterialProxy) == 0x38, "Engine post material proxy size");

// @decomp va=0x1407556e0 status=cleaned name=CreateEnginePostMaterialProxy subsys=client_entities symbol=CreateEnginePostMaterialProxy_1407556E0
extern "C" DECOMP_NOINLINE EnginePostMaterialProxy* CreateEnginePostMaterialProxy_1407556E0()
{
    EnginePostMaterialProxy* p = static_cast<EnginePostMaterialProxy*>(MemAlloc_Get()->AllocImpl(0x38));
    if (p)
    {
        p->vtbl = &g_EnginePostMaterialProxyTable_141422978;
        p->q10 = ~0ULL;
        unsigned invalid;
        _addcarry_u32(0, 0xffffffffu, 0, &invalid);
        p->w28 = static_cast<s16>(invalid);
        p->w2E = static_cast<s16>(invalid);
        p->q18 = ~0ULL;
        p->q20 = ~0ULL;
        p->d2A = -1;
        return p;
    }
    return nullptr;
}
