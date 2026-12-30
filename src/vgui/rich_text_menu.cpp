#include "tier0/platform.h"

#include "rich_text_mouse.h"

extern "C" void VGuiPanel_SetPos(Menu*, int, int);

// @decomp va=0x1404de900 symbol=RichTextCommon_ShowMenu status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextCommon_ShowMenu(RichTextMouse* self)
{
    int x, y;
    g_pIInput_14d40b3b8->methods->GetCursorPos(g_pIInput_14d40b3b8, &x, &y);
    int start, end;
    if (self->methods->GetSelectionRange(self, &start, &end))
    {
        self->menu->methods->SetItemEnabled(self->menu, "&Cut", true);
        self->menu->methods->SetItemEnabled(self->menu, "C&opy", true);
    }
    else
    {
        self->menu->methods->SetItemEnabled(self->menu, "&Cut", false);
        self->menu->methods->SetItemEnabled(self->menu, "C&opy", false);
    }
    self->menu->methods->SetVisible(self->menu, true);
    self->menu->methods->RequestFocus(self->menu, 0);
    self->menu->methods->MakePopup(self->menu, true, 0);

    int w, h;
    auto panel = g_pIPanel_14d40b358;
    panel->methods->GetSize(panel, self->menu->methods->GetVPanel(self->menu), &w, &h);
    int sw, sh;
    g_pISurface_14d40b3b0->methods->GetScreenSize(g_pISurface_14d40b3b0, &sw, &sh);
    if (sw - w > x)
    {
        if (sh - h > y)
            VGuiPanel_SetPos(self->menu, x, y);
        else
            VGuiPanel_SetPos(self->menu, x, y - h);
    }
    else
    {
        if (sh - h > y)
            VGuiPanel_SetPos(self->menu, x - w, y);
        else
            VGuiPanel_SetPos(self->menu, x - w, y - h);
    }
    self->menu->methods->RequestFocus(self->menu, 0);
}
