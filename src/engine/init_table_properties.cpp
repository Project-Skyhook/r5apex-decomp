// @decomp-ltcg
// @decomp-flags /d2SSAOptimizerCFG-
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Table;
struct Property
{
    int type;
    byte pad04[0x14];
    Property* element;
    byte pad20[8];
    int count;
    byte pad2C[0x1c];
    u32 bytes;
    u32 words;
    byte pad50[8];
    u32 flags;
    byte pad5C[0x14];
    Table* table;
    byte pad78[0x10];
};
static_assert(sizeof(Property) == 0x88, "property size");
struct Table
{
    Property* fields;
    int count;
    byte pad0C[0x500 - 12];
    byte flags;
};
}

// @decomp va=0x1402158c0 symbol=InitTableProperties_1402158C0 status=cleaned name=InitTableProperties subsys=engine_core
extern "C" DECOMP_NOINLINE void InitTableProperties_1402158C0(Table* table, bool computeSize)
{
    if (table->flags & 1)
        return;
    table->flags |= 1;
    for (int i = 0; i < table->count; ++i)
    {
        Property& field = table->fields[i];
        int type = field.type;
        Property* element = nullptr;
        if (type == 10)
        {
            InitTableProperties_1402158C0(field.table, computeSize);
            continue;
        }
        if (type == 5)
        {
            element = &table->fields[i - 1];
            element->flags |= 0x80;
            field.element = element;
        }
        if (computeSize && !((u8(field.flags >> 6)) & 1))
        {
            u32 size;
            if (type == 5)
                size = element->words * field.count + 3;
            else if (type == 4)
            {
                field.words = 129;
                continue;
            }
            else
                size = (field.bytes + 3) >> 2;
            field.words = size;
        }
    }
}
