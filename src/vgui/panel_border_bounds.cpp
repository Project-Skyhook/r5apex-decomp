// @decomp-ltcg
#include "tier0/platform.h"
#include "tier0/pointer_bits.h"

namespace
{
struct ScrollBorder
{
    struct Methods
    {
        void* slot;
        void (*SetBounds)(ScrollBorder*, s32, s32, s32, s32);
        void (*Reset)(ScrollBorder*);
    }* methods;
    u8 reserved[0x20];
    s32 m_nVal28;
    s32 m_nVal2C;
};

struct PanelWithBorder
{
    struct Methods
    {
        void* pad[0x750 / sizeof(void*)];
        void (*GetInsets)(PanelWithBorder*, s32*, s32*, s32*, s32*);
    }* methods;
    u8 reserved[0x238];
    ScrollBorder* m_pBorder;
};

extern "C" void sub_1404c8ee0(ScrollBorder*);
}

// @decomp va=0x1404c91e0 size=131 status=cleaned name=Panel_UpdateBorderBounds subsys=vgui_and_input symbol=Panel_UpdateBorderBounds_1404C91E0
extern "C" DECOMP_NOINLINE void Panel_UpdateBorderBounds_1404C91E0(PanelWithBorder* self)
{
    ScrollBorder* border = self->m_pBorder;
    if (!border)
        return;
    sub_1404c8ee0(border);
    s32 left, top, right, bottom;
    auto* vtable = self->methods;
    vtable->GetInsets(self, &left, &top, &right, PointerOps::ThroughCarry(&bottom));
    auto* current = self->m_pBorder;
    current->methods->SetBounds(current, left, top, right, bottom);
    ScrollBorder* updated = self->m_pBorder;
    if (updated->m_nVal28 == -1 || updated->m_nVal2C == -1)
        updated->methods->Reset(updated);
}
