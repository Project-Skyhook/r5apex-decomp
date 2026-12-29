// Server shuffle entities.
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <algorithm>
#include <random>

namespace
{
struct Entity;
using RandomRange = std::_Rng_from_urng<ptrdiff_t, std::mt19937>;
}

// @decomp va=0x140d27ca0 symbol=ShuffleEntities_140D27CA0 status=cleaned name=ShuffleEntities subsys=server_and_world
extern "C" DECOMP_NOINLINE void ShuffleEntities_140D27CA0(Entity** first, Entity** last, RandomRange& random)
{
    if (first == last)
        return;

    Entity** current = first;
    for (ptrdiff_t index = 1; ++current != last; ++index)
    {
        ptrdiff_t other = random(index + 1);
        if (other != index)
            std::iter_swap(current, first + other);
    }
}
