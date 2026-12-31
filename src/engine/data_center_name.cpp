#include "tier0/pointer_bits.h"

namespace
{
struct DataCenter
{
    char display[64];
    char name[64];
    byte reserved[52];
};
static_assert(sizeof(DataCenter) == 180, "Data center stride");

struct Directory
{
    int count;
    DataCenter entries[128];
};

extern "C" Directory g_Directory_16068CCC0;
extern "C" const char g_Empty_141324120[];
}

// @decomp va=0x1401febd0 symbol=GetDataCenterName_1401FEBD0 status=cleaned name=CEngineClient::GetDataCenterName subsys=engine_core
extern "C" DECOMP_NOINLINE const char* GetDataCenterName_1401FEBD0(void*, int index)
{
    if (index >= g_Directory_16068CCC0.count)
        return g_Empty_141324120;
    return PointerOps::ThroughSimd(g_Directory_16068CCC0.entries[index].name);
}
