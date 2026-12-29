// Source Engine: Serializes a CreateStringTable network message payload.
#include "tier0/platform.h"

struct StringTableWriter
{
    void* data;
    int bytes, bits, cursor;
    bool overflow;
};

struct CreateStringTable
{
    char pad[0x20];
    const char* name;
    int limit, count;
    bool fixed;
    int dataSize, dataBits, flags;
    char reserved[0x48];
    StringTableWriter stream;
};

struct StringTableSource
{
    char pad[0x10];
    const char* name;
    int limit;
    char reserved[0xc];
    unsigned char options;
    int flags, dataSize, dataBits;
    char padding[0x10];
    struct Dictionary
    {
        struct Methods
        {
            void* unused;
            int (*count)(Dictionary*);
        }* methods;
    }* dict;
};

extern "C" int WriteUpdates_14025C5B0(StringTableSource*, void*, StringTableWriter*, int);

// @decomp va=0x14025e040 symbol=NetworkStringTable_WriteCreate_14025E040 status=cleaned name=CNetworkStringTable::vfunc_21 subsys=engine_core
extern "C" DECOMP_NOINLINE bool NetworkStringTable_WriteCreate_14025E040(StringTableSource* table, CreateStringTable* msg, void* buffer, int size)
{
    StringTableWriter& out = msg->stream;
    out.data = buffer;
    __int64 bytes = static_cast<__int64>(size) & ~3LL;
    out.bytes = int(bytes);
    out.bits = int(bytes << 3);
    out.cursor = 0;
    out.overflow = false;

    msg->flags = table->flags;
    msg->name = table->name;
    msg->limit = table->limit;
    msg->count = table->dict->methods->count(table->dict);
    msg->fixed = (table->options & 4) != 0;
    msg->dataSize = table->dataSize;
    msg->dataBits = table->dataBits;
    return WriteUpdates_14025C5B0(table, nullptr, &out, -1) == msg->count;
}
