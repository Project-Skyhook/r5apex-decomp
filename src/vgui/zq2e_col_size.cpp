// @decomp-ltcg
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots0[4];
        void (*Repaint)(Panel*);
        void* slots1[66];
        void (*InvalidateLayout)(Panel*, bool, bool);
    }* methods;
};

struct Column
{
    Panel* header;
    int minimumWidth;
    int maximumWidth;
    byte reserved[0x68];
};
static_assert(sizeof(Column) == 0x78, "ListPanel column size");

struct ListPanel : Panel
{
    byte reserved[0x280];
    Column* columns;
    byte reserved2[0x40];
    byte* columnOrder;
    byte reserved3[0x10];
    int columnCount;
    int reserved4;
    int resizeColumn;
    byte reserved5[0x84];
    Panel* scrollBar;
};

struct PanelManager
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void GetPosition(void*, int&, int&) = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void SetSize(void*, int, int) = 0;
    virtual void GetSize(void*, int&, int&) = 0;
};

extern "C" PanelManager* g_PanelManager_14D40B358;

static FORCEINLINE void GetSize(Panel* panel, int& width, int& height)
{
    auto manager = g_PanelManager_14D40B358;
    manager->GetSize(panel->methods->Handle(panel), width, height);
}
}

// @decomp va=0x1404b4fb0 symbol=ListPanel_ResizeColumn_1404B4FB0 status=cleaned name=vgui::ListPanel::ResizeColumn subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ListPanel_ResizeColumn_1404B4FB0(ListPanel* panel, int index, int delta)
{
    auto order = panel->columnOrder;
    auto first = g_PanelManager_14D40B358;
    panel->resizeColumn = index;
    auto& column = panel->columns[order[index]];
    auto header = column.header;
    int width, height;
    reinterpret_cast<PanelManager*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(first))))->GetSize(header->methods->Handle(header), width, height);
    width += delta;
    if (width < column.minimumWidth)
        width = column.minimumWidth;
    if (width > column.maximumWidth)
        width = column.maximumWidth;

    int panelWidth, panelHeight;
    GetSize(panel, panelWidth, panelHeight);
    int headerX, headerY;
    auto manager = g_PanelManager_14D40B358;
    manager->GetPosition(header->methods->Handle(header), headerX, headerY);

    int remainingWidth = 0;
    for (int i = index + 1; i < panel->columnCount; ++i)
        remainingWidth += panel->columns[panel->columnOrder[i]].minimumWidth;

    int scrollWidth, scrollHeight;
    GetSize(panel->scrollBar, scrollWidth, scrollHeight);
    panelWidth += -2 - scrollWidth - remainingWidth - headerX;
    if (width > panelWidth)
        width = panelWidth;
    const int currentWidth = width;
    const int currentHeight = height;
    manager = g_PanelManager_14D40B358;
    manager->SetSize(header->methods->Handle(header), currentWidth, currentHeight);
    header->methods->InvalidateLayout(header, false, false);
    panel->methods->InvalidateLayout(panel, false, false);
    panel->methods->Repaint(panel);
}
