// @decomp-flags /Od
// vgui::TextEntry formatted text-run draw loop
#include "tier0/platform.h"

namespace TextRuns
{
struct Event
{
    Event* next;
    int position, type;
};
struct Span { int start, length, flags; };
struct TextEntry;
struct Methods
{
    void* pad[308];
    int (*draw)(TextEntry*, int, int, int, int, u16, int, u32, u32, bool, int);
};
struct TextEntry { Methods* methods; };
}
using namespace TextRuns;

extern "C" void EventInit_1404F2B00(Event*);
extern "C" void Construct_1401B32C0(Event*, size_t, size_t, void (*)(Event*));
extern "C" void Insert_1404F25E0(int, int, int, int, int, Event*, Event**);

// @decomp va=0x1404f26f0 symbol=TextEntry_DrawRuns status=cleaned name=shared_vfunc_4f26f0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_DrawRuns(TextEntry* self, int x, int y, int start, int end,
    int selectionStart, int selectionEnd, const Span* spans, int spanCount,
    u16 font, int size, u32 color, u32 highlight)
{
    if (!(end - start))
        return;
    bool selected;
    int count, i, position;
    Event* head;
    int marked;
    Event events[64];
    Construct_1401B32C0(events, sizeof(Event), 64, EventInit_1404F2B00);
    head = nullptr;
    count = 0;
    if (selectionStart >= 0)
    {
        Insert_1404F25E0(start, end, selectionStart, 3, count++, events, &head);
    }
    if (selectionEnd >= 0)
    {
        Insert_1404F25E0(start, end, selectionEnd, 4, count++, events, &head);
    }
    for (i = 0; i < spanCount; ++i)
    {
        Insert_1404F25E0(start, end, spans[i].start, 1, count++, events, &head);
        Insert_1404F25E0(start, end, spans[i].start + spans[i].length, 2, count++, events, &head);
    }
    position = start;
    selected = false;
    marked = 0;
    while (head)
    {
        if (head->position - position > 0)
            x += self->methods->draw(self, x, y, position, head->position, font, size, color, highlight, selected, marked);
        position = head->position;
        switch (head->type)
        {
        case 3: selected = true; break;
        case 4: selected = false; break;
        case 1: marked = 1; break;
        case 2: marked = 0; break;
        }
        head = head->next;
    }
    if (position < end)
        x += self->methods->draw(self, x, y, position, end, font, size, color, highlight, selected, marked);
}
