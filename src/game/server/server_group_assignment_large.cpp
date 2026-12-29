// @decomp-flags /volatile:iso
// Server group assignment and record copy helper.
#include "game/shared/record_copy.h"
using namespace RecordCopy;

struct ServerGroup
{
    struct Item { u32 fields[5]; };
    Item items[10];
    s64 count;
    volatile u32 values[4];
};

// @decomp va=0x140e220d0 symbol=AssignServerGroups_140E220D0 status=cleaned name=AssignServerGroups subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* AssignServerGroups_140E220D0(u8* dst, const u8* src)
{
    for (int i = 0; i < 30; ++i)
    {
        ServerGroup& out = reinterpret_cast<ServerGroup*>(dst)[i];
        const ServerGroup& in = reinterpret_cast<const ServerGroup*>(src)[i];
        if (&in != &out)
        {
            s64 count = in.count;
            out.count = 0;
            if (count)
                out.count = count;
            ServerGroup::Item* target = out.items;
            const ServerGroup::Item* first = in.items;
            for (s64 j = 0; j < count; ++j)
                *target++ = *first++;
        }
        out.values[0] = in.values[0];
        out.values[1] = in.values[1];
        out.values[2] = in.values[2];
        out.values[3] = in.values[3];
    }
    Copy<u32, 2>(dst, src, 0x1a40);
    Copy<u8, 56>(dst, src, 0x1a48);
    return dst;
}
