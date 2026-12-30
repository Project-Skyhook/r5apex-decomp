// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

extern "C" int DrawBaseOverlay_140CE5C70(void*);
extern "C" char* CopyBounded_1411BD6D0(char*, const char*, size_t);
extern "C" void DrawEntityText_140CE53E0(void*, int, const char*, float, int, int, int, int);

// @decomp va=0x140e26fa0 symbol=DrawEnabledOverlay_140E26FA0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE int DrawEnabledOverlay_140E26FA0(byte* self)
{
    int offset = DrawBaseOverlay_140CE5C70(self);
    if (self[0x5E0] & 1)
    {
        char text[255];
        u32 flags = *reinterpret_cast<const u32*>(self + 0x350);
        if ((u8(flags >> 3) & 1))
        {
            CopyBounded_1411BD6D0(text, "State: Enabled", sizeof(text));
        }
        else
            CopyBounded_1411BD6D0(text, "State: Disabled", sizeof(text));
        text[sizeof(text) - 1] = 0;
        DrawEntityText_140CE53E0(self, offset, text, 0.0f, 255, 255, 255, 255);
        ++offset;
    }
    return offset;
}
