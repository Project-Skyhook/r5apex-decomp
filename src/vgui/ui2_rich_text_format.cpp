// Source Engine vgui: vgui::RichTextCommon::SetTextColor, vgui::RichTextCommon::SetTextIndent, and vgui::RichTextCommon::ResetFormatAtOffset helpers.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Format
{
    u32 color;
    int indent;
    int fields[4];
    int position;
};

struct RichText
{
    struct Methods
    {
        void* reserved[278];
        bool (*CanEdit)(RichText*);
        void* others[18];
        int (*FindTextLine)(RichText*, int);
    }* methods;
    byte start[0xd8];
    u32 foreground;
    byte reserved[0x1c4];
    int position;
    byte beforeFormats[0x24];
    struct Formats
    {
        Format* entries;
        s64 capacity;
        s64 growSize;
        int count;
    } formats;
    byte other[0x1c];
    int selection;
    byte selectionState[0x40];
    bool hasSelection;
    byte beforeLine[0x27];
    int line;
    byte beforePending[0x24];
    bool pending;
    byte beforeWorking[0xb];
    u32 currentColor;
    int currentIndent;
    bool transient;
    byte pad[3];
    int format;
};

extern "C" int AppendRichTextFormat_1404E1AF0(RichText::Formats*, const Format*);
extern "C" int FindRichTextFormat_1404DC3A0(RichText*, int);
}

// @decomp va=0x1404dc460 symbol=RichTextCommon_1404DC460 status=cleaned name=vgui::RichTextCommon::SetTextColor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextCommon_1404DC460(RichText* text, u32 color)
{
    Format& last = (text->formats.entries + text->formats.count)[-1];
    if (last.color == color)
        return;
    const int position = text->position;
    if (last.position == position)
        last.color = color;
    else
    {
        Format format = last;
        format.position = position;
        format.color = color;
        AppendRichTextFormat_1404E1AF0(&text->formats, &format);
    }
}

// @decomp va=0x1404dc6e0 symbol=RichTextCommon_1404DC6E0 status=cleaned name=vgui::RichTextCommon::SetTextIndent subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextCommon_1404DC6E0(RichText* text, int indent)
{
    if (indent < 0)
        indent = 0;
    else if (indent > 255)
        indent = 255;
    Format& last = (text->formats.entries + text->formats.count)[-1];
    if (last.indent == indent)
        return;
    const int position = text->position;
    if (last.position == position)
        last.indent = indent;
    else
    {
        Format format = last;
        format.position = position;
        format.indent = indent;
        AppendRichTextFormat_1404E1AF0(&text->formats, &format);
    }
}

// @decomp va=0x1404dc2f0 symbol=RichTextCommon_1404DC2F0 status=cleaned name=vgui::RichTextCommon::ResetFormatAtOffset subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextCommon_1404DC2F0(RichText* text, int offset)
{
    if (!text->methods->CanEdit(text))
        return;
    text->currentColor = text->foreground;
    text->selection = 0;
    text->hasSelection = false;
    text->line = text->methods->FindTextLine(text, offset);
    text->format = FindRichTextFormat_1404DC3A0(text, offset);
    text->currentColor = text->formats.entries[text->format].color;
    _ReadWriteBarrier();
    text->currentIndent = text->formats.entries[text->format].indent;
    text->transient = false;
    text->pending = false;
}
