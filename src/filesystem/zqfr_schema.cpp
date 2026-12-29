// Persistence: advances a persistence schema iterator to the next field.
#include "tier0/platform.h"

namespace
{
struct Field
{
    byte pad[8];
    int type;
    int reserved;
    int offset;
    int pad2;
    long long count;
    int stride;
    int reserved2;
    u64 structure;
};
struct Definition
{
    byte pad[24];
    Field* fields;
    byte reserved[8];
    int count;
};
struct Frame
{
    int offset;
    int field;
    int item;
    Definition* definition;

    Frame() : offset(0), field(0), item(0), definition(nullptr) {}
};
struct Iterator
{
    byte* schema;
    byte pad[8];
    bool active;
    int current;
    int total;
    int depth;
    byte reserved[0x300];
    Frame stack[32];
};
}

// @decomp va=0x140361d50 symbol=AdvanceSchemaIterator status=cleaned name=AdvanceSchemaIterator subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void AdvanceSchemaIterator(Iterator* self)
{
    if (!self->active || ++self->current >= self->total)
        return;

    while (self->active)
    {
        auto& frame = self->stack[self->depth];
        long long count = frame.definition->fields[frame.field].count;
        if (count <= 0)
            count = *reinterpret_cast<long long*>(self->schema + 0x20740 - count * 40);
        if (++frame.item < int(count))
            break;
        frame.item = 0;
        if (++frame.field < frame.definition->count)
            break;
        if (self->active)
        {
            self->stack[self->depth] = {};
            --self->depth;
        }
    }
    while (self->active)
    {
        auto& frame = self->stack[self->depth];
        auto& field = frame.definition->fields[frame.field];
        if (field.type != 5)
            break;
        auto* nested = reinterpret_cast<Definition*>(self->schema) + 0xb71 + field.structure;
        int offset = frame.offset + field.offset + frame.item * field.stride;
        if (self->active)
        {
            ++self->depth;
            self->stack[self->depth].offset = offset;
            self->stack[self->depth].field = 0;
            self->stack[self->depth].item = 0;
            self->stack[self->depth].definition = nested;
        }
    }
}
