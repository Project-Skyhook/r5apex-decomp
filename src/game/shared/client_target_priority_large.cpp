// @decomp-flags /fp:precise
// Explicit std::_Sort_unchecked instantiation for client target priority candidates.
#include "tier0/platform.h"
#include <algorithm>

namespace ClientPriority
{
struct Target
{
    byte pad[0x38];
    int index;
    int Index() const { return index; }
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
    byte pad[0x245a];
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
using namespace ClientPriority;
using PriorityPredicate = std::_Ref_fn<Order>;

// @decomp va=0x140a21410 symbol=??$_Partition_by_median_guess_unchecked@PEAUCandidate@ClientPriority@@U?$_Ref_fn@UOrder@ClientPriority@@@std@@@std@@YA?AU?$pair@PEAUCandidate@ClientPriority@@PEAU12@@0@PEAUCandidate@ClientPriority@@0U?$_Ref_fn@UOrder@ClientPriority@@@0@@Z status=cleaned name=ClientPriority_PartitionByMedianGuess subsys=weapons_and_combat
// @decomp va=0x140a21dc0 symbol=??$_Make_heap_unchecked@PEAUCandidate@ClientPriority@@U?$_Ref_fn@UOrder@ClientPriority@@@std@@@std@@YAXPEAUCandidate@ClientPriority@@0U?$_Ref_fn@UOrder@ClientPriority@@@0@@Z status=cleaned name=ClientPriority_MakeHeap subsys=weapons_and_combat
// @decomp va=0x140a22180 symbol=??$_Insertion_sort_unchecked@PEAUCandidate@ClientPriority@@U?$_Ref_fn@UOrder@ClientPriority@@@std@@@std@@YAXPEAUCandidate@ClientPriority@@0U?$_Ref_fn@UOrder@ClientPriority@@@0@@Z status=cleaned name=ClientPriority_InsertionSort subsys=weapons_and_combat
// @decomp va=0x1409f54f0 symbol=??$?RAEAUCandidate@ClientPriority@@AEAU01@@?$_Ref_fn@UOrder@ClientPriority@@@std@@QEAA_NAEAUCandidate@ClientPriority@@0@Z status=cleaned name=ClientPriority_RefFnOrder subsys=weapons_and_combat
// @decomp va=0x140a22960 symbol=??$_Pop_heap_hole_by_index@PEAUCandidate@ClientPriority@@U12@U?$_Ref_fn@UOrder@ClientPriority@@@std@@@std@@YAXPEAUCandidate@ClientPriority@@_J1$$QEAU12@U?$_Ref_fn@UOrder@ClientPriority@@@0@@Z status=cleaned name=ClientPriority_PopHeapHoleByIndex subsys=weapons_and_combat
template void std::_Sort_unchecked(Candidate*, Candidate*, ptrdiff_t, PriorityPredicate);
