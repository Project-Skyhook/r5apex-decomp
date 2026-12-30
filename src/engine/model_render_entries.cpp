#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ModelRenderMgr
{
    byte reserved[0x140];
    byte* entries;
    u32 pad;
    volatile u32 base;
};
extern "C" ModelRenderMgr* g_ModelRenderMgr_141740D58;
}

// @decomp va=0x140243e60 symbol=CModelRender_vfunc9 status=cleaned name=CModelRender::vfunc_9 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CModelRender_vfunc9(void* self, u32 idx)
{
    unsigned entry = static_cast<u16>(idx);
    ModelRenderMgr* mgr = g_ModelRenderMgr_141740D58;
    entry += mgr->base - 32u;
    return mgr->entries + size_t(entry) * 0x70;
}
