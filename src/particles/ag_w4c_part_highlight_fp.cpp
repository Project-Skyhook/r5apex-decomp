// @decomp-flags /fp:precise
// Source Engine entity highlight parameter accessors.

#include "tier0/platform.h"

struct HighlightObj
{
    u8  pad_00[0x1e0];
    u32 packed[8];
};

extern "C" void __cdecl Warning_1408ddb70(const char* fmt, ...);

// @decomp va=0x140b5a450 symbol=Highlight_GetFade_140B5A450 status=cleaned name=sub_140b5a450 subsys=particles
extern "C" DECOMP_NOINLINE float Highlight_GetFade_140B5A450(HighlightObj* self, s32 ctxId)
{
    if (ctxId < 0 || ctxId >= 8)
    {
        Warning_1408ddb70("Highlight: context ID should be >= 0 and < %d. Actual value is %d.\n", 8, ctxId);
        return 0.0f;
    }
    u32 v = *reinterpret_cast<volatile u32*>(&self->packed[ctxId]);
    return (static_cast<float>(static_cast<u8>(v >> 16)) * 8.0f) / 255.0f;
}
