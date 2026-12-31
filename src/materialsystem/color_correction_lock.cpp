#include "materialsystem/color_correction_lookup.h"
#include "tier0/index_bits.h"

using namespace ColorCorrection;

namespace
{
FORCEINLINE Lookup* FindLookup(Correction* self, s32 handle, bool readActive = false)
{
    s32 selected = 0;
    if (self->count <= 0)
        return nullptr;

    Lookup** cursor = self->entries;
    if (readActive)
        handle = self->active;
    const s64 count = self->count;
    s64 index = 0;
    do
    {
        if ((*cursor)->id == handle)
            return self->entries[selected];
        ++selected;
        ++index;
        ++cursor;
    } while (index < count);
    return nullptr;
}
}

extern "C" int AddLookup_1403A8AC0(Correction*, const char*);

// @decomp va=0x1403a8420 symbol=LockLookup_1403A8420 status=cleaned name=CColorCorrectionSystem::LockLookup subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void LockLookup_1403A8420(Correction* self)
{
    if (!FindLookup(self, 0, true))
        AddLookup_1403A8AC0(self, "unnamed");
    Lookup* lookup = FindLookup(self, IndexOps::ThroughSimd(self->active));
    if (lookup)
        lookup->locked = true;
}
