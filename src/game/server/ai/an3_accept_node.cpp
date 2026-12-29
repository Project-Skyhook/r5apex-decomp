// Server AI CNodeFilter helper: accept node.
#include "tier0/platform.h"

namespace
{
struct Navigator
{
    byte pad[0x18];
    int mode;
};
struct Actor
{
    byte pad[0x5c28];
    Navigator* navigator;
};
struct NodeFilter
{
    void* methods;
    Actor* actor;
    byte pad[0x0c];
    unsigned flags;
};
struct Node
{
    byte pad[0x28];
    int type;
};
}

// @decomp va=0x140f1adc0 symbol=AcceptNode_140F1ADC0 status=cleaned name=CNodeFilter::vfunc_0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool AcceptNode_140F1ADC0(NodeFilter* filter, const Node* node)
{
    int type = node->type;
    if (type == 1)
        return false;
    if ((type == 3 && !(filter->flags & 4)) || (type == 2 && !(filter->flags & 1)))
        return false;

    Actor* actor = filter->actor;
    if (actor && actor->navigator->mode == 2 && type != 3)
        return false;
    return true;
}

