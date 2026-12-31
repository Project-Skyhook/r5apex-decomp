// @decomp-flags /d2SSAOptimizer-
// @decomp va=0x140528a90 symbol=RemoveTickSignal_140528A90 status=cleaned subsys=vgui_and_input
#include "tier0/platform.h"

namespace
{
struct TickEntry
{
    u64 id;
};

struct Container
{
    u8 pad00[0x68];
    TickEntry** entries; // +0x68
    u8 pad70[0x80 - 0x70];
    s32 count;           // +0x80
};

extern "C" void operator_delete_sized(TickEntry*, size_t);
extern "C" void* CopyBytes_14119E100(void*, const void*, size_t);
} // namespace

extern "C" DECOMP_NOINLINE void RemoveTickSignal_140528A90(Container* self, u64 handle)
{
    const s32 count = self->count;
    s32 selected = 0;
    if (count > 0)
    {
        TickEntry** entries = self->entries;
        const s64 limit = count;
        s64 index = selected;
        do
        {
            TickEntry* item = entries[index];
            if (item->id == handle)
            {
                const s64 tail = count - selected - 1;
                s32 current = count;
                if (static_cast<s32>(tail) > 0)
                {
                    CopyBytes_14119E100(entries + selected, entries + (selected + 1), tail * sizeof(*entries));
                    current = self->count;
                }
                self->count = current - 1;
                operator_delete_sized(item, 0x50);
                return;
            }
            ++selected;
            ++index;
        } while (index < limit);
    }
}
