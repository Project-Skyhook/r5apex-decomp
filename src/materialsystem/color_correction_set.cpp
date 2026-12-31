#include "materialsystem/color_correction_lookup.h"
#include "tier0/pointer_bits.h"

using namespace ColorCorrection;

// @decomp va=0x1403a84e0 symbol=SetActiveLookup_1403A84E0 status=cleaned name=CColorCorrectionSystem::SetLookup subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void SetActiveLookup_1403A84E0(Correction* self, RGBX5551 color, const Color* value)
{
    const s64 count = self->count;
    s32 selected = 0;
    if (static_cast<s32>(count) <= 0)
        return;

    const s32 active = self->active;
    Lookup** entries = self->entries;
    auto** cursor = PointerOps::ThroughCarry(entries);
    s64 index = 0;
    do
    {
        if ((*cursor)->id == active)
            goto checkEntry;
        ++selected;
        ++index;
        ++cursor;
    } while (index < count);
    return;

checkEntry:
    if (!entries[selected] || _mm_cvtsi128_si32(_mm_cvtsi32_si128(static_cast<s32>(count))) <= 0)
        return;
    s32 destination = 0;
    s64 scan = 0;
    auto** position = entries;
    do
    {
        if ((*static_cast<Lookup* volatile*>(position))->id == active)
        {
            Lookup* lookup = entries[destination];
            if (lookup && lookup->colors)
            {
                const u32 offset = (color.b * 32 + color.g) * 32 + color.r;
                lookup->colors[offset] = *value;
            }
            return;
        }
        ++destination;
        ++scan;
        ++position;
    } while (scan < count);
}

extern "C" void* CopyBytes_14119E100(void*, const void*, size_t);

static FORCEINLINE Lookup* ActiveLookup(Correction* self)
{
    const s32 count = self->count;
    s32 selected = 0;
    if (count <= 0)
        return nullptr;

    const s32 active = self->active;
    Lookup** entries = self->entries;
    const s64 limit = count;
    auto** cursor = entries;
    s64 index = 0;
    do
    {
        if ((*cursor)->id == active)
            goto checkEntry;
        ++selected;
        ++index;
        ++cursor;
    } while (index < limit);
    return nullptr;

checkEntry:
    if (!entries[selected] || _mm_cvtsi128_si32(_mm_cvtsi32_si128(count)) <= 0)
        return nullptr;
    s32 destination = 0;
    s64 scan = 0;
    auto** position = entries;
    do
    {
        if ((*static_cast<Lookup* volatile*>(position))->id == active)
        {
            return entries[destination];
        }
        ++destination;
        ++scan;
        ++position;
    } while (scan < limit);
    return nullptr;
}

// @decomp va=0x1403a8830 symbol=CColorCorrectionSystem_CopyLookup status=cleaned name=CColorCorrectionSystem::CopyLookup subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CColorCorrectionSystem_CopyLookup(Correction* self, const void* colors)
{
    Lookup* lookup = ActiveLookup(self);
    if (lookup && lookup->colors)
        CopyBytes_14119E100(lookup->colors, colors, 0x18000);
}

// @decomp va=0x1403a85e0 symbol=UnlockActiveLookup_1403A85E0 status=cleaned name=CColorCorrectionSystem::UnlockLookup subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void UnlockActiveLookup_1403A85E0(Correction* self)
{
    Lookup* lookup = ActiveLookup(self);
    if (lookup)
    {
        lookup->locked = 0;
        Texture* texture = lookup->texture;
        texture->methods->unlock(texture, 0, 0, 0);
        _ReadBarrier();
    }
}
