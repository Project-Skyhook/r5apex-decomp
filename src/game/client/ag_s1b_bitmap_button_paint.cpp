// CBitmapButton::PaintBackground state image selection.
#include "tier0/platform.h"

namespace BitmapButtonPaintImpl
{
struct ImageSlot
{
    u8 m_pad00[0x58];
};

struct CBitmapButtonVtbl
{
    u64 (*GetVPanel)(void* self);
    u8 m_pad08[0x1F0];
    bool (*IsEnabled)(void* self);
    u8 m_pad200[0x6D0];
    bool (*IsArmed)(void* self);
    bool (*IsDepressed)(void* self);
};

struct CBitmapButton
{
    CBitmapButtonVtbl* vtbl;
    u8 m_pad08[0x460];
    ImageSlot m_Slots[4]; // +0x468 (stride 0x58)
    u8 m_bHasSlot[4];     // +0x5C8
};

extern "C" void DrawImageSlot_140748860(ImageSlot* slot, u64 vpanel, float x, float y);
extern "C" void Panel_PaintBackground_1404980F0(CBitmapButton* self);
} // namespace BitmapButtonPaintImpl

using namespace BitmapButtonPaintImpl;

// @decomp va=0x1407481e0 symbol=BitmapButton_PaintBackground_1407481E0 status=cleaned name=CBitmapButton::vfunc_135 subsys=client_entities
extern "C" DECOMP_NOINLINE void BitmapButton_PaintBackground_1407481E0(CBitmapButton* self)
{
    s64 idx;
    if (self->vtbl->IsArmed(self))
    {
        idx = self->vtbl->IsDepressed(self) ? 2 : 1;
    }
    else
    {
        idx = 0;
        if (!self->vtbl->IsEnabled(self))
            idx = 3;
    }

    if (self->m_bHasSlot[idx])
        DrawImageSlot_140748860(&self->m_Slots[idx], self->vtbl->GetVPanel(self), 0.0f, 1.0f);

    Panel_PaintBackground_1404980F0(self);
}
