#include <stddef.h>
#include "tier0/platform.h"

namespace HudScriptElements
{
struct Element
{
    u8 pad[0x2d4];
    int value;
};

// @decomp va=0x14095be00 symbol=HudElement_FieldAddress status=cleaned subsys=hud_and_rui
extern "C" size_t HudElement_FieldAddress(Element* element)
{
    size_t field = reinterpret_cast<size_t>(element) + offsetof(Element, value);
    if (!element)
        field = 0x324;
    return field;
}
}
