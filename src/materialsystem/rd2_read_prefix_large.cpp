// Source Engine materialsystem: ReadPrefix implementation.
#include "tier0/platform.h"

#include <string.h>

namespace
{
struct Stream
{
    byte reserved[0x2a0];
    size_t offset;
    void* storage;
    const byte* source;
    byte state[0x298];
    size_t available;
    byte* output;
    void* context;
    bool (*next)(Stream*, size_t&);
};

static FORCEINLINE void Copy(Stream* stream, size_t count)
{
    memcpy(stream->output, stream->source, count);
    stream->source += count;
    stream->offset += count;
    stream->available -= count;
    stream->output += count;
}
extern "C" bool Resume_1404425D0(Stream*, size_t&);
extern "C" bool Continue_14043E2A0(Stream*, size_t&);
}

// @decomp va=0x140442630 symbol=ReadPrefix_140442630 status=cleaned name=ReadPrefix subsys=rendering
extern "C" DECOMP_NOINLINE bool ReadPrefix_140442630(Stream* stream, size_t& remaining)
{
    size_t total = remaining;
    size_t count = 2;
    if (total < count)
    {
        if (!total)
            return false;
        count = total;
    }
    size_t available = stream->available;
    if (count <= available)
    {
        Copy(stream, count);
        if (total < 2)
        {
            stream->next = Resume_1404425D0;
            remaining = 0;
            return false;
        }
        stream->next = Continue_14043E2A0;
        remaining = total - count;
        return Continue_14043E2A0(stream, remaining);
    }
    Copy(stream, available);
    stream->next = Resume_1404425D0;
    remaining = total - available;
    return false;
}
