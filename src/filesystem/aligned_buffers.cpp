#include "tier0/memalloc.h"
#include <intrin.h>

namespace
{
struct AlignedTriple
{
    u8    pad_00[0x48];
    void* p48;
    u8    pad_50[0x08];
    void* p58;
    u8    pad_60[0x08];
    void* p68;
};

static FORCEINLINE void FreeAlignedPtr(void* p)
{
    if (p && (reinterpret_cast<uintptr_t>(p) & 0xf) == 0)
        MemAlloc_Get()->FreeImpl(p);
}
}

// @decomp va=0x140368b50 symbol=ReleaseAlignedBuffers_140368B50 status=cleaned name=ReleaseAlignedBuffers_140368B50 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ReleaseAlignedBuffers_140368B50(AlignedTriple* self)
{
    u64 bits;
    _addcarry_u64(0, reinterpret_cast<u64>(self), 0, &bits);
    self = reinterpret_cast<AlignedTriple*>(bits);

    FreeAlignedPtr(self->p68);
    FreeAlignedPtr(self->p58);
    FreeAlignedPtr(self->p48);
}
