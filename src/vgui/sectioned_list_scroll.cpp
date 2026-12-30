#include "tier0/platform.h"

namespace
{
struct PanelBase
{
    struct Methods
    {
        void* (*GetVPanel)(PanelBase*);
    }* methods;
};
struct Panels
{
    struct Methods
    {
        void* pad00[3];
        void (*GetPos)(Panels*, void*, int*, int*);
        void* pad20[8];
        void (*GetSize)(Panels*, void*, int*, int*);
    }* methods;
};
struct ListHeader
{
    struct Methods
    {
        void* pad00[255];
        int (*GetFont)(ListHeader*);
    }* methods;
};
struct Surface
{
    struct Methods
    {
        void* pad00[88];
        int (*GetFontTall)(Surface*, int);
    }* methods;
};
struct ScrollBar
{
    struct Methods
    {
        void* pad00[239];
        void (*SetScrollVal)(ScrollBar*, int);
        int (*GetScrollVal)(ScrollBar*);
    }* methods;
};

struct Section { void* data; ListHeader* header; };
struct ListItem { PanelBase* item; void* data; };
extern "C" Surface* g_pISurface_14d40b3b0;
extern "C" Panels* g_pIPanel_14d40b358;
struct SecListScroll
{
    struct Methods
    {
        void* (*GetVPanel)(SecListScroll*);
        void* pad08[4];
        void (*InvalidateLayout)(SecListScroll*);
    }* methods;
    byte pad08[0x290];
    Section* hdr;
    byte pad2A0[0x10];
    int sectionCount;
    byte pad2B4[0x4];
    ListItem* items;
    byte pad2C0[0x98];
    int contentHeight;
    byte pad35C[0x4];
    ScrollBar* scrollBar;
};
}

// @decomp va=0x1404e90b0 symbol=SectionedListPanel_ScrollToItem status=cleaned name=vgui::SectionedListPanel::vfunc_286 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SectionedListPanel_ScrollToItem(SecListScroll* self, s32 itemIdx)
{
    s32 lineH;
    u32 font;
    if (self->sectionCount && (font = self->hdr->header->methods->GetFont(self->hdr->header)) != 0)
    {
        lineH = g_pISurface_14d40b3b0->methods->GetFontTall(g_pISurface_14d40b3b0, font) + 7;
    }
    else
    {
        lineH = 20;
    }

    s32 scrollVal = self->scrollBar->methods->GetScrollVal(self->scrollBar);
    s32 ix, iy;
    PanelBase* item = self->items[itemIdx].item;
    auto panel = g_pIPanel_14d40b358;
    panel->methods->GetPos(panel, item->methods->GetVPanel(item), &ix, &iy);
    iy += scrollVal;


    s32 px, py, pw, ph;
    panel = g_pIPanel_14d40b358;
    panel->methods->GetPos(panel, self->methods->GetVPanel(self), &px, &py);
    panel = g_pIPanel_14d40b358;
    panel->methods->GetSize(panel, self->methods->GetVPanel(self), &pw, &ph);

    if (self->contentHeight > ph)
    {
        if (iy < scrollVal)
            self->scrollBar->methods->SetScrollVal(self->scrollBar, iy);
        else if (iy > ph - lineH + scrollVal)
            self->scrollBar->methods->SetScrollVal(self->scrollBar, iy - ph + lineH);
    }
    else
    {
        self->scrollBar->methods->SetScrollVal(self->scrollBar, 0);
    }
    self->methods->InvalidateLayout(self);
}
