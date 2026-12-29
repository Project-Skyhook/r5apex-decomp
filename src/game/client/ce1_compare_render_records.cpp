#include "tier0/platform.h"

// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast

namespace
{
struct RenderRecord
{
    byte reserved[0x1c];
    float depth;
    bool priority;
};
}

// @decomp va=0x1405ca730 symbol=CompareRenderRecords_1405CA730 status=matched name=sub_1405ca730 subsys=client_entities
extern "C" DECOMP_NOINLINE int CompareRenderRecords_1405CA730(const RenderRecord* const* lhs, const RenderRecord* const* rhs)
{
    const RenderRecord* left = *lhs;
    const RenderRecord* right = *rhs;
    if (left->priority != right->priority)
        return left->priority ? -1 : 1;

    if (left->depth < right->depth)
        return -1;
    return left->depth > right->depth;
}
