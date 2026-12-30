#include "tier0/platform.h"

extern "C" const char* g_Index_141723838;

// @decomp va=0x140959940 symbol=MeterFilter_Query_140959940 status=cleaned subsys=hud_and_rui
extern "C" DECOMP_NOINLINE size_t MeterFilter_Query_140959940(void*, void*, void*, int property)
{
    if (property == 0x1001)
        return 4;
    if (property == 0x1004)
        return 1;
    if (property == 0x1005)
        return reinterpret_cast<size_t>(&g_Index_141723838);
    return property == 0x1009;
}
