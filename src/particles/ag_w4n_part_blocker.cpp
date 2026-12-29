// Source Engine particles: CEntityBlocker collision predicate.
#include "tier0/platform.h"

namespace AgW4nPartBlocker
{
struct Entry { byte* entity; u32 serial; byte reserved[0x24]; };
static_assert(sizeof(Entry) == 0x30, "Entry size");
extern "C" Entry g_Entities_14241F1A8[];

static FORCEINLINE byte* Resolve(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    Entry* entry = &g_Entities_14241F1A8[u16(handle)];
    if (entry->serial == (handle >> 16))
        return entry->entity;
    return nullptr;
}
} // namespace AgW4nPartBlocker

using namespace AgW4nPartBlocker;

// @decomp va=0x140b86c90 size=183 status=cleaned symbol=CEntityBlocker_ShouldCollide_140B86C90 name=CEntityBlocker::vfunc_18 subsys=particles
extern "C" DECOMP_NOINLINE bool CEntityBlocker_ShouldCollide_140B86C90(byte* entity, byte* other, int group, int mask)
{
    using Query = bool (*)(byte*);
    if ((other && ((*reinterpret_cast<Query**>(other))[0x368 / 8](other)
        || Resolve(*reinterpret_cast<u32*>(entity + 0x3a0)) == other))
        || ((mask & 0xeb0000) && !(*reinterpret_cast<int*>(entity + 0x3a8) & mask)))
        return false;
    if (*reinterpret_cast<int*>(entity + 0x3a4) == 1 && !(mask & 0x4000000))
        return false;
    if (other && !(*reinterpret_cast<volatile u64*>(other + 0xae8) & *reinterpret_cast<u64*>(entity + 0xae8)))
        return false;
    return true;
}
