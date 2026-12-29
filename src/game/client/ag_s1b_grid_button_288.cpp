// GridButton::vfunc_288 visual state refresh.
#include "tier0/platform.h"

namespace GridButton288Impl
{
struct GridButtonVtbl
{
    u8 m_pad00[0x140];
    bool (*IsFunc140)(void* self);
    u8 m_pad148[0xB0];
    bool (*IsEnabled)(void* self);
    u8 m_pad200[0x6F0];
    void (*SetSelected)(void* self, bool selected);
    u8 m_pad8F8[0xB0];
    void (*SetPartVisible)(void* self, s32 part, bool visible);
};

struct GridButton
{
    GridButtonVtbl* vtbl;
    u8 m_pad08[0x774];
    u8 m_bCheckFlag; // +0x77C
};
} // namespace GridButton288Impl

using namespace GridButton288Impl;

// @decomp va=0x14092ee60 symbol=GridButton_UpdateState_14092EE60 status=cleaned name=GridButton::vfunc_288 subsys=client_entities
extern "C" DECOMP_NOINLINE void GridButton_UpdateState_14092EE60(GridButton* self)
{
    if (self->m_bCheckFlag && self->vtbl->IsFunc140(self))
        return;

    if (self->vtbl->IsEnabled(self))
    {
        self->vtbl->SetPartVisible(self, 1, true);
        self->vtbl->SetPartVisible(self, 3, false);
        self->vtbl->SetPartVisible(self, 2, false);
    }
    else
    {
        self->vtbl->SetPartVisible(self, 1, false);
        self->vtbl->SetPartVisible(self, 3, false);
        self->vtbl->SetPartVisible(self, 2, true);
    }
    self->vtbl->SetSelected(self, false);
}
