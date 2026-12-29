// Engine networking: parses a string-table update message from a bitstream.
#include <intrin.h>
// @decomp-ltcg
#include <string.h>
#include "tier0/platform.h"

static const u32 g_BitMasks_141314490[] = {
    0x0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff,
    0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x7fff, 0xffff,
    0x1ffff, 0x3ffff, 0x7ffff, 0xfffff, 0x1fffff, 0x3fffff, 0x7fffff, 0xffffff,
    0x1ffffff, 0x3ffffff, 0x7ffffff, 0xfffffff, 0x1fffffff, 0x3fffffff, 0x7fffffff, 0xffffffff
};

struct MessageReader
{
    void* vtable;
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

    FORCEINLINE void Grab(bool immediate)
    {
        if (next == end)
        {
            available = 1;
            word = 0;
            ++next;
            if (immediate) overflow = true;
        }
        else if (next > end)
        {
            if (!overflow) overflow = true;
            word = 0;
        }
        else
            word = *next++;
    }

    FORCEINLINE u32 ReadBit()
    {
        u32 result = word & 1;
        if (--available == 0)
        {
            available = 32;
            Grab(false);
        }
        else
            word >>= 1;
        return result;
    }

    FORCEINLINE u32 Read(int bits)
    {
        if (available >= bits)
        {
            u32 result = word & g_BitMasks_141314490[bits];
            available -= bits;
            if (available)
                word >>= bits;
            else
            {
                available = 32;
                Grab(false);
            }
            return result;
        }
        else
        {
            u32 result = word;
            bits -= available;
            Grab(true);
            if (overflow)
                return 0;
            result |= (word & g_BitMasks_141314490[bits]) << available;
            available = 32 - bits;
            word >>= bits;
            return result;
        }
    }
};


extern "C" void Host_Error_14022FAB0(const char*, ...);
extern "C" void Error_140464C60(const char*, ...);
extern "C" void ReadBits_14047A470(MessageReader*, void*, int);
static DECOMP_NOINLINE bool ReadTableString(MessageReader* reader, char* output, int capacity, bool, int* length)
{
    bool truncated = false;
    int count = 0;
    while (char c = char(reader->Read(8)))
    {
        if (count < capacity - 1)
            output[count++] = c;
        else
            truncated = true;
    }
    output[count] = 0;
    if (length)
        *length = count;
    return !reader->overflow && !truncated;
}
extern "C" __declspec(dllexport) bool ReadTableStringWithLength(MessageReader* reader, char* output, int capacity, bool line, int* length)
{
    return ReadTableString(reader, output, capacity, line, length);
}
extern "C" byte g_MessageReaderTable_1413329A0[];
struct Entry;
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
extern "C" bool SetData_14025EE70(Entry*, int, int, const void*);
extern "C" void Changed_14025D1E0(Table*, int, Entry*);
extern "C" int AddString_14025CF30(Table*, bool, const char*, int, const void*);

// @decomp va=0x14025c8e0 symbol=ParseUpdate_14025C8E0 status=cleaned name=ParseUpdate subsys=engine_core
extern "C" void ParseUpdate_14025C8E0(Table* table, MessageReader* reader, int count)
{
    reader->vtable = g_MessageReaderTable_1413329A0;
    int index = -1;
    for (int i = 0; i < count; ++i)
    {
        ++index;
        if (!reader->ReadBit())
            index = reader->Read(table->bits);
        index = _mm_cvtsi128_si32(_mm_cvtsi32_si128(index));
        if (index < 0 || index >= table->limit)
            Host_Error_14022FAB0("Server sent bogus string index %i for table %s\n", index, table->name);
        char name[1024];
        ReadTableString(reader, name, sizeof(name), false, nullptr);
        byte storage[16384] = {};
        byte* data = nullptr;
        int length = 0;
        if (reader->ReadBit())
        {
            int bits;
            if (table->flags & 4)
            {
                length = table->size;
                bits = table->dataBits;
                storage[length - 1] = 0;
            }
            else
            {
                length = reader->Read(14);
                if (length > 16384)
                    Error_140464C60("CNetworkStringTableClient::ParseUpdate: message too large (%d bytes).", length);
                bits = length * 8;
            }
            ReadBits_14047A470(reader, storage, bits);
            data = storage;
        }
        if (index < table->server->Count())
        {
            Dictionary* dict = table->server;
            int n = index;
            if (table->client && index < -1)
            {
                dict = table->client;
                n = -index;
            }
            Entry* item = dict->Get(n);
            if (SetData_14025EE70(item, table->tick, length, data))
                Changed_14025D1E0(table, index, item);
            dict = table->server;
            n = index;
            if (table->client && index < -1)
            {
                dict = table->client;
                n = -index;
            }
            if (dict->IsValid(n))
                dict->Name(n);
        }
        else
            AddString_14025CF30(table, true, name, length, data);
    }
}
