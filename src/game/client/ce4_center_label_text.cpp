#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CCenterStringLabel::vfunc_283, CCenterStringLabel::vfunc_282.
// ---------------------------------------------------------------------------

namespace
{
struct TextImage;
struct CenterLabel
{
    struct Methods
    {
        void* prefix[5];
        void (*InvalidateLayout)(CenterLabel*);
        void* slots1[66];
        void (*SetPaintFlags)(CenterLabel*, bool, bool);
        void* slots2[183];
        void (*SelectText)(CenterLabel*, unsigned short);
        void* slots3[15];
        unsigned short (*SetUnicodeText)(CenterLabel*, const wchar_t*);
        unsigned short (*SetAnsiText)(CenterLabel*, const char*);
    }* methods;
    byte reserved0[0x280];
    TextImage* image;
    byte reserved1[0x69];
    byte horizontalAlignment;
    byte activeHorizontalAlignment;
    byte verticalAlignment;
    byte activeVerticalAlignment;
    byte reserved2[0x23];
    float expiration;
};

struct Localize
{
    struct Methods
    {
        void* slots[11];
        const wchar_t* (*Find)(Localize*, const char*);
    }* methods;
};

struct PrintDuration
{
    byte reserved[0x68];
    float seconds;
};

struct ClientGlobals
{
    byte reserved[0x10];
    float currentTime;
};

extern "C" Localize* g_Localize_14D40B388;
extern "C" PrintDuration* g_PrintDuration_1422DDC88;
extern "C" ClientGlobals* g_ClientGlobals_14171F448;

extern "C" void TextImage_SetPosition_1404FEE10(TextImage*, const char*, int, int);
extern "C" void CenterLabel_UpdateText_1404AB7F0(CenterLabel*, const wchar_t*, bool);

static FORCEINLINE void UpdateExpiration(CenterLabel* label)
{
    label->expiration = g_PrintDuration_1422DDC88->seconds + g_ClientGlobals_14171F448->currentTime;
}
}

// @decomp va=0x140749200 symbol=CenterLabel_SetText_140749200 status=cleaned name=CCenterStringLabel::vfunc_283 subsys=client_entities
extern "C" DECOMP_NOINLINE void CenterLabel_SetText_140749200(CenterLabel* label, const char* text)
{
    TextImage_SetPosition_1404FEE10(label->image, text, 0, 0);
    const CenterLabel::Methods* methods = label->methods;
    unsigned short index;
    if (*text == '#')
        index = methods->SetUnicodeText(label, g_Localize_14D40B388->methods->Find(g_Localize_14D40B388, text));
    else
        index = methods->SetAnsiText(label, text);
    methods->SelectText(label, index);
    label->activeHorizontalAlignment = label->horizontalAlignment;
    label->activeVerticalAlignment = label->verticalAlignment;
    label->methods->SetPaintFlags(label, false, false);
    label->methods->InvalidateLayout(label);
    UpdateExpiration(label);
}

// @decomp va=0x1407492d0 symbol=CenterLabel_SetUnicodeText_1407492D0 status=cleaned name=CCenterStringLabel::vfunc_282 subsys=client_entities
extern "C" DECOMP_NOINLINE void CenterLabel_SetUnicodeText_1407492D0(CenterLabel* label, const wchar_t* text)
{
    CenterLabel_UpdateText_1404AB7F0(label, text, false);
    UpdateExpiration(label);
}

