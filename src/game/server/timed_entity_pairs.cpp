#include "tier0/pointer_bits.h"
#include "game/server/entity_handle_cast.h"

namespace
{
struct Entity;
struct TimedPair
{
    u32 first;
    u32 second;
    float start;
    float end;
};
extern "C" TimedPair g_TimedPairs_1660AA590[];
extern "C" s64 g_TimedPairCount_1660AA690;
}

// @decomp va=0x141045710 symbol=FindTimedPair_141045710 status=cleaned name=FindTimedPair subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 FindTimedPair_141045710(const Entity* first, const Entity* second)
{
    first = PointerOps::ThroughSimd(first);
    const s64 count = g_TimedPairCount_1660AA690;
    s32 index = 0;
    if (count > 0)
    {
        const TimedPair* cursor = g_TimedPairs_1660AA590;
        do
        {
            const Entity* entry = ServerHandles::ResolveByIndex<Entity>(cursor->first);
            if (entry && entry == first && ServerHandles::ResolveEntity<Entity>(cursor->second) == second)
                return index;
            ++index;
            ++cursor;
        } while (static_cast<s64>(index) < count);
        return -1;
    }
    return -1;
}
