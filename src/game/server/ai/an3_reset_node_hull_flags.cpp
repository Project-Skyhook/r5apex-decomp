// Server AI reset node hull flags.
#include "tier0/platform.h"
#include <intrin.h>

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
}

// @decomp va=0x140f222c0 symbol=ResetNodeHullFlags_140F222C0 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ResetNodeHullFlags_140F222C0(void*, Network* network)
{
    ptrdiff_t count = network->count;
    Node** nodes = network->nodes;
    if (count < 1)
        return;

    ptrdiff_t i = 0;
    do
    {
        Node* node = nodes[i];
        node->hullFlags[0] = 3;
        node->hullFlags[1] = 3;
        node->hullFlags[2] = 3;
        node->hullFlags[3] = 3;
        node->hullFlags[4] = 3;
        ++i;
    } while (i < count);
    __nop();
}


