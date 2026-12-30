#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* slots[38];
        void (*SetVisible)(Panel*, bool);
    }* methods;
};

struct PanelGroup
{
    Panel** panels;
    byte reserved[16];
    int count;
};

struct GroupControl
{
    byte pad[0x380];
    PanelGroup groups[7];
    unsigned visible;
};
}

// @decomp va=0x14049a200 symbol=SetPanelGroupVisible status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SetPanelGroupVisible(GroupControl* self, int bit, bool on)
{
    unsigned mask = 1u << bit;
    if (on)
    {
        if (!(self->visible & mask))
        {
            self->visible |= 1u << bit;
            for (int i = 0; i < self->groups[bit].count; ++i)
            {
                Panel* panel = self->groups[bit].panels[i];
                panel->methods->SetVisible(panel, true);
            }
        }
    }
    else
    {
        if (self->visible & mask)
        {
            self->visible &= ~(1u << bit);
            for (int i = 0; i < self->groups[bit].count; ++i)
            {
                Panel* panel = self->groups[bit].panels[i];
                panel->methods->SetVisible(panel, false);
            }
        }
    }
}
