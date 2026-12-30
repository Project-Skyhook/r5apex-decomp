#include "tier1/utlmemory.h"
#include "tier1/utl_tree_ops.h"

namespace
{
using TreeStorage = UtlTree::CUtlRBTree<u16, 16>;
using NodeMemory = CUtlMemory<UtlTree::RBNode<u16, 16>>;

struct TreeGameSystem
{
    const void* methods;
    u8 pad[0x10];
    TreeStorage tree;
};
}

extern "C" void PurgeTree_140223880(TreeStorage*);
extern "C" void GameSystem_Unregister_140bbf470(void*);
extern "C" const u8 g_GameSystemMethods_1414D92F8[];

// @decomp va=0x140cfd440 symbol=DestroyTreeGameSystem_140CFD440 size=120 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void DestroyTreeGameSystem_140CFD440(TreeGameSystem* __restrict self)
{
    TreeStorage* tree = &self->tree;
    PurgeTree_140223880(tree);
    reinterpret_cast<NodeMemory*>(&tree->m_pElements)->Purge();
    self->methods = g_GameSystemMethods_1414D92F8;
    GameSystem_Unregister_140bbf470(self);
}
