// Engine networking: applies baseline delta-encoded properties from a message reader.
// @decomp-ltcg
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
    bool terminate;
    void* writer;
    int last;
};

extern "C" PropertyFunctions g_PropFunctions_141717008[];
extern "C" EncodedIndex* g_EncodedIndices_14C198A88;
extern "C" bool Seek_140479E60(MessageReader*, s64);
extern "C" void WriteBits_14046D130(void*, const void*, s64);
extern "C" void CopyBits_14046D400(void*, MessageReader*, s64);
}

static DECOMP_NOINLINE void CopyEncodedProperty(Property* property, void*, int index,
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
struct Decoder
{
    byte pad[24];
    Property** properties;
};
struct RecvTable
{
    byte pad[1216];
    Decoder* decoder;
    const char* name;
};
struct Writer
{
    byte pad[20];
    bool overflow;
};
struct IndexReader
{
    MessageReader* input;
    bool finished;
    int last;

    IndexReader(MessageReader* reader) : input(reader), finished(false), last(-1) {}
};
extern "C" int NextIndex_140214680(IndexReader*);
extern "C" void Error_140464C60(const char*, ...);

// @decomp va=0x14021c400 symbol=ApplyBaselineDeltas_14021C400 status=cleaned name=ApplyBaselineDeltas subsys=engine_core
extern "C" int ApplyBaselineDeltas_14021C400(RecvTable* table, MessageReader* base, MessageReader* updates, Writer* writer)
{
    if (!table || !updates || !writer)
        Error_140464C60("RecvTable_UseBaselinePlusDeltasForChangesToEveryField: invalid parameters passed.");
    Decoder* decoder = table->decoder;
    if (!decoder)
        Error_140464C60("RecvTable_UseBaselinePlusDeltasForChangesToEveryField: table '%s' is missing its decoder.", table->name);
    int count = 0;
    IndexReader a(base);
    IndexReader b(updates);
    CopyContext dst;
    dst.writer = writer;
    dst.last = -1;
    dst.terminate = true;
    int oldIndex = 65535;
    if (base)
        oldIndex = NextIndex_140214680(&a);
    int index = NextIndex_140214680(&b);
    for (;;)
    {
        while (oldIndex < index)
        {
            CopyEncodedProperty(decoder->properties[oldIndex], nullptr, oldIndex, base, &dst);
            oldIndex = NextIndex_140214680(&a);
        }
        if (index == 65535)
            break;
        if (oldIndex == index)
        {
            Property* prop = decoder->properties[oldIndex];
            g_PropFunctions_141717008[prop->type].skip(prop, base);
            oldIndex = NextIndex_140214680(&a);
        }
        CopyEncodedProperty(decoder->properties[index], nullptr, index, updates, &dst);
        ++count;
        index = NextIndex_140214680(&b);
    }
    if ((base && base->overflow) || updates->overflow || writer->overflow)
        Error_140464C60("RecvTable_UseBaselinePlusDeltasForChangesToEveryField: overflowed in RecvTable '%s'.", table->name);
    if (dst.terminate)
    {
        const EncodedIndex& entry = g_EncodedIndices_14C198A88[2047];
        WriteBits_14046D130(dst.writer, &entry.value, entry.bits);
    }
    return count;
}
