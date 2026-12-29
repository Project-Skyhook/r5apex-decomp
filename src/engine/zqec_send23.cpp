// Engine networking: serializes send-table property definitions to a bit writer.
// @decomp-ltcg
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct BitWriter
{
    unsigned* data;
    int bytes;
    int bits;
    int position;
    bool overflow;

};

struct SendTable;
struct Prop
{
    int type, bits;
    byte pad0[8];
    float low, high;
    byte pad1[16];
    int count;
    byte pad2[4];
    const char* exclude;
    byte pad3[8];
    const char* name;
    byte pad4[12];
    byte priority;
    unsigned flags;
    byte pad5[20];
    SendTable* child;
    byte pad6[16];
};
static_assert(sizeof(Prop) == 0x88, "Prop size");

struct SendTable
{
    Prop* props;
    int count;
    byte pad[0x4b8 - 12];
    const char* name;
};

extern "C" void WriteString_14046DE30(BitWriter*, const char*);
extern "C" unsigned g_WriteMasks_14D40D6A0[32][33];
static FORCEINLINE void WriteIndex(BitWriter* writer, unsigned value, int bits)
{
    if (writer->position + bits > writer->bits)
    {
        writer->position = writer->bits;
        writer->overflow = true;
        return;
    }
    unsigned word = _mm_cvtsi128_si32(_mm_cvtsi32_si128(writer->position >> 5));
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

static DECOMP_NOINLINE void WriteCheckedBits_1401F9620(BitWriter* writer, unsigned value, int bits, bool = true, const char* = nullptr)
{
    WriteIndex(writer, value, bits);
}

static FORCEINLINE void WriteFloat(BitWriter* writer, float value)
{
    volatile float copy = value;
    WriteCheckedBits_1401F9620(writer, *reinterpret_cast<volatile unsigned*>(&copy), 32);
}
}

// @decomp va=0x14021c5f0 symbol=WriteSendTable_14021C5F0 status=cleaned name=WriteSendTable subsys=engine_core
extern "C" bool WriteSendTable_14021C5F0(SendTable* table, BitWriter* writer)
{
    WriteString_14046DE30(writer, table->name);
    WriteCheckedBits_1401F9620(writer, table->count, 10);
    for (int i = 0; i < table->count; ++i)
    {
        Prop& prop = table->props[i];
        WriteIndex(writer, prop.type, 5);
        WriteString_14046DE30(writer, prop.name);
        WriteIndex(writer, (u16)prop.flags, 16);
        WriteCheckedBits_1401F9620(writer, prop.priority, 8);
        if (prop.type == 10)
            WriteString_14046DE30(writer, prop.child->name);
        else if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(prop.flags >> 6)) & 1)
            WriteString_14046DE30(writer, prop.exclude);
        else if (prop.type == 5)
            WriteCheckedBits_1401F9620(writer, prop.count, 10);
        else
        {
            WriteFloat(writer, prop.low);
            WriteFloat(writer, prop.high);
            WriteCheckedBits_1401F9620(writer, prop.bits, 7);
        }
    }
    return !writer->overflow;
}
