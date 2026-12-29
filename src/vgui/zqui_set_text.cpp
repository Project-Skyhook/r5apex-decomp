// VGUI: sets narrow or localized text content on vgui::TextEntry.
// @decomp-flags /Od /fp:precise
#include "tier0/platform.h"
#include <string.h>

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
