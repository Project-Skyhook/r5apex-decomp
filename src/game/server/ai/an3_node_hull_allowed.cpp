// Server AI is node hull allowed.
#include "tier0/platform.h"

namespace
{
struct Node
{
    byte pad[0x30];
    int hullFlags[5];
};
struct Network
{
    byte pad[0x1068];
    int count;
    Node** nodes;
};
struct Actor
{
    byte pad[0x15f4];
    int hull;
};
struct Navigator
{
    void* methods;
    Actor* actor;
    byte pad[0x38 - 0x10];
    Network* network;
};
extern "C" Node g_defaultNode_1427C0300;
}

// @decomp va=0x140f16e40 symbol=IsNodeHullAllowed_140F16E40 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool IsNodeHullAllowed_140F16E40(const Navigator* navigator, int index)
{
    Network* network = navigator->network;
    if (!network)
        return reinterpret_cast<uintptr_t>(network) != 0;

    Node* node;
    if (index >= 0 && index < network->count)
        node = network->nodes[index];
    else if (network->count == 0)
        node = &g_defaultNode_1427C0300;
    else
        node = network->nodes[0];

    int hull = navigator->actor->hull;
    if (hull >= 5)
        return true;
    return node->hullFlags[hull] != 2;
}


