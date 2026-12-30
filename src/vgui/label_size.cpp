#include "tier0/platform.h"

namespace
{
struct SizeLabel
{
    struct Methods
    {
        void* (*Handle)(SizeLabel*);
        void* slots[0x788 / 8 - 1];
        void (*GetContentSize)(SizeLabel*, int*, int*);
    }* methods;
};
struct SizeManager
{
    struct Methods
    {
        void* slots[0x58 / 8];
        void (*SetSize)(SizeManager*, void*, int, int);
    }* methods;
};
extern "C" SizeManager* g_SizeManager_14D40B358;
}

// @decomp va=0x14049a160 size=102 symbol=Label_SizeToContentsPad8_14049A160 status=cleaned name=Label::SizeToContentsPad8 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Label_SizeToContentsPad8_14049A160(SizeLabel* label)
{
    int height, width;
    label->methods->GetContentSize(label, &width, &height);
    int h = height + 8;
    int w = width + 8;
    auto manager = g_SizeManager_14D40B358;
    manager->methods->SetSize(manager, label->methods->Handle(label), w, h);
}
