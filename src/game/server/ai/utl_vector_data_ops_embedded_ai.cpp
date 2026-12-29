// Server AI CUtlVectorDataOps serialization save handlers for embedded vectors.
#include "game/shared/utl_vector_data_ops.h"

using namespace VectorDataOps;

extern "C" Map DataMap_141727450;
// @decomp va=0x140f381d0 symbol=SaveVector_140F381D0 status=cleaned name=CUtlVectorDataOps::Save subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SaveVector_140F381D0(void*, Vector<24, false>** info, Save* save)
{
    SaveEmbedded<&DataMap_141727450, 56>(info, save);
}

extern "C" Map DataMap_14172B550;
// @decomp va=0x140f38590 symbol=SaveVector_140F38590 status=cleaned name=CUtlVectorDataOps::Save subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SaveVector_140F38590(void*, Vector<24, false>** info, Save* save)
{
    SaveEmbedded<&DataMap_14172B550, 56>(info, save);
}

extern "C" Map DataMap_14172B350;
// @decomp va=0x140f3de10 symbol=SaveVector_140F3DE10 status=cleaned name=CUtlVectorDataOps::Save subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SaveVector_140F3DE10(void*, Vector<24, false>** info, Save* save)
{
    SaveEmbedded<&DataMap_14172B350, 20>(info, save);
}

extern "C" Map DataMap_1417272A0;
// @decomp va=0x140f3e070 symbol=SaveVector_140F3E070 status=cleaned name=CUtlVectorDataOps::Save subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SaveVector_140F3E070(void*, Vector<40, true>** info, Save* save)
{
    SaveEmbedded<&DataMap_1417272A0, 8>(info, save);
}

extern "C" Map DataMap_14172B820;
// @decomp va=0x140f3e300 symbol=SaveVector_140F3E300 status=cleaned name=CUtlVectorDataOps::Save subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SaveVector_140F3E300(void*, Vector<24, false>** info, Save* save)
{
    SaveEmbedded<&DataMap_14172B820, 36>(info, save);
}
