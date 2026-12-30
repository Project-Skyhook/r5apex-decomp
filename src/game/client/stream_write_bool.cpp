// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct StreamObjVtbl
{
    u8 pad00[0x08];
    void (*Release)(void* self);
    u8 pad10[0x3e0];
    void* (*Acquire)(void* self);
    u8 pad3F8[0x110];
    void (*WriteBool)(void* self, s32 zero, bool val);
};

struct StreamObj
{
    StreamObjVtbl* vtbl;
};
extern "C" StreamObj* g_pStreamSys_14D40B378;
}

// @decomp va=0x140772070 symbol=WriteStreamBool_140772070 status=cleaned name=WriteStreamBool subsys=client_entities
extern "C" DECOMP_NOINLINE void WriteStreamBool_140772070(void*, bool val)
{
    StreamObj* sInput = reinterpret_cast<StreamObj*>(g_pStreamSys_14D40B378->vtbl->Acquire(g_pStreamSys_14D40B378));
    u64 sBits = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(sInput)));
    StreamObj* s = reinterpret_cast<StreamObj*>(sBits);
    s->vtbl->WriteBool(s, 0, val);
    s->vtbl->Release(s);
}
