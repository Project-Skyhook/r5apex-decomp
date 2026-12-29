// Server record copy helper.
// @decomp-flags /volatile:iso
#include "game/shared/record_copy.h"

using namespace RecordCopy;

// @decomp va=0x140e1f310 symbol=CopyRecord_140E1F310 status=cleaned name=CopyRecord subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* CopyRecord_140E1F310(u8* dest, const u8* src)
{
    Copy<u32, 20>(dest, src, 0);
    CopyTail<false>(dest + 0x50, src + 0x50);
    return dest;
}
