// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>
extern "C" void EntBaseVfuncUpdate_140CE57B0(u8* self);
extern "C" void DebugDraw_EntBounds_140B76710(u8* self, s32 r, s32 g, s32 b, s32 alpha, float duration);

// @decomp va=0x140df0050 symbol=Ent_DrawDebugBounds_140DF0050 status=cleaned name=shared_vfunc_df0050 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_DrawDebugBounds_140DF0050(u8* self)
{
    EntBaseVfuncUpdate_140CE57B0(self);
    if ((*reinterpret_cast<u32*>(self + 0x5e0) & 0x10000000u) == 0)
        return;
    s32 r, g, b;
    if (*reinterpret_cast<u32*>(self + 0x4a8) > 0 || self[0x4a4] == 0)
    {
        r = 0xff;
        g = 0;
        b = 0;
        DebugDraw_EntBounds_140B76710(self, r, g, b, 0, 0.0f);
    }
    else if (self[0x4a4] == 1)
    {
        r = 0xff;
        g = 0xff;
        b = 0xff;
        DebugDraw_EntBounds_140B76710(self, r, g, b, 0, 0.0f);
    }
    else
    {
        float v = (static_cast<float>(*reinterpret_cast<s32*>(self + 0x48c)) - 0.f) * 191.0f / 100.0f + 64.0f;
        if (v < 0.0f)
            v = 0.0f;
        else if (v > 255.0f)
            v = 255.0f;
        r = 0;
        g = static_cast<s32>(v);
        b = 0;
        DebugDraw_EntBounds_140B76710(self, r, g, b, 0, 0.0f);
    }
}
