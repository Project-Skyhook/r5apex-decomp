// Source Engine: CDrawTreeFrame::PerformLayout positions VGui debug tree filter controls and tree panel.

#include "tier0/platform.h"

struct TreePanel;
struct PanelManager
{
    struct VTable
    {
        void *pad[2];
        void (*SetPos)(PanelManager *, void *, int, int);
        void *pad2[8];
        void (*SetSize)(PanelManager *, void *, int, int);
        void (*GetSize)(PanelManager *, void *, int &, int &);
    } *vtable;
};

extern PanelManager *g_PanelManager_14D40B358;

struct TreePanel
{
    struct VTable
    {
        void *(*GetVPanel)(TreePanel *);
    } *vtable;

    FORCEINLINE void SetPos(int x, int y)
    {
        auto *manager = g_PanelManager_14D40B358;
        manager->vtable->SetPos(manager, vtable->GetVPanel(this), x, y);
    }

    FORCEINLINE void SetWide(int width, int &w, int &h)
    {
        auto *manager = g_PanelManager_14D40B358;
        manager->vtable->GetSize(manager, vtable->GetVPanel(this), w, h);
        int height = h;
        manager->vtable->SetSize(manager, vtable->GetVPanel(this), width, height);
    }

    FORCEINLINE int GetTall()
    {
        auto *manager = g_PanelManager_14D40B358;
        int h, w;
        manager->vtable->GetSize(manager, vtable->GetVPanel(this), w, h);
        return h;
    }
};

struct DrawTreeFrame
{
    struct VTable
    {
        void *pad[303];
        void (*GetClientArea)(DrawTreeFrame *, int &, int &, int &, int &);
    } *vtable;
    byte pad[0x3b0];
    TreePanel *tree;
    TreePanel *showVisible, *showHidden, *popupsOnly;
    TreePanel *freeze, *showPanelPtr, *showPanelAlpha, *renderOrder;
    TreePanel *drawFocus, *showBounds, *highlightSelected, *showScheme;
};

extern "C" void FrameLayout_1404A5900(DrawTreeFrame *);
extern "C" void SetBounds_1404C3930(TreePanel *, int, int, int, int);

// @decomp va=0x1402877f0 symbol=CDrawTreeFrame_PerformLayout_1402877F0 status=cleaned name=CDrawTreeFrame::PerformLayout subsys=engine_core
extern "C" DECOMP_NOINLINE void CDrawTreeFrame_PerformLayout_1402877F0(DrawTreeFrame *frame)
{
    FrameLayout_1404A5900(frame);
    int x, y, width, height;
    frame->vtable->GetClientArea(frame, x, y, width, height);
    int top = y;


    {
        int wideW, wideH;
        frame->showVisible->SetPos(x, top);
        frame->showVisible->SetWide(width / 2, wideW, wideH);
        top += frame->showVisible->GetTall();
    }

    {
        int wideW, wideH;
        frame->showHidden->SetPos(x, top);
        frame->showHidden->SetWide(width / 2, wideW, wideH);
        top += frame->showHidden->GetTall();
    }

    {
        int wideW, wideH;
        frame->popupsOnly->SetPos(x, top);
        frame->popupsOnly->SetWide(width / 2, wideW, wideH);
        top += frame->popupsOnly->GetTall();
    }

    {
        int wideW, wideH;
        frame->drawFocus->SetPos(x, top);
        frame->drawFocus->SetWide(width / 2, wideW, wideH);
        top += frame->drawFocus->GetTall();
    }

    {
        int wideW, wideH;
        frame->showBounds->SetPos(x, top);
        frame->showBounds->SetWide(width / 2, wideW, wideH);
        top += frame->showBounds->GetTall();
    }

    {
        int wideW, wideH;
        frame->showScheme->SetPos(x, top);
        frame->showScheme->SetWide(width / 2, wideW, wideH);
        top += frame->showScheme->GetTall();
    }

    SetBounds_1404C3930(frame->tree, x, top, width, height - (top - y));
    top = y;

    {
        int wideW, wideH;
        frame->freeze->SetPos(x + width / 2, top);
        frame->freeze->SetWide(width / 2, wideW, wideH);
        top += frame->freeze->GetTall();
    }

    {
        int wideW, wideH;
        frame->showPanelPtr->SetPos(x + width / 2, top);
        frame->showPanelPtr->SetWide(width / 2, wideW, wideH);
        top += frame->showPanelPtr->GetTall();
    }

    {
        int wideW, wideH;
        frame->showPanelAlpha->SetPos(x + width / 2, top);
        frame->showPanelAlpha->SetWide(width / 2, wideW, wideH);
        top += frame->showPanelAlpha->GetTall();
    }

    {
        int wideW, wideH;
        frame->renderOrder->SetPos(x + width / 2, top);
        frame->renderOrder->SetWide(width / 2, wideW, wideH);
        top += frame->renderOrder->GetTall();
    }

    {
        int wideW, wideH;
        frame->highlightSelected->SetPos(x + width / 2, top);
        frame->highlightSelected->SetWide(width / 2, wideW, wideH);
        top += frame->highlightSelected->GetTall();
    }
}
