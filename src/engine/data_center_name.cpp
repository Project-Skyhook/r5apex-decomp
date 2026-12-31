#include "networksystem/datacenter_directory.h"

#include "tier0/pointer_bits.h"

namespace
{
extern "C" const char g_Empty_141324120[];
}

// @decomp va=0x1401febd0 symbol=GetDataCenterName_1401FEBD0 status=cleaned name=CEngineClient::GetDataCenterName subsys=engine_core
extern "C" DECOMP_NOINLINE const char* GetDataCenterName_1401FEBD0(void*, int index)
{
    if (index >= Datacenters::g_Centers_16068CCC0.count)
        return g_Empty_141324120;
    return PointerOps::ThroughSimd(Datacenters::g_Centers_16068CCC0.entries[index].name);
}
