// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct EntSlot
{
    u8* ent;
    u32 serial;
    u8 pad0C[0x14];
};
struct FieldDesc_88a
{
    u8 pad00[0x0C];
    s32 type;
    s32 idx;
};
extern "C" EntSlot g_EntSlots_141F33F58[];
static __forceinline u8* ResolveH(const u32& h)
{
    if (h != static_cast<u32>(-1))
    {
        EntSlot* slot = &g_EntSlots_141F33F58[h & 0xFFFFu];
        if (slot->serial == (h >> 16))
            return slot->ent;
    }
    return nullptr;
}
} // namespace

// @decomp va=0x14088a0f0 size=192 status=cleaned symbol=CompareFieldValue_88a0f0 name=CompareFieldValue subsys=client_entities
extern "C" DECOMP_NOINLINE bool CompareFieldValue_88a0f0(void* /*unused*/, u8* base, const FieldDesc_88a* desc, const void* val)
{
    switch (desc->type)
    {
    case 0:
        return *static_cast<const u8*>(val) == base[desc->idx + 0x28];
    case 1:
    case 2:
        return *static_cast<const u16*>(val) == reinterpret_cast<const u16*>(base + 0x38)[desc->idx];
    case 3:
        return *static_cast<const volatile u32*>(val) == reinterpret_cast<const u32*>(base + 0x78)[desc->idx];
    case 6:
    {
        f32 v = *static_cast<const f32*>(val);
        return v == reinterpret_cast<const f32*>(base + 0xA8)[desc->idx];
    }
    case 7:
    {
        u8* ent = ResolveH(*static_cast<const u32*>(val));
        return ent == nullptr;
    }
    default:
        return false;
    }
}
