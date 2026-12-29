// Source Engine vgui: vgui::Label::Init implementation.
#include "tier0/platform.h"

namespace
{
#pragma pack(push, 1)
struct Label
{
    struct Methods
    {
        void* slots[77];
        void (*SetMouseInputEnabled)(Label*, bool);
    }* volatile methods;
    byte reserved0[0x278];
    int alignment;
    byte reserved1[0x2c];
    void* imageOverrides;
    u32 disabledColor1;
    u32 disabledColor2;
    byte reserved2[8];
    int imageInset;
    byte reserved3[4];
    s64 volatile imageHandle;
    u64 imageCapacity, imageGrowSize, imageCount, imageCache;
    byte reserved4;
    u16 textFlags;
    u32 layoutFlags;
    byte reserved5;
    u16 layoutMode;
    byte reserved6[2];
    int initialLayout;
    void* imageCallback;
    void* callbackData;
};
#pragma pack(pop)
extern "C" void SetColorVariable_140496CA0(Label*, u32*, const char*);
}

// @decomp va=0x1404ab2c0 symbol=Label_Init_1404AB2C0 status=cleaned name=vgui::Label::Init subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Label_Init_1404AB2C0(Label* label)
{
    label->alignment = 3;
    label->imageInset = 0;
    label->imageOverrides = nullptr;
    label->imageCache = 0;
    label->imageHandle = -1;
    auto methods = label->methods;
    label->imageCapacity = 0;
    label->imageGrowSize = 0;
    label->imageCount = 0;
    label->layoutFlags = 0;
    label->textFlags = 0;
    label->imageCallback = nullptr;
    label->callbackData = nullptr;
    methods->SetMouseInputEnabled(label, false);
    label->layoutMode = 0;
    label->initialLayout = 0;
    SetColorVariable_140496CA0(label, &label->disabledColor1, "disabledFgColor1_override");
    SetColorVariable_140496CA0(label, &label->disabledColor2, "disabledFgColor2_override");
}
