#include "tier0/platform.h"

namespace
{
struct PanelRef
{
    u8 reserved[0x28];
    u8* panel;
    void* pad;
    u8* context;
    u8 gap[0x168 - 0x40];
    void* handlers[7][4];
};
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" void* Retain_1410595E0(void*, void*);
}

// @decomp va=0x140986d10 symbol=RegisterPanelHandler_140986D10 status=cleaned name=RegisterPanelHandler subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void RegisterPanelHandler_140986D10(PanelRef* self, int type, void* callback)
{
    if (unsigned(type) <= 6)
    {
        void* vm = *reinterpret_cast<void**>(self->context + 0xfa20);
        unsigned slot;
        for (slot = 0; slot < 4; ++slot)
        {
            if (!self->handlers[type][slot])
                break;
        }
        if (slot >= 4)
        {
            using Name = const char* (*)(u8*);
            Warning_1408DDB70("Too many event handlers for event %d on \"%s\"", type,
                (*reinterpret_cast<Name**>(self->panel))[0xc0 / 8](self->panel));
            return;
        }
        self->handlers[type][slot] = Retain_1410595E0(vm, callback);
    }
    else
        Warning_1408DDB70("Invalid event type %d", type);
}
