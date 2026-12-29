// Source Engine vgui: vgui::GuiMessageBox::MessageBox_SetText and vgui::GuiMessageBox::MessageBox_OnCommand helpers.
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
        void* (*Handle)(MessageBox*);
        void* slots0[55];
        void (*PostAction)(MessageBox*, void*);
        void* slots1[15];
        void (*InvalidateLayout)(MessageBox*, bool, bool);
        void* slots2[242];
        void (*Close)(MessageBox*);
    }* methods;
    byte reserved[0x3b0];
    Label* label;
    byte reserved2[0x18];
    void* okAction;
    void* cancelAction;
    byte reserved3[8];
    byte messageFlags;
};
struct Localize
{
    struct Methods
    {
        void* slots[11];
        const wchar_t* (*Find)(Localize*, const char*);
    }* methods;
};
struct Input
{
    struct Methods
    {
        void* slots0[21];
        void* (*GetModalPanel)(Input*);
        void* slot;
        void (*ClearModalPanel)(Input*);
    }* methods;
};
extern "C" Input* g_Input_14D40B3B8;
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" void* CopyAction_140475760(void*);
extern "C" Localize* g_Localize_14D40B388;
extern "C" void SetTextImage_1404FEE10(void*, const char*, const char**, int);
}

// @decomp va=0x1404bec80 symbol=MessageBox_SetText_1404BEC80 status=cleaned name=vgui::GuiMessageBox::MessageBox_SetText subsys=vgui_and_input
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



// @decomp va=0x1404be1b0 symbol=MessageBox_OnCommand_1404BE1B0 status=cleaned name=vgui::GuiMessageBox::MessageBox_OnCommand subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MessageBox_OnCommand_1404BE1B0(MessageBox* box, const char* command)
{
    auto input = g_Input_14D40B3B8;
    auto modal = input->methods->GetModalPanel(input);
    if (modal == box->methods->Handle(box))
    {
        input = g_Input_14D40B3B8;
        input->methods->ClearModalPanel(input);
    }
    void* action;
    if (!Compare_140466D30(command, "OnOk"))
        action = box->okAction;
    else if (!Compare_140466D30(command, "OnCancel"))
        action = box->cancelAction;
    else
        action = nullptr;

    if (action)
    {
        auto methods = box->methods;
        methods->PostAction(box, CopyAction_140475760(action));
    }
    if (!(box->messageFlags & 1))
        box->methods->Close(box);
}
