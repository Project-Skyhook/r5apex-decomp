// Engine networking: serializes a string table payload to a bit writer.
// @decomp-ltcg
#include <cstring>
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

    FORCEINLINE void WriteBit(bool bit)
    {
        if (position + 1 > bits)
        {
            overflow = true;
            return;
        }
        if (overflow)
            return;
        auto* target = reinterpret_cast<byte*>(data) + (position >> 3);
        unsigned mask = 1u << (position & 7);
        if (bit)
            *target |= mask;
        else
            *target &= ~mask;
        ++position;
    }
};

struct Entry
{
    const void* data;
    int length;
};
struct Dictionary
{
    virtual void Slot0() = 0;
    virtual int Count() = 0;
    virtual void Slot2() = 0;
    virtual const char* Name(int) = 0;
    virtual bool IsValid(int) = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual Entry* Get(int) = 0;
};
struct Table
{
    byte pad[16];
    const char* name;
    int limit, bits, tick, reserved, flags, spare, size, dataBits;
    byte pad2[16];
    Dictionary* server;
    Dictionary* client;
};

extern "C" unsigned g_WriteMasks_14D40D6A0[32][33];
static DECOMP_NOINLINE void WriteCheckedBits_1401F9620(BitWriter* writer, unsigned value, int bits, bool = true, const char* = nullptr)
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
extern "C" void WriteBits_14046D130(BitWriter*, const void*, s64);
extern "C" void WriteString_14046DE30(BitWriter*, const char*);

static FORCEINLINE void WriteData(BitWriter* writer, Entry* entry)
{
    int length = entry->length;
    const void* data = entry->data;
    if (length > 0)
    {
        writer->WriteBit(true);
        WriteCheckedBits_1401F9620(writer, short(length), 16);
        WriteBits_14046D130(writer, data, s64(length) * 8);
    }
    else
        writer->WriteBit(false);
}
}

__declspec(dllexport) DECOMP_NOINLINE void WriteTableBits(BitWriter* writer, unsigned value, int bits)
{
    WriteCheckedBits_1401F9620(writer, value, bits);
}

// @decomp va=0x14025d260 symbol=WriteTable_14025D260 status=cleaned name=WriteTable subsys=engine_core
extern "C" void WriteTable_14025D260(Table* table, BitWriter* writer)
{
    int count = table->server->Count();
    WriteCheckedBits_1401F9620(writer, count, 16);
    for (int i = 0; i < count; ++i)
    {
        Dictionary* dict = table->server;
        int n = i;
        if (table->client && i < -1)
        {
            dict = table->client;
            n = -i;
        }
        WriteString_14046DE30(writer, dict->IsValid(n) ? dict->Name(n) : nullptr);
        dict = table->server;
        n = i;
        if (table->client && i < -1)
        {
            dict = table->client;
            n = -i;
        }
        WriteData(writer, dict->Get(n));
    }
    if (table->client)
    {
        writer->WriteBit(true);
        int clients = table->client->Count();
        WriteCheckedBits_1401F9620(writer, clients, 16);
        for (int i = 0; i < clients; ++i)
        {
            WriteString_14046DE30(writer, table->client->Name(i));
            WriteData(writer, table->client->Get(i));
        }
    }
    else
        writer->WriteBit(false);
}
