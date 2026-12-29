// @decomp-ltcg
// @decomp-flags /fp:precise
// Source Engine: Explicit std::_Med3_unchecked instantiation for client target priority sorting.
#include "tier0/platform.h"
#include <algorithm>

namespace TargetMed3
{
struct ClientTarget
{
    uint8_t pad[0x38];
    int index;
    int Index() const { return index; }
};

struct ClientCandidate
{
    ClientTarget* target;
    int reserved;
    float priority;
    int pad;
    float weight;
    unsigned flags;
    uint8_t data[8];
    float distance;
    float angle;
    int slot;
};
static_assert(sizeof(ClientCandidate) == 48, "ClientCandidate layout");

struct ClientOrder
{
    uint8_t pad[0x245a];
    bool preferFullWeight;

    bool operator()(const ClientCandidate& a, const ClientCandidate& b) const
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
} // namespace TargetMed3

using ClientPred = std::_Ref_fn<TargetMed3::ClientOrder>;

// @decomp va=0x140a23250 symbol=??$_Med3_unchecked@PEAUClientCandidate@TargetMed3@@U?$_Ref_fn@UClientOrder@TargetMed3@@@std@@@std@@YAXPEAUClientCandidate@TargetMed3@@00U?$_Ref_fn@UClientOrder@TargetMed3@@@0@@Z status=cleaned name=ClientPriority_Med3Unchecked subsys=weapons_and_combat
template void std::_Med3_unchecked(TargetMed3::ClientCandidate*, TargetMed3::ClientCandidate*, TargetMed3::ClientCandidate*, ClientPred);
