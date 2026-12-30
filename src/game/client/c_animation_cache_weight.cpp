// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct LazyCacheEnt
{
    byte reserved[16];
    struct Sub
    {
        struct Methods
        {
            void* reserved[11];
            void* (*GetData)(Sub*);
        }* vtbl;
    } m_sub;
    byte pad18[0xf2c - 0x18];
    int m_nIndex;
    byte padF30[0x10e0 - 0xf30];
    void* m_pCache;
};
extern "C" void LazyCache_Init_1407CA870(LazyCacheEnt*);
extern "C" float LazyCache_Eval_1407C88D0(LazyCacheEnt*, void*, int);
}

// @decomp va=0x140692f70 symbol=LazyCache_HasWeight_140692F70 status=cleaned name=LazyCache_HasWeight subsys=client_entities
extern "C" DECOMP_NOINLINE int LazyCache_HasWeight_140692F70(LazyCacheEnt* self)
{
    if (self->m_nIndex == -1)
        return false;
    if (!self->m_pCache && self->m_sub.vtbl->GetData(&self->m_sub))
        LazyCache_Init_1407CA870(self);
    if (!self->m_pCache || LazyCache_Eval_1407C88D0(self, self->m_pCache, self->m_nIndex) == 0.0f)
        return 0;
    return 1;
}
