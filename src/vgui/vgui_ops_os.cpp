// @decomp-remove-flags /Ot
// @decomp-flags /Os
// VGui string getter clone pair (2 funcs, 38 B).
#include "tier0/platform.h"

namespace VguiStrW5J
{
struct StrWrap48 { u8 pad00[0x30]; const char* buf; u8 pad38[0x10]; size_t len; };
struct StrWrap28 { u8 pad00[0x10]; const char* buf; u8 pad18[0x10]; size_t len; };

// @decomp va=0x140522be0 size=19 symbol=StrWrap48_Get_140522BE0 status=cleaned name=sub_140522be0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE const char* StrWrap48_Get_140522BE0(const StrWrap48* self)
{
    const char* s = "";
    if (self->len)
        s = self->buf;
    return s;
}

// @decomp va=0x140522c00 size=19 symbol=StrWrap28_Get_140522C00 status=cleaned name=sub_140522c00 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE const char* StrWrap28_Get_140522C00(const StrWrap28* self)
{
    const char* s = "";
    if (self->len)
        s = self->buf;
    return s;
}
} // namespace VguiStrW5J
