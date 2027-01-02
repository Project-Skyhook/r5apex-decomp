// @decomp-flags /fp:precise
#include "tier0/index_bits.h"
#include <cstring>
// @decomp-remove-flags /fp:fast
// BaseCritColorProxy::OnBind color selection by mode.
// @decomp-ltcg
#include "tier0/platform.h"

namespace BaseCritColorProxyImpl
{
extern "C" s32 g_nColorMode_14D4752B4;
extern "C" u32 g_ColorDefault_14183EB28;
extern "C" u32 g_ColorMode1_141809A38;
extern "C" u32 g_ColorMode2_141809AA8;
extern "C" u32 g_ColorMode3_141744204;

extern "C" void SetValue_1406E7C30(void* self, float r, float g, float b, float a);
} // namespace BaseCritColorProxyImpl

using namespace BaseCritColorProxyImpl;

// @decomp va=0x14073c590 symbol=BaseCritColorProxy_OnBind_14073C590 status=cleaned name=BaseCritColorProxy::OnBind subsys=client_entities
extern "C" DECOMP_NOINLINE void BaseCritColorProxy_OnBind_14073C590(void* self)
{
    const int mode = g_nColorMode_14D4752B4;

    u32 rgba;
    switch (mode)
    {
    case 1:
        rgba = g_ColorMode1_141809A38;
        break;
    case 2:
        rgba = g_ColorMode2_141809AA8;
        break;
    case 3:
        rgba = g_ColorMode3_141744204;
        break;
    default:
        rgba = g_ColorDefault_14183EB28;
        break;
    }

    struct ColorBytes { u8 r, g, b, a; };
    u32 selected = IndexOps::ThroughSimd(rgba);
    ColorBytes c;
    memcpy(&c, &selected, sizeof(c));
    SetValue_1406E7C30(self, c.r / 255.0f, c.g / 255.0f, c.b / 255.0f, c.a / 255.0f);
}
