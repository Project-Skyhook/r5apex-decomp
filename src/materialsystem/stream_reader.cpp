#include "tier0/platform.h"

extern "C" void* Move_14119E100(void*, const void*, size_t);

namespace
{
struct StreamReader
{
    byte reserved[0x2b0];
    const byte* cursor;
    byte padding[0x290];
    size_t skipRemaining;
    size_t destinationRemaining;
    byte* destination;
    size_t remaining;
};
}

// @decomp va=0x14043e3f0 symbol=ReadStreamChunk_14043E3F0 status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE bool ReadStreamChunk_14043E3F0(StreamReader* reader)
{
    size_t remaining = reader->remaining;
    const size_t skip = reader->skipRemaining;
    if (skip)
    {
        const byte* cursor = reader->cursor;
        if (remaining <= skip)
        {
            reader->remaining = 0;
            reader->cursor = cursor + remaining;
            reader->skipRemaining = skip - remaining;
            return true;
        }
        reader->skipRemaining = 0;
        reader->cursor = cursor + skip;
        remaining -= skip;
        reader->remaining = remaining;
    }

    remaining = reader->remaining;
    size_t copied = reader->destinationRemaining;
    copied = remaining < copied ? remaining : copied;
    Move_14119E100(reader->destination, reader->cursor, copied);
    reader->cursor += copied;
    reader->destinationRemaining -= copied;
    reader->destination += copied;
    return (reader->remaining -= copied) == 0;
}
