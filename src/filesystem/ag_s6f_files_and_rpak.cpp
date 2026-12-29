// Source Engine: RPAK Adler-32 rolling checksum.
#include "tier0/platform.h"

// @decomp va=0x140368c70 symbol=rpak_adler32 status=cleaned name=rpak_adler32 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE u32 rpak_adler32(const u8* buf, size_t len, u32 adler)
{
    if (!buf)
        return 1;
    u32 s1 = adler & 0xFFFFu;
    u32 s2 = (adler >> 16) & 0xFFFFu;
    size_t k = len % 5552;
    while (len > 0)
    {
        u32 n = 0;
        for (; n + 7 < k; n += 8, buf += 8)
        {
            s1 += buf[0]; s2 += s1;
            s1 += buf[1]; s2 += s1;
            s1 += buf[2]; s2 += s1;
            s1 += buf[3]; s2 += s1;
            s1 += buf[4]; s2 += s1;
            s1 += buf[5]; s2 += s1;
            s1 += buf[6]; s2 += s1;
            s1 += buf[7]; s2 += s1;
        }
        for (; n < k; ++n, ++buf)
        {
            s1 += *buf;
            s2 += s1;
        }
        s1 %= 65521u;
        s2 %= 65521u;
        len -= k;
        k = 5552;
    }
    return (s2 << 16) + s1;
}
