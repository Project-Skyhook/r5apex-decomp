// @decomp-ltcg
// @decomp-flags /d2SSAOptimizer-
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

// The range-check arguments are unused for fixed-width message fields.
extern "C" {
static DECOMP_NOINLINE void WriteCheckedBits_1401F9620(Writer* writer, unsigned value, int bits, bool checkRange = false, const char* field = nullptr)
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
}

extern "C" void WriteSigned_14046D090(Writer*, int, int);

extern "C" bool WriteString_14046DE30(Writer*, const char*);
extern "C" bool WriteBits_14046D130(Writer*, const void*, size_t);


static FORCEINLINE void WriteFlag(Writer* writer, byte value)
{
    if (writer->position + 1 > writer->bits)
    {
        writer->overflow = true;
        return;
    }
    if (writer->overflow)
        return;
    auto* base = reinterpret_cast<byte*>(writer->data);
    s64 index = _mm_cvtsi128_si64(_mm_cvtsi64_si128(writer->position)) >> 3;
    u64 addr;
    _addcarry_u64(0, uintptr_t(base), index, &addr);
    byte& dest = *reinterpret_cast<byte*>(addr);
    if (value)
        dest |= 1u << (writer->position & 7);
    else
        dest &= ~(1u << (writer->position & 7));
    ++writer->position;
}

struct Definition
{
    byte header[8];
    int type;
};

struct Field
{
    Definition* definition;
    size_t offset;
    byte reserved[16];
};

extern "C" Field g_Fields_1635172E8[];
extern "C" size_t g_FieldCount_1635942E8;

struct Baseline
{
    byte header[32];
    const byte* data;
    int version;
};

}

// @decomp va=0x140355880 symbol=WriteBaseline_140355880 status=cleaned name=SVC_PersistenceBaseline::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool WriteBaseline_140355880(Baseline* msg, Writer* writer)
{
    WriteCheckedBits_1401F9620(writer, msg->version, 16);
    const byte* data = msg->data;
    for (size_t i = 0; i < g_FieldCount_1635942E8; ++i)
    {
        const Field& field = g_Fields_1635172E8[i];
        switch (field.definition->type)
        {
        case 0:
            WriteFlag(writer, data[field.offset]);
            break;
        case 1:
            WriteSigned_14046D090(writer, *reinterpret_cast<const int*>(data + field.offset), 32);
            break;
        case 2:
        {
            float number = *reinterpret_cast<const float*>(data + field.offset);
            WriteBits_14046D130(writer, &number, 32);
            break;
        }
        case 3:
            WriteString_14046DE30(writer, reinterpret_cast<const char*>(data + field.offset));
            break;
        case 4:
            WriteCheckedBits_1401F9620(writer, data[field.offset], 8);
            break;
        default:
            return false;
        }
    }
    return true;
}
