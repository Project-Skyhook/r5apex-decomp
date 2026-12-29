// @decomp-ltcg
// @decomp-flags /fp:precise
// Explicit std::_Med3_unchecked instantiation for server target priority sorting.

#include <stddef.h>
#include <stdint.h>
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

using PriorityPred_w3e = std::_Ref_fn<ServerPriority_w3e::Order>;

// @decomp va=0x140fe94b0 size=240 status=cleaned symbol=??$_Med3_unchecked@PEAUCandidate@ServerPriority_w3e@@U?$_Ref_fn@UOrder@ServerPriority_w3e@@@std@@@std@@YAXPEAUCandidate@ServerPriority_w3e@@00U?$_Ref_fn@UOrder@ServerPriority_w3e@@@0@@Z
template void std::_Med3_unchecked(
    ServerPriority_w3e::Candidate*,
    ServerPriority_w3e::Candidate*,
    ServerPriority_w3e::Candidate*,
    PriorityPred_w3e);
