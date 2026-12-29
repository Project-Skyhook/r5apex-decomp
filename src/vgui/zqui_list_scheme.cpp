// @decomp-ltcg
// Source Engine vgui: vgui::ListPanel::ApplySchemeSettings implementation.
#include <string.h>
#include "tier0/platform.h"

namespace
{
struct Scheme
{
    struct Methods
    {
        void* slot0;
        const char* (*GetResourceString)(Scheme*, const char*);
        void* (*Border)(Scheme*, const char*);
        int (*GetFont)(Scheme*, const char*, bool);
    }* methods;
};
struct Color
{
    byte r, g, b, a;

    Color& operator=(const Color& src)
    {
        *reinterpret_cast<volatile unsigned*>(this) = *reinterpret_cast<const unsigned*>(&src);
        return *this;
    }
};

struct Image
{
    struct Methods
    {
        void* reserved[5];
        void (*SetColor)(Image*, Color);
        void* unused[32];
        void (*SetFont)(Image*, int);
    }* methods;
};

struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots1[26];
        bool (*IsProportional)(Panel*);
        void* slots28[38];
        void (*SetBgColor)(Panel*, Color);
        void* slots67[5];
        void (*InvalidateLayout)(Panel*, bool, bool);
        void* slot73;
        void (*SetBorder)(Panel*, void*);
        void* slots75[17];
        Color* (*GetColorOrDefault)(Panel*, Color*, const char*, Color, Scheme*);
        Color* (*GetColor)(Panel*, Color*, const char*, Scheme*);
        void* slots94[186];
        void (*SetFont)(Panel*, int);
    }* methods;
    byte reserved[0x358 - 8];
    Image* image;
    void* unused;
    Panel* child;
    byte pad[0x385 - 0x370];
    byte flags;
    byte pad2[0x3cc - 0x386];
    float maxScrollVelocity, joystickDeadZone;
    byte pad3[8];
    Color text, disabledText, selectedText, disabledSelectedText, selectedBg, mouseOverBg;
    byte pad4[12];
    Image* emptyImage;
};
struct PanelManager
{
    struct Methods
    {
        void* slots[57];
        void (*SetCursorPriority)(PanelManager*, void*, int);
    }* methods;
};
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" void ApplyPanelScheme_1404C98C0(Panel*, Scheme*);
extern "C" double ParseDouble_1411B2F0C(const char*);
extern "C" int ParseInteger_1411ADD80(const char*);
}

// @decomp va=0x1404b47e0 symbol=ListPanel_ApplyScheme_1404B47E0 status=matched name=vgui::ListPanel::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ListPanel_ApplyScheme_1404B47E0(Panel* self, Scheme* scheme)
{
    self->child->methods->InvalidateLayout(self->child, true, false);
    ApplyPanelScheme_1404C98C0(self, scheme);
    {
        Color color;
        self->methods->SetBgColor(self, *self->methods->GetColor(self, &color, "ListPanel.BgColor", scheme));
        self->methods->SetBorder(self, scheme->methods->Border(scheme, "ButtonDepressedBorder"));
        auto childMethods = self->child->methods;
        Color bg = *self->methods->GetColor(self, &color, "ListPanel.BgColor", scheme);
        childMethods->SetBgColor(self->child, bg);
        self->text = *self->methods->GetColor(self, &color, "ListPanel.TextColor", scheme);
        self->disabledText = *self->methods->GetColorOrDefault(self, &color, "ListPanel.DisabledTextColor", self->text, scheme);
        self->selectedText = *self->methods->GetColorOrDefault(self, &color, "ListPanel.SelectedTextColor", self->text, scheme);
        self->disabledSelectedText = *self->methods->GetColorOrDefault(self, &color, "ListPanel.DisabledSelectedTextColor", self->text, scheme);
        self->mouseOverBg = *self->methods->GetColor(self, &color, "ListPanel.MouseOverBgColor", scheme);
        self->selectedBg = *self->methods->GetColor(self, &color, "ListPanel.SelectedBgColor", scheme);
        auto emptyMethods = self->emptyImage->methods;
        Color empty = *self->methods->GetColor(self, &color, "ListPanel.EmptyListInfoTextColor", scheme);
        emptyMethods->SetColor(self->emptyImage, empty);
    }
    if (!(self->flags & 1))
    {
        self->methods->SetFont(self, scheme->methods->GetFont(scheme, "Default", self->methods->IsProportional(self)));
        auto emptyMethods = self->emptyImage->methods;
        int font = scheme->methods->GetFont(scheme, "Default", self->methods->IsProportional(self));
        emptyMethods->SetFont(self->emptyImage, font);
        auto methods = self->image->methods;
        font = scheme->methods->GetFont(scheme, "Default", self->methods->IsProportional(self));
        methods->SetFont(self->image, font);
    }
    self->joystickDeadZone = float(ParseDouble_1411B2F0C(scheme->methods->GetResourceString(scheme, "ListPanel.JoystickDeadZone")));
    float velocity = (float)ParseDouble_1411B2F0C(scheme->methods->GetResourceString(scheme, "ListPanel.MaxScrollVel"));
    self->maxScrollVelocity = velocity;
    auto manager = g_PanelManager_14D40B358;
    auto methods = manager->methods;
    int priority = ParseInteger_1411ADD80(scheme->methods->GetResourceString(scheme, "ListPanel.CursorPriority"));
    methods->SetCursorPriority(manager, self->methods->Handle(self), priority);
}
