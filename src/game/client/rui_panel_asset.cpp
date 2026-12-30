#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct PanelAsset
{
    u32 handle;
    int state;
    void* asset;
};

struct RuiSlot
{
    u64 header;
    u8* instance;
    u8 pad10[0x18];
};
}

extern "C" u32 CreateRui_140720FC0(void*, u8, u16, u32, u32);
extern "C" void CMatScale_ComputeFrom1080p(u8*, void*);
extern "C" u8* g_PanelInstances_1646E4688[];

// @decomp va=0x140937ef0 symbol=Rui_LoadAssetForVGuiPanel_140937EF0 status=cleaned name=Rui_LoadAssetForVGuiPanel subsys=client_entities
extern "C" DECOMP_NOINLINE bool Rui_LoadAssetForVGuiPanel_140937EF0(PanelAsset* asset, void* panel)
{
    if (asset->state == 1)
        return true;
    if (asset->state != 0)
        return false;
    if (asset->asset)
    {
        u32 h = CreateRui_140720FC0(asset->asset, 0, 0, -1, 0);
        asset->handle = h;
        if (h != 0xffffffffu)
        {
            asset->state = 1;
            const u64 index = h & 0xfffu;
            const u64 offset = index * (sizeof(RuiSlot) / sizeof(void*));
            u8* instanceInput = g_PanelInstances_1646E4688[offset];
            u64 instanceBits = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(instanceInput)));
            u8* instance = reinterpret_cast<u8*>(instanceBits);
            CMatScale_ComputeFrom1080p(instance, panel);
            return true;
        }
    }
    asset->state = 2;
    return false;
}
