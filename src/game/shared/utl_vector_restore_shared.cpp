// Source Engine: Restore handler for dynamic CUtlVectorDataOps serialized vectors.
#include "game/shared/utl_vector_restore.h"

using namespace VectorDataOps;

extern "C" void GrowVector_140223740(DynamicVector*, int);

// @decomp va=0x140fe3750 symbol=RestoreVector_140FE3750 status=cleaned name=CUtlVectorDataOps::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void RestoreVector_140FE3750(void*, DynamicVector** info, Restore* restore)
{
    RestoreValues<3, 12, GrowVector_140223740>(info, restore);
}
