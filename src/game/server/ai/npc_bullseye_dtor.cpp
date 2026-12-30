// @decomp-flags /d2SSAOptimizer-
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"

namespace
{
struct CNPC_Bullseye;
extern "C" CUtlVector<CNPC_Bullseye*> g_Bullseyes_1423A4BC0;
extern "C" void* g_vtbl_14159B2E8[];
extern "C" void* g_vtbl_14159C208[];
extern "C" void* g_vtbl_14159B208[];

extern "C" void DestroyOutput_140D0D0C0(void* sub);
extern "C" void DestroyBaseNPC_140EB8230(void* self);
extern "C" void FreeSized_1401B3280(void* p, size_t sz);

struct CNPC_Bullseye
{
    void** v0;
    u8     pad08[0x5958];
    void** v1;
    void** v2;
    u8     pad5970[0x6658 - 0x5970];
    u8     output1[0x28];
    u8     output2[0x28];
    u8     pad66a8[0x66b0 - 0x66a8];
};
static_assert(sizeof(CNPC_Bullseye) == 0x66b0, "CNPC_Bullseye");

static FORCEINLINE void FastRemove(CUtlVector<CNPC_Bullseye*>& list, int i)
{
    if (i != -1 && list.Count() > 0)
    {
        const int last = list.Count() - 1;
        if (i != last)
            list[i] = list.Base()[s64(list.Count()) - 1];
        --list.m_Size;
    }
}

static FORCEINLINE void* FinishScalarDelete(void* self, u32 flags, size_t sz)
{
    DestroyBaseNPC_140EB8230(self);
    if (flags & 1)
    {
        if (!(flags & 4))
            MemAlloc_Get()->FreeImpl(self);
        else
            FreeSized_1401B3280(self, sz);
    }
    return self;
}
}

// @decomp va=0x140f50670 symbol=CNPC_Bullseye_ScalarDeletingDtor_140F50670 status=cleaned name=CNPC_Bullseye::ScalarDeletingDtor subsys=particles
extern "C" DECOMP_NOINLINE void* CNPC_Bullseye_ScalarDeletingDtor_140F50670(CNPC_Bullseye* self, u32 flags)
{
    self->v0 = g_vtbl_14159B2E8;
    self->v1 = g_vtbl_14159C208;
    self->v2 = g_vtbl_14159B208;
    auto& list = g_Bullseyes_1423A4BC0;
    for (int i = 0; i < list.Count(); ++i)
    {
        if (list[i] == self)
        {
            FastRemove(list, i);
            break;
        }
    }
    DestroyOutput_140D0D0C0(self->output2);
    DestroyOutput_140D0D0C0(self->output1);
    return FinishScalarDelete(self, flags, sizeof(CNPC_Bullseye));
}
