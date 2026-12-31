#include "tier0/pointer_bits.h"
#include "tier0/index_bits.h"

extern "C" const s8 g_Base64DecodeTable_1413010a0[80]; // 0x1413010a0

// @decomp va=0x140317620 symbol=Base64_Decode status=cleaned name=Base64_Decode subsys=network
extern "C" DECOMP_NOINLINE s32 __fastcall Base64_Decode(const char* src, s32 srcLen, u8* dst, s32 dstCap)
{
    s32 written = 0;
    s64 len = srcLen;
    s64 outOff = 0;
    s64 pos = 0;
    const auto* table = g_Base64DecodeTable_1413010a0;
    s32 rem = IndexOps::ThroughCarry(dstCap);
    for (;;)
    {
        u32 accum = 0;
        s32 shift = 18;
        s32 count = -1;
        while (pos < len)
        {
            u8 c = (u8)(src[pos++] - 0x2b);
            if (c < 0x50)
            {
                s8 v = table[c];
                if (v >= 0)
                {
                    accum |= static_cast<u32>(static_cast<u8>(v)) << shift;
                    ++count;
                    if (shift == 0)
                        break;
                    unsigned nextShift;
                    _addcarry_u32(0, static_cast<u32>(shift), static_cast<u32>(-6), &nextShift);
                    shift = static_cast<s32>(nextShift);
                }
            }
        }
        s32 emit = (count <= rem) ? count : rem;
        if (emit != 3)
        {
            if (emit >= 1)
            {
                dst[written++] = (u8)(accum >> 16);
                if (emit == 2)
                    PointerOps::ThroughCarry(dst)[written++] = (u8)(accum >> 8);
            }
            return written;
        }
        dst[outOff + 0] = (u8)(accum >> 16);
        dst[outOff + 1] = (u8)(accum >> 8);
        dst[outOff + 2] = (u8)accum;
        written += 3;
        rem -= 3;
        outOff += 3;
    }
}
