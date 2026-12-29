// @decomp-flags /volatile:iso
#include "game/shared/record_copy.h"
#include <cstring>

// ---------------------------------------------------------------------------
// Source Engine client state helpers: fixed-layout record copy routines.
// ---------------------------------------------------------------------------

using namespace RecordCopy;

// @decomp va=0x1406449b0 symbol=CopyRecord_1406449B0 status=cleaned name=CopyRecord_1406449B0 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* CopyRecord_1406449B0(u8* dest, const u8* src)
{
    Copy<u32, 13>(dest, src, 0);
    Copy<u64>(dest, src, 0x38);
    Copy<u32>(dest, src, 0x40);
    Copy<u64>(dest, src, 0x48);
    Copy<u32, 7>(dest, src, 0x50);
    CopyTail<false>(dest + 0x6c, src + 0x6c);
    return dest;
}

// @decomp va=0x1406465d0 symbol=CopyRecord_1406465D0 status=cleaned name=CopyRecord_1406465D0 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* CopyRecord_1406465D0(u8* dest, const u8* src)
{
    CopyPair(dest, src, 0x0);
    Copy<u32>(dest, src, 0x8);
    CopyPair(dest, src, 0xc);
    Copy<u32>(dest, src, 0x14);
    CopyPair(dest, src, 0x18);
    Copy<u32>(dest, src, 0x20);
    CopyPair(dest, src, 0x24);
    Copy<u32>(dest, src, 0x2c);
    Copy<u32>(dest, src, 0x30);
    Copy<u64>(dest, src, 0x38);
    Copy<u32>(dest, src, 0x40);
    Copy<u64>(dest, src, 0x48);
    Copy<u32, 7>(dest, src, 0x50);
    CopyTail<true>(dest + 0x6c, src + 0x6c);
    return dest;
}

// @decomp va=0x1406b9f50 symbol=CopyRecord_1406B9F50 status=cleaned name=CopyRecord_1406B9F50 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* CopyRecord_1406B9F50(u8* dest, const u8* src)
{
    Copy<u32, 4>(dest, src, 0);
    std::memcpy(dest + 0x10, src + 0x10, 16);
    Copy<u32, 30>(dest, src, 0x20);
    return dest;
}
