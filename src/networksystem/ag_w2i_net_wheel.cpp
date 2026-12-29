// Network scrollbar wheel forwarding helper.
#include "tier0/platform.h"

namespace AgW2iNetWheel
{
struct ScrollBarVtbl
{
    u8 pad00[0x138];
    bool (*IsVisible)(void* self);
    u8 pad140[0x638];
    void (*SetValue)(void* self, s32 val);
    s32 (*GetValue)(void* self);
};

struct ScrollBar
{
    ScrollBarVtbl* vtbl;
};

struct PanelWithScroll
{
    void** vtbl;
    u8 pad08[0x2a0];
    ScrollBar* m_pScrollBar; // +0x2a8
};
} // namespace AgW2iNetWheel

using namespace AgW2iNetWheel;

extern "C" {

// @decomp va=0x1402c3910 size=82 status=cleaned symbol=Panel_OnMouseWheeled_1402C3910
DECOMP_NOINLINE void Panel_OnMouseWheeled_1402C3910(PanelWithScroll* self, s32 delta)
{
    if (self->m_pScrollBar->vtbl->IsVisible(self->m_pScrollBar))
    {
        s32 cur = self->m_pScrollBar->vtbl->GetValue(self->m_pScrollBar);
        s32 next = cur - delta;
        self->m_pScrollBar->vtbl->SetValue(self->m_pScrollBar, next);
    }
}

} // extern "C"
