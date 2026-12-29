// @decomp-ltcg
// @decomp-flags /fp:precise
// Source Engine game/shared: ClientPriority::SortCandidates implementation.
#include "tier0/platform.h"
#include <algorithm>

extern "C" __declspec(selectany) int _fltused = 0x9875;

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
struct SortOrder : Order {};
}

using namespace ClientPriority;
using SortPredicate = std::_Ref_fn<SortOrder>;

// @decomp va=0x140a1de90 symbol=??$_Sort_unchecked@PEAUCandidate@ClientPriority@@U?$_Ref_fn@USortOrder@ClientPriority@@@std@@@std@@YAXPEAUCandidate@ClientPriority@@0_JU?$_Ref_fn@USortOrder@ClientPriority@@@0@@Z status=cleaned name=ClientPriority::SortCandidates subsys=weapons_and_combat
template void std::_Sort_unchecked(Candidate*, Candidate*, ptrdiff_t, SortPredicate);
