#include "tier0/pointer_bits.h"
#include "tier0/platform.h"

namespace
{
struct PanelSurface
{
    struct Methods
    {
        void* reserved[12];
        void (*GetSize)(PanelSurface*, void*, s32*, s32*);
        void* reserved2[29];
        bool (*HasParent)(PanelSurface*, void*, void*);
    }* methods;
};

struct Input
{
    struct Methods
    {
        void* reserved[4];
        void* (*GetFocus)(Input*);
    }* methods;
};

struct Surface
{
    struct Methods
    {
        void* reserved[13];
        void (*DrawSetColor)(Surface*, u32);
        void* reserved2[2];
        void (*DrawFilledRect)(Surface*, s32, s32, s32, s32);
    }* methods;
};

struct Image
{
    struct Methods
    {
        void* reserved[5];
        void (*SetColor)(Image*, u32);
    }* methods;
};

#pragma pack(push, 1)
struct ListViewItem
{
    struct Methods
    {
        void* (*GetVPanel)(ListViewItem*);
        void* reserved[4];
        void (*AfterPaint)(ListViewItem*);
        void* reserved2[(0x178 - 0x30) / 8];
        void* (*GetFocusPanel)(ListViewItem*);
        void* reserved3[(0x230 - 0x180) / 8];
        bool (*HasFocus)(ListViewItem*);
        void* reserved4[(0x868 - 0x238) / 8];
        Image* (*GetImage)(ListViewItem*);
    }* methods;
    u8 reserved[0xd8];
    u32 normalForeground;
    u32 normalBackground;
    u8 reserved2[0x237];
    u32 unfocusedForeground;
    u32 reserved3;
    u32 focusedForeground;
    u32 focusedBackground;
    u32 unfocusedBackground;
    u8 reserved4[0x15];
    u8 selected;
};
#pragma pack(pop)
static_assert(offsetof(ListViewItem, unfocusedForeground) == 0x31f, "List foreground color offset");
static_assert(offsetof(ListViewItem, selected) == 0x348, "List selection offset");

extern "C" PanelSurface* g_PanelSurface_14D40B358;
extern "C" Input* g_pVGuiInput_14D40B3B8;
extern "C" Surface* g_Surface_14D40B3B0;

extern "C" void Label_Paint_1404AE010(ListViewItem*);

static FORCEINLINE bool HasFocusParent(ListViewItem* item, void* focus)
{
    auto* methods = PointerOps::ThroughSimd(item->methods);
    PanelSurface* panels = g_PanelSurface_14D40B358;
    auto* panelMethods = panels->methods;
    return panelMethods->HasParent(panels, focus, methods->GetFocusPanel(item));
}
}

// @decomp va=0x1404b79d0 size=219 status=cleaned symbol=ListViewItem_PaintBackground_1404B79D0
extern "C" DECOMP_NOINLINE void ListViewItem_PaintBackground_1404B79D0(ListViewItem* s)
{
    s32 h, w;
    PanelSurface* p = g_PanelSurface_14D40B358;
    PanelSurface::Methods* pv = p->methods;
    pv->GetSize(p, s->methods->GetVPanel(s), &w, &h);
    u32 col;
    if (s->selected)
    {
        void* focus = g_pVGuiInput_14D40B3B8->methods->GetFocus(g_pVGuiInput_14D40B3B8);
        const bool focused = s->methods->HasFocus(s) || (focus && HasFocusParent(s, focus));
        col = focused ? s->focusedBackground : s->unfocusedBackground;
    }
    else
        col = s->normalBackground;
    g_Surface_14D40B3B0->methods->DrawSetColor(g_Surface_14D40B3B0, col);
    g_Surface_14D40B3B0->methods->DrawFilledRect(g_Surface_14D40B3B0, 0, 0, w, h);
}

// @decomp va=0x1404b78f0 size=209 status=cleaned symbol=ListViewItem_Paint_1404B78F0
extern "C" DECOMP_NOINLINE void ListViewItem_Paint_1404B78F0(ListViewItem* self)
{
    Image* image = self->methods->GetImage(self);
    if (self->selected)
    {
        void* focus = g_pVGuiInput_14D40B3B8->methods->GetFocus(g_pVGuiInput_14D40B3B8);
        if (self->methods->HasFocus(self) ||
            (focus && HasFocusParent(self, focus)))
        {
            image->methods->SetColor(image, self->focusedForeground);
        }
        else
        {
            image->methods->SetColor(image, self->unfocusedForeground);
        }
    }
    else
    {
        image->methods->SetColor(image, self->normalForeground);
    }
    Label_Paint_1404AE010(self);
    self->methods->AfterPaint(self);
}
