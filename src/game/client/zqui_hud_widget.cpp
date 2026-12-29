#include <intrin.h>
#include <float.h>
#include "tier0/platform.h"

namespace {
struct Label;
struct Methods
{
    void* slots[5];
    void (*Repaint)(Label*);
    void* slots2[18];
    const char* (*Name)(Label*);
    void* slots25[47];
    void (*Layout)(Label*, bool, bool);
    void* slots3[66];
    void (*Resize)(Label*);
    void* slots140[53];
    bool (*IsLabel)(Label*);
    bool (*IsButton)(Label*);
    void* slots195[6];
    bool (*IsTextEntry)(Label*);
    bool (*IsRichText)(Label*);
    void* slots203[36];
    void (*EntryText)(Label*, const char*);
    void (*RichText)(Label*, const char*);
    void* slots241[15];
    void (*SetHotkey)(Label*, u16);
    void* slots4[4];
    void (*Scroll)(Label*);
    void* slots262[10];
    u16 (*FindWide)(Label*, const wchar_t*);
    u16 (*FindNarrow)(Label*, const char*);
};
struct Localize
{
    struct Table
    {
        void* slots[11];
        const wchar_t* (*Find)(Localize*, const char*);
    }* methods;
};
extern "C" Localize* g_Localize_14D40B388;
struct Image;
struct Label
{
    Methods* methods;
    byte pad[0x280];
    Image* text;
    void* images;
    s64 capacity, grow;
    int count;
    byte pad2[12];
    void* font;
    int style;
    int index;
    void* unused;
    s64 target;
    byte pad3[0x1e];
    bool fit, autoWidth, reserved;
    bool wrap, currentWrap, center, currentCenter;
};
extern "C" void SetText_1404FEE10(Image*, const char*, const char**, int);
static FORCEINLINE void Update(Label* label, const char* token, const char** args, int count)
{
    SetText_1404FEE10(label->text, token, args, count);
    auto methods = label->methods;
    methods->SetHotkey(label, *token == '#'
        ? label->methods->FindWide(label, g_Localize_14D40B388->methods->Find(g_Localize_14D40B388, token))
        : label->methods->FindNarrow(label, token));
    label->currentWrap = label->wrap;
    label->currentCenter = label->center;
    label->methods->Layout(label, false, false);
    label->methods->Repaint(label);
}
struct Widget {
    byte pad[0x28];
    Label* panel;
};
extern "C" void Text_1404AB740(Label*, const char*, const char**, s64);
extern "C" void Resize_140500DC0(Image*);
extern "C" void Refresh_1405010A0(Image*);
extern "C" void Button_1404AE190(Label*);
extern "C" void Update_1404C40C0(Label*);
extern "C" void Error_1408DDB70(const char*, ...);
}

// @decomp va=0x140980c10 symbol=Hud_Widget_140980C10 status=cleaned name=HudWidget::SetText subsys=hud_and_rui
extern "C" void Hud_Widget_140980C10(Widget* self, const char* token, const char** args, s64 count)
{
    if (self->panel->methods->IsLabel(self->panel))
    {
        auto label = self->panel;
        if (!count)
            Update(label, token, nullptr, 0);
        else
            Text_1404AB740(label, token, args, count);
        label->methods->Resize(label);
        if (label->fit || label->autoWidth)
            Resize_140500DC0(label->text);
        Refresh_1405010A0(label->text);
        return;
    }
    bool entry = self->panel->methods->IsTextEntry(self->panel);
    auto panel = self->panel;
    if (entry)
    {
        if (!count)
            panel->methods->EntryText(panel, token);
    }
    else if (panel->methods->IsButton(panel))
    {
        auto label = self->panel;
        if (!count)
            Update(label, token, nullptr, 0);
        else
            Text_1404AB740(label, token, args, count);
        Button_1404AE190(label);
    }
    else if (self->panel->methods->IsRichText(self->panel))
    {
        auto label = self->panel;
        if (count)
            Error_1408DDB70("RichText vgui widgets don't support args.");
        else
        {
            label->methods->RichText(label, token);
            Update_1404C40C0(label);
            label->methods->Scroll(label);
        }
    }
    else
        Error_1408DDB70("No textEntry, label, or button element with name '%s'.", self->panel->methods->Name(self->panel));
}
