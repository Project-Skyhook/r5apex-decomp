// @decomp-flags /d2SSAOptimizerCFG-
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Writer
{
    unsigned* data;
    int bytes, bits, position;
    bool overflow;
};

extern "C" unsigned g_WriteMasks_14D40D6A0[32][33];

template<class T> struct Entries
{
    T* entries;
    s64 capacity, growSize;
    int count;
};
struct ClassInfo { int index; char table[256], name[256]; };
struct Classes { byte header[32]; bool local; Entries<ClassInfo> entries; int total; };

extern "C" void WriteSigned_14046D090(Writer*, int, int);
extern "C" bool WriteString_14046DE30(Writer*, const char*);

static FORCEINLINE void WriteIndex(Writer* writer, unsigned value, int bits)
{
    if (writer->position + bits > writer->bits)
    {
        writer->position = writer->bits;
        writer->overflow = true;
        return;
    }
    unsigned word = writer->position >> 5;
    unsigned offset = writer->position & 31;
    unsigned& dest = writer->data[word];
    dest &= g_WriteMasks_14D40D6A0[offset][bits];
    dest |= value << offset;
    int available = 32 - offset;
    if (available < bits)
    {
        ++word;
        unsigned& next = writer->data[word];
        next &= g_WriteMasks_14D40D6A0[0][bits - available];
        next |= value >> available;
    }
    writer->position += bits;
}

static FORCEINLINE void WriteFlag(Writer* writer, bool value)
{
    if (writer->position + 1 > writer->bits)
    {
        writer->overflow = true;
        return;
    }
    if (!writer->overflow)
    {
        byte& target = reinterpret_cast<byte*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(size_t(writer->data))))[static_cast<s64>(writer->position) >> 3];
        if (value)
            target |= 1 << (writer->position & 7);
        else
            target &= ~(1 << (writer->position & 7));
        ++writer->position;
    }
}
}

// @decomp va=0x14035aa40 symbol=WriteClasses_14035AA40 status=cleaned name=SVC_ClassInfo::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool WriteClasses_14035AA40(Classes* msg, Writer* writer)
{
    if (!msg->local)
        msg->total = msg->entries.count;
    WriteSigned_14046D090(writer, msg->total, 16);
    WriteFlag(writer, msg->local);
    if (msg->local)
        return !writer->overflow;

    int width = 0;
    for (unsigned n = msg->total; n >>= 1;)
        ++width;
    ++width;
    for (int i = 0; i < msg->total; ++i)
    {
        const ClassInfo& entry = msg->entries.entries[i];
        WriteIndex(writer, entry.index, width);
        WriteString_14046DE30(writer, entry.name);
        WriteString_14046DE30(writer, entry.table);
    }
    return !writer->overflow;
}
