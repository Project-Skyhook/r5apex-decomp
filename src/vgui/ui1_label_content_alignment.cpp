// Source Engine vgui: Label_CalculateContentBounds implementation.
#include "tier0/platform.h"

namespace
{
struct Image
{
    struct Methods
    {
        void* slots[3];
        void (*GetContentSize)(Image*, int&, int&);
    }* methods;
};

struct LabelImage
{
    Image* image;
    short offset;
};

struct Label
{
    struct Methods
    {
        void* slots[81];
        void (*GetPaintSize)(Label*, int&, int&);
    }* methods;
    byte reserved[0x278];
    int alignment;
    byte reserved2[0xc];
    LabelImage* images;
    byte reserved3[0x10];
    int count;
};
}

// @decomp va=0x1404ab9f0 symbol=Label_CalculateContentBounds_1404AB9F0 status=cleaned name=Label_CalculateContentBounds subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Label_CalculateContentBounds_1404AB9F0(Label* label, int& x, int& y, int& right, int& bottom)
{
    int width, height;
    label->methods->GetPaintSize(label, width, height);
    x = 0;
    y = 0;
    int contentWidth = 0;
    int contentHeight = 0;
    int alignment = label->alignment;
    for (int i = 0; i < label->count; ++i)
    {
        const auto& image = label->images[i];
        if (image.image)
        {
            int imageWidth, imageHeight;
            image.image->methods->GetContentSize(image.image, imageWidth, imageHeight);
            if (imageWidth > width)
                alignment = 3;
            contentHeight = contentHeight > imageHeight ? contentHeight : imageHeight;
            contentWidth += imageWidth + image.offset;
        }
    }

    switch (alignment)
    {
        case 0: case 3: case 6:
            x = 0;
            break;
        case 1: case 4: case 7:
            x = (width - contentWidth) / 2;
            break;
        case 2: case 5: case 8:
            x = width - contentWidth;
            break;
    }
    switch (label->alignment)
    {
        case 0: case 1: case 2:
            y = 0;
            break;
        case 3: case 4: case 5:
            y = (height - contentHeight) / 2;
            break;
        case 6: case 7: case 8:
            y = height - contentHeight;
            break;
    }
    right = x + contentWidth;
    bottom = y + contentHeight;
}

