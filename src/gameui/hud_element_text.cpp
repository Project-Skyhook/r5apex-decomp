#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Label
{
    struct Methods
    {
        void* slots0[5];
        void (*OnTextChanged)(Label*);
        void* slots1[66];
        void (*InvalidateLayout)(Label*, bool, bool);
        void* slots2[66];
        void (*UpdateLayout)(Label*);
        void* slots3[116];
        void (*SetTextIndex)(Label*, u16);
        void* slots4[15];
        u16 (*SetWideText)(Label*, const wchar_t*);
        u16 (*SetNarrowText)(Label*, const char*);
    }* methods;
    byte reserved[0x280];
    void* image;
    byte reserved2[0x66];
    bool resizeX, resizeY;
    byte reserved3[1];
    bool initialX, currentX, initialY, currentY;
};
struct HudElement
{
    byte reserved[0x28];
    Label* label;
};
struct Localize
{
    struct Methods
    {
        void* slots[11];
        const wchar_t* (*Find)(Localize*, const char*);
    }* methods;
};
extern "C" Localize* g_Localize_14D40B388;
extern "C" void SetTextImage_1404FEE10(void*, const char*, const char**, int);
extern "C" void ResizeTextImage_140500DC0(void*);
extern "C" void UpdateTextImage_1405010A0(void*);
}

// @decomp va=0x1409866b0 symbol=HudElement_SetText_1409866B0 status=cleaned name=HudElement_SetText subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElement_SetText_1409866B0(HudElement* elementInput, const char* textInput)
{
    u64 elementBits = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(elementInput)));
    HudElement* element = reinterpret_cast<HudElement*>(elementBits);
    u64 textBits = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(textInput)));
    const char* text = reinterpret_cast<const char*>(textBits);
    Label* label = element->label;
    SetTextImage_1404FEE10(label->image, text, nullptr, 0);
    const Label::Methods* methods = label->methods;
    u16 index;
    if (*text == '#')
    {
        const wchar_t* translated = g_Localize_14D40B388->methods->Find(g_Localize_14D40B388, text);
        index = methods->SetWideText(label, translated);
    }
    else
        index = methods->SetNarrowText(label, text);
    methods->SetTextIndex(label, index);
    label->currentX = label->initialX;
    label->currentY = label->initialY;
    label->methods->InvalidateLayout(label, false, false);
    label->methods->OnTextChanged(label);
    label->methods->UpdateLayout(label);
    if (label->resizeX || label->resizeY)
        ResizeTextImage_140500DC0(label->image);
    UpdateTextImage_1405010A0(label->image);
}
