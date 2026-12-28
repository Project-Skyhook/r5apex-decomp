#include "tier0/platform.h"

extern double g_RenderValue_14D3FBF60;

// @decomp va=0x1403cf2c0 symbol=SetRenderDouble_1403CF2C0 status=cleaned name=CMatQueuedRenderContext::vfunc_138 subsys=rendering
extern "C" DECOMP_NOINLINE void SetRenderDouble_1403CF2C0(void*, double value)
{
    g_RenderValue_14D3FBF60 = value;
}
