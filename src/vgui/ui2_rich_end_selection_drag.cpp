// Source Engine vgui: vgui::RichTextCommon::EndRichSelectionDrag implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Input
{
    struct Methods
    {
        void* reserved[2];
        void (*SetMouseCapture)(Input*, void*);
    }* methods;
};

struct RichText
{
    struct Methods
    {
        void* reserved[287];
        bool (*GetSelection)(RichText*, int*, int*);
    }* methods;
    byte panel[0x2f8];
    bool dragging;
    int selectionAnchor;
};

}

extern "C" Input* g_Input_14D40B3B8;

// @decomp va=0x1404ddd50 symbol=EndRichSelectionDrag_1404DDD50 status=cleaned name=vgui::RichTextCommon::EndRichSelectionDrag subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void EndRichSelectionDrag_1404DDD50(RichText* text)
{
    text->dragging = false;
    g_Input_14D40B3B8->methods->SetMouseCapture(g_Input_14D40B3B8, nullptr);
    alignas(16) int start;
    alignas(16) int end;
    if (text->methods->GetSelection(text, &start, &end))
    {
        const int last = end;
        _ReadBarrier();
        if (last == start)
            text->selectionAnchor = -1;
    }
}
