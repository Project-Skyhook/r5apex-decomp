// @decomp-ltcg
// VGUI factory helper (vgui_and_input).
#include "tier0/platform.h"

namespace AgW5kVguiLtcg
{
struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void  v2() = 0;
    virtual void  v3() = 0;
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;
};

static IMemAlloc* g_pMemAlloc;
static volatile u64 g_vguiSink;

static DECOMP_NOINLINE void* CvarToggleCheckButton_Init_14049DD20(void* p, s32, s32, s32, s32)
{
    if (p)
        g_vguiSink = reinterpret_cast<u64>(p);
    return p;
}

extern "C" __declspec(dllexport) void* __keep_ag_w5k_vgui_ltcg_factory(void* p)
{
    return CvarToggleCheckButton_Init_14049DD20(p, 0, 0, 0, 0);
}

extern "C" IMemAlloc* CreateGlobalMemAlloc();

static FORCEINLINE void* Allocate(size_t n)
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc->Alloc(n);
}
} // namespace AgW5kVguiLtcg

using namespace AgW5kVguiLtcg;

// @decomp va=0x14049dbc0 size=66 symbol=CreateCvarToggleCheckButton_14049DBC0 status=cleaned name=sub_14049dbc0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* CreateCvarToggleCheckButton_14049DBC0()
{
    void* mem = Allocate(0x4b0);
    return mem ? CvarToggleCheckButton_Init_14049DD20(mem, 0, 0, 0, 0) : nullptr;
}
