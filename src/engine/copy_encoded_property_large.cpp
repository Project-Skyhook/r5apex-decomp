// Source Engine: Skips an encoded property in a message bitstream and copies its bit span.

#include "tier0/platform.h"

namespace
{
struct MessageReader
{
    byte pad[8];
    bool overflow;
    byte reserved[7];
    s64 bitCount;
    int byteCount, reserved2;
    u32 word;
    int available;
    const u32* next;
    const u32* end;
    const u32* start;

    FORCEINLINE s64 Position() const
    {
        if (!start) return 0;
        s64 bits = 8 * ((byteCount & 3) + (next - start) * 4 - 4) + (32 - available);
        return bits < bitCount ? bits : bitCount;
    }
};

struct Property
{
    int type;
};

struct PropertyFunctions
{
    void (*skip)(Property*, MessageReader*);
    void* other[5];
};

struct EncodedIndex
{
    u64 value;
    byte bits;
};

struct CopyContext
{
    void* data;
    void* writer;
    int last;
};

extern "C" PropertyFunctions g_PropFunctions_141717008[];
extern "C" EncodedIndex* g_EncodedIndices_14C198A88;
extern "C" bool Seek_140479E60(MessageReader*, s64);
extern "C" void WriteBits_14046D130(void*, const void*, s64);
extern "C" void CopyBits_14046D400(void*, MessageReader*, s64);
}

// @decomp va=0x14021c2e0 symbol=CopyEncodedProperty_14021C2E0 status=cleaned name=CopyEncodedProperty_14021C2E0 subsys=engine_core
extern "C" DECOMP_NOINLINE void CopyEncodedProperty_14021C2E0(Property* property, void*, int index,
    MessageReader* reader, CopyContext* context)
{
    int start = static_cast<int>(reader->Position());
    g_PropFunctions_141717008[property->type].skip(property, reader);
    int end = static_cast<int>(reader->Position());
    Seek_140479E60(reader, start);

    int delta = index - context->last;
    context->last = index;
    const EncodedIndex& entry = g_EncodedIndices_14C198A88[delta - 1];
    WriteBits_14046D130(context->writer, &entry.value, entry.bits);
    CopyBits_14046D400(context->writer, reader, end - start);
}
