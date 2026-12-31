// @decomp-flags /d2SSAOptimizer-
#include "materialsystem/color_correction_lookup.h"
#include "tier0/pointer_bits.h"

using namespace ColorCorrection;

extern "C" void DestroyColorLookup_1403A82D0(Lookup*);
extern "C" void* CopyBytes_14119E100(void*, const void*, size_t);

// @decomp va=0x1403a8dc0 symbol=RemoveColorLookup_1403A8DC0 status=cleaned name=RemoveColorLookup subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool RemoveColorLookup_1403A8DC0(Correction* self, s32 handle)
{
    const s32 count = self->count;
    s32 selected = 0;
    if (count > 0)
    {
        Lookup** entries = self->entries;
        const s64 limit = count;
        s64 index = selected;
        do
        {
            Lookup* item = entries[index];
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
                DestroyColorLookup_1403A82D0(item);
                return true;
            }
            ++selected;
            ++index;
        } while (index < limit);
    }
    return false;
}
