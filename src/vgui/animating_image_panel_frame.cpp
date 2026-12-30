// @decomp-ltcg
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct AnimatingImagePanel
{
    struct Methods
    {
        void* reserved[5];
        void (*Repaint)(AnimatingImagePanel*);
    }* methods;
    byte pad[0x27c - 8];
    int currentFrame;
    byte gap[0x20];
    int frameCount;
};
}

// @decomp va=0x140484660 size=40 status=cleaned symbol=SetFrame_140484660 name=AnimatingImagePanel::SetFrame subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SetFrame_140484660(AnimatingImagePanel* self, int frame)
{
    bool valid = frame >= 0 && frame < self->frameCount;
    u32 frameValue;
    _addcarry_u32(0, static_cast<u32>(frame), 0, &frameValue);
    frame = static_cast<int>(frameValue);
    if (!valid)
        frame = 0;
    self->currentFrame = frame;
    u64 address;
    _addcarry_u64(0, reinterpret_cast<u64>(self), 0, &address);
    self = reinterpret_cast<AnimatingImagePanel*>(address);
    self->methods->Repaint(self);
}
