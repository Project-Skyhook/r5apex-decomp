#include "tier1/utf16_conversion.h"
#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"
#include "tier0/wide_bits.h"

static_assert(sizeof(wchar_t) == 2, "UTF-16 code unit size");

// @decomp va=0x14053cb70 size=284 symbol=UTF16ToUTF8_14053CB70 status=cleaned name=UTF16ToUTF8 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE size_t UTF16ToUTF8_14053CB70(char* dst, const wchar_t* src, size_t dstSize)
{
    src = PointerOps::ThroughCarry(src);

    size_t out = 0;
    u32 cp;
    do
    {
        cp = *src++;
        if (cp >= 0xD800 && cp <= 0xDFFF)
        {
            u32 lo = *src++;
            cp = ((cp - 0xD800) << 10) + (lo - 0xDC00) + 0x10000;
        }
        size_t need;
        if (cp <= 0x7F)
            need = 1;
        else if (cp <= 0x7FF)
            need = 2;
        else if (cp <= 0xFFFF)
            need = 3;
        else
            need = 4;

        dstSize = WideOps::ThroughSimd(dstSize);
        if (out + need >= dstSize)
        {
            dst[out] = 0;
            return dstSize;
        }
        size_t n;
        if (cp <= 0x7F)
        {
            dst[out] = (char)cp;
            n = 1;
        }
        else if (cp <= 0x7FF)
        {
            dst[out + 1] = (char)((cp & 0x3F) | 0x80);
            dst[out]     = (char)((cp >> 6) | 0xC0);
            n = 2;
        }
        else if (cp <= 0xFFFF)
        {
            dst[out + 1] = (char)((IndexOps::ThroughSimd(cp >> 6) & 0x3F) | 0x80);
            dst[out + 2] = (char)((cp & 0x3F) | 0x80);
            dst[out]     = (char)((cp >> 12) | 0xE0);
            n = 3;
        }
        else
        {
            dst[out + 2] = (char)(((cp >> 6) & 0x3F) | 0x80);
            dst[WideOps::ThroughSimd(out) + 3] = (char)((cp & 0x3F) | 0x80);
            dst[out + 1] = (char)(((cp >> 12) & 0x3F) | 0x80);
            dst[out]     = (char)((cp >> 18) | 0xF0);
            n = 4;
        }
        out += n;
    } while (cp != 0);
    return out - 1;
}
