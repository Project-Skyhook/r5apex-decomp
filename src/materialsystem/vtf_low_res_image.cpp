#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct VTFResEntry
{
    u32 pad00;
    u32 size;
};

struct CVTFTexture
{
    u8 pad00[0x10];
    s32 width;
    s32 height;
    s32 pad18;
    s32 imageFormat;
    u8 pad20[0x38];
    s32 lowResFormat;
    s32 lowResWidth;
    s32 lowResHeight;
};

static FORCEINLINE s32* SizeSlot(s32* slot)
{
    return reinterpret_cast<s32*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(slot))));
}

extern "C" VTFResEntry* Phys_BinSearch24(CVTFTexture* self, u32 tag);
extern "C" s32 MemoryRequired_1401BFCD0(s32 w, s32 h, s32 depth, s32 mips, s32 fmt, void* output);
}

// @decomp va=0x1405a1750 symbol=CVTFTexture_vfunc13 status=cleaned name=CVTFTexture::vfunc_13 subsys=physics
extern "C" DECOMP_NOINLINE void CVTFTexture_vfunc13(CVTFTexture* self, s32* pOutSize, s32* pOutMem)
{
    pOutSize = SizeSlot(pOutSize);
    VTFResEntry* res = Phys_BinSearch24(self, 1);
    if (res)
    {
        *pOutSize = res->size;
        *pOutMem = MemoryRequired_1401BFCD0(self->lowResWidth, self->lowResHeight, 1, 1, self->lowResFormat, nullptr);
    }
    else
    {
        *SizeSlot(pOutSize) = 0;
        *pOutMem = 0;
    }
}
