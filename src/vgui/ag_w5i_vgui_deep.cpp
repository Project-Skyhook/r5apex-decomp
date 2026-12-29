// VGUI panel child layout propagation and SectionedListPanel scheme application.
#include "tier0/platform.h"
#include <stdlib.h>

namespace
{
struct Panel;
struct PanelManager
{
    struct Methods
    {
        void*  slots0[0x108 / 8];
        s32    (*GetChildCount)(PanelManager*, void*);
        void*  (*GetChild)(PanelManager*, void*, s32);
        void*  slots1[(0x270 - 0x118) / 8];
        Panel* (*Resolve)(PanelManager*, void*, void*);
    }* methods;
};

struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots0[(0x240 - 0x08) / 8];
        void  (*InvalidateLayout)(Panel*, bool, bool);
    }* methods;
    u8  pad_08[0xf8];
    u8  flags100; // +0x100
};

struct Color926 { u32 rgba; };
struct Scheme926
{
    struct Methods
    {
        void*       slot0;
        const char* (*GetResourceString)(Scheme926*, const char*);
        void*       (*GetBorder)(Scheme926*, const char*);
    }* methods;
};

struct SecEntry
{
    u8* panel; // +0x00
    u8  pad_08[0x04];
    s32 next;  // +0x0c
};
static_assert(sizeof(SecEntry) == 0x10, "SecEntry size");

struct SectionedListFixed
{
    struct Methods
    {
        void*     slots0[0x210 / 8];
        void      (*SetBgColor)(SectionedListFixed*, Color926);
        void*     slots1[(0x250 - 0x218) / 8];
        void      (*SetBorder)(SectionedListFixed*, void*);
        void*     slots2[(0x2E0 - 0x258) / 8];
        Color926* (*GetSchemeColor)(SectionedListFixed*, Color926*, const char*, Color926, Scheme926*);
    }* methods;
    u8        pad_08[0xdc];
    Color926  bgE4;     // +0xe4
    u8        pad_e8[0x1d0];
    SecEntry* sections; // +0x2b8
    u8        pad_2c0[0x10];
    s32       head2D0;  // +0x2d0
    u8        pad_2d4[0xbc];
    float     maxVel390;// +0x390
    u8        pad_394[0x0c];
    float     dead3A0;  // +0x3a0
    u8        pad_3a4;
    u8        flag3A5;  // +0x3a5
};

extern "C"
{
    extern PanelManager* g_PanelManager_14D40B358;
    extern u8            g_Module_167F4FAF0;

    void Panel_ApplyScheme_1404C98C0(SectionedListFixed* self, Scheme926* scheme);
}
} // namespace

// @decomp va=0x14049ee30 size=204 symbol=Panel_RepaintChildren_14049EE30 status=cleaned name=shared_vfunc_49ee30 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_RepaintChildren_14049EE30(Panel* panel)
{
    panel->methods->InvalidateLayout(panel, false, false);
    for (s32 i = 0; ; ++i)
    {
        PanelManager* mgr = g_PanelManager_14D40B358;
        s32 count = mgr ? mgr->methods->GetChildCount(mgr, panel->methods->Handle(panel)) : 0;
        if (i >= count)
            break;
        mgr = g_PanelManager_14D40B358;
        auto* methods = mgr->methods;
        void* handle = methods->GetChild(mgr, panel->methods->Handle(panel), i);
        Panel* child = methods->Resolve(mgr, handle, &g_Module_167F4FAF0);
        if (child && (child->flags100 & 0x0fu))
            child->methods->InvalidateLayout(child, false, false);
    }
}

// @decomp va=0x1404e9200 size=261 symbol=SectionedListPanel_ApplyScheme_1404E9200 status=cleaned name=vgui::SectionedListPanel::vfunc_94 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SectionedListPanel_ApplyScheme_1404E9200(SectionedListFixed* self, Scheme926* scheme)
{
    Panel_ApplyScheme_1404C98C0(self, scheme);
    Color926 c;
    self->methods->SetBgColor(self, *self->methods->GetSchemeColor(self, &c, "SectionedListPanel.BgColor", self->bgE4, scheme));
    self->methods->SetBorder(self, scheme->methods->GetBorder(scheme, "ButtonDepressedBorder"));
    for (s32 i = self->head2D0; i != -1; i = self->sections[i].next)
        self->sections[i].panel[0x38a] = self->flag3A5;
    self->dead3A0 = static_cast<float>(atof(scheme->methods->GetResourceString(scheme, "SectionedListPanel.JoystickDeadZone")));
    self->maxVel390 = static_cast<float>(atof(scheme->methods->GetResourceString(scheme, "SectionedListPanel.MaxScrollVel")));
}
