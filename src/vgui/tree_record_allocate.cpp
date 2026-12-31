// @decomp-flags /Ob1 /GA
// @decomp-ltcg

#include "tier1/utl_tree_record_pool.h"

namespace
{
struct Node
{
    u16 left, right, parent, color;
    int id;
    u32 data[2];
};
static_assert(sizeof(Node) == 20, "Tree node stride");
using Tree = UtlTree::RecordPool<Node, 2>;
}

// @decomp va=0x14052e0e0 symbol=AllocateTreeRecord_14052E0E0 status=cleaned name=AllocateTreeRecord subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u16 AllocateTreeRecord_14052E0E0(Tree* tree)
{
    u16 index = tree->AllocateIndex();
    auto& record = tree->memory[index];
    record.id = -1;
    record.data[0] = 0;
    record.data[1] = 0;
    tree->nodes = tree->memory;
    return index;
}
