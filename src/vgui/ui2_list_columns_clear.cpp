// Source Engine vgui: ClearColumns implementation.
#include "tier1/utl_buffer_purge.h"

namespace
{
struct Column
{
    byte reserved[0x10];
    BufferCleanup::Buffer items;
    int count;
    byte tail[12];
};

struct Columns
{
    BufferCleanup::Buffer storage;
    int count;
};
}

// @decomp va=0x1404ec190 symbol=ClearColumns_1404EC190 status=cleaned name=ClearColumns subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ClearColumns_1404EC190(Columns* columns)
{
    for (int index = columns->count - 1; index >= 0; --index)
    {
        Column& column = static_cast<Column*>(columns->storage.data)[index];
        column.count = 0;
        BufferCleanup::Purge(column.items);
        BufferCleanup::Purge(column.items);
    }
    columns->count = 0;
}
