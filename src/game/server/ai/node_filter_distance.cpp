#include <xmmintrin.h>
// @decomp-ltcg
// @decomp-flags /fp:precise
#include "game/server/ai/climb_node_position.h"

using namespace AIClimb;

extern "C"
{
static DECOMP_NOINLINE Vector* AI_GetNodePosition_140F29860(Node* self, Vector* __restrict out, int hull)
{
    return AIClimb::GetNodePosition(self, out, hull);
}
}

namespace
{
struct Owner
{
    byte reserved[0x15f4];
    int hull;
};
struct NodeFilter
{
    void* methods;
    Owner* owner;
    Vector origin;
};
}

// @decomp va=0x140f1ae10 symbol=CNodeFilter_vfunc_1 status=cleaned name=CNodeFilter::DistanceSquared subsys=ai_and_nav
extern "C" DECOMP_NOINLINE float CNodeFilter_vfunc_1(NodeFilter* self, Node* node)
{
    auto* owner = self->owner;
    float x, y, z;
    if (owner)
    {
        Vector origin;
        const Vector* position = AI_GetNodePosition_140F29860(node, &origin, owner->hull);
        x = _mm_cvtss_f32(_mm_move_ss(_mm_setzero_ps(), _mm_load_ss(&self->origin.x))) - position->x;
        y = self->origin.y - position->y;
        z = self->origin.z - position->z;
    }
    else
    {
        const Vector* position = &node->position;
        x = _mm_cvtss_f32(_mm_move_ss(_mm_setzero_ps(), _mm_load_ss(&self->origin.x))) - position->x;
        y = self->origin.y - position->y;
        z = self->origin.z - position->z;
    }
    float horizontal = y * y;
    horizontal += x * x;
    return horizontal + z * z;
}
