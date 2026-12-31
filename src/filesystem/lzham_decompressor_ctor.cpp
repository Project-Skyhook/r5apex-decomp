#include "filesystem/lzham_decompressor.h"

// @decomp va=0x140379670 symbol=lzham_decompressor_ctor_140379670 status=cleaned name=lzham_decompressor_ctor subsys=files_and_rpak
extern "C" DECOMP_NOINLINE lzham_decode::lzham_decompressor* lzham_decompressor_ctor_140379670(lzham_decode::lzham_decompressor* self)
{
    return new (self) lzham_decode::lzham_decompressor();
}
