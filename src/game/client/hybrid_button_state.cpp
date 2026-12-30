#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct BaseModHybridButton
{
    struct Methods
    {
        void* pad[0x1F8 / 8];
        bool (*Enabled)(BaseModHybridButton*);
        void* pad200[6];
        bool (*Focused)(BaseModHybridButton*);
        void* pad238[(0x8D0 - 0x238) / 8];
        bool (*Special)(BaseModHybridButton*);
    }* methods;

    byte reserved[0x47C];
    bool selected;
    bool pending;
    byte pad[2];
    bool highlight;

    bool HasFocus() { return methods->Focused(this); }
    bool IsEnabled() { return methods->Enabled(this); }
    bool IsSpecialState() { return methods->Special(this); }
};
}

// @decomp va=0x140944f10 symbol=BaseModHybridButton_GetCurrentState status=cleaned name=BaseModHybridButton::GetCurrentState subsys=hud_and_rui
extern "C" DECOMP_NOINLINE s32 BaseModHybridButton_GetCurrentState(BaseModHybridButton* self)
{
    s32 state = 0;
    if (self->HasFocus() && self->highlight)
        state = self->IsEnabled() ? 2 : 3;
    if (self->selected)
        return 4;
    if (!self->IsSpecialState() && !self->pending)
    {
        if (!self->IsEnabled())
        {
            _ReadBarrier();
            return 1;
        }
        return state;
    }
    s32 ret = self->IsEnabled() ? 2 : 3;
    if (!self->IsSpecialState())
        return ret;
    self->pending = false;
    return ret;
}
