// @decomp-flags /fp:precise
// Source Engine: Insertion-sort and comparator helpers for server target priority ranking.
#include "tier0/platform.h"
#include <algorithm>

namespace ServerPriority
{
struct Target
{
    byte pad[0x58];
    short index;
    int Index() const { return index != -1 ? index : 0; }
};
struct Candidate
{
    Target* target;
    int reserved;
    float priority;
    int pad;
    float weight;
    unsigned flags;
    byte data[8];
    float distance;
    float angle;
    int slot;
};
static_assert(sizeof(Candidate) == 48, "Candidate layout");

struct Order
{
    byte pad[0x23ca];
    bool preferFullWeight;

    bool operator()(const Candidate& a, const Candidate& b) const
    {
        if (a.priority <= 0.0f)
        {
            if (b.priority > 0.0f) return true;
        }
        else if (b.priority > 0.0f)
            return a.priority > b.priority;
        if (preferFullWeight)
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
        return a.target->Index() < b.target->Index();
    }
};
}
using namespace ServerPriority;
using PriorityPredicate = std::_Ref_fn<Order>;

// @decomp va=0x140fe8480 symbol=??$_Insertion_sort_unchecked@PEAUCandidate@ServerPriority@@U?$_Ref_fn@UOrder@ServerPriority@@@std@@@std@@YAXPEAUCandidate@ServerPriority@@0U?$_Ref_fn@UOrder@ServerPriority@@@0@@Z status=cleaned name=ServerPriority::InsertionSortCandidates subsys=weapons_and_combat
// @decomp va=0x140fb83d0 symbol=??$?RAEAUCandidate@ServerPriority@@AEAU01@@?$_Ref_fn@UOrder@ServerPriority@@@std@@QEAA_NAEAUCandidate@ServerPriority@@0@Z status=cleaned name=ServerPriority::CompareCandidates subsys=weapons_and_combat
template void std::_Sort_unchecked(Candidate*, Candidate*, ptrdiff_t, PriorityPredicate);
