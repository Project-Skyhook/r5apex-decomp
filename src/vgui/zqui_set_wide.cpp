// VGUI: replaces the wide-string buffer content on vgui::TextEntry.
// @decomp-flags /Od /fp:precise
#include "tier0/platform.h"
#include <wchar.h>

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
