// CUtlVectorDataOps embedded datamap save instantiations for server entities.
#include "game/shared/utl_vector_data_ops.h"

using namespace VectorDataOps;

extern "C" Map DataMap_1417262E0;
// @decomp va=0x140c8a330 symbol=SaveVector_140C8A330 status=cleaned name=CUtlVectorDataOps::SaveEmbedded_140C8A330 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SaveVector_140C8A330(void*, Vector<24, false>** info, Save* save)
{
    SaveEmbedded<&DataMap_1417262E0, 40>(info, save);
}

extern "C" Map DataMap_141727490;
// @decomp va=0x140d1d6e0 symbol=SaveVector_140D1D6E0 status=cleaned name=CUtlVectorDataOps::SaveEmbedded_140D1D6E0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SaveVector_140D1D6E0(void*, Vector<24, false>** info, Save* save)
{
    SaveEmbedded<&DataMap_141727490, 32>(info, save);
}

extern "C" Map DataMap_141727130;
// @decomp va=0x140d213a0 symbol=SaveVector_140D213A0 status=cleaned name=CUtlVectorDataOps::SaveEmbedded_140D213A0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SaveVector_140D213A0(void*, Vector<16640, true>** info, Save* save)
{
    SaveEmbedded<&DataMap_141727130, 260>(info, save);
}

extern "C" Map DataMap_141727C20;
// @decomp va=0x140d26610 symbol=SaveVector_140D26610 status=cleaned name=CUtlVectorDataOps::SaveEmbedded_140D26610 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SaveVector_140D26610(void*, Vector<24, false>** info, Save* save)
{
    SaveEmbedded<&DataMap_141727C20, 8>(info, save);
}

extern "C" Map DataMap_14172AFC0;
// @decomp va=0x140d26ee0 symbol=SaveVector_140D26EE0 status=cleaned name=CUtlVectorDataOps::SaveEmbedded_140D26EE0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SaveVector_140D26EE0(void*, Vector<80, true>** info, Save* save)
{
    SaveEmbedded<&DataMap_14172AFC0, 16>(info, save);
}

extern "C" Map DataMap_1417275C0;
// @decomp va=0x140d27270 symbol=SaveVector_140D27270 status=cleaned name=CUtlVectorDataOps::SaveEmbedded_140D27270 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SaveVector_140D27270(void*, Vector<24, false>** info, Save* save)
{
    SaveEmbedded<&DataMap_1417275C0, 32>(info, save);
}

extern "C" Map DataMap_141728B90;
// @decomp va=0x140d86480 symbol=SaveVector_140D86480 status=cleaned name=CUtlVectorDataOps::SaveEmbedded_140D86480 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SaveVector_140D86480(void*, Vector<24, false>** info, Save* save)
{
    SaveEmbedded<&DataMap_141728B90, 8>(info, save);
}

extern "C" Map DataMap_141728F70;
// @decomp va=0x140e69f20 symbol=SaveVector_140E69F20 status=cleaned name=CUtlVectorDataOps::SaveEmbedded_140E69F20 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SaveVector_140E69F20(void*, Vector<24, false>** info, Save* save)
{
    SaveEmbedded<&DataMap_141728F70, 68>(info, save);
}
