// VGUI: fires action signals and handles URL commands for vgui::Button.
#include "tier0/platform.h"

namespace
{
struct KeyValues
{
    byte reserved[3], low;
    byte pad[0x14];
    int integer;
    byte pad2[12];
    byte type, flags;
    u16 high;
};
struct Keys
{
    struct Methods
    {
        void* reserved[4];
        const char* (*Name)(Keys*, int);
    }* methods;
};
struct Button
{
    struct Methods
    {
        void* slots[56];
        void (*PostAction)(Button*, KeyValues*);
    }* methods;
    byte reserved[0x320];
    KeyValues* command;
};
extern "C" Keys g_KeySystem_141F105C0;
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" void SetString_140474FD0(KeyValues*, const char*);

struct System
{
    struct Methods
    {
        void* slots[3];
        void (*Execute)(System*, const char*, const char*);
    }* methods;
};
extern "C" System* g_System_14D40B370;
extern "C" const char* Find_14119E548(const char*, const char*);
extern "C" KeyValues* CopyAction_140475760(KeyValues*);
extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" void* _alloca(size_t);

static FORCEINLINE bool UrlPrefix(const char* text)
{
    const char* prefix = "url ";
    size_t offset = size_t(text) - size_t(prefix);
    size_t left = 4;
    do
    {
        int a = *reinterpret_cast<const char*>(size_t(prefix) + offset);
        --left;
        int b = *prefix++;
        if (a != b)
        {
            if (a >= 'a' && a <= 'z') a -= 32;
            if (b >= 'a' && b <= 'z') b -= 32;
            if (a != b)
                return false;
        }
        if (!a)
            break;
    } while (left);
    return true;
}
}

// @decomp va=0x140498f70 symbol=Button_FireActionSignal_140498F70 status=cleaned name=vgui::Button::FireActionSignal subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Button_FireActionSignal_140498F70(Button* self)
{
    auto kv = self->command;
    if (!kv)
        return;
    auto name = g_KeySystem_141F105C0.methods->Name(&g_KeySystem_141F105C0, (kv->high << 8) | kv->low);
    if (!Compare_140466D30(name, "command"))
    {
        auto text = GetString_140474AE0(self->command, "command", "");
        if (UrlPrefix(text) && Find_14119E548(text, "://"))
        {
            auto system = g_System_14D40B370;
            auto methods = system->methods;
            methods->Execute(system, "open", GetString_140474AE0(self->command, "command", "      ") + 4);
        }
        if (text[0] == '#' && text[1] == '#')
        {
            text += 2;
            if (auto end = Find_14119E548(text, "##"))
            {
                auto copy = CopyAction_140475760(self->command);
                size_t len = end - text;
                char* command = (char*)_alloca((len + 16) & ~size_t(15));
                Format_14047CBE0(command, len + 1, "%.*s", len, text);
                if (auto field = FindKey_1404744E0(copy, "command", true))
                    SetString_140474FD0(field, command);
                self->methods->PostAction(self, copy);
                return;
            }
        }
    }
    self->methods->PostAction(self, CopyAction_140475760(self->command));
}
