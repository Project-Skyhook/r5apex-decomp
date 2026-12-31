// @decomp-flags /Ob1 /GA
// @decomp-ltcg

#include "tier1/utl_tree_record_pool.h"

namespace
{
struct Node
{
    u16 left, right, parent, color;
    u64 key;
    void* value;
    int id;
    bool active;
    byte reserved[43];
};
static_assert(sizeof(Node) == 72, "Tree node stride");
using Tree = UtlTree::RecordPool<Node, 1>;
}

// @decomp va=0x1406ba8f0 symbol=AllocateTreeRecord_1406BA8F0 status=cleaned name=AllocateTreeRecord subsys=client_entities
extern "C" DECOMP_NOINLINE u16 AllocateTreeRecord_1406BA8F0(Tree* tree)
{
    u16 index = tree->AllocateIndex();
    auto& record = tree->memory[index];
    record.active = false;
    record.value = nullptr;
    record.id = -1;
    tree->nodes = tree->memory;
    return index;
}
