// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from rd1_lod_limit.cpp ---
namespace src_u1 {
// Source Engine materialsystem: SetRenderLodLimit and SetClampedRenderLod helpers.
namespace
{
struct LodListener
{
    void** methods;
};
extern "C" u32 g_MaxLod_14D403224;
extern "C" u32 g_UserMaxLod_14D403220;
extern "C" LodListener g_LodQuery_141F03730;
extern "C" LodListener* g_LodListeners_167171C50[32];
extern "C" void UpdateLod_1404140F0();
extern "C" void FinishLod_1403B38C0();
}

static FORCEINLINE void RefreshLodListeners()
{
    UpdateLod_1404140F0();
    for (size_t offset = 0; offset < sizeof(g_LodListeners_167171C50); offset += sizeof(LodListener*))
    {
        auto* address = reinterpret_cast<const u8*>(g_LodListeners_167171C50) + offset;
        auto* listener = *reinterpret_cast<LodListener* const*>(address);
        reinterpret_cast<void (*)(LodListener*)>(listener->methods[2])(listener);
    }
    FinishLod_1403B38C0();
}

// @decomp va=0x1404142f0 symbol=SetRenderLodLimit_1404142F0 status=cleaned name=SetRenderLodLimit subsys=rendering
extern "C" DECOMP_NOINLINE void SetRenderLodLimit_1404142F0(u8 value)
{
    if (value != g_MaxLod_14D403224)
    {
        g_MaxLod_14D403224 = value;
        RefreshLodListeners();
    }
}

// @decomp va=0x140414280 symbol=SetClampedRenderLod_140414280 status=cleaned name=SetClampedRenderLod subsys=rendering
extern "C" DECOMP_NOINLINE void SetClampedRenderLod_140414280(u32 value)
{
    if (value != g_UserMaxLod_14D403220)
    {
        u32 limit = reinterpret_cast<u32 (*)(LodListener*)>(g_LodQuery_141F03730.methods[3])(&g_LodQuery_141F03730);
        g_UserMaxLod_14D403220 = limit < value ? limit : value;
        RefreshLodListeners();
    }
}
} // namespace src_u1
