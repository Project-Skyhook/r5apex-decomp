// @decomp-ltcg
#include "tier0/pointer_bits.h"
#include "tier0/platform.h"
// @decomp-flags /d2SSAOptimizer-
#include "tier1/convar_ref.h"

struct TextureControl;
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

struct TextureControl
{
    struct VTable
    {
        void *(*GetVPanel)(TextureControl *);
        void *pad08[37];
        void (*Show)(TextureControl *, bool);
        void *pad138[(0x8f8 - 0x138) / 8];
        bool (*IsShown)(TextureControl *);
    } *vtable;

    FORCEINLINE void SetPos(int x, int y)
    {
        auto *manager = g_PanelManager_14D40B358;
        manager->vtable->SetPos(manager, vtable->GetVPanel(this), x, y);
    }

    FORCEINLINE void SetWide(int width)
    {
        int w, h;
        auto *manager = g_PanelManager_14D40B358;
        manager->vtable->GetSize(manager, vtable->GetVPanel(this), w, h);
        int height = h;
        manager->vtable->SetSize(manager, vtable->GetVPanel(this), width, height);
    }

    FORCEINLINE int GetTall()
    {
        auto *manager = g_PanelManager_14D40B358;
        int w, h;
        manager->vtable->GetSize(manager, vtable->GetVPanel(this), w, h);
        return h;
    }

    FORCEINLINE void SetSize(int w, int h)
    {
        auto *manager = g_PanelManager_14D40B358;
        manager->vtable->SetSize(manager, vtable->GetVPanel(this), w, h);
    }

    FORCEINLINE void SetBounds(int x, int y, int w, int h)
    {
        SetPos(x, y);
        SetSize(w, h);
    }

    FORCEINLINE void SetTall(int height)
    {
        auto *manager = g_PanelManager_14D40B358;
        int w, h;
        manager->vtable->GetSize(manager, vtable->GetVPanel(this), w, h);
        int wide = w;
        manager->vtable->SetSize(manager, vtable->GetVPanel(this), wide, height);
    }
    FORCEINLINE void Show(bool value) { vtable->Show(this, value); }
    FORCEINLINE bool IsShown() { return vtable->IsShown(this); }
};

struct TextureListPanel
{
    struct VTable
    {
        void *pad[303];
        void (*GetClientArea)(TextureListPanel *, int &, int &, int &, int &);
    } *vtable;
    byte pad[0x3b0];
    TextureControl *list, *tiles;
    TextureControl *first, *fifth, *second, *third, *sixth;
    TextureControl *compactMode, *thirdOption, *thirdExtra;
    TextureControl *fourth, *fourthOption, *reserved, *label, *filter;
};

extern "C" void FrameLayout_1404A5900(TextureListPanel *);
extern "C" ConsoleVariable::ConVar *g_TextureTiles_14183EC18;

// @decomp va=0x1402cb530 symbol=TextureListPanel_PerformLayout_1402CB530 status=cleaned name=CTextureListPanel::PerformLayout subsys=network
extern "C" DECOMP_NOINLINE void TextureListPanel_PerformLayout_1402CB530(TextureListPanel *frame)
{
    FrameLayout_1404A5900(frame);
    frame->compactMode->SetPos(2, 10);
    frame->compactMode->SetSize(10, 10);
    frame->compactMode->Show(true);
    const bool compact = frame->compactMode->IsShown();

    int x, y, width, height;
    frame->vtable->GetClientArea(frame, x, y, width, height);
    int top = y;
    frame->label->SetPos(x, top);
    frame->label->SetWide(width);
    frame->label->Show(false);
    frame->filter->SetPos(x, top);
    frame->filter->SetWide(width);
    top += frame->filter->GetTall();
    const bool expanded = !compact;
    frame->filter->Show(expanded);

    {
        TextureControl *rows[] = {frame->first, frame->second, frame->third,
                                  frame->fourth, frame->fifth, frame->sixth};
        for (auto *it = rows; it != rows + 6; ++it)
        {
            (*it)->SetPos(x, top);
            auto *row = *it;
            row->SetWide(width / 2);
            top += row->GetTall();
            row->Show(expanded);
            if (row == frame->third)
            {
                frame->third->SetWide(170);
                frame->thirdOption->SetPos(x + 175, top - frame->third->GetTall());
                frame->thirdOption->SetWide(85);
                frame->thirdExtra->SetPos(x + 260, top - frame->third->GetTall());
                frame->thirdExtra->SetWide(85);
            }
            if (row == frame->fourth)
            {
                frame->fourth->SetWide(60);
                frame->fourthOption->SetPos(x + 65, top - frame->fourth->GetTall());
                frame->fourthOption->SetWide(170);
                frame->fourthOption->SetTall(frame->fourth->GetTall());
                frame->fourthOption->Show(expanded);
            }
        }
    }
    if (compact)
    {
        struct Item { TextureControl *panel; int width; };
        Item items[] = {{frame->filter, 290}, {frame->third, 170}, {frame->thirdOption, 60},
                        {frame->fourth, 60}, {frame->fourthOption, 130}};
        int left = 85;
        for (int i = 0; i < 5; ++i)
        {
            const auto &item = items[i];
            auto *panel = item.panel;
            panel->SetPos(left, 2);
            int available = width - left - 30;
            int wide = available >= item.width ? item.width : available;
            panel->SetWide(wide);
            panel->Show(wide > 50);
            if (wide > 50)
                left += wide + 5;
        }
        top = y;
    }

    auto *vt = frame->thirdOption->vtable;
    vt->Show(frame->thirdOption, frame->third->IsShown());
    if (!compact && frame->third->IsShown())
        frame->thirdExtra->Show(true);
    else
        frame->thirdExtra->Show(false);
    frame->list->SetBounds(x, top, width, y + height - top);
    frame->tiles->SetBounds(x, top, width, y + height - top);
    frame->list->Show(!g_TextureTiles_14183EC18->value);
    frame->tiles->Show(g_TextureTiles_14183EC18->value != 0);
}
