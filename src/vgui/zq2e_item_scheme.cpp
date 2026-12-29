// @decomp-ltcg
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Scheme
{
    struct Methods
    {
        void* slot0;
        const char* (*GetResourceString)(Scheme*, const char*);
        void* slot2;
        int (*GetFont)(Scheme*, const char*, bool);
    }* methods;
};
struct Panels
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot30() = 0;
    virtual void Slot31() = 0;
    virtual void Slot32() = 0;
    virtual void Slot33() = 0;
    virtual void Slot34() = 0;
    virtual void Slot35() = 0;
    virtual void Slot36() = 0;
    virtual void Slot37() = 0;
    virtual void Slot38() = 0;
    virtual void Slot39() = 0;
    virtual void Slot40() = 0;
    virtual void Slot41() = 0;
    virtual void Slot42() = 0;
    virtual void Slot43() = 0;
    virtual void Slot44() = 0;
    virtual void Slot45() = 0;
    virtual void Slot46() = 0;
    virtual void Slot47() = 0;
    virtual void Slot48() = 0;
    virtual void Slot49() = 0;
    virtual void Slot50() = 0;
    virtual void Slot51() = 0;
    virtual void Slot52() = 0;
    virtual void Slot53() = 0;
    virtual void Slot54() = 0;
    virtual void Slot55() = 0;
    virtual void Slot56() = 0;
    virtual void SetCursorPriority(void*, int) = 0;
};
struct ListPanel
{
    byte reserved[0x37c];
    int font;
};
struct Color
{
    byte r, g, b, a;

    Color& operator=(const Color& src)
    {
        *reinterpret_cast<unsigned*>(this) = *reinterpret_cast<const unsigned*>(&src);
        return *this;
    }
};
struct Item
{
    struct Methods
    {
        void* (*GetVPanel)(Item*);
        void* slots1[26];
        bool (*IsProportional)(Item*);
        void* slots28[64];
        Color* (*GetColorOrDefault)(Item*, Color*, const char*, Color, Scheme*);
        Color* (*GetColor)(Item*, Color*, const char*, Scheme*);
        void* slots94[160];
        void (*SetFont)(Item*, int);
        void* slots255[10];
        void (*Update)(Item*);
    }* methods;
    byte pad[0xe4 - 8];
    Color bg;
    byte pad2[0x320 - 0xe8];
    ListPanel* owner;
    byte pad3[24];
    Color text, background, bright, selected, inactive;
    Color selectionBg, inactiveBg, hoverBg, columnBg;
};
extern "C" Panels* g_Panels_14D40B358;
extern "C" void ApplyLabelScheme_1404ACC20(Item*, Scheme*);
extern "C" int ParseInt_1411ADD80(const char*);
}

// @decomp va=0x1404e7270 symbol=ItemButton_ApplyScheme_1404E7270 status=cleaned name=vgui::CItemButton::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ItemButton_ApplyScheme_1404E7270(Item* self, Scheme* scheme)
{
    ApplyLabelScheme_1404ACC20(self, scheme);
    Panels* panels;
    {
        Color color;
        self->bright = *self->methods->GetColor(self, &color, "SectionedListPanel.BrightTextColor", scheme);
        self->selected = *self->methods->GetColor(self, &color, "SectionedListPanel.SelectedTextColor", scheme);
        self->inactive = *self->methods->GetColor(self, &color, "SectionedListPanel.OutOfFocusSelectedTextColor", scheme);
        self->selectionBg = *self->methods->GetColor(self, &color, "SectionedListPanel.SelectedBgColor", scheme);
        self->text = *self->methods->GetColor(self, &color, "SectionedListPanel.TextColor", scheme);
        self->background = *self->methods->GetColorOrDefault(self, &color, "SectionedListPanel.BgColor", self->bg, scheme);
        self->inactiveBg = *self->methods->GetColor(self, &color, "SectionedListPanel.OutOfFocusSelectedBgColor", scheme);
        self->hoverBg = *self->methods->GetColor(self, &color, "SectionedListPanel.MouseOverBgColor", scheme);
        Color* column = self->methods->GetColor(self, &color, "SectionedListPanel.ColumnBgColor", scheme);
        panels = g_Panels_14D40B358;
        self->columnBg = *reinterpret_cast<Color*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(column))));
    }

    reinterpret_cast<Panels*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(panels))))->SetCursorPriority(
        self->methods->GetVPanel(self),
        ParseInt_1411ADD80(scheme->methods->GetResourceString(scheme, "SectionedListPanel.ButtonCursorPriority")));
    if (self->owner->font)
        self->methods->SetFont(self, self->owner->font);
    else
    {
        const char* name = scheme->methods->GetResourceString(scheme, "SectionedListPanel.Font");
        int font = scheme->methods->GetFont(scheme, name, self->methods->IsProportional(self));
        if (font)
            self->methods->SetFont(self, font);
    }
    self->methods->Update(self);
}

