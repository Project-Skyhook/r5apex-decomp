#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Manager
{
    struct Methods
    {
        void* pad00[12];
        void (*GetSize)(Manager*, void*, int*, int*);
    }* methods;
};
struct Surface
{
    struct Methods
    {
        void* pad00[13];
        void (*SetColor)(Surface*, u32);
        void* pad70[2];
        void (*FillRect)(Surface*, int, int, int, int);
        void* pad88[20];
        void (*Flush)(Surface*);
    }* methods;
};
struct Image
{
    struct Methods
    {
        void (*Paint)(Image*);
        void (*SetPosition)(Image*, int, int);
        void (*GetSize)(Image*, int*, int*);
        void (*GetContentSize)(Image*, int*, int*);
        void* pad20[1];
        void (*SetColor)(Image*, u32);
    }* methods;
};
struct Item
{
    struct Methods
    {
        void* (*Handle)(Item*);
        void* pad08[26];
        bool (*IsProportional)(Item*);
        void* padE0[11];
        bool (*IsVisible)(Item*);
        void* pad140[23];
        bool (*IsEnabled)(Item*);
        void* pad200[183];
        u32* (*DisabledLight)(Item*, u32*);
        u32* (*DisabledDark)(Item*, u32*);
        void* pad7C8[61];
        u32* (*Foreground)(Item*, u32*);
        void* pad9B8[12];
        int (*State)(Item*);
    }* methods;
};
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" Manager* g_Manager_14D40B358;
extern "C" void Panel_DrawInset(Item*);

static FORCEINLINE void GetSize(Item* item, int& width, int& height)
{
    auto manager = g_Manager_14D40B358;
    auto methods = manager->methods;
    methods->GetSize(manager, item->methods->Handle(item), &width, &height);
}

struct FrameButton : Item { byte pad08[0x478]; byte flags; byte pad481[7]; Image* icon; };
}

// @decomp va=0x1404bc0c0 symbol=FrameSystemButton_PaintSeparator status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void FrameSystemButton_PaintSeparator(FrameButton* self)
{
    Panel_DrawInset(self);
    if (!(self->flags & 1))
        return;
    int iw, ih;
    u32 color;
    int right;
    self->icon->methods->GetSize(self->icon, &iw, &ih);
    int state = self->methods->State(self);
    self->methods->Foreground(self, &color);
    if (!self->methods->IsEnabled(self) || state <= 1)
    {
        u32 temp;
        color = *self->methods->DisabledLight(self, &temp);
    }
    self->icon->methods->SetColor(self->icon, color);
    {
        int width, height;
        GetSize(self, width, height);
        right = width - iw;
    }
    g_Surface_14D40B3B0->methods->SetColor(g_Surface_14D40B3B0, color);
    auto surface = g_Surface_14D40B3B0;
    {
        int width, height;
        GetSize(self, width, height);
        surface->methods->FillRect(surface, right - 2, 3, right - 1, height - 3);
    }
}
