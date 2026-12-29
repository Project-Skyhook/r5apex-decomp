#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Manager
{
    struct Methods
    {
        void* pad[2];
        void (*SetPos)(Manager*, void*, int, int);
        void (*GetPos)(Manager*, void*, int&, int&);
        void* skip[7];
        void (*SetSize)(Manager*, void*, int, int);
        void (*GetSize)(Manager*, void*, int&, int&);
    }* methods;
};
extern "C" Manager* Manager_14D40B358;
struct Choice
{
    byte data[72];
};
struct Localize
{
    struct Methods
    {
        void* pad[11];
        const wchar_t* (*Find)(Localize*, const char*);
        void* slot;
        int (*ToUnicode)(Localize*, const char*, wchar_t*, int);
    }* methods;
};
struct Surface
{
    struct Methods
    {
        byte pad[0x2e0];
        int (*GetCharacterWidth)(Surface*, int, wchar_t);
        void (*GetTextSize)(Surface*, int, const wchar_t*, int&, int&);
    }* methods;
};
extern "C" Localize* Localize_14D40B388;
extern "C" Surface* Surface_14D40B3B0;
extern "C" const char* Text_14047FB40(Choice*);
extern "C" wchar_t* CopyText_1411BC214(wchar_t*, const wchar_t*, size_t);
struct Panel
{
    struct Methods
    {
        void* (*GetHandle)(Panel*);
    }* methods;
    byte pad[0x474 - 8];
    int inset;
    byte gap[0x20];
    int font;
    int arrowFont;
    byte reserve[8];
    int selected;
    byte extra[0x548 - 0x4ac];
    Choice* choices;
    byte padding[0x10];
    int count;
    FORCEINLINE void GetSize(int& w, int& h)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetSize(m, methods->GetHandle(this), w, h);
    }
    FORCEINLINE int Width(int& w, int& h) { GetSize(w, h); return w; }
    FORCEINLINE int Height(int& w, int& h) { GetSize(w, h); return h; }
};
}

// @decomp va=0x1409454e0 symbol=GetSelectionPos_1409454E0 status=cleaned name=GetSelectionPos subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool GetSelectionPos_1409454E0(Panel* self, int& __restrict x, int& y)
{
    // Preserve the selected index and the stride calculation in separate
    // temporaries. The carry-free additions leave both values unchanged.
    unsigned index;
    _addcarry_u32(0, self->selected, 0, &index);
    if (int(index) < 0 || int(index) >= self->count)
        return false;

    wchar_t text[512];
    u64 offset;
    _addcarry_u64(0, static_cast<u64>(int(index)) * (sizeof(Choice) / sizeof(u64)), 0, &offset);
    auto* item = reinterpret_cast<Choice*>(reinterpret_cast<byte*>(self->choices) + offset * sizeof(u64));
    auto* table = Localize_14D40B388->methods;
    auto* localized = table->Find(Localize_14D40B388, Text_14047FB40(item));
    if (!localized)
    {
        item = &self->choices[self->selected];
        table = Localize_14D40B388->methods;
        table->ToUnicode(Localize_14D40B388, Text_14047FB40(item), text, sizeof(text));
    }
    else
    {
        CopyText_1411BC214(text, localized, 512);
        text[511] = 0;
    }

    struct Metrics { int aw, extra, th, ah; } m;
    int tw;
    Surface_14D40B3B0->methods->GetTextSize(Surface_14D40B3B0, self->font, text, tw, m.th);
    {
        int extent;
        x = self->Width(extent, m.extra) - self->inset - tw;
    }
    if (self->arrowFont)
    {
        Surface_14D40B3B0->methods->GetTextSize(Surface_14D40B3B0, self->arrowFont, L"3", m.aw, m.ah);
        x -= m.aw;
    }
    else
    {
        int width = Surface_14D40B3B0->methods->GetCharacterWidth(Surface_14D40B3B0, self->font, L'<');
        x += 2 * (-width);
    }
    x += tw / 2;
    {
        int extent;
        y = self->Height(m.extra, extent) / 2;
    }
    return true;
}
