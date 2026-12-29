#include <string.h>
#include "tier0/platform.h"

namespace {
extern "C" const char* Language_140465100();
extern "C" char* CopyName_1411BD6D0(char*, const char*, size_t);
extern "C" void (*Acquire_1412969C0)(void*);
extern "C" void (*Release_1412969B0)(void*);
extern "C" void* g_LanguageLock_1641E4900;
struct Command
{
    struct Table {
        void* pad[11];
        int (*Find)(Command*, const char*);
    }* methods;
};
extern "C" Command cmd_141F07600;
extern "C" bool started_167208B0D;
static FORCEINLINE void GetLanguage(char* name)
{
    Acquire_1412969C0(&g_LanguageLock_1641E4900);
    auto current = Language_140465100();
    Release_1412969B0(&g_LanguageLock_1641E4900);
    CopyName_1411BD6D0(name, current, 64);
    name[63] = 0;
}
static FORCEINLINE bool HasParam(const char* name)
{
    Command* cmd = &cmd_141F07600;
    if (!started_167208B0D) cmd = nullptr;
    return cmd->methods->Find(cmd, name) != 0;
}

struct KeySystem
{
    struct Table {
        void* pad[4];
        const char* (*Lookup)(KeySystem*, int);
    }* methods;
};
extern "C" KeySystem keys_141F105C0;
struct KeyValues
{
    byte pad[3], low;
    byte pad2[0x26];
    u16 high;
    int reserved;
    KeyValues* next;
    KeyValues* child;
    FORCEINLINE const char* Name() {
        return keys_141F105C0.methods->Lookup(&keys_141F105C0, low | (high << 8));
    }
};
struct Fonts
{
    struct Table {
        void* pad[16];
        bool (*Add)(Fonts*, const char*);
        void (*Register)(Fonts*, const char*, const char*);
    }* methods;
};
struct Manager
{
    struct Table {
        void* pad[18];
        Fonts* (*Get)(Manager*);
    }* methods;
    FORCEINLINE Fonts* FontSystem() { return methods->Get(this); }
};
extern "C" Manager manager_141F0ACB0;
struct Scheme
{
    struct Table {
        void* pad[10];
        void (*Reload)(Scheme*, int);
    }* methods;
    byte pad[0x48];
    KeyValues* data;
};
extern "C" void Setup_140524E40(Scheme*, const char*);
extern "C" KeyValues* Find_1404744E0(KeyValues*, const char*, bool);
extern "C" const char* Value_140474AE0(KeyValues*, const char*, const char*);
extern "C" void LoadFont_140525170(Scheme*, const char*, bool);
extern "C" void Scheme_FontChars_140527310(Scheme*, const char*, KeyValues*);
}

// @decomp va=0x140524b10 symbol=LoadFonts_140524B10 status=cleaned name=vgui::Scheme::LoadFonts subsys=vgui_and_input
extern "C" void LoadFonts_140524B10(Scheme* self)
{
    char language[64];
    GetLanguage(language);
    if (HasParam("-tools")) {
        Setup_140524E40(self, language);
        if (auto list = Find_1404744E0(self->data, "BitmapFontFiles", true)) {
            for (auto item = list->child; item; item = item->next) {
                auto path = Value_140474AE0(item, nullptr, "");
                if (path && *path) {
                    auto fonts = manager_141F0ACB0.FontSystem();
                    if (fonts->methods->Add(fonts, path)) {
                        fonts = manager_141F0ACB0.FontSystem();
                        fonts->methods->Register(fonts, item->Name(), path);
                    }
                }
            }
        }
    }
    if (auto list = Find_1404744E0(self->data, "Fonts", true)) {
        for (auto item = list->child; item; item = item->next) {
            auto name = item->Name();
            auto mode = Value_140474AE0(item, "isproportional", "");
            if (mode && *mode) {
                if (!strcmp(mode, "only"))
                    LoadFont_140525170(self, name, true);
                else if (!strcmp(mode, "no"))
                    LoadFont_140525170(self, name, false);
                else
                    for (int i = 0; i < 2; ++i)
                        LoadFont_140525170(self, name, i != 0);
            } else {
                for (int i = 0; i < 2; ++i)
                    LoadFont_140525170(self, name, i != 0);
            }
        }
    }
    if (auto list = Find_1404744E0(self->data, "CriticalFonts", true)) {
        for (auto item = list->child; item; item = item->next) {
            auto name = item->Name();
            if (name && *name)
                Scheme_FontChars_140527310(self, name, item);
        }
    }
    self->methods->Reload(self, -1);
}
