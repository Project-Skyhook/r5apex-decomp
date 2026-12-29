#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CCenterStringLabel::vfunc_281, CCenterPrint::SetTextColor, and 1 more.
// ---------------------------------------------------------------------------

namespace
{
struct Color
{
    unsigned char red, green, blue, alpha;
};

struct CenterLabel
{
    struct Methods
    {
        void* prefix[67];
        void (*SetForegroundColor)(CenterLabel*, Color);
        void* slots[213];
        void (*SetTextColor)(CenterLabel*, int, int, int, int);
        void* reserved[2];
        void (*ColorPrintUnicode)(CenterLabel*, int, int, int, int, const wchar_t*);
        void (*ColorPrintAnsi)(CenterLabel*, int, int, int, int, const char*);
    }* methods;
};

struct CenterPrint
{
    void* methods;
    CenterLabel* label;
};
}

// @decomp va=0x1407491d0 symbol=CenterLabel_SetTextColor_1407491D0 status=cleaned name=CCenterStringLabel::vfunc_281 subsys=client_entities
extern "C" DECOMP_NOINLINE void CenterLabel_SetTextColor_1407491D0(CenterLabel* label, int r, int g, int b, int a)
{
    Color color = {byte(r), byte(g), byte(b), byte(a)};
    label->methods->SetForegroundColor(label, color);
}

// @decomp va=0x140749400 symbol=CenterPrint_SetTextColor_140749400 status=cleaned name=CCenterPrint::SetTextColor subsys=client_entities
extern "C" DECOMP_NOINLINE void CenterPrint_SetTextColor_140749400(CenterPrint* center, int r, int g, int b, int a)
{
    CenterLabel* label = center->label;
    if (label)
        label->methods->SetTextColor(label, r, g, b, a);
}

// @decomp va=0x1407494a0 symbol=CenterPrint_ColorPrintAnsi_1407494A0 status=cleaned name=CCenterPrint::ColorPrint subsys=client_entities
extern "C" DECOMP_NOINLINE void CenterPrint_ColorPrintAnsi_1407494A0(CenterPrint* center, int r, int g, int b, int a, const char* text)
{
    CenterLabel* label = center->label;
    if (label)
        label->methods->ColorPrintAnsi(label, r, g, b, a, text);
}

// @decomp va=0x1407494c0 symbol=CenterPrint_ColorPrintUnicode_1407494C0 status=cleaned name=CCenterPrint::ColorPrint subsys=client_entities
extern "C" DECOMP_NOINLINE void CenterPrint_ColorPrintUnicode_1407494C0(CenterPrint* center, int r, int g, int b, int a, const wchar_t* text)
{
    CenterLabel* label = center->label;
    if (label)
        label->methods->ColorPrintUnicode(label, r, g, b, a, text);
}

