#include <float.h>
#include "tier0/platform.h"

namespace {
struct Label;
struct Methods
{
    void* slots[5];
    void (*Repaint)(Label*);
    void* slots2[66];
    void (*Layout)(Label*, bool, bool);
    void* slots3[176];
    void (*Size)(Label*, bool);
    void* slots250[6];
    void (*SetHotkey)(Label*, u16);
    void* slots4[15];
    u16 (*FindWide)(Label*, const wchar_t*);
    u16 (*FindNarrow)(Label*, const char*);
};
struct Localize
{
    struct Table
    {
        void* slots[11];
        const wchar_t* (*Find)(Localize*, const char*);
        void* unused;
        int (*Convert)(Localize*, const char*, wchar_t*, int);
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
    byte pad3[0x21];
    bool wrap, currentWrap, center, currentCenter;
};
extern "C" void SetText_1404FEE10(Image*, const char*, const char**, int);
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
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
struct KeyValues;
struct Panel {
    struct Methods {
        void* a[24];
        const char* (*Name)(Panel*);
        const char* (*Class)(Panel*);
        void* b[70];
        void (*Settings)(Panel*, KeyValues*);
    }* methods;
};
struct Entry {
    struct Methods {
        void* a[240];
        void (*Text)(Entry*, const wchar_t*);
    }* methods;
};
struct Check {
    struct Methods {
        void* a[280];
        void (*Set)(Check*, int);
    }* methods;
};
struct Toggle {
    byte pad[0x770];
    Check* control;
};
struct Field {
    void* panel;
    Entry* entry;
    Toggle* toggle;
    Label* label;
    char key[64];
    int type;
};
struct Fields {
    Field* data;
    s64 capacity, grow;
    int size;
    int reserved;
    KeyValues* config;
};
struct Dialog {
    byte pad[0x3d8];
    Label* title;
    byte gap[16];
    Fields* fields;
};
extern "C" KeyValues* Find_1404744E0(KeyValues*, const char*, bool);
extern "C" const char* Get_140474AE0(KeyValues*, const char*, const char*);
extern "C" int Integer_1411ADD80(const char*);
}

// @decomp va=0x1404946e0 symbol=Build_Read_1404946E0 status=cleaned name=vgui::BuildModeDialog::ReadPanel subsys=vgui_and_input
extern "C" void Build_Read_1404946E0(Dialog* self, Panel* panel)
{
    auto settings = Find_1404744E0(self->fields->config, panel->methods->Name(panel), true);
    panel->methods->Settings(panel, settings);
    for (int i = 0; i < self->fields->size; ++i)
    {
        auto value = Get_140474AE0(settings, self->fields->data[i].key, "");
        auto& field = self->fields->data[i];
        switch (field.type)
        {
        case 4:
        case 5:
        {
            int state = Integer_1411ADD80(value);
            auto check = field.toggle->control;
            check->methods->Set(check, state);
            break;
        }
        case 6:
            Update(field.label, value, nullptr, 0);
            break;
        default:
        {
            wchar_t wide[512];
            g_Localize_14D40B388->methods->Convert(g_Localize_14D40B388, value, wide, sizeof(wide));
            field.entry->methods->Text(field.entry, wide);
            break;
        }
        }
    }
    char title[512];
    Format_14047CBE0(title, sizeof(title), "%s: '%s'", panel->methods->Class(panel), panel->methods->Name(panel));
    Update(self->title, title, nullptr, 0);
    self->title->methods->Size(self->title, false);
}
