#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace
{
static FORCEINLINE void SetGlyph(char* output, const char* glyph)
{
    strncpy(output, glyph, 32);
    output[31] = 0;
}
}

// @decomp va=0x1409a2fb0 symbol=ButtonGlyph_1409A2FB0 status=cleaned name=MixedFontMessage::ButtonGlyph subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool ButtonGlyph_1409A2FB0(char* output, void*, const char* button)
{
    bool found = true;
    if (!strcmp(button, "X_BUTTON"))
        SetGlyph(output, "X");
    else if (!strcmp(button, "Y_BUTTON"))
        SetGlyph(output, "Y");
    else if (!strcmp(button, "A_BUTTON"))
        SetGlyph(output, "A");
    else if (!strcmp(button, "B_BUTTON"))
        SetGlyph(output, "B");
    else if (!strcmp(button, "L_SHOULDER"))
        SetGlyph(output, "2");
    else if (!strcmp(button, "R_SHOULDER"))
        SetGlyph(output, "3");
    else if (!strcmp(button, "BACK"))
        SetGlyph(output, "4");
    else if (!strcmp(button, "START"))
        SetGlyph(output, "5");
    else if (!strcmp(button, "STICK1"))
        SetGlyph(output, "6");
    else if (!strcmp(button, "STICK2"))
        SetGlyph(output, "7");
    else if (!strcmp(button, "L_TRIGGER"))
        SetGlyph(output, "0");
    else if (!strcmp(button, "R_TRIGGER"))
        SetGlyph(output, "1");
    else if (!strcmp(button, "UP"))
        SetGlyph(output, "U");
    else if (!strcmp(button, "DOWN"))
        SetGlyph(output, "D");
    else if (!strcmp(button, "LEFT"))
        SetGlyph(output, "L");
    else if (!strcmp(button, "RIGHT"))
        SetGlyph(output, "R");
    else if (!strcmp(button, "CREDITSIGN"))
        SetGlyph(output, "c");
    else
    {
        SetGlyph(output, "");
        found = false;
    }
    output[31] = 0;
    return found;
}
