#include "tier0/platform.h"

namespace
{
struct State
{
    int count;
    byte pad04[0xc];
    int type;
    byte payload[12];
};
struct Node
{
    int type;
    int argument;
    byte pad08[0x10];
    Node* child;
};
extern "C" void Process_14021B0E0(void*, State*, bool, int);
}

// @decomp va=0x1402bc4f0 symbol=Message_ProcessNodeTree status=cleaned subsys=network
extern "C" DECOMP_NOINLINE void Message_ProcessNodeTree(void* context, void*, const Node* node)
{
    State state;
    state.type = node->type;
    Process_14021B0E0(context, &state, true, node->argument);
    if (state.type == 5)
    {
        const Node* child = node->child;
        state.type = child->type;

        int count = state.count;
        if (count > 0)
        {
            u64 remaining = u32(count);
            int argument = child->argument;
            do
            {
                Process_14021B0E0(context, &state, true, argument);
            } while (--remaining);
        }
    }
}
