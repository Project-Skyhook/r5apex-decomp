// Source Engine vgui: vgui::RichTextCommon::MoveCursorNextWord and vgui::RichTextCommon::MoveCursorPrevWord helpers.
#include "tier0/platform.h"

namespace
{
struct RichText
{
    struct Methods
    {
        void* reserved[5];
        void (*Repaint)(RichText*);
    }* methods;
    byte reserved[0x288];
    const wchar_t* text;
    s64 capacity;
    s64 growSize;
    int length;
    byte state[0x50];
    int cursor;
};
extern "C" int IsSpace_1411BBE04(wchar_t);
}

// @decomp va=0x1404de220 symbol=RichTextCommon_1404DE220 status=cleaned name=vgui::RichTextCommon::MoveCursorNextWord subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextCommon_1404DE220(RichText* text)
{
    while (++text->cursor < text->length)
        if (IsSpace_1411BBE04(text->text[text->cursor]))
            break;
    while (++text->cursor < text->length)
        if (!IsSpace_1411BBE04(text->text[text->cursor]))
            break;
    if (text->cursor > text->length)
        text->cursor = text->length;
    text->methods->Repaint(text);
}

// @decomp va=0x1404de2e0 symbol=RichTextCommon_1404DE2E0 status=cleaned name=vgui::RichTextCommon::MoveCursorPrevWord subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextCommon_1404DE2E0(RichText* text)
{
    if (text->cursor < 1)
        return;
    while (--text->cursor >= 0)
        if (!IsSpace_1411BBE04(text->text[text->cursor]))
            break;
    while (--text->cursor >= 0)
        if (IsSpace_1411BBE04(text->text[text->cursor]))
            break;
    ++text->cursor;
    text->methods->Repaint(text);
}
