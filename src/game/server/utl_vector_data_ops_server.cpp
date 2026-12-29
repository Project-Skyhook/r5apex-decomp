// Server CUtlVectorDataOps serialization save handlers.
#include "game/shared/utl_vector_data_ops.h"

using namespace VectorDataOps;

// @decomp va=0x140d269e0 symbol=SaveVector_140D269E0 status=cleaned name=CUtlVectorDataOps::Save subsys=server_and_world
extern "C" DECOMP_NOINLINE void SaveVector_140D269E0(void*, Vector<24, false>** info, Save* save)
{
    SaveValues<13, 4>(info, save);
}

// @decomp va=0x140d26c60 symbol=SaveVector_140D26C60 status=cleaned name=CUtlVectorDataOps::Save subsys=server_and_world
extern "C" DECOMP_NOINLINE void SaveVector_140D26C60(void*, Vector<24, false>** info, Save* save)
{
    SaveValues<5, 4>(info, save);
}

// @decomp va=0x140d86f00 symbol=SaveVector_140D86F00 status=cleaned name=CUtlVectorDataOps::Save subsys=server_and_world
extern "C" DECOMP_NOINLINE void SaveVector_140D86F00(void*, Vector<16, true>** info, Save* save)
{
    SaveValues<13, 4>(info, save);
}

// @decomp va=0x140e674e0 symbol=SaveVector_140E674E0 status=cleaned name=CUtlVectorDataOps::Save subsys=server_and_world
extern "C" DECOMP_NOINLINE void SaveVector_140E674E0(void*, Vector<24, false>** info, Save* save)
{
    SaveValues<12, 8>(info, save);
}

// @decomp va=0x140e7ca70 symbol=SaveVector_140E7CA70 status=cleaned name=CUtlVectorDataOps::Save subsys=server_and_world
extern "C" DECOMP_NOINLINE void SaveVector_140E7CA70(void*, Vector<64, true>** info, Save* save)
{
    SaveValues<5, 4>(info, save);
}
