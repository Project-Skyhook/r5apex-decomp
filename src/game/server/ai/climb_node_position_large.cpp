// @decomp-flags /fp:precise
// Server AI climb node world position lookup helper.
#include "climb_node_position.h"

using namespace AIClimb;

// @decomp va=0x140f29860 symbol=AI_GetNodePosition_140F29860 status=cleaned name=AI_GetNodePosition subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Vector* AI_GetNodePosition_140F29860(Node* self, Vector* __restrict out, int hull)
{
    return AIClimb::GetNodePosition(self, out, hull);
}
