// Source Engine vgui: vgui::Button::ApplySettings implementation.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct KeyValues
{
    byte reserved[8];
    const char* text;
    const wchar_t* wideText;
    union
    {
        int integer;
        float real;
    } value;
    byte reserved2[0xc];
    signed char type;
};


struct Button
{
    struct Methods
    {
        void* slots0[26];
        int (*GetScheme)(Button*);
        void* slots27[259];
        void (*SetSelected)(Button*, bool);
        void* slots287[10];
        void (*SetClickEnabled)(Button*, int, bool);
        void* slot298;
        void (*SetActivationType)(Button*, int);
        void* slot300;
        bool (*CanBeDefault)(Button*);
        void (*SetDefault)(Button*, int);
        void* slots303[13];
        void (*SetCommand)(Button*, const char*);
    }* methods;
    byte reserved[0x108 - 8];
    byte flags;
    byte reserved2[0x370 - 0x109];
    u16 armed, depressed, released;
    bool hasSelection, pad, rightClick, middleClick, doubleClick;
};

struct Scheme;
struct SchemeManager
{
    struct Methods
    {
        void* slots[9];
        Scheme* (*GetScheme)(SchemeManager*, int);
    }* methods;
};
struct SymbolTable;
extern "C" SchemeManager* g_SchemeManager_14D40B3A8;
extern "C" SymbolTable g_Symbols_1641E4FB0;
extern "C" void LabelApplySettings_1404AD440(Button*, KeyValues*);
extern "C" u16* AddSymbol_140480280(SymbolTable*, u16*, const char*);
extern "C" void ApplyChildGroup_1404998C0(Button*, KeyValues*, Scheme*, const char*, int);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" int ParseInteger_1411ADD80(const char*);
extern "C" int ParseWideInteger_1411ADD54(const wchar_t*);

static FORCEINLINE int ReadInt(KeyValues* value)
{
    switch (value->type)
    {
        case 1:
            return ParseInteger_1411ADD80(value->text);
        case 3:
            return static_cast<int>(value->value.real);
        case 5:
            return ParseWideInteger_1411ADD54(value->wideText);
        case 7:
            return 0;
        default:
            return value->value.integer;
    }
}
}



// @decomp va=0x140499450 symbol=Button_ApplySettings_140499450 status=cleaned name=vgui::Button::ApplySettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Button_ApplySettings_140499450(Button* self, KeyValues* settings)
{
    LabelApplySettings_1404AD440(self, settings);
    const char* text = GetString_140474AE0(settings, "command", "");
    if (*text)
        self->methods->SetCommand(self, text);
    KeyValues* value = FindKey_1404744E0(settings, "default", false);
    if (value && ReadInt(value) && self->methods->CanBeDefault(self))
        self->methods->SetDefault(self, 1);
    value = FindKey_1404744E0(settings, "selected", false);
    if (value)
    {
        int selected = ReadInt(value);
        if (selected != -1)
        {
            self->methods->SetSelected(self, selected != 0);
            self->hasSelection = true;
        }
    }
    u16 symbol;
    text = GetString_140474AE0(settings, "sound_armed", "");
    if (*text)
        self->armed = *AddSymbol_140480280(&g_Symbols_1641E4FB0, &symbol, text);
    text = GetString_140474AE0(settings, "sound_depressed", "");
    if (*text)
        self->depressed = *AddSymbol_140480280(&g_Symbols_1641E4FB0, &symbol, text);
    text = GetString_140474AE0(settings, "sound_released", "");
    if (*text)
        self->released = *AddSymbol_140480280(&g_Symbols_1641E4FB0, &symbol, text);

    text = GetString_140474AE0(settings, "consoleStyle", "");
    if (*text)
    {
        self->flags |= 8;
        self->methods->SetActivationType(self, 1);
    }
    auto* manager = g_SchemeManager_14D40B3A8;
    Scheme* scheme = manager->methods->GetScheme(manager, self->methods->GetScheme(self));
    if (!scheme)
        return;
    value = FindKey_1404744E0(settings, "rightClickEvents", false);
    self->rightClick = (value ? ReadInt(value) : 0) != 0;
    if (self->rightClick)
        self->methods->SetClickEnabled(self, 109, true);
    value = FindKey_1404744E0(settings, "middleClickEvents", false);
    self->middleClick = (value ? ReadInt(value) : 0) != 0;
    if (self->middleClick)
        self->methods->SetClickEnabled(self, 110, true);
    value = FindKey_1404744E0(settings, "doubleClickEvents", false);
    self->doubleClick = (value ? ReadInt(value) : 0) != 0;
    ApplyChildGroup_1404998C0(self, settings, scheme, "childGroupAlways", 0);
    ApplyChildGroup_1404998C0(self, settings, scheme, "childGroupNormal", 1);
    ApplyChildGroup_1404998C0(self, settings, scheme, "childGroupDisabled", 2);
    ApplyChildGroup_1404998C0(self, settings, scheme, "childGroupFocused", 3);
    ApplyChildGroup_1404998C0(self, settings, scheme, "childGroupSelected", 4);
    ApplyChildGroup_1404998C0(self, settings, scheme, "childGroupLocked", 5);
    ApplyChildGroup_1404998C0(self, settings, scheme, "childGroupNew", 6);
}
