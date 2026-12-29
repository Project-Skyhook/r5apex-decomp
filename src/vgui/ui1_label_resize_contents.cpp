// Source Engine vgui: Label_ResizeToText implementation.
#include "tier0/platform.h"

namespace
{
struct Image
{
    struct Methods
    {
        void* slots[2];
        void (*GetSize)(Image*, int&, int&);
        void (*GetContentSize)(Image*, int&, int&);
        void (*SetSize)(Image*, int, int);
    }* methods;
};

struct Label
{
    struct Methods
    {
        void* (*Handle)(Label*);
        void* slots[240];
        void (*GetContentSize)(Label*, int&, int&);
    }* methods;
    byte reserved[0x280];
    Image* textImage;
    byte reserved2[0x6a];
    bool resizeWidth;
    byte reserved3;
    bool resizeHeight;
};

struct PanelManager
{
    struct Methods
    {
        void* slots[11];
        void (*SetSize)(PanelManager*, void*, int, int);
        void (*GetSize)(PanelManager*, void*, int&, int&);
    }* methods;
};

extern "C" PanelManager* g_PanelManager_14D40B358;

static FORCEINLINE void GetSize(Label* label, int& width, int& height)
{
    auto manager = g_PanelManager_14D40B358;
    auto methods = manager->methods;
    methods->GetSize(manager, label->methods->Handle(label), width, height);
}

static FORCEINLINE void SetSize(Label* label, const int& width, const int& height)
{
    auto manager = g_PanelManager_14D40B358;
    auto methods = manager->methods;
    const int h = height;
    const int w = width;
    methods->SetSize(manager, label->methods->Handle(label), w, h);
}
}

// @decomp va=0x1404ae230 symbol=Label_ResizeToText_1404AE230 status=cleaned name=Label_ResizeToText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Label_ResizeToText_1404AE230(Label* label)
{
    if (label->resizeWidth)
    {
        int panelHeight, contentWidth, contentHeight, panelWidth;
        label->methods->GetContentSize(label, contentWidth, contentHeight);
        GetSize(label, panelWidth, panelHeight);
        SetSize(label, contentWidth, panelHeight);
    }
    if (label->resizeHeight)
    {
        int contentHeight, panelWidth, contentWidth, panelHeight;
        label->methods->GetContentSize(label, contentWidth, contentHeight);
        GetSize(label, panelWidth, panelHeight);
        SetSize(label, panelWidth, contentHeight);
    }
    if (label->resizeWidth || label->resizeHeight)
    {
        int imageWidth, imageHeight, contentWidth, contentHeight;
        auto image = label->textImage;
        image->methods->GetSize(image, imageWidth, imageHeight);
        image = label->textImage;
        image->methods->GetContentSize(image, contentWidth, contentHeight);
        image = label->textImage;
        image->methods->SetSize(image, label->resizeWidth ? imageWidth : contentWidth,
            label->resizeHeight ? imageHeight : contentHeight);
    }
    label->resizeWidth = false;
    label->resizeHeight = false;
}



