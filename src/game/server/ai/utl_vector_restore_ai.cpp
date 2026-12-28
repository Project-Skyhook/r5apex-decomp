// @decomp-flags /d2ssa-patterns-vect- /d2ssa-sdsu-trees- /d2ssa-cfg-jt-
#include "game/shared/utl_vector_restore.h"

using namespace VectorDataOps;

extern "C" int InsertVector_140F41AD0(DynamicVector*, int, int);
extern "C" Map DataMap_14172B550;

// @decomp va=0x140f38470 symbol=RestoreVector_140F38470 status=matched name=CUtlVectorDataOps::vfunc_1 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void RestoreVector_140F38470(void*, DynamicVector** info, Restore* restore)
{
    RestoreEmbedded<&DataMap_14172B550, 56, nullptr, InsertVector_140F41AD0, false>(info, restore);
}

extern "C" void GrowVector_140F3E810(DynamicVector*, int);
extern "C" Map DataMap_14172B350;

// @decomp va=0x140f3dca0 symbol=RestoreVector_140F3DCA0 status=matched name=CUtlVectorDataOps::vfunc_1 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void RestoreVector_140F3DCA0(void*, DynamicVector** info, Restore* restore)
{
    RestoreEmbedded<&DataMap_14172B350, 20, GrowVector_140F3E810, nullptr, true>(info, restore);
}
