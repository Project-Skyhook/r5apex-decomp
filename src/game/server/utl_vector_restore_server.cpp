// Server CUtlVectorDataOps save/restore deserialization handlers.
#include "game/shared/utl_vector_restore.h"

using namespace VectorDataOps;

extern "C" int InsertVector_140C8F810(DynamicVector*, int, int);
extern "C" Map DataMap_1417262E0;

// @decomp va=0x140c8a210 symbol=RestoreVector_140C8A210 status=cleaned name=CUtlVectorDataOps::Restore subsys=server_and_world
extern "C" DECOMP_NOINLINE void RestoreVector_140C8A210(void*, DynamicVector** info, Restore* restore)
{
    RestoreEmbedded<&DataMap_1417262E0, 40, nullptr, InsertVector_140C8F810, false>(info, restore);
}

extern "C" void GrowVector_140BCA490(DynamicVector*, int);
extern "C" Map DataMap_141727490;

// @decomp va=0x140d1d590 symbol=RestoreVector_140D1D590 status=cleaned name=CUtlVectorDataOps::Restore subsys=server_and_world
extern "C" DECOMP_NOINLINE void RestoreVector_140D1D590(void*, DynamicVector** info, Restore* restore)
{
    RestoreEmbedded<&DataMap_141727490, 32, GrowVector_140BCA490, nullptr, false>(info, restore);
}

extern "C" void GrowVector_140E7D000(DynamicVector*, int);
extern "C" Map DataMap_141728F70;

// @decomp va=0x140e69dd0 symbol=RestoreVector_140E69DD0 status=cleaned name=CUtlVectorDataOps::Restore subsys=server_and_world
extern "C" DECOMP_NOINLINE void RestoreVector_140E69DD0(void*, DynamicVector** info, Restore* restore)
{
    RestoreEmbedded<&DataMap_141728F70, 68, GrowVector_140E7D000, nullptr, false>(info, restore);
}

extern "C" void GrowVector_140225F70(DynamicVector*, int);

// @decomp va=0x140d26b00 symbol=RestoreVector_140D26B00 status=cleaned name=CUtlVectorDataOps::Restore subsys=server_and_world
extern "C" DECOMP_NOINLINE void RestoreVector_140D26B00(void*, DynamicVector** info, Restore* restore)
{
    RestoreValues<5, 4, GrowVector_140225F70>(info, restore);
}

extern "C" void GrowVector_1401EE690(DynamicVector*, int);

// @decomp va=0x140e67380 symbol=RestoreVector_140E67380 status=cleaned name=CUtlVectorDataOps::Restore subsys=server_and_world
extern "C" DECOMP_NOINLINE void RestoreVector_140E67380(void*, DynamicVector** info, Restore* restore)
{
    RestoreValues<12, 8, GrowVector_1401EE690>(info, restore);
}

extern "C" void GrowVector_140225F70(DynamicVector*, int);

// @decomp va=0x140e68280 symbol=RestoreVector_140E68280 status=cleaned name=CUtlVectorDataOps::Restore subsys=server_and_world
extern "C" DECOMP_NOINLINE void RestoreVector_140E68280(void*, DynamicVector** info, Restore* restore)
{
    RestoreValues<13, 4, GrowVector_140225F70>(info, restore);
}
