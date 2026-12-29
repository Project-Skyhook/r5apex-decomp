// Source Engine vgui: Label_SetWideText implementation.
#include "tier0/platform.h"

namespace
{
struct TextImage
{
    byte reserved[0x20];
    const wchar_t* text;
};
struct Label
{
    struct Methods
    {
        void* slots0[5];
        void (*OnTextChanged)(Label*);
        void* slots1[66];
        void (*InvalidateLayout)(Label*, bool, bool);
        void* slots2[183];
        void (*SetTextIndex)(Label*, u16);
        void* slots3[15];
        u16 (*InternText)(Label*, const wchar_t*);
    }* methods;
    byte reserved1[0x280];
    TextImage* image;
    byte reserved2[0x69];
    bool baseX, currentX, baseY, currentY;
    byte reserved3[0xb];
    void (*callback)(Label*, TextImage*, void*);
    void* context;
};
extern "C" void SetTextImage_1404FEF80(TextImage*, const wchar_t*, bool, void*, void*);
}

// @decomp va=0x1404ab7f0 symbol=Label_SetWideText_1404AB7F0 status=cleaned name=Label_SetWideText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Label_SetWideText_1404AB7F0(Label* label, const wchar_t* text, bool format)
{
    label->currentX = label->baseX;
    label->currentY = label->baseY;
    if (text)
    {
        auto current = label->image->text;
        if (current)
        {
            auto requested = text;
            while (*requested == *current)
            {
                if (!*requested)
                    return;
                ++requested;
                ++current;
            }
        }
    }

    SetTextImage_1404FEF80(label->image, text, format, nullptr, nullptr);
    auto methods = label->methods;
    methods->SetTextIndex(label, methods->InternText(label, text));
    label->methods->InvalidateLayout(label, false, false);
    label->methods->OnTextChanged(label);
    if (label->callback)
        label->callback(label, label->image, label->context);
}
