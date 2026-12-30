#include "tier1/utl_tree_clear.h"

using namespace UtlTree;
extern "C" void PurgeTreeStorage_1409C4AE0(void*);

extern "C" RBNode<u16, 200>* GetLinks_1409C51E0(CUtlRBTree<u16, 200>*, u16);
extern "C" void ReleaseValue_1409B0730(void*);

// @decomp va=0x1409b4ca0 symbol=PurgeHudTree_1409B4CA0 status=cleaned name=PurgeHudTree subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void PurgeHudTree_1409B4CA0(CUtlRBTree<u16, 200>* tree)
{
    PurgeTreeValues(tree, GetLinks_1409C51E0, ReleaseValue_1409B0730, PurgeTreeStorage_1409C4AE0);
}

extern "C" RBNode<u16, 112>* GetLinks_1409C54B0(CUtlRBTree<u16, 112>*, u16);
extern "C" void ReleaseValue_14044F540(void*);

// @decomp va=0x1409b4d80 symbol=PurgeHudTree_1409B4D80 status=cleaned name=PurgeHudTree subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void PurgeHudTree_1409B4D80(CUtlRBTree<u16, 112>* tree)
{
    PurgeTreeValues(tree, GetLinks_1409C54B0, ReleaseValue_14044F540, PurgeTreeStorage_1409C4AE0);
}
