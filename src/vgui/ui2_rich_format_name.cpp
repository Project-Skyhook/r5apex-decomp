// Source Engine vgui: vgui::RichTextCommon::SetRichTextFormatName implementation.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct RichText
{
    byte attributes[0x328];
    char formatName[32];
};
}

// @decomp va=0x1404deed0 symbol=SetRichTextFormatName_1404DEED0 status=cleaned name=vgui::RichTextCommon::SetRichTextFormatName subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool SetRichTextFormatName_1404DEED0(RichText* text, const char* name)
{
    if (strlen(name) >= sizeof(text->formatName))
        return false;
    strcpy(text->formatName, name);
    return true;
}
