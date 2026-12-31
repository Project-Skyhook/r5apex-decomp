#include "tier0/pointer_bits.h"
// @decomp-ltcg
#include "game/server/ai/climb_node_position.h"

namespace
{
using namespace AIClimb;

struct Owner { byte reserved[0x15f4]; int hull; };
struct Network { byte reserved[0x1068]; int count; byte padding[4]; Node** nodes; };
struct Navigator
{
    byte prefix[8];
    Owner* owner;
    byte padding[0x18];
    void* movement;
    byte reserved[8];
    Network* network;
};
struct HullHeight { float step; byte reserved[60]; };
extern "C" Node g_defaultNode_1427C0300;
extern "C" HullHeight g_hullHeight_1427C2884[];
extern "C" bool IsNavigationPositionPassable_140F0AFB0(void*, const Vector&, int);
extern "C" bool CanStandAtPosition_140F16FB0(Navigator*, const Vector&, int);

static DECOMP_NOINLINE Vector* AI_GetNodePosition_140F29860(Node* node, Vector* position, int hull)
{
    return GetNodePosition(node, position, hull);
}
}

// @decomp va=0x140f16eb0 symbol=CanStandAtNode_140F16EB0 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CanStandAtNode_140F16EB0(Navigator* navigator, int index, int flags)
{
    auto* network = navigator->network;
    if (!network)
        return false;
    Node* node;
    if (index >= 0 && index < network->count)
        node = network->nodes[index];
    else if (network->count == 0)
        node = &g_defaultNode_1427C0300;
    else
        node = network->nodes[0];

    // The position starts 16 bytes into the aligned scratch allocation.
    struct alignas(16) PositionScratch
    {
        byte reserved[16];
        Vector position;
    } scratch;
    Vector& position = scratch.position;
    AI_GetNodePosition_140F29860(node, &position, navigator->owner->hull);
    if (node->type == 4 && (node->flags & 0x1d) &&
        !IsNavigationPositionPassable_140F0AFB0(navigator->movement, position, flags))
        return false;
    if (!CanStandAtPosition_140F16FB0(navigator, position, flags))
    {
        position.z += g_hullHeight_1427C2884[navigator->owner->hull].step;
        if (!CanStandAtPosition_140F16FB0(navigator, position, flags))
            return false;
    }
    return true;
}

// @decomp va=0x140f0fcf0 symbol=AI_GetPathNodePosition_140F0FCF0 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Vector* AI_GetPathNodePosition_140F0FCF0(Navigator* path, Vector* out, int index)
{
    const int hull = path->owner->hull;
    auto* network = path->network;
    if (index >= 0 && index < network->count)
    {
        AI_GetNodePosition_140F29860(PointerOps::ThroughSimd(network->nodes[index]), out, hull);
        return out;
    }
    Node* node = network->count == 0 ? &g_defaultNode_1427C0300 : network->nodes[0];
    AI_GetNodePosition_140F29860(node, out, hull);
    return out;
}
