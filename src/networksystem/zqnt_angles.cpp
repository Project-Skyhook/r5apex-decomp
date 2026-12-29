// Network: WriteToBuffer serializers for SVC_CrosshairAngle and SVC_UpdateStringTable.
// @decomp-flags /fp:precise
// @decomp-ltcg
#include "tier0/platform.h"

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
    {
        writer->overflow = true;
        return;
    }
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



struct Crosshair
{
    byte header[32];
    float angles[3];
};

static FORCEINLINE void WriteAngle(Writer* writer, float value)
{
    int encoded = static_cast<int>((value / 360.0) * 65536.0);
    WriteCheckedBits_1401F9620(writer, encoded & 0xffff, 16);
}
}

// @decomp va=0x140356f50 symbol=CrosshairAngle_Write_140356F50 status=cleaned name=SVC_CrosshairAngle::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool CrosshairAngle_Write_140356F50(Crosshair* msg, Writer* writer)
{
    WriteAngle(writer, msg->angles[0]);
    WriteAngle(writer, msg->angles[1]);
    WriteAngle(writer, msg->angles[2]);
    return !writer->overflow;
}

namespace
{
static FORCEINLINE void WriteFlag(Writer* writer, bool value)
{
    if (writer->position + 1 > writer->bits)
    {
        writer->overflow = true;
        return;
    }
    if (!writer->overflow)
    {
        byte& target = reinterpret_cast<byte*>(writer->data)[static_cast<s64>(writer->position) >> 3];
        if (value)
            target |= 1 << (writer->position & 7);
        else
            target &= ~(1 << (writer->position & 7));
        ++writer->position;
    }
}

static FORCEINLINE int EntryBits(unsigned limit)
{
    int bits = 0;
    while (limit >>= 1)
        ++bits;
    return bits + 1;
}

struct UpdateTable
{
    byte header[32];
    int table, changed, length;
    byte reserved[68];
    void* data;
    int capacity, bits, position;
};

}

// @decomp va=0x1403593f0 symbol=UpdateStringTable_Write_1403593F0 status=cleaned name=SVC_UpdateStringTable::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool UpdateStringTable_Write_1403593F0(UpdateTable* msg, Writer* writer)
{
    msg->length = msg->position;
    WriteCheckedBits_1401F9620(writer, msg->table, EntryBits(32) - 1);
    if (msg->changed == 1)
        WriteFlag(writer, false);
    else
    {
        WriteFlag(writer, true);
        WriteCheckedBits_1401F9620(writer, msg->changed, 16);
    }
    WriteCheckedBits_1401F9620(writer, msg->length, 20);
    return WriteBits_14046D130(writer, msg->data, msg->length);
}
