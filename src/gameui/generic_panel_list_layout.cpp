// @decomp-ltcg
#include "tier0/platform.h"

namespace PanelListLayout
{
struct Panel;
struct GenericPanelList;
struct PanelManager;
struct ManagerOps
{
    void* reserved00[2];
    void (*SetPos)(PanelManager*, void*, int, int);
    void (*GetPos)(PanelManager*, void*, int*, int*);
    void* reserved20[7];
    void (*SetSize)(PanelManager*, void*, int, int);
    void (*GetSize)(PanelManager*, void*, int*, int*);
};
struct PanelManager { ManagerOps* ops; };

struct PanelOps
{
    void* (*GetVPanel)(Panel*);
    void* reserved08[37];
    void (*SetVisible)(Panel*, bool);
    bool (*IsVisible)(Panel*);
    void* reserved140[32];
    void (*InvalidateLayout)(Panel*, bool, bool);
};
struct Panel { PanelOps* ops; };
struct ScrollBarOps : PanelOps
{
    void* reserved248[(0x780 - 0x248) / 8];
    int (*GetValue)(Panel*);
    void (*SetRange)(Panel*, int, int);
    void* reserved790;
    void (*SetRangeWindow)(Panel*, int);
    void* reserved7A0[7];
    void (*SetButtonPressedScrollValue)(Panel*, int);
};
struct LabelOps : PanelOps
{
    void* reserved248[(0x788 - 0x248) / 8];
    void (*GetContentSize)(Panel*, int*, int*);
};
struct ListOps : PanelOps
{
    void* reserved248[(0x890 - 0x248) / 8];
    bool (*GetScrollArrowsVisible)(GenericPanelList*);
    void* reserved898[7];
    void (*UpdateArrows)(GenericPanelList*);
    void (*UpdatePanels)(GenericPanelList*);
};
static_assert(sizeof(PanelOps) == 0x248, "Panel interface prefix");
static_assert(sizeof(ScrollBarOps) == 0x7e0, "Scroll bar interface prefix");
static_assert(sizeof(ListOps) == 0x8e0, "List interface prefix");

extern "C" void Layout_14049EBC0(Panel*);
extern "C" PanelManager* g_PanelSurface_14D40B358;

static inline void* GetVPanel(Panel* panel)
{
    return panel->ops->GetVPanel(panel);
}

static inline void IPanel_SetPos(Panel* panel, int x, int y)
{
    PanelManager* ip = g_PanelSurface_14D40B358;
    ManagerOps* v = ip->ops;
    v->SetPos(ip, GetVPanel(panel), x, y);
}

static inline void IPanel_GetPos(Panel* panel, int& x, int& y)
{
    PanelManager* ip = g_PanelSurface_14D40B358;
    ManagerOps* v = ip->ops;
    v->GetPos(ip, GetVPanel(panel), &x, &y);
}

static inline void IPanel_SetSize(Panel* panel, int w, int h, PanelManager* ip)
{
    ManagerOps* v = ip->ops;
    v->SetSize(ip, GetVPanel(panel), w, h);
}

static inline void IPanel_SetSize(Panel* panel, int w, int h)
{
    IPanel_SetSize(panel, w, h, g_PanelSurface_14D40B358);
}

static inline void IPanel_GetSize(Panel* panel, int& w, int& h, PanelManager* ip = g_PanelSurface_14D40B358)
{
    ManagerOps* v = ip->ops;
    v->GetSize(ip, GetVPanel(panel), &w, &h);
}

static inline int Panel_GetWide(Panel* panel)
{
    int w, h;
    IPanel_GetSize(panel, w, h);
    return w;
}

static inline int Panel_GetTall(Panel* panel)
{
    int w, h;
    IPanel_GetSize(panel, w, h);
    return h;
}

static inline void Panel_SetWide(Panel* panel, int w)
{
    PanelManager* ip = g_PanelSurface_14D40B358;
    int curW, curH;
    IPanel_GetSize(panel, curW, curH, ip);
    IPanel_SetSize(panel, w, curH, ip);
}

static inline void Panel_SetTall(Panel* panel, int h)
{
    PanelManager* ip = g_PanelSurface_14D40B358;
    int curW, curH;
    IPanel_GetSize(panel, curW, curH, ip);
    IPanel_SetSize(panel, curW, h, ip);
}

static __forceinline void SizeContent(int& w, int& h, int wide, int tall)
{
    h = tall;
    w = wide;
}

struct GenericPanelList : Panel
{
    u8 m_pad08[0x2E0];
    Panel** m_pItems;             // 0x2E8
    u8 m_pad2F0[0x10];
    int m_nItemCount;             // 0x300
    u8 m_pad304[0x84];
    Panel* m_pContent;            // 0x388
    u8 m_pad390[8];
    Panel* m_pScrollBar;          // 0x398
    Panel* m_pDownArrow;          // 0x3A0
    Panel* m_pUpArrow;            // 0x3A8
    Panel* m_pScrollProgress;     // 0x3B0
    int m_nBorder;                // 0x3B8
    u8 m_pad3BC[6];
    bool m_bShowScrollProgress;   // 0x3C2
};

static_assert(offsetof(GenericPanelList, m_pContent) == 0x388, "Content region");
static_assert(offsetof(GenericPanelList, m_bShowScrollProgress) == 0x3c2, "Progress visibility");
}
using namespace PanelListLayout;

// @decomp va=0x1409426c0 symbol=GenericPanelList_PerformLayout status=cleaned name=GenericPanelList::PerformLayout subsys=hud_and_rui
extern "C" void GenericPanelList_PerformLayout(GenericPanelList* self)
{
    Layout_14049EBC0(self);

    IPanel_SetPos(self->m_pContent, 0, self->m_nBorder);

    int contentW, contentH;
    if (static_cast<ListOps*>(self->ops)->GetScrollArrowsVisible(self))
    {
        SizeContent(contentW, contentH, Panel_GetWide(self), Panel_GetTall(self) - Panel_GetTall(self->m_pDownArrow) - self->m_nBorder * 2);
    }
    else
    {
        SizeContent(contentW, contentH, Panel_GetWide(self), Panel_GetTall(self) - self->m_nBorder * 2);
    }

    IPanel_SetSize(self->m_pContent, contentW, contentH);
    int myX, myY;
    IPanel_GetPos(self, myX, myY);
    int totalHeight = 0;

    int yPos = 0;
    int itemWide = Panel_GetWide(self) - self->m_nBorder * 2;
    if (self->m_pScrollBar->ops->IsVisible(self->m_pScrollBar))
    {
        itemWide -= Panel_GetWide(self->m_pScrollBar);
        yPos = -static_cast<ScrollBarOps*>(self->m_pScrollBar->ops)->GetValue(self->m_pScrollBar);
        Panel_SetWide(self->m_pContent, Panel_GetWide(self->m_pContent) - Panel_GetWide(self->m_pScrollBar));
    }

    for (int i = 0; i < self->m_nItemCount; ++i)
    {
        IPanel_SetPos(self->m_pItems[i], self->m_nBorder, yPos);
        Panel_SetWide(self->m_pItems[i], itemWide);
        int itemX, itemY;
        IPanel_GetPos(self->m_pItems[i], itemX, itemY);
        totalHeight += Panel_GetTall(self->m_pItems[i]) + self->m_nBorder;
        yPos = itemY + Panel_GetTall(self->m_pItems[i]) + self->m_nBorder;
    }

    IPanel_SetPos(self->m_pScrollBar, Panel_GetWide(self) - Panel_GetWide(self->m_pScrollBar), 0);
    Panel_SetTall(self->m_pScrollBar, Panel_GetTall(self));

    int rangeMax = totalHeight - self->m_nBorder;
    static_cast<ScrollBarOps*>(self->m_pScrollBar->ops)->SetRange(self->m_pScrollBar, 0, rangeMax);
    int winSize;
    if (Panel_GetTall(self->m_pContent) < totalHeight - self->m_nBorder)
        winSize = Panel_GetTall(self->m_pContent);
    else
        winSize = totalHeight - self->m_nBorder;
    static_cast<ScrollBarOps*>(self->m_pScrollBar->ops)->SetRangeWindow(self->m_pScrollBar, winSize);
    static_cast<ScrollBarOps*>(self->m_pScrollBar->ops)->SetButtonPressedScrollValue(self->m_pScrollBar, 24);
    self->m_pScrollBar->ops->InvalidateLayout(self->m_pScrollBar, false, false);

    int bw, bh;
    static_cast<LabelOps*>(self->m_pDownArrow->ops)->GetContentSize(self->m_pDownArrow, &bw, &bh);
    IPanel_SetSize(self->m_pDownArrow, bw, bh);

    static_cast<LabelOps*>(self->m_pUpArrow->ops)->GetContentSize(self->m_pUpArrow, &bw, &bh);
    IPanel_SetSize(self->m_pUpArrow, bw, bh);

    int bx = Panel_GetWide(self) - Panel_GetWide(self->m_pUpArrow) - Panel_GetWide(self->m_pDownArrow) - self->m_nBorder;
    int by = Panel_GetTall(self) - Panel_GetTall(self->m_pDownArrow) - self->m_nBorder;
    IPanel_SetPos(self->m_pDownArrow, bx, by);
    IPanel_SetPos(self->m_pUpArrow, bx + Panel_GetWide(self->m_pDownArrow), by);

    IPanel_SetPos(self->m_pScrollProgress, self->m_nBorder * 2, by + self->m_nBorder);
    Panel_SetWide(self->m_pScrollProgress, 200);
    self->m_pScrollProgress->ops->SetVisible(self->m_pScrollProgress, self->m_bShowScrollProgress);

    static_cast<ListOps*>(self->ops)->UpdateArrows(self);
    static_cast<ListOps*>(self->ops)->UpdatePanels(self);
}
