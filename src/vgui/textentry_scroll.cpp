// @decomp-flags /Od /fp:precise /Ob2
// vgui::TextEntry horizontal/vertical scroll start calculation
#include "tier0/platform.h"


namespace
{
template<int N> struct PanelSlots : PanelSlots<N - 1>
{
    virtual void reserved(PanelSlots<N>*) = 0;
};
template<> struct PanelSlots<0> {};
struct ScrollBar : PanelSlots<240> { virtual int getValue() = 0; };
struct Buffer { u8 storage[32]; };
struct Entry
{
    u8 panel[0x428];
    Buffer text;
    Buffer undo;
    Buffer breaks;
    int cursor;
    u8 gap0[9];
    bool hidden;
    u8 gap1[2];
    bool pending;
    u8 gap2[0x1f];
    int font;
    u8 gap3[4];
    wchar_t mask;
    u8 gap4[6];
    int spacing;
    u8 gap5[5];
    bool multiline;
    u8 gap6[6];
    ScrollBar* scroll;
    u8 gap7[0x1c];
    int firstLine;
    int firstVisible;
    bool horizontalScroll;
};
struct CommandLine;
struct CommandMethods
{
    void* gap[11];
    int (*find)(CommandLine*, const char*);
};
struct CommandLine { CommandMethods* methods; };
struct Variable
{
    u8 gap[0x48];
    Variable* parent;
    u8 gap2[0x1c];
    int value;
    FORCEINLINE void read(int& output) const { output = parent->value; }
};
struct Surface;
struct SurfaceMethods
{
    void* gap[88];
    int (*fontHeight)(Surface*, int);
};
struct Surface { SurfaceMethods* methods; };
}

extern "C" CommandLine* CommandLine_14045D320();
extern "C" const char Tools_14132DAC0[];
extern "C" Variable Variable_141F0A8D0;
extern "C" int Length_1401E9530(Buffer*);
extern "C" wchar_t& At_1403A6AE0(Buffer*, int);
extern "C" int& Break_1401E9520(Buffer*, int);
extern "C" int Height_1404C8D40(Entry*);
extern "C" int Width_1404C8C90(Entry*);
extern "C" Surface* Surface_1401FD8E0();
extern "C" int Max_1401F8FA0(int, int);
extern "C" int CursorLine_1404F7F80(Entry*);
extern "C" void Scroll_1404F7740(Entry*, int);
extern "C" int CharWidth_1404F0A40(int, wchar_t, wchar_t, int);

// @decomp va=0x1404fabe0 symbol=TextEntry_ComputeScrollStart status=cleaned name=shared_vfunc_4fabe0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int TextEntry_ComputeScrollStart(Entry* self, int* outLine)
{
    int first = 0;
    int lines = Length_1401E9530(&self->breaks);
    int line = 0;
    CommandLine* command = CommandLine_14045D320();
    int currentValue;
    // This build evaluates the tools setting even though scrolling ignores it.
    bool setting = !command->methods->find(command, Tools_14132DAC0) &&
        (Variable_141F0A8D0.read(currentValue), static_cast<u8>(currentValue ? 1 : 0)) ? true : false;
    if (self->scroll && !self->pending)
        line = self->scroll->getValue();
    else
    {
        int font = self->font;
        int visible;
        if (font)
        {
            int height = Height_1404C8D40(self);
            Surface* surface = Surface_1401FD8E0();
            int row = surface->methods->fontHeight(surface, font) + 1;
            visible = height / row;
            visible = Max_1401F8FA0(visible, 1);
        }
        else
            visible = 1;
        if (lines > visible)
        {
            int current = CursorLine_1404F7F80(self);
            line = self->firstLine;
            if (current < self->firstLine)
            {
                line = current;
                if (self->scroll)
                {
                    Scroll_1404F7740(self, 1);
                    line = self->scroll->getValue();
                }
            }
            else if (current > self->firstLine + visible - 1)
            {
                line = current - visible + 1;
                if (self->scroll)
                {
                    Scroll_1404F7740(self, -1);
                    line = self->scroll->getValue();
                }
            }
        }
        else if (!self->multiline)
        {
            bool done = false;
            while (!done)
            {
                done = true;
                int x = 3;
                for (int i = self->firstVisible; i < Length_1401E9530(&self->text); ++i)
                {
                    done = false;
                    wchar_t ch = At_1403A6AE0(&self->text, i);
                    if (self->hidden)
                        ch = L'*';
                    if (self->cursor == i)
                        break;
                    x += CharWidth_1404F0A40(font, ch, self->mask, self->spacing);
                }
                if (x >= Width_1404C8C90(self))
                {
                    self->firstVisible++;
                    continue;
                }
                if (x <= 0 && self->firstVisible > 0)
                    self->firstVisible--;
                break;
            }
            if (self->firstVisible > Length_1401E9530(&self->text))
                self->firstVisible = Length_1401E9530(&self->text);
        }
    }
    if (line > 0)
    {
        *outLine = line;
        if (line && line < Length_1401E9530(&self->breaks))
            first = Break_1401E9520(&self->breaks, line - 1);
    }
    if (!self->horizontalScroll)
        return 0;
    self->firstLine = line;
    if (self->multiline)
        return first;
    else
        return self->firstVisible;
}
