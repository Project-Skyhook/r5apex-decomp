#include "tier0/memalloc.h"

namespace
{
struct TextImage;
struct Frame
{
    struct Methods
    {
        void* (*Handle)(Frame*);
        void* pad[4];
        void (*Layout)(Frame*);
    }* methods;
    byte pad08[0x2f0];
    TextImage* caption;
};
struct Surface
{
    struct Methods
    {
        void* pad[62];
        void (*SetTitle)(Surface*, void*, const wchar_t*);
    }* methods;
};
struct Localize
{
    struct Methods
    {
        void* pad[13];
        int (*ToUnicode)(Localize*, const char*, wchar_t*, int);
        void* pad70;
        int (*Find)(Localize*, const char*);
        void* pad80[5];
        const wchar_t* (*Get)(Localize*, int);
    }* methods;
};
extern "C" Localize* g_Localize_14D40B388;
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" TextImage* CreateTextImage_1404FE4C0(void*, const char*);
extern "C" void SetText_1404FEE10(TextImage*, const char*, int, int);
extern "C" wchar_t* CopyText_1411BC214(wchar_t*, const wchar_t*, size_t);

static FORCEINLINE TextImage* Caption(Frame* self)
{
    TextImage* image = self->caption;
    if (!image)
    {
        void* memory = MemAlloc_Get()->AllocImpl(0x3c0);
        image = memory ? CreateTextImage_1404FE4C0(memory, "") : nullptr;
        self->caption = image;
    }
    return self->caption;
}

static FORCEINLINE void SetSurfaceTitle(Frame* self, const wchar_t* title)
{
    auto surface = g_Surface_14D40B3B0;
    auto methods = surface->methods;
    methods->SetTitle(surface, self->methods->Handle(self), title);
}
}

// @decomp va=0x1404a5e40 symbol=Frame_SetTitle status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Frame_SetTitle(Frame* self, const char* text, bool notify)
{
    SetText_1404FEE10(Caption(self), text, 0, 0);
    wchar_t title[128];
    title[0] = 0;
    auto localize = g_Localize_14D40B388;
    if (*text == '#')
    {
        int index = localize->methods->Find(localize, text + 1);
        if (index != -1)
        {
            localize = g_Localize_14D40B388;
            CopyText_1411BC214(title, localize->methods->Get(localize, index), 128);
        }
    }
    else
        localize->methods->ToUnicode(localize, text, title, sizeof(title));
    if (notify)
        SetSurfaceTitle(self, title);
    self->methods->Layout(self);
}
