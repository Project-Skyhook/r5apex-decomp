// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct BitWriter
{
    void* data;
    int bytes;
    int bits;
    int position;
    bool overflow;
};
struct NumberTable
{
    byte pad00[0x10];
    char* name;
    int capacity;
    byte pad1C[0xc];
    int count;
};
struct TableMessage
{
    byte pad00[0x20];
    char* name;
    int capacity;
    int count;
    bool fullUpdate;
    byte pad31[0x3];
    int start;
    int end;
    int type;
    byte pad40[0x48];
    BitWriter writer;
};
extern "C" int WriteNumberTableUpdates_14025B580(NumberTable*, void*, BitWriter*, int);
}

// @decomp va=0x14025b510 symbol=NetworkU64Table_WriteBaseline status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE bool NetworkU64Table_WriteBaseline(NumberTable* table, TableMessage* msg, void* data, int bytes)
{
    BitWriter* writer = &msg->writer;
    size_t n = size_t(bytes) & ~size_t(3);
    writer->data = data;

    writer->bytes = int(n);
    writer->position = 0;
    writer->overflow = false;
    writer->bits = int(n << 3);
    msg->type = 2;
    msg->name = table->name;
    msg->capacity = table->capacity;
    msg->count = table->count;
    msg->fullUpdate = true;
    msg->start = 0;
    msg->end = 0;
    return WriteNumberTableUpdates_14025B580(table, nullptr, writer, -1) == msg->count;
}
