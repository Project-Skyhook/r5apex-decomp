// C_OP_RenderDecal and C_ParticleCollection deleting destructors
#include "game/shared/entity_release.h"

static FORCEINLINE void ReleaseParticleObject(void* self, unsigned flags, size_t size)
{
    if (flags & 1)
    {
        if (!(flags & 4))
        {
            if (!self)
                return;
            void* allocation = reinterpret_cast<void**>(reinterpret_cast<u64>(self) & ~7ull)[-1];
            FreeFromAllocator(allocation);
        }
        else
            FreeSized_1401B3280(self, size);
    }
}

extern "C" void Destroy_140AFCB40(void*);

// @decomp va=0x140afcc10 symbol=C_OP_RenderDecal_Delete_AFCC10 status=cleaned name=C_OP_RenderDecal::vfunc_47 subsys=particles
extern "C" DECOMP_NOINLINE void* C_OP_RenderDecal_Delete_AFCC10(void* self, unsigned flags)
{
    Destroy_140AFCB40(self);
    ReleaseParticleObject(self, flags, 0x1c0);
    return self;
}

extern "C" void Destroy_140B125B0(void*);

// @decomp va=0x140b12530 symbol=C_ParticleCollection_Delete_B12530 status=cleaned name=C_ParticleCollection::vfunc_0 subsys=particles
extern "C" DECOMP_NOINLINE void* C_ParticleCollection_Delete_B12530(void* self, unsigned flags)
{
    Destroy_140B125B0(self);
    ReleaseParticleObject(self, flags, 0x750);
    return self;
}
