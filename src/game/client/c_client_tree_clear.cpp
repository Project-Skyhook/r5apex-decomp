#include "tier1/utl_tree_clear.h"

using namespace UtlTree;
using ClientTree = CUtlRBTree<u16, 64>;
using ClientNode = RBNode<u16, 64>;
extern "C" ClientNode* GetLinks_140911CB0(ClientTree*, u16);
extern "C" void ReleaseValue_140911480(void*);

// @decomp va=0x1409118b0 symbol=ClearClientTree_1409118B0 status=cleaned name=ClearClientTree subsys=client_entities
extern "C" DECOMP_NOINLINE void ClearClientTree_1409118B0(ClientTree* tree)
{
    ClearTreeValues<64, 16>(tree, GetLinks_140911CB0, ReleaseValue_140911480);
}
