#include "tier0/pointer_bits.h"

namespace
{
struct BitMaskSpec
{
    u8 maxVal;      // +0x00
    u8 subVal;      // +0x01
    u8 bitsA;       // +0x02
    u8 maskLowA;    // +0x03
    u8 bitsB;       // +0x04
    u8 maskMid;     // +0x05
    u8 bitsRem;     // +0x06
    u8 maskHigh;    // +0x07
};

static inline u8 CountUsedBits8(u8 v)
{
    u8 bits = 8;
    u8 m = 0x80;
    do
    {
        if (m & v)
            break;
        --bits;
        m >>= 1;
    } while (m != 0);
    return bits;
}
}

// @decomp va=0x140464190 symbol=BitMaskSpec_Init status=cleaned name=BitMaskSpec_Init subsys=engine_core
extern "C" DECOMP_NOINLINE void __fastcall BitMaskSpec_Init(BitMaskSpec* spec, u8 total, u8 sub)
{
    PointerOps::ThroughCarry(spec)->maxVal = total;
    spec->subVal = sub;
    if (sub > total)
        spec->subVal = total;
    const u8 q = static_cast<u8>(total / static_cast<u32>(spec->subVal));
    const u8 quotientMinusOne = static_cast<u8>(q - 1);
    u8 bitsA = CountUsedBits8(quotientMinusOne);
    spec->bitsA = bitsA;
    const u8 subMinusOne = static_cast<u8>(spec->subVal - 1);
    u8 bitsB = CountUsedBits8(subMinusOne);
    spec->bitsB = bitsB;
    spec->bitsRem = static_cast<u8>(8 - bitsB - bitsA);
    u8 mHigh = static_cast<u8>(0xffu << (bitsB + bitsA));
    u8 mLow = static_cast<u8>(0xffu << bitsA);
    spec->maskHigh = mHigh;
    spec->maskMid = static_cast<u8>(mLow ^ mHigh);
    spec->maskLowA = static_cast<u8>(~mLow);
}
