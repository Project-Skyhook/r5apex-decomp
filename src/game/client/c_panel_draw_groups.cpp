#include "tier0/platform.h"
#include <cstring>

namespace
{
struct Panel
{
    u8 data[4];
    union
    {
        u32 sortKey;
        struct
        {
            u16 priority;
            u8 group;
            u8 flags;
        };
    };
    u8 reserved[32];
};

struct DrawGroups
{
    Panel panels[4096];
    u8 reserved[0x2ECE0 - 4096 * sizeof(Panel)];
    u16 offsets[9];
    u16 order[4096];
};
extern "C" DrawGroups g_DrawGroups_1646E4680;
}

// @decomp va=0x14071c580 symbol=RemovePanel_14071C580 status=cleaned name=RemovePanel subsys=client_entities
extern "C" void RemovePanel_14071C580(unsigned index)
{
    auto& groups = g_DrawGroups_1646E4680;
    const u8 group = groups.panels[index].group;
    const u32 end = groups.offsets[group + 1];
    // Rotate the panel to the end of its group, then close the gap.
    u32 pos = end - 1;
    u16 current = groups.order[pos];
    groups.order[pos] = u16(index);
    while (current != index)
    {
        const u32 previous = current;
        current = groups.order[--pos];
        groups.order[pos] = static_cast<u16>(previous);
    }

    std::memmove(&groups.order[end] - 1, &groups.order[end], (groups.offsets[8] - end) * sizeof(u16));
    for (u32 i = group + 1; i <= 8; ++i)
        --groups.offsets[i];
}

// @decomp va=0x14071c470 symbol=InsertPanel_14071C470 status=cleaned name=InsertPanel subsys=client_entities
extern "C" void InsertPanel_14071C470(unsigned index)
{
    auto& groups = g_DrawGroups_1646E4680;
    const Panel& panel = groups.panels[index];
    const u8 group = panel.group;
    const u32 start = groups.offsets[group];
    u32 end = groups.offsets[group + 1];
    u16* write = &groups.order[end];
    std::memmove(&groups.order[end] + 1, &groups.order[end], (groups.offsets[8] - end) * sizeof(u16));
    for (u32 i = group + 1; i <= 8; ++i)
        ++groups.offsets[i];

    const u32 key = panel.sortKey;
    while (end > start)
    {
        const u16 previous = groups.order[end - 1];
        if (groups.panels[previous].sortKey <= key)
            break;
        *write = static_cast<u16>(previous);
        --write;
        --end;
    }
    groups.order[end] = u16(index);
}
