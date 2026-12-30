// @decomp-ltcg
#include "tier0/memalloc.h"
#include <intrin.h>

struct PhysicsStorage
{
    void* mem;      // +0x00
    u64 cap;        // +0x08
    s64 flags;      // +0x10
    s32 count;      // +0x18
    u32 pad1C;
    u8 sub20[0x28]; // +0x20
    u64 q48;        // +0x48
    u64 pad50;
    u64 q58;        // +0x58
    s64 q60;        // +0x60
    s64 q68;        // +0x68
    u64 q70;        // +0x70
};
extern "C" void Reset_14059A460(void*);
extern "C" void Clear_1402DA030(void*);
extern "C" void Finish_14059A1D0(PhysicsStorage*);

// @decomp va=0x14059a120 symbol=PhysicsStorage_Reset status=cleaned name=PhysicsStorage_Reset subsys=physics
extern "C" DECOMP_NOINLINE void PhysicsStorage_Reset(PhysicsStorage* self, bool finish)
{
    self->count = 0;
    _ReadBarrier();
    if (self->flags >= 0)
    {
        if (self->mem)
        {
            auto heap = MemAlloc_Get();
            heap->FreeImpl(self->mem);
            self->mem = nullptr;
        }
        self->cap = 0;
    }
    Reset_14059A460(self->sub20);
    Clear_1402DA030(self->sub20);
    self->q48 = 0;
    self->q58 = 0;
    self->q70 = 0;
    _mm_storeu_ps(reinterpret_cast<f32*>(&self->q60), _mm_castsi128_ps(_mm_set_epi64x(-1LL, 0LL)));
    if (finish)
        Finish_14059A1D0(self);
}
