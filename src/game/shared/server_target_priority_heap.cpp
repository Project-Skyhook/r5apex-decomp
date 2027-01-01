#include <intrin.h>
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <cstddef>

namespace ServerPriorityHeap
{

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
static_assert(offsetof(Target, index) == 0x58, "Target index offset");
static_assert(offsetof(Candidate, angle) == 0x28, "Candidate angle offset");
static_assert(sizeof(Candidate) == 48, "Candidate layout");

struct Order {
    unsigned char pad[0x23ca];
    bool preferFullWeight;

    template<bool CompareSaved>
    FORCEINLINE bool Prior(const Candidate& a, const Candidate& b) const {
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
        if (CompareSaved)
        {
            const short saved = b.target->index;
            const short parent = a.target->index;
            const int left = parent != -1 ? parent : 0;
            const int right = saved != -1 ? saved : 0;
            return left < right;
        }

        const int left = a.target->Index();
        _ReadBarrier();
        const int right = b.target->Index();
        return left < right;
    }
};
static_assert(offsetof(Order, preferFullWeight) == 0x23ca, "Priority option offset");

struct Predicate
{
    Order& order;
};
static_assert(sizeof(Predicate) == sizeof(void*), "Priority reference size");

// @decomp va=0x140fe8050 symbol=ServerPriority_Heap_140FE8050 status=cleaned name=ServerPriority_MakeHeap subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ServerPriority_Heap_140FE8050(Candidate* first, Candidate* last, Predicate before)
{
    // The candidate range holds live targets for the final index tie-break.
    const ptrdiff_t count = last - first;
    for (ptrdiff_t top = count >> 1; top > 0; )
    {
        --top;
        Candidate saved = first[top];
        ptrdiff_t hole = top;
        ptrdiff_t child = hole;
        const ptrdiff_t limit = (count - 1) >> 1;

        // Move the larger child into the hole until only a leaf remains.
        while (child < limit)
        {
            child = 2 * child + 2;
            if (before.order.Prior<false>(first[child], first[child - 1]))
                --child;
            first[hole] = first[child];
            hole = child;
        }
        if (child == limit && count % 2 == 0)
        {
            first[hole] = first[count - 1];
            hole = count - 1;
        }

        // Walk back up to insert the saved candidate within this subtree.
        for (ptrdiff_t parent = (hole - 1) >> 1;
             top < hole && before.order.Prior<true>(first[parent], saved);
             parent = (hole - 1) >> 1)
        {
            first[hole] = first[parent];
            hole = parent;
        }
        first[hole] = saved;
    }
}
}
