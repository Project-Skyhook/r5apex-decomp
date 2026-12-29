// W14 VGUI2 panel visibility/flag helper.

#include <stdint.h>

struct PanelFlagsBC
{
    uint8_t m_b00; // +0x00
    uint8_t m_b01; // +0x01
    uint8_t m_b02; // +0x02
};

struct PanelFlagObjBC
{
    void** vtable;
    uint8_t pad008[0x28];
    PanelFlagsBC* m_pFlags; // +0x30

    void SetFlag(int a, int b, int c)
    {
        typedef void (*Fn)(PanelFlagObjBC*, int, int, int);
        (*(Fn*)((uint8_t*)vtable + 0x680))(this, a, b, c);
    }
};

// @decomp va=0x1404d02a0 symbol=Panel_SetFlag4d02a0 status=matched name=shared_vfunc_4d02a0 subsys=vgui_and_input
extern "C" void Panel_SetFlag4d02a0(PanelFlagObjBC* self, bool bVal)
{
    if (!bVal && self->m_pFlags->m_b02)
    {
        self->SetFlag(0, -1, 0);
    }
    self->m_pFlags->m_b00 = bVal;
}
