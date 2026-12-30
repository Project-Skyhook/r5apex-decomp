#include "tier0/platform.h"

namespace
{
struct Surface
{
    struct Methods
    {
        void* pad00[92];
        int (*GetCharacterWidth)(Surface*, int, unsigned);
    }* methods;
};
struct RichTextPos
{
    struct Methods
    {
        void* pad00[290];
        void (*LineBreak)(RichTextPos*, int*, int*);
        void* pad918[4];
        int (*FindLineStart)(RichTextPos*, int*);
    }* methods;
    byte pad08[0x288];
    u16* text;
    byte pad298[0x10];
    int textLen;
    byte pad2AC[0x4];
    int* lineBreaks;
    byte pad2B8[0x54];
    int indent;
    byte pad310[0x4];
    int font;
    byte pad318[0x68];
    int marginX;
    int marginY;
};
extern "C" Surface* g_pISurface_14d40b3b0;
}

// @decomp va=0x1404db340 symbol=RichTextCommon_GetCharPos status=cleaned name=vgui::RichTextCommon::GetCharPos subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextCommon_GetCharPos(RichTextPos* self, s32 targetPos, s32* outX, s32* outY)
{
    s32 x = self->marginX;
    s32 y = self->marginY;
    self->indent = 0;
    s32 lineIdx = 0;
    s32 i = self->methods->FindLineStart(self, &lineIdx);
    for (; i < self->textLen; i++)
    {
        u16 ch = self->text[i];
        if (targetPos == i)
        {
            if (self->lineBreaks[lineIdx] == i)
            {
                self->methods->LineBreak(self, &x, &y);
            }
            break;
        }
        if (self->lineBreaks[lineIdx] == i)
        {
            self->methods->LineBreak(self, &x, &y);
            lineIdx++;
        }
        auto surface = g_pISurface_14d40b3b0;
        int font = self->font;
        x += surface->methods->GetCharacterWidth(surface, font, ch);
    }
    *outX = x;
    *outY = y;
}
