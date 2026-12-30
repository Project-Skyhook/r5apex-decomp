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

namespace
{
using EntityTree = UtlTree::CUtlRBTree<u16, 24>;
using EntityNodes = CUtlMemory<UtlTree::RBNode<u16, 24>>;
struct EntityTreeSystem
{
    const void* methods;
    u8 pad[0x10];
    EntityTree tree;
};
}

extern "C" void ClearNodes_140E5CF50(EntityTree*);

// @decomp va=0x140e00c20 size=207 symbol=DestroyEntityTreeSystem_140E00C20 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void DestroyEntityTreeSystem_140E00C20(EntityTreeSystem* self)
{
    EntityTree* tree = &self->tree;
    ClearNodes_140E5CF50(tree);
    tree->m_FirstFree = 0xffff;
    reinterpret_cast<EntityNodes*>(&tree->m_pElements)->Purge();
    tree->m_LastAlloc = 0xffff;
    reinterpret_cast<EntityNodes*>(&tree->m_pElements)->Purge();
    self->methods = g_GameSystemMethods_1414D92F8;
    GameSystem_Unregister_140bbf470(self);
}
