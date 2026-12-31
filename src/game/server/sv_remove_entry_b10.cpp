#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"
// @decomp-flags /d2SSAOptimizer-
// @decomp va=0x140e138d0 symbol=RemoveEntryB10_140E138D0 status=cleaned subsys=server_and_world
#include "tier0/platform.h"

namespace
{
struct Owner
{
    u8 pad00[0xb10];
    void** entries;
    u8 padB18[0xb28 - 0xb18];
    s32 count;
};

extern "C" void* CopyBytes_14119E100(void*, const void*, size_t);
} // namespace

extern "C" DECOMP_NOINLINE void RemoveEntryB10_140E138D0(Owner* self, void* key)
{
    const s32 count = self->count;
    s32 selected = 0;
    if (count > 0)
    {
        void** entries = self->entries;
        const s64 limit = count;
        s64 index = selected;
        do
        {
            if (entries[index] == key)
            {
                const s64 tail = IndexOps::ThroughCarry(count - selected - 1);
                s32 current = count;
                if (static_cast<s32>(tail) > 0)
                {
                    CopyBytes_14119E100(entries + selected, PointerOps::ThroughCarry(entries + (selected + 1)), tail * sizeof(*entries));
                    current = self->count;
                }
                self->count = current - 1;
                return;
            }
            ++selected;
            ++index;
        } while (index < limit);
    }
}
