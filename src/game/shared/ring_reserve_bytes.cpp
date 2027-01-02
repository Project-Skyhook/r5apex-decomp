// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>
struct WordRing {
    u64 pad00;
    volatile s64 writePos;
    u32* words;
};

template<unsigned SizeLog>
static FORCEINLINE u8* ReserveRingBytes(WordRing* self, u8** outHdr, u32 bytes)
{
    const u32 nWords = u32((static_cast<u64>(bytes) + (1u << SizeLog) + 3u) >> 2);
    const u32 step = nWords + 1;
    _ReadWriteBarrier();
    s64 pos = _InterlockedExchangeAdd64(&self->writePos, step);
    u32 slot = static_cast<u32>(pos) & 0x1ffu;
    if (nWords)
    {
        do
        {
            const u32 nextSlot = (static_cast<u32>(pos) + step) & 0x1ffu;
            if (nextSlot <= 0 || nextSlot >= slot)
                break;
            self->words[slot] = (nWords << 16) | 1u;
            pos = _InterlockedExchangeAdd64(&self->writePos, step);
            slot = static_cast<u32>(pos) & 0x1ffu;
        } while (nWords > 0);
    }
    self->words[slot] = (nWords << 16) | (1u << (8 + SizeLog));
    u8* ptr = reinterpret_cast<u8*>(self->words + slot + 1);
    *outHdr = ptr;
    return ptr + (1u << SizeLog);
}

// @decomp va=0x140aa88f0 size=152 status=cleaned symbol=RingBuf_AllocDword subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u8* RingBuf_AllocDword(WordRing* self, u8** outHdr, u32 bytes)
{
    return ReserveRingBytes<2>(self, outHdr, bytes);
}

// @decomp va=0x140aa8740 size=152 status=cleaned symbol=RingBuf_AllocWord subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u8* RingBuf_AllocWord(WordRing* self, u8** outHdr, u32 bytes)
{
    return ReserveRingBytes<1>(self, outHdr, bytes);
}

// @decomp va=0x140aa87e0 size=151 status=cleaned symbol=RingBuf_AllocByte subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u8* RingBuf_AllocByte(WordRing* self, u8** outHdr, u32 bytes)
{
    return ReserveRingBytes<0>(self, outHdr, bytes);
}
