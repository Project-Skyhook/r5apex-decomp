#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct alignas(16) Block
{
    __m128 data[2];
};
struct Buffer
{
    const u8* input;
    u32 count;
    byte pad0C[0x4B40 - 12];
    Block blocks[1];
};
struct Decoder
{
    byte pad00[0x18];
    Buffer* buffer;
};
}

// @decomp va=0x1402f1dd0 symbol=CopyIndexedBlocks status=cleaned subsys=network
extern "C" DECOMP_NOINLINE void CopyIndexedBlocks(Decoder* decoder)
{
    auto buffer = decoder->buffer;
    u8 count = buffer->input[0];
    auto src = buffer->input + 1;
    Block* out = &buffer->blocks[buffer->count];
    buffer->count += count;
    do
    {
        u16 idx;
        memcpy(&idx, src, 2);
        src += 2;
        *out++ = buffer->blocks[idx];
    } while (--count);
    buffer->input = src;
}
