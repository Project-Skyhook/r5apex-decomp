// Particles: std:: algorithm median-guess partition instantiation for particle points by X descending.
// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <algorithm>
#include <intrin.h>

struct ParticlePoint
{
    float x, y, z;
};
struct GreaterX
{
    bool operator()(const ParticlePoint& a, const ParticlePoint& b) const { return a.x > b.x; }
};

namespace ParticlePoints
{
using Item = ParticlePoint;
using Compare = GreaterX;

static __declspec(noinline) void Median(Item* first, Item* mid, Item* last, Compare less)
{
    if (less(*mid, *first))
        std::iter_swap(mid, first);
    if (less(*last, *mid))
    {
        std::iter_swap(last, mid);
        if (less(*mid, *first))
            std::iter_swap(mid, first);
    }
}
}

namespace std
{
template<> __forceinline void _Guess_median_unchecked(ParticlePoints::Item* first, ParticlePoints::Item* mid,
                                                    ParticlePoints::Item* last, ParticlePoints::Compare less)
{
    auto count = last - first;
    if (_mm_cvtsi128_si64(_mm_cvtsi64_si128(count)) > 40)
    {
        auto step = (count + 1) >> 3;
        auto twice = step << 1;
        ParticlePoints::Median(first, first + step, first + twice, less);
        ParticlePoints::Median(mid - step, mid, mid + step, less);
        auto pivot = last - step;
        auto tail = last - twice;
        ParticlePoints::Median(tail, pivot, last, less);
        ParticlePoints::Median(first + step, mid, pivot, less);
    }
    else
        ParticlePoints::Median(first, mid, last, less);
}
}

// @decomp va=0x140f40810 symbol=??$_Partition_by_median_guess_unchecked@PEAUParticlePoint@@UGreaterX@@@std@@YA?AU?$pair@PEAUParticlePoint@@PEAU1@@0@PEAUParticlePoint@@0UGreaterX@@@Z status=cleaned name=PartitionPoints subsys=particles
auto g_KeepPartitionPoints = &std::_Partition_by_median_guess_unchecked<ParticlePoint*, GreaterX>;
