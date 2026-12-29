#include "tier0/platform.h"

namespace
{
struct Label
{
    struct Methods
    {
        void* slots0[5];
        void (*OnTextChanged)(Label*);
        void* slots1[66];
        void (*InvalidateLayout)(Label*, bool, bool);
        void* slots2[183];
        void (*SetTextIndex)(Label*, u16);
        void* slots4[15];
        u16 (*SetWideText)(Label*, const wchar_t*);
        u16 (*SetNarrowText)(Label*, const char*);
    }* methods;
    byte reserved[0x280];
    void* image;
    byte reserved2[0x69];
    bool initialX, currentX, initialY, currentY;
};
struct MessageBox
{
    struct Methods
    {
        void* slots[72];
        void (*InvalidateLayout)(MessageBox*, bool, bool);
    }* methods;
    byte reserved[0x3b0];
    Label* label;
};
struct Localize
{
    struct Methods
    {
        void* slots[11];
        const wchar_t* (*Find)(Localize*, const char*);
    }* methods;
};
extern "C" Localize* g_Localize_14D40B388;
extern "C" void SetTextImage_1404FEE10(void*, const char*, const char**, int);
}

// @decomp va=0x1404bec80 symbol=MessageBox_SetText_1404BEC80 status=matched name=vgui::GuiMessageBox::vfunc_313 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MessageBox_SetText_1404BEC80(MessageBox* element, const char* text)
{
    auto label = element->label;
    SetTextImage_1404FEE10(label->image, text, nullptr, 0);
    auto methods = label->methods;
    u16 index;
    if (*text == '#')
    {
        auto translated = g_Localize_14D40B388->methods->Find(g_Localize_14D40B388, text);
        index = methods->SetWideText(label, translated);
    }
    else
        index = methods->SetNarrowText(label, text);
    methods->SetTextIndex(label, index);
    label->currentX = label->initialX;
    label->currentY = label->initialY;
    label->methods->InvalidateLayout(label, false, false);
    label->methods->OnTextChanged(label);
    element->methods->InvalidateLayout(element, false, false);
}

