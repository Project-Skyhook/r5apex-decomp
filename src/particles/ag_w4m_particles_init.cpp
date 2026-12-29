// Particle object initializer constructor.
#include "tier0/platform.h"

namespace AgW4mPartInit
{
#pragma pack(push, 4)
struct InitObj
{
    void* vtbl;
    u32 handle;
    u64 q0c;
    u32 d14;
    u8 pad18[0x28];
    u64 q40;
};
#pragma pack(pop)
static_assert(offsetof(InitObj, q40) == 0x40, "q40 offset");
extern "C" void* g_Vtbl_1414F5C30[];
} // namespace AgW4mPartInit

using namespace AgW4mPartInit;

// @decomp va=0x140bde5f0 symbol=ParticleInit_Ctor_140BDE5F0 status=cleaned name=sub_140bde5f0 subsys=particles
extern "C" DECOMP_NOINLINE InitObj* ParticleInit_Ctor_140BDE5F0(InitObj* self)
{
    volatile InitObj* v = self;
    v->vtbl = g_Vtbl_1414F5C30;
    v->handle = 0xffffffffu;
    v->q0c = 0;
    v->d14 = 0;
    v->q40 = 0;
    return self;
}
