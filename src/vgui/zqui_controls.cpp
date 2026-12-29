// VGui: mouse press handlers and AnalogBar/ProgressBar KeyValues settings readers.
#include "tier0/platform.h"

namespace
{
struct Button
{
    struct Methods
    {
        void* (*Handle)(Button*);
        void* slots0[4];
        void (*Repaint)(Button*);
        void* slots1[57];
        bool (*IsEnabled)(Button*);
        void* slots2[222];
        void (*SetSelected)(Button*, bool);
        void* slots3[7];
        bool (*IsCaptureEnabled)(Button*);
        void* slots4[3];
        bool (*IsClickEnabled)(Button*, int);
    }* methods;
};

struct Input
{
    struct Methods
    {
        void* slots[2];
        void (*SetMouseCapture)(Input*, void*);
    }* methods;
};
extern "C" Input* g_Input_14D40B3B8;

FORCEINLINE void MousePressed(Button* button, int code)
{
    if (button->methods->IsEnabled(button) && button->methods->IsClickEnabled(button, code)
        && button->methods->IsCaptureEnabled(button))
    {
        button->methods->SetSelected(button, true);
        button->methods->Repaint(button);
        auto input = g_Input_14D40B3B8;
        input->methods->SetMouseCapture(input, button->methods->Handle(button));
    }
}

struct Bar
{
    byte reserved[0x284];
    float value;
    byte pad[0x10];
    const char* variable;
};
struct KeyValues
{
    byte reserved[0x18];
    float value;
    byte pad[12];
    byte type;
};

extern "C" void Panel_GetSettings_1404CBD80(Bar*, KeyValues*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void SetString_140474FD0(KeyValues*, const char*);

FORCEINLINE void GetBarSettings(Bar* bar, KeyValues* settings, const char* name)
{
    Panel_GetSettings_1404CBD80(bar, settings);
    const float value = bar->value;
    if (auto entry = FindKey_1404744E0(settings, name, true))
    {
        entry->value = value;
        entry->type = 3;
    }
    if (auto variable = bar->variable)
    {
        if (auto entry = FindKey_1404744E0(settings, "variable", true))
            SetString_140474FD0(entry, variable);
    }
}
}

// @decomp va=0x1404a3470 symbol=MousePressed_1404A3470 status=cleaned name=MousePressed_4A3470 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MousePressed_1404A3470(Button* button, int code)
{
    MousePressed(button, code);
}

// @decomp va=0x1404e3800 symbol=MousePressed_1404E3800 status=cleaned name=MousePressed_4E3800 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MousePressed_1404E3800(Button* button, int code)
{
    MousePressed(button, code);
}

// @decomp va=0x1404838b0 symbol=AnalogBar_GetSettings_1404838B0 status=cleaned name=AnalogBar_GetSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void AnalogBar_GetSettings_1404838B0(Bar* bar, KeyValues* settings)
{
    GetBarSettings(bar, settings, "analogValue");
}

// @decomp va=0x1404d8300 symbol=ProgressBar_GetSettings_1404D8300 status=cleaned name=ProgressBar_GetSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ProgressBar_GetSettings_1404D8300(Bar* bar, KeyValues* settings)
{
    GetBarSettings(bar, settings, "progress");
}
