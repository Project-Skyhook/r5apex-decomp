// Network: serializes an SVC_ServerInfo message to a bit writer.
#include <intrin.h>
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


static FORCEINLINE void WriteFlag(Writer* writer, bool value)
{
    if (writer->position + 1 > writer->bits)
        writer->overflow = true;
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

static FORCEINLINE void WriteFirstFlag(Writer* writer, bool value)
{
    if (writer->position + 1 > writer->bits)
        writer->overflow = true;
    if (!writer->overflow)
    {
        auto* data = reinterpret_cast<byte*>(writer->data);
        s64 index = static_cast<s64>(writer->position) >> 3;
        unsigned current = *(index + data);
        if (value)
            current |= 1u << (writer->position & 7);
        else
            current &= ~(1u << (writer->position & 7));
        data[_mm_cvtsi128_si64(_mm_cvtsi64_si128(index))] = byte(current);
        ++writer->position;
    }
}

struct ServerInfo
{
    byte header[32];
    int protocol, serverCount;
    bool dedicated;
    int gameType;
    char platform;
    int checksum, maxClients, maxClasses, playerSlot;
    float tickInterval;
    const char* strings[8];
};

struct Setting
{
    byte reserved[0x6c];
    int value;
};

extern "C" Setting* g_TestPayload_141875678;
}

// @decomp va=0x140353e70 symbol=ServerInfo_Write_140353E70 status=cleaned name=SVC_ServerInfo::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool ServerInfo_Write_140353E70(ServerInfo* msg, Writer* writer)
{
    WriteSigned_14046D090(writer, msg->protocol, 16);
    WriteSigned_14046D090(writer, msg->serverCount, 32);
    WriteFirstFlag(writer, msg->dedicated);
    WriteFlag(writer, false);
    WriteFlag(writer, false);
    WriteSigned_14046D090(writer, msg->gameType, 16);
    WriteSigned_14046D090(writer, msg->checksum, 32);
    WriteCheckedBits_1401F9620(writer, msg->maxClasses, 16);
    WriteCheckedBits_1401F9620(writer, msg->playerSlot, 8);
    WriteCheckedBits_1401F9620(writer, msg->maxClients, 8);
    float interval = msg->tickInterval;
    WriteBits_14046D130(writer, &interval, 32);
    WriteSigned_14046D090(writer, msg->platform, 8);
    WriteString_14046DE30(writer, msg->strings[0]);
    WriteString_14046DE30(writer, msg->strings[1]);
    WriteString_14046DE30(writer, msg->strings[2]);
    WriteString_14046DE30(writer, msg->strings[3]);
    WriteString_14046DE30(writer, msg->strings[4]);
    WriteString_14046DE30(writer, msg->strings[5]);
    WriteString_14046DE30(writer, msg->strings[6]);
    WriteString_14046DE30(writer, msg->strings[7]);

    if (g_TestPayload_141875678->value)
    {
        WriteCheckedBits_1401F9620(writer, 1, 8);
        for (int i = 0; i < 64000; ++i)
            WriteSigned_14046D090(writer, i, 32);
    }
    else
        WriteCheckedBits_1401F9620(writer, 0, 8);
    return !writer->overflow;
}
