#include "tier0/pointer_bits.h"
#include <intrin.h>
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <algorithm>

namespace ServerPriority_w3e {

struct Target {
    unsigned char pad[0x58];
    short index;
    int Index() const { return index != -1 ? index : 0; }
};

struct Candidate {
    Target* target;
    int reserved;
    float priority;
    int pad;
    float weight;
    unsigned flags;
    unsigned char data[8];
    float distance;
    float angle;
    int slot;
};
static_assert(sizeof(Candidate) == 48, "Candidate layout");

struct Order {
    unsigned char pad[0x23ca];
    bool preferFullWeight;

    bool operator()(const Candidate& a, const Candidate& b) const {
        if (a.priority <= 0.0f) {
            if (b.priority > 0.0f) return true;
        } else if (b.priority > 0.0f) {
            return a.priority > b.priority;
        }
        if (preferFullWeight) {
            if (a.weight == 1.0f) {
                if (b.weight != 1.0f) return true;
            } else if (b.weight == 1.0f) {
                return false;
            }
        }
        if (a.flags & 0x8000) {
            if (!(b.flags & 0x8000)) return true;
        } else if (b.flags & 0x8000) {
            return false;
        }
        if (a.angle != b.angle) {
            return a.angle < b.angle;
        }
        if (a.distance != b.distance) {
            return a.distance < b.distance;
        }
        return a.target->Index() < b.target->Index();
    }
};

} // namespace ServerPriority_w3e

using namespace ServerPriority_w3e;
using Predicate = std::_Ref_fn<Order>;
using Range = std::pair<Candidate*, Candidate*>;

extern template void std::_Med3_unchecked(Candidate*, Candidate*, Candidate*, Predicate);

// Preserve the target priority ordering used by the median picker. Stage
// the two entity indices together for the final tie break.
static inline bool Before(const Order& order, const Candidate& a, const Candidate& b)
{
    if (a.priority <= 0.0f)
    {
        if (b.priority > 0.0f) return true;
    }
    else if (b.priority > 0.0f)
        return a.priority > b.priority;
    if (order.preferFullWeight)
    {
        if (a.weight == 1.0f)
        {
            if (b.weight != 1.0f) return true;
        }
        else if (b.weight == 1.0f)
            return false;
    }
    if (a.flags & 0x8000)
    {
        if (!(b.flags & 0x8000)) return true;
    }
    else if (b.flags & 0x8000)
        return false;
    if (a.angle != b.angle)
        return a.angle < b.angle;
    if (a.distance != b.distance)
        return a.distance < b.distance;
    short first = a.target->index;
    short second = b.target->index;
    int left = first != -1 ? first : 0;
    int right = second != -1 ? second : 0;
    return left < right;
}

// The backward scan compares the pivot to the previous candidate.
static inline bool PivotBeforeNeighbor(const Order& order, const Candidate& a, const Candidate& b)
{
    if (a.priority <= 0.0f)
    {
        if (b.priority > 0.0f) return true;
    }
    else if (b.priority > 0.0f)
        return a.priority > b.priority;
    if (order.preferFullWeight)
    {
        if (a.weight == 1.0f)
        {
            if (b.weight != 1.0f) return true;
        }
        else if (b.weight == 1.0f)
            return false;
    }
    if (a.flags & 0x8000)
    {
        if (!(b.flags & 0x8000)) return true;
    }
    else if (b.flags & 0x8000)
        return false;
    if (a.angle != b.angle)
        return a.angle < b.angle;
    if (a.distance != b.distance)
        return a.distance < b.distance;
    s16 first = PointerOps::ThroughCarry(a.target)->index;
    s16 second = PointerOps::ThroughSimd(b.target)->index;
    int left = static_cast<int>(first != -1 ? first : 0);
    int right = static_cast<int>(second != -1 ? second : 0);
    return left < right;
}

// Partition a nonempty range of scored targets around a sampled pivot.
// Returns the half-open range of candidates tied with the median.
// @decomp va=0x140fe75c0 symbol=?PartitionWeaponTargets_140FE75C0@@YA?AU?$pair@PEAUCandidate@ServerPriority_w3e@@PEAU12@@std@@PEAUCandidate@ServerPriority_w3e@@0U?$_Ref_fn@UOrder@ServerPriority_w3e@@@2@@Z status=cleaned name=ServerPriority_w3e::Partition subsys=weapons_and_combat
DECOMP_NOINLINE Range PartitionWeaponTargets_140FE75C0(Candidate* first, Candidate* last, Predicate pred)
{
    Candidate* mid = first + ((last - first) >> 1);
    std::_Guess_median_unchecked(first, mid, last - 1, pred);
    Candidate* equalFirst = mid;
    Candidate* equalLast = equalFirst + 1;

    while (first < equalFirst
        && !Before(pred._Fn, *(equalFirst - 1), *equalFirst)
        && !PivotBeforeNeighbor(pred._Fn, *equalFirst, *(equalFirst - 1)))
    {
        --equalFirst;
    }

    while (equalLast < last
        && !Before(pred._Fn, *equalLast, *equalFirst)
        && !Before(pred._Fn, *equalFirst, *equalLast))
    {
        ++equalLast;
    }

    Candidate* scanFirst = equalLast;
    Candidate* scanLast = equalFirst;

    for (;;)
    {
        for (; scanFirst < last; ++scanFirst)
        {
            if (Before(pred._Fn, *equalFirst, *scanFirst))
            {
                // This entry belongs after the pivot.
            }
            else if (Before(pred._Fn, *scanFirst, *equalFirst))
            {
                break;
            }
            else if (equalLast != scanFirst)
            {
                std::iter_swap(equalLast, scanFirst);
                ++equalLast;
            }
            else
            {
                ++equalLast;
            }
        }

        for (; first < scanLast; --scanLast)
        {
            if (Before(pred._Fn, *(scanLast - 1), *equalFirst))
            {
                // This entry belongs before the pivot.
            }
            else if (Before(pred._Fn, *equalFirst, *(scanLast - 1)))
            {
                break;
            }
            else if (--equalFirst != scanLast - 1)
            {
                std::iter_swap(equalFirst, scanLast - 1);
            }
        }

        if (scanLast == first && scanFirst == last)
        {
            return Range(equalFirst, equalLast);
        }

        if (scanLast == first)
        {
            if (equalLast != scanFirst)
            {
                std::iter_swap(equalFirst, equalLast);
            }

            ++equalLast;
            std::iter_swap(equalFirst, scanFirst);
            ++equalFirst;
            ++scanFirst;
        }
        else if (scanFirst == last)
        {
            if (--scanLast != --equalFirst)
            {
                std::iter_swap(scanLast, equalFirst);
            }

            std::iter_swap(equalFirst, --equalLast);
        }
        else
        {
            std::iter_swap(scanFirst, --scanLast);
            ++scanFirst;
        }
    }
}
