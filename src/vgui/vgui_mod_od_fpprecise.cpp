// @decomp-flags /Od /fp:precise
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <wchar.h>
#include <malloc.h>
#include <string.h>

// --- Merged from zqui_drop_text.cpp ---
namespace src_m0 {
// VGUI: handles dropped text payloads in vgui::TextEntry.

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
} // namespace src_m0

// --- Merged from zqui_set_text.cpp ---
namespace src_m1 {
// VGUI: sets narrow or localized text content on vgui::TextEntry.

namespace
{
struct TextEntry
{
    struct Methods
    {
        void* slots[240];
        void (*SetWide)(TextEntry*, const wchar_t*);
    }* methods;
    byte reserved[0x75c];
    bool localize;
};
struct Localize
{
    struct Methods
    {
        void* slots[11];
        const wchar_t* (*Find)(Localize*, const char*);
        void* unused;
        void (*Convert)(Localize*, const char*, wchar_t*, size_t);
    }* methods;
};
struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
extern "C" Localize* g_Localize_14D40B388;
extern "C" Allocator* g_pMemAlloc;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" wchar_t* Alloc_1401B31C0(size_t);
}

// @decomp va=0x1404f0410 symbol=TextEntry_SetText_1404F0410 status=cleaned name=TextEntry_SetText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_SetText_1404F0410(TextEntry* self, const char* text)
{
    if (!text)
        text = "";
    if (text[0] == '#' && self->localize)
    {
        const wchar_t* localized = g_Localize_14D40B388->methods->Find(g_Localize_14D40B388, text);
        if (localized)
        {
            self->methods->SetWide(self, localized);
            return;
        }
    }
    size_t length = strlen(text);
    if (length < 1023)
    {
        wchar_t buffer[1024];
        g_Localize_14D40B388->methods->Convert(g_Localize_14D40B388, text, buffer, sizeof(buffer));
        self->methods->SetWide(self, buffer);
    }
    else
    {
        size_t size = (length + 2) * sizeof(wchar_t);
        wchar_t* buffer = Alloc_1401B31C0(size);
        g_Localize_14D40B388->methods->Convert(g_Localize_14D40B388, text, buffer, size);
        self->methods->SetWide(self, buffer);
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        Allocator* allocator = g_pMemAlloc;
        allocator->methods->Free(allocator, buffer);
    }
}
} // namespace src_m1

// --- Merged from zqui_set_wide.cpp ---
namespace src_m2 {
// VGUI: replaces the wide-string buffer content on vgui::TextEntry.

namespace
{
struct Buffer { byte storage[32]; };
struct TextEntry
{
    struct Methods
    {
        void* slots[72];
        void (*Invalidate)(TextEntry*, bool, bool);
        void* pad[180];
        void (*ResetCursor)(TextEntry*);
        void* pad2[7];
        void (*ClearSelection)(TextEntry*);
        void* pad3[49];
        void (*SetChar)(TextEntry*, wchar_t, int);
    }* methods;
    byte reserved[0x294];
    bool allowSpecial;
    byte reserved2[0x183];
    bool allowNonAscii;
    byte pad[7];
    Buffer text, undo, breaks;
    byte pad2[0x48];
    bool changed;
    byte pad3[0x57];
    int dirtyLine;
};
extern "C" void Clear_1401E9D60(Buffer*);
extern "C" void Reserve_1404E19E0(Buffer*, int);
extern "C" bool IsSpecial_1404F05E0(wchar_t);
extern "C" void AppendChar_1404E19A0(Buffer*, const wchar_t*);
extern "C" void AddBreak_1401E9540(Buffer*, const int*);
}

// @decomp va=0x1404f0680 symbol=TextEntry_SetWide_1404F0680 status=cleaned name=TextEntry_SetWide subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_SetWide_1404F0680(TextEntry* self, const wchar_t* text)
{
    if (!text)
        text = L"";
    long long length = wcslen(text);
    Clear_1401E9D60(&self->text);
    Reserve_1404E19E0(&self->text, static_cast<int>(length));
    long long skipped = 0;
    for (long long i = 0; i < length; ++i)
    {
        if (text[i] == '\r')
        {
            ++skipped;
            continue;
        }
        if (!self->allowNonAscii && text[i] > 127)
        {
            ++skipped;
            continue;
        }
        if (!self->allowSpecial && IsSpecial_1404F05E0(text[i]))
        {
            ++skipped;
            continue;
        }
        AppendChar_1404E19A0(&self->text, &text[i]);
        self->methods->SetChar(self, text[i], static_cast<int>(i - skipped));
    }
    self->methods->ResetCursor(self);
    self->methods->ClearSelection(self);
    self->changed = false;
    self->dirtyLine = 0;
    Clear_1401E9D60(&self->breaks);
    int end = 999999;
    AddBreak_1401E9540(&self->breaks, &end);
    self->methods->Invalidate(self, false, false);
}
} // namespace src_m2
