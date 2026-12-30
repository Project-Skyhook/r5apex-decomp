#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ImeSlot
{
    u32 count;     // +0x00
    u32 base;      // +0x04
    u8  pad_08[0x10];
    struct { u32 off; u32 len; } runs[16]; // +0x18
    u8  pad_98[0x20];
    u16 text[1];   // +0xb8
};

struct ImeStore
{
    u8 pad_00[0x2c8];
    u8 slots[2][0x8b8];
    u8 pad_1438[0x3b1];
    u8 curSlot; // +0x17e9
};
static_assert(offsetof(ImeStore, curSlot) == 0x17e9, "curSlot");
}

extern "C" void CopyWideText_1411C0BC8(u16*, size_t, const u16*, size_t);

// @decomp va=0x14039cb80 symbol=ImeTextStore_CopyRun_14039CB80 status=cleaned name=ImeTextStore::vfunc_12 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE u32 ImeTextStore_CopyRun_14039CB80(ImeStore* self, u32 idx, u32 maxLenInput, u16* outBuf)
{
    unsigned maxLenBits = _mm_cvtsi128_si32(_mm_cvtsi32_si128(static_cast<unsigned>(maxLenInput)));
    u32 maxLen = static_cast<u32>(maxLenBits);
    u8 slotIdx = self->curSlot ^ 1;
    ImeSlot* slot = reinterpret_cast<ImeSlot*>(self->slots[slotIdx]);
    u32 rel = idx - slot->base;
    if (rel >= slot->count)
    {
        *outBuf = 0;
        return 0;
    }
    u32 copyLen = (slot->runs[rel].len < maxLen) ? slot->runs[rel].len : maxLen;
    CopyWideText_1411C0BC8(outBuf, maxLen, &slot->text[slot->runs[rel].off], copyLen);
    return (slot->runs[rel].len < maxLen) ? slot->runs[rel].len : maxLen;
}
