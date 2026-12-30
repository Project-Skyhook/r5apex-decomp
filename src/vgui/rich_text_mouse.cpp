// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

#include "rich_text_mouse.h"

// @decomp va=0x1404dae40 symbol=RichTextCommon_ClearSelection status=cleaned name=vgui::RichTextCommon::vfunc_104 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextCommon_ClearSelection(RichTextMouse* self)
{
    bool bPressed = g_pIInput_14d40b3b8->methods->WasMousePressed(g_pIInput_14d40b3b8, 0x6d);
    bool bDown = g_pIInput_14d40b3b8->methods->IsMouseDown(g_pIInput_14d40b3b8, 0x6d);
    bool bDouble = g_pIInput_14d40b3b8->methods->WasMouseDoublePressed(g_pIInput_14d40b3b8, 0x6d);
    if (bPressed || bDouble || bDown)
    {
        s32 a, b;
        if (self->methods->GetSelectionRange(self, &a, &b))
        {
            s32 x0, y0, x1, y1;
            self->methods->GetCharPos(self, a, &x0, &y0);
            self->methods->GetCharPos(self, b, &x1, &y1);
            s32 cx, cy, px, py;
            g_pIInput_14d40b3b8->methods->GetCursorPos(g_pIInput_14d40b3b8, &cx, &cy);
            auto panel = g_pIPanel_14d40b358;
            panel->methods->GetAbsPos(panel, self->methods->GetVPanel(self), &px, &py);
            cx -= px;
            cy -= py;
            s32 tall = g_pISurface_14d40b3b0->methods->GetFontTall(g_pISurface_14d40b3b0, self->font);
            int bottom = y1 + tall;
            _ReadBarrier();
            if (y0 < cy && bottom > cy)
                return;
        }
    }

    self->methods->ResetSelection(self);
    self->methods->InvalidateLayout(self);
}

// @decomp va=0x1404ddc10 symbol=RichTextCommon_OnMousePressed status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextCommon_OnMousePressed(RichTextMouse* self, int code)
{
    if (code == 0x6c)
    {
        self->methods->ResetSelection(self);
        int x, y, px, py;
        g_pIInput_14d40b3b8->methods->GetCursorPos(g_pIInput_14d40b3b8, &x, &y);
        auto panel = g_pIPanel_14d40b358;
        panel->methods->GetAbsPos(panel, self->methods->GetVPanel(self), &px, &py);
        x -= px;
        y -= py;
        self->cursor = self->methods->CursorAt(self, x, y);
        if (self->selectable)
        {
            auto input = g_pIInput_14d40b3b8;
            input->methods->SetMouseCapture(input, self->methods->GetVPanel(self));
            self->dragging = true;
            _ReadBarrier();
            if (self->start < 0)
                self->start = self->cursor;
            self->end = self->cursor;
        }
        self->methods->RequestFocus(self, 0);
        self->methods->InvalidateLayout(self);
    }
    else if (code == 0x6d && self->selectable && self->contextMenuEnabled)
    {
        self->methods->PrepareMenu(self);
        self->methods->ShowMenu(self);
    }
}
