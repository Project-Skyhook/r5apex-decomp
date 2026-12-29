// @decomp-flags /Od /fp:precise
// vgui::TextEntry KeyValues settings application
#include "tier0/platform.h"

namespace
{
struct Entry;
struct KeyValues;
struct Methods
{
    void* gap0[26];
    int (*scheme)(Entry*);
    bool (*proportional)(Entry*);
    void* gap1[251];
    void (*setFont)(Entry*, int);
    void (*setRuiFont)(Entry*, u16);
    void* gap2;
    void (*setHeight)(Entry*, int);
    void (*setMinimum)(Entry*, int);
    void (*hideText)(Entry*, bool);
    void (*editable)(Entry*, bool);
    void* gap3[4];
    void (*setMultiline)(Entry*, bool);
    bool (*multiline)(Entry*);
    void* gap4;
    void (*enableScroll)(Entry*, bool);
    void* gap5[3];
    void (*setMaxChars)(Entry*, int);
};

struct ConVar
{
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual bool hasFlags(int) = 0;
};

struct Entry
{
    Methods* methods;
    u8 panel[0x288];
    ConVar* variable;
    bool asFloat, asInt, updating, menu, special, consume;
    u8 gap[2];
    char title[64];
    char description[64];
    char whiteList[128];
    char blackList[128];
    bool input;
    u8 reserved;
    u16 font;
    int height;
    u8 state[0x104];
    bool selectOnce : 1;
    bool selectAlways : 1;
};

struct Scheme;
struct SchemeMethods
{
    void* gap[3];
    int (*font)(Scheme*, const char*, bool);
};
struct Scheme { SchemeMethods* methods; };
struct Manager;
struct ManagerMethods
{
    void* gap[9];
    Scheme* (*lookup)(Manager*, int);
};
struct Manager { ManagerMethods* methods; };
struct Surface;
struct SurfaceMethods
{
    void* gap[160];
    u16 (*font)(Surface*, const char*);
};
struct Surface { SurfaceMethods* methods; };
struct Console;
struct ConsoleMethods
{
    void* gap[16];
    ConVar* (*find)(Console*, const char*);
};
struct Console { ConsoleMethods* methods; };
using Listener = void (*)(void*, const char*, float, void*);
}

extern "C" void PanelSettings_1404CA510(Entry*, KeyValues*);
extern "C" bool Bool_1401FB0B0(KeyValues*, const char*, bool);
extern "C" int Int_1404748F0(KeyValues*, const char*, int);
extern "C" const char* String_140474AE0(KeyValues*, const char*, const char*);
extern "C" void Numeric_1404FCAE0(Entry*, bool);
extern "C" void Unicode_1404FCAC0(Entry*, bool);
extern "C" void Copy_14047CA90(char*, const char*, size_t);
extern "C" void Scroll_1404F8520(Entry*, bool);
extern "C" Manager* Manager_1401FD8D0();
extern "C" Surface* Surface_1401FD8E0();
extern "C" Console* Console_14D40B348;
extern "C" void VariableChanged_1404FBB00(void*, const char*, float, void*);
extern "C" void Remove_14046FE00(ConVar*, Listener, Entry*);
extern "C" void Subscribe_14046FD40(ConVar*, Listener, Entry*, bool);
extern "C" const char Key_textHidden_14138E368[];
extern "C" const char Key_editable_141327158[];
extern "C" const char Key_maxchars_1413866C8[];
extern "C" const char Key_allowRightClickMenu_14138E378[];
extern "C" const char Key_allowSpecialCharacters_14138E390[];
extern "C" const char Key_selectOnFocus_14138E3A8[];
extern "C" const char Key_NumericInputOnly_14138E3B8[];
extern "C" const char Key_unicode_14138E5C8[];
extern "C" const char Key_empty_141324120[];
extern "C" const char Key_charWhiteList_14138E5D0[];
extern "C" const char Key_charBlackList_14138E5E0[];
extern "C" const char Key_multiline_14138E5F0[];
extern "C" const char Key_font_141345658[];
extern "C" const char Key_ruiFontHeight_14138E600[];
extern "C" const char Key_ruiMinFontHeight_14138E610[];
extern "C" const char Key_ruiFont_14138E628[];
extern "C" const char Key_keyboardTitle_14138E630[];
extern "C" const char Key_keyboardDescription_14138E640[];
extern "C" const char Key_showConVarAsFloat_14138E658[];
extern "C" const char Key_showConVarAsInt_14138E670[];
extern "C" const char Key_syncedConVar_14138E680[];

// @decomp va=0x1404fbca0 symbol=TextEntry_ApplySettings status=cleaned name=vgui::TextEntry::ApplySettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_ApplySettings(Entry* self, KeyValues* settings)
{
    PanelSettings_1404CA510(self, settings);
    self->methods->hideText(self, Bool_1401FB0B0(settings, Key_textHidden_14138E368, false));
    self->methods->editable(self, Bool_1401FB0B0(settings, Key_editable_141327158, true));
    self->methods->setMaxChars(self, Int_1404748F0(settings, Key_maxchars_1413866C8, -1));
    self->menu = Bool_1401FB0B0(settings, Key_allowRightClickMenu_14138E378, true);
    self->special = Bool_1401FB0B0(settings, Key_allowSpecialCharacters_14138E390, true);
    self->selectOnce = self->selectAlways = Bool_1401FB0B0(settings, Key_selectOnFocus_14138E3A8, false);
    Numeric_1404FCAE0(self, Bool_1401FB0B0(settings, Key_NumericInputOnly_14138E3B8, false));
    Unicode_1404FCAC0(self, Bool_1401FB0B0(settings, Key_unicode_14138E5C8, false));
    Copy_14047CA90(self->whiteList, String_140474AE0(settings, Key_charWhiteList_14138E5D0, Key_empty_141324120), 128);
    Copy_14047CA90(self->blackList, String_140474AE0(settings, Key_charBlackList_14138E5E0, Key_empty_141324120), 128);
    self->methods->setMultiline(self, Bool_1401FB0B0(settings, Key_multiline_14138E5F0, false));
    if (self->methods->multiline(self))
    {
        self->methods->enableScroll(self, true);
        Scroll_1404F8520(self, false);
        self->consume = false;
    }

    const char* font = String_140474AE0(settings, Key_font_141345658, nullptr);
    if (font && font[0])
    {
        Manager* manager = Manager_1401FD8D0();
        Scheme* scheme = manager->methods->lookup(manager, self->methods->scheme(self));
        int handle = scheme->methods->font(scheme, font, self->methods->proportional(self));
        if (handle)
            self->methods->setFont(self, handle);
        else
        {
            int fallback = scheme->methods->font(scheme, font, !self->methods->proportional(self));
            // The fallback lookup survives in this build, but no font is applied.
            if (!fallback) {}
        }
    }

    self->height = Int_1404748F0(settings, Key_ruiFontHeight_14138E600, 28);
    int minimum = Int_1404748F0(settings, Key_ruiMinFontHeight_14138E610, 16);
    const char* rui = String_140474AE0(settings, Key_ruiFont_14138E628, nullptr);
    if (rui && rui[0])
    {
        Surface* surface = Surface_1401FD8E0();
        self->font = surface->methods->font(surface, rui);
        self->methods->setRuiFont(self, self->font);
        self->methods->setHeight(self, self->height);
        self->methods->setMinimum(self, minimum);
    }
    Copy_14047CA90(self->title, String_140474AE0(settings, Key_keyboardTitle_14138E630, Key_empty_141324120), 64);
    Copy_14047CA90(self->description, String_140474AE0(settings, Key_keyboardDescription_14138E640, Key_empty_141324120), 64);
    if (self->variable)
    {
        Remove_14046FE00(self->variable, VariableChanged_1404FBB00, self);
        self->variable = nullptr;
    }
    self->asFloat = Bool_1401FB0B0(settings, Key_showConVarAsFloat_14138E658, false);
    self->asInt = Bool_1401FB0B0(settings, Key_showConVarAsInt_14138E670, false);
    const char* name = String_140474AE0(settings, Key_syncedConVar_14138E680, nullptr);
    if (name && name[0])
    {
        self->variable = Console_14D40B348->methods->find(Console_14D40B348, name);
        if (self->variable)
        {
            Subscribe_14046FD40(self->variable, VariableChanged_1404FBB00, self, true);
            // The retail build retains both condition evaluations without their bodies.
            if (self->input) {}
            if (self->variable->hasFlags(0x1000)) {}
        }
    }
}
