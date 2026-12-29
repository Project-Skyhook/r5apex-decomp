// Source Engine vgui: vgui::ImagePanel::GetSettings implementation.
#include "tier0/platform.h"

namespace
{
struct KeyValues
{
    byte reserved[0x18];
    union
    {
        int integer;
        float real;
    } value;
    byte reserved2[0xc];
    byte type;
};

struct Border
{
    struct Methods
    {
        void* slots[7];
        const char* (*Name)(Border*);
    }* methods;
};

struct ImagePanel
{
    struct Methods
    {
        void* slots[75];
        Border* (*GetBorder)(ImagePanel*);
    }* methods;
    byte reserved[0x280];
    const char* image;
    const char* fillColor;
    const char* drawColor;
    byte scaleImage;
    byte tileImage;
    byte tileHorizontally;
    byte tileVertically;
    float scaleAmount;
    byte reserved2[0x14];
    int tileHorizontalOverride;
    int tileVerticalOverride;
};

extern "C" void Panel_GetSettings_1404CBD80(ImagePanel*, KeyValues*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void SetStringValue_140474FD0(KeyValues*, const char*);

static FORCEINLINE void SetString(KeyValues* settings, const char* key, const char* text)
{
    auto value = FindKey_1404744E0(settings, key, true);
    if (value)
        SetStringValue_140474FD0(value, text);
}

static FORCEINLINE void SetBoolean(KeyValues* settings, const char* key, byte state)
{
    auto value = FindKey_1404744E0(settings, key, true);
    if (value)
    {
        value->type = 2;
        value->value.integer = state != 0;
    }
}

static FORCEINLINE void SetInteger(KeyValues* settings, const char* key, int number)
{
    auto value = FindKey_1404744E0(settings, key, true);
    if (value)
    {
        value->value.integer = number;
        value->type = 2;
    }
}
}

// @decomp va=0x1404a99c0 symbol=ImagePanel_GetSettings_1404A99C0 status=cleaned name=vgui::ImagePanel::GetSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ImagePanel_GetSettings_1404A99C0(ImagePanel* panel, KeyValues* settings)
{
    Panel_GetSettings_1404CBD80(panel, settings);
    if (auto image = panel->image)
        SetString(settings, "image", image);
    if (auto fill = panel->fillColor)
        SetString(settings, "fillcolor", fill);
    if (auto draw = panel->drawColor)
        SetString(settings, "drawcolor", draw);
    if (panel->methods->GetBorder(panel))
    {
        auto border = panel->methods->GetBorder(panel);
        SetString(settings, "border", border->methods->Name(border));
    }
    SetBoolean(settings, "scaleImage", panel->scaleImage);
    const float scale = panel->scaleAmount;
    if (auto value = FindKey_1404744E0(settings, "scaleAmount", true))
    {
        value->value.real = scale;
        value->type = 3;
    }
    SetBoolean(settings, "tileImage", panel->tileImage);
    SetBoolean(settings, "tileHorizontally", panel->tileHorizontally);
    SetBoolean(settings, "tileVertically", panel->tileVertically);
    SetInteger(settings, "tileHorizontalOverride", panel->tileHorizontalOverride);
    SetInteger(settings, "tileVerticalOverride", panel->tileVerticalOverride);
}
