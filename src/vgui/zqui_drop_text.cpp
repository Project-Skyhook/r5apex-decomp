// VGUI: handles dropped text payloads in vgui::TextEntry.
// @decomp-flags /Od /fp:precise
#include "tier0/platform.h"
#include <wchar.h>
#include <malloc.h>

namespace
{
struct KeyValues;
struct TextEntry
{
    struct Methods
    {
        void* slots[240];
        void (*SetWide)(TextEntry*, const wchar_t*);
    }* methods;
    byte reserved[0x420];
    byte text[0xa8];
    bool changed;
};
extern "C" int Length_1401E9530(void*);
extern "C" KeyValues** At_140480FE0(void*, int);
extern "C" const wchar_t* GetWide_140474C80(KeyValues*, const char*, const wchar_t*);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" void Notify_1404FB710(TextEntry*);
extern "C" void Fill_14047C3A0(void*, int, size_t);
extern "C" wchar_t* Data_1404E1990(void*);
extern "C" wchar_t* Copy_1411BC214(wchar_t*, const wchar_t*, size_t);
extern "C" wchar_t* Append_1411C32D4(wchar_t*, const wchar_t*, size_t);
}

// @decomp va=0x1404fd950 symbol=TextEntry_DropText_1404FD950 status=cleaned name=TextEntry_DropText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_DropText_1404FD950(TextEntry* self, void* messages)
{
    if (Length_1401E9530(messages) != 1)
        return;
    KeyValues* message = *At_140480FE0(messages, 0);
    const wchar_t* text = GetWide_140474C80(message, "text", L"");
    if (!text || !text[0])
        return;
    const char* command = GetString_140474AE0(message, "command", "");
    if (!Compare_140466D30(command, "replace") || !Compare_140466D30(command, "default"))
    {
        self->methods->SetWide(self, text);
        self->changed = true;
        Notify_1404FB710(self);
    }
    else if (!Compare_140466D30(command, "append"))
    {
        size_t length = wcslen(text);
        size_t current = Length_1401E9530(self->text);
        size_t size = (length + current + 1) * sizeof(wchar_t);
        auto* buffer = static_cast<wchar_t*>(_alloca((size + 15) & ~size_t(15)));
        Fill_14047C3A0(buffer, 0, size);
        Copy_1411BC214(buffer, Data_1404E1990(self->text), current);
        Append_1411C32D4(buffer, text, wcslen(text));
        buffer[length + current] = 0;
        self->methods->SetWide(self, buffer);
        self->changed = true;
        Notify_1404FB710(self);
    }
    else if (!Compare_140466D30(command, "prepend"))
    {
        size_t length = wcslen(text);
        size_t current = Length_1401E9530(self->text);
        size_t size = (length + current + 1) * sizeof(wchar_t);
        auto* buffer = static_cast<wchar_t*>(_alloca((size + 15) & ~size_t(15)));
        Fill_14047C3A0(buffer, 0, size);
        Copy_1411BC214(buffer, text, wcslen(text));
        Append_1411C32D4(buffer, Data_1404E1990(self->text), current);
        buffer[length + current] = 0;
        self->methods->SetWide(self, buffer);
        self->changed = true;
        Notify_1404FB710(self);
    }
}
