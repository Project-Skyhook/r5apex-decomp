// Network: implements WriteNetMessage, WriteToBuffer, WriteToBuffer.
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

struct Block
{
    byte header[32];
    int type, length;
    byte reserved[64];
    void* data;
    int capacity, bits, position;
};


struct ConsoleVoice
{
    byte header[32];
    int type, length;
    int channel;
    bool flag;
    byte reserved[67];
    void* data;
};

struct Message
{
    struct Methods
    {
        void* reserved[5];
        bool (*WriteToBuffer)(Message*, Writer*);
        void* unused[2];
        int (*GetType)(Message*);
        const char* (*GetName)(Message*);
    }* methods;
};

static FORCEINLINE bool WriteBytes(Writer* writer, const void* data, s64 count)
{
    return WriteBits_14046D130(writer, data, count * 8);
}
}

// @decomp va=0x140350f50 symbol=WriteNetMessage_140350F50 status=cleaned name=WriteNetMessage subsys=network
extern "C" DECOMP_NOINLINE bool WriteNetMessage_140350F50(Message* msg, Writer* writer)
{
    msg->methods->GetName(msg);
    WriteCheckedBits_1401F9620(writer, msg->methods->GetType(msg), 7);
    if (writer->overflow)
        return false;
    if (!msg->methods->WriteToBuffer(msg, writer))
        return false;
    return true;
}

// @decomp va=0x1403579c0 symbol=ServerConsoleVoice_Write_1403579C0 status=cleaned name=SVC_DurangoVoiceData::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool ServerConsoleVoice_Write_1403579C0(ConsoleVoice* msg, Writer* writer)
{
    WriteCheckedBits_1401F9620(writer, msg->type, 8);
    WriteCheckedBits_1401F9620(writer, msg->length, 16);
    WriteBits_14046D130(writer, &msg->channel, 2);
    WriteBits_14046D130(writer, &msg->flag, 1);
    return WriteBytes(writer, msg->data, msg->length);
}

// @decomp va=0x140357640 symbol=SVC_VoiceData_Write_357640 status=cleaned name=SVC_VoiceData::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool SVC_VoiceData_Write_357640(Block* msg, Writer* writer)
{
    WriteCheckedBits_1401F9620(writer, msg->type, 8);
    WriteCheckedBits_1401F9620(writer, msg->length, 16);
    return WriteBytes(writer, msg->data, msg->length);
}

