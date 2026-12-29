// Source Engine filesystem: LF to CRLF line-ending expansion loop.
#include "tier0/platform.h"

// @decomp va=0x140390af0 size=71 status=cleaned symbol=FS_ExpandCRLF_140390AF0 name=sub_140390af0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void FS_ExpandCRLF_140390AF0(char* dst, const char* src, int, int count)
{
    const char* end = src + count;
    for (const char* p = src; p < end; ++p)
    {
        if (*p == '\n')
        {
            *dst++ = '\r';
            *dst++ = '\n';
        }
        else
        {
            *dst++ = *p;
        }
    }
}
