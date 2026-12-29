// Source Engine vgui: vgui::ProgressBar::PaintProgressBar implementation.
#include "tier0/platform.h"

namespace
{
enum FillDirection
{
    FillRight,
    FillLeft,
    FillUp,
    FillDown
};

struct ProgressBar
{
    struct Methods
    {
        void* (*GetPanel)(ProgressBar*);
    }* methods;
    byte panel[0xd8];
    unsigned foreground;
    byte drawing[0x19c];
    FillDirection direction;
    float progress;
    int gap;
    int segment;
    int crossAxisInset;
    int fillAxisInset;
};

struct Panels
{
    struct Methods
    {
        void* reserved[12];
        void (*GetSize)(Panels*, void*, int*, int*);
    }* methods;
};

struct Surface
{
    struct Methods
    {
        void* reserved[13];
        void (*SetColor)(Surface*, unsigned);
        void* remaining[2];
        void (*FillRect)(Surface*, int, int, int, int);
    }* methods;
};
extern "C" Panels* g_Panels_14D40B358;
extern "C" Surface* g_Surface_14D40B3B0;

__forceinline int CountSegments(const ProgressBar* bar, int span)
{
    return static_cast<int>(static_cast<float>(span / (bar->segment + bar->gap)) * bar->progress);
}
}

// @decomp va=0x1404d7f60 symbol=PaintProgressBar_1404D7F60 status=cleaned name=vgui::ProgressBar::PaintProgressBar subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PaintProgressBar_1404D7F60(ProgressBar* bar)
{
    int width, height;
    Panels* panels = g_Panels_14D40B358;
    panels->methods->GetSize(panels, bar->methods->GetPanel(bar), &width, &height);

    int filled = 0;
    int x = 0;
    int y = 0;
    switch (bar->direction)
    {
    case FillRight:
        x = bar->fillAxisInset;
        width -= x * 2;
        y = bar->crossAxisInset;
        filled = CountSegments(bar, width);
        break;
    case FillLeft:
        width -= bar->fillAxisInset * 2;
        x = width - bar->fillAxisInset;
        y = bar->crossAxisInset;
        filled = CountSegments(bar, width);
        break;
    case FillUp:
        height -= bar->fillAxisInset * 2;
        y = height - bar->fillAxisInset;
        x = bar->crossAxisInset;
        filled = CountSegments(bar, height);
        break;
    case FillDown:
        y = bar->fillAxisInset;
        height -= y * 2;
        x = bar->crossAxisInset;
        filled = CountSegments(bar, height);
        break;
    default:
        break;
    }
    g_Surface_14D40B3B0->methods->SetColor(g_Surface_14D40B3B0, bar->foreground);
    if (filled <= 0)
        return;
    size_t remaining = static_cast<unsigned>(filled);
    do
    {
        switch (bar->direction)
        {
        case FillRight:
            x += bar->gap;
            g_Surface_14D40B3B0->methods->FillRect(g_Surface_14D40B3B0, x, y, x + bar->segment, height - y);
            x += bar->segment;
            break;
        case FillLeft:
            x -= bar->gap + bar->segment;
            g_Surface_14D40B3B0->methods->FillRect(g_Surface_14D40B3B0, x, y, x + bar->segment, height - y);
            break;
        case FillUp:
            y -= bar->gap + bar->segment;
            g_Surface_14D40B3B0->methods->FillRect(g_Surface_14D40B3B0, x, y, width - x, y + bar->segment);
            break;
        case FillDown:
            y += bar->gap;
            g_Surface_14D40B3B0->methods->FillRect(g_Surface_14D40B3B0, x, y, width - x, y + bar->segment);
            y += bar->segment;
            break;
        }
    } while (--remaining);
}
