#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ColorBtnF
{
    void** vtbl;
    u8     pad08[0x318];
    u16    m_flags320;
    u8     pad322[0x32];
    u32    m_col354;   // +0x354
    u32    pad358;
    u32    m_col35C;   // +0x35C
    u32    pad360;
    u32    m_col364;   // +0x364
    u8     pad368[0x100];
    u32    m_col468;   // +0x468
};
}

// @decomp va=0x14049af10 size=138 symbol=Button_GetFgColor_14049AF10 status=cleaned name=sub_14049af10 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u32* Button_GetFgColor_14049AF10(ColorBtnF* self, u32* out)
{
    if (reinterpret_cast<bool (*)(ColorBtnF*)>(self->vtbl[0x1F8 / 8])(self))
    {
        u16 f = self->m_flags320;
        const u8 v = static_cast<u8>(f);
        u8 shifted;
        _addcarry_u8(0, v >> 1, 0, &shifted);
        if (shifted & 1)
            *out = self->m_col364;
        else if (f & 1)
            *out = self->m_col35C;
        else
            *out = self->m_col354;
    }
    else
    {
        *out = self->m_col468;
    }
    return out;
}
