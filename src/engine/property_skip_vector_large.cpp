// Source Engine: Skips an encoded vector property in a network message reader.
#include "tier0/platform.h"

namespace
{
struct MessageReader
{
    byte pad[0x10];
    s64 bitCount;
    int byteCount, reserved;
    u32 word;
    int available;
    const u32* next;
    const u32* end;
    const u32* start;

    FORCEINLINE s64 Position() const
    {
        if (!start)
            return 0;
        s64 bits = 8 * ((byteCount & 3) + (next - start) * 4 - 4) + (32 - available);
        return bits < bitCount ? bits : bitCount;
    }
};

struct Property
{
    byte pad[0x58];
    unsigned flags;
};

extern "C" bool Seek_140479E60(MessageReader*, s64);
extern "C" void SkipFloat_140216D80(Property*, MessageReader*);
}

// @decomp va=0x1402173b0 symbol=SkipVectorProperty_1402173B0 status=cleaned name=SkipVectorProperty subsys=engine_core
extern "C" DECOMP_NOINLINE void SkipVectorProperty_1402173B0(Property* property, MessageReader* reader)
{
    if (property->flags & 0x20)
    {
        Seek_140479E60(reader, reader->Position() + 23);
        return;
    }
    SkipFloat_140216D80(property, reader);
    SkipFloat_140216D80(property, reader);
    SkipFloat_140216D80(property, reader);
}
