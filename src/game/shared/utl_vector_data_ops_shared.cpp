// Source Engine: Save handlers for CUtlVectorDataOps serialized vector fields.
#include "game/shared/utl_vector_data_ops.h"

using namespace VectorDataOps;

// @decomp va=0x140fe0360 symbol=SaveVector_140FE0360 status=cleaned name=CUtlVectorDataOps::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SaveVector_140FE0360(void*, Vector<224, false>** info, Save* save)
{
    SaveValues<3, 12>(info, save);
}

// @decomp va=0x140fe38b0 symbol=SaveVector_140FE38B0 status=cleaned name=CUtlVectorDataOps::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SaveVector_140FE38B0(void*, Vector<24, false>** info, Save* save)
{
    SaveValues<3, 12>(info, save);
}
