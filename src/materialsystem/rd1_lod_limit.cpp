#include "tier0/platform.h"
namespace
{
struct LodListener
{
    void** methods;
};
extern "C" u32 g_MaxLod_14D403224;
extern "C" LodListener* g_LodListeners_167171C50[32];
extern "C" void UpdateLod_1404140F0();
extern "C" void FinishLod_1403B38C0();
}

// @decomp va=0x1404142f0 symbol=SetRenderLodLimit_1404142F0 status=matched name=sub_1404142f0 subsys=rendering
extern "C" DECOMP_NOINLINE void SetRenderLodLimit_1404142F0(u8 value)
{
    if (value != g_MaxLod_14D403224)
    {
        g_MaxLod_14D403224 = value;
        UpdateLod_1404140F0();
        for (size_t offset = 0; offset < sizeof(g_LodListeners_167171C50); offset += sizeof(LodListener*))
        {
            auto* address = reinterpret_cast<const u8*>(g_LodListeners_167171C50) + offset;
            auto* listener = *reinterpret_cast<LodListener* const*>(address);
            reinterpret_cast<void (*)(LodListener*)>(listener->methods[2])(listener);
        }
        FinishLod_1403B38C0();
    }
}

