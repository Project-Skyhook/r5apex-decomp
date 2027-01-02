#include "tier0/platform.h"
#include <intrin.h>

namespace
{
static FORCEINLINE const unsigned char* Cursor(const unsigned char* p)
{
    return reinterpret_cast<const unsigned char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)p)));
}

static FORCEINLINE int FoldLower(int character) {
    return static_cast<unsigned int>(character - 'A') <= ('Z' - 'A') ? character + ('a' - 'A') : character;
}

static FORCEINLINE int CompareLanguage(const unsigned char* rhs, const unsigned char* lhs) {
    for (;;) {
        int left = lhs[0], right = rhs[0];
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            rhs = Cursor(rhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
        left = lhs[1];
        right = rhs[1];
        lhs += 2;
        rhs = Cursor(rhs + 2);
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            rhs = Cursor(rhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
    }
}

struct Label;
struct Methods
{
    byte start[0x28];
    void (*Repaint)(Label*);
    byte slots[0x130 - 0x30];
    void (*Visible)(Label*, bool);
    byte slots2[0x240 - 0x138];
    void (*Layout)(Label*, bool, bool);
    byte slots3[0x788 - 0x248];
    void (*Size)(Label*, int*, int*);
    void (*Align)(Label*, int);
    byte slots4[0x7d8 - 0x798];
    void (*Font)(Label*, u16);
    void (*Color)(Label*, int);
    byte slots5[0x800 - 0x7e8];
    void (*SetHotkey)(Label*, u16);
    byte slots6[0x880 - 0x808];
    u16 (*FindWide)(Label*, const wchar_t*);
    u16 (*FindNarrow)(Label*, const char*);
};
struct Localize
{
    struct Table
    {
        void* slots[11];
        const wchar_t* (*Find)(Localize*, const char*);
    }* methods;
};
extern "C" Localize* g_Localize_14D40B388;
struct Image { byte pad[0x50]; byte flags; };
struct Label
{
    Methods* methods;
    byte pad[0x280];
    Image* text;
    byte reserved[0x68];
    bool english, wrap, currentWrap, center, currentCenter;
};
struct Engine
{
    struct Table
    {
        byte slots[0x820];
        void (*Language)(Engine*, char*, int);
    }* methods;
};
struct Item
{
    byte text[6][32];
    int mask, type, reserved, x, y, extra;
};
struct Layout
{
    byte pad[0x714];
    int selected;
    Item items[3];
    Label* labels[6];
    byte reserved[8];
    u16 font;
    int color;
    byte pad2[12];
    int gap, unused, margin;
    byte pad3[8];
    bool active;
};
static_assert(sizeof(Item) == 0xd8, "Footer data stride");
static_assert(offsetof(Layout, labels) == 0x9a0, "Footer button array");
static_assert(offsetof(Label, text) == 0x288, "Button text image");

extern "C" Engine* g_Engine_14D415040;
extern "C" void SetText_1404FEE10(Image*, const char*, bool, bool);
extern "C" const char* GetText_14047FB40(const byte*);
extern "C" void SetBounds_1404C3930(Label*, int, int, int, int);

static FORCEINLINE void Update(Label* label, const byte* field)
{
    const char* text = GetText_14047FB40(field);
    SetText_1404FEE10(label->text, text, false, false);
    auto* methods = label->methods;
    if (*text == '#')
        methods->SetHotkey(label, methods->FindWide(label,
            g_Localize_14D40B388->methods->Find(g_Localize_14D40B388, text)));
    else
        methods->SetHotkey(label, methods->FindNarrow(label, text));
    label->currentWrap = label->wrap;
    label->currentCenter = label->center;
    label->methods->Layout(label, false, false);
    label->methods->Repaint(label);
}

}
// @decomp va=0x14093e940 symbol=LayoutItemLabels_14093E940 status=cleaned name=BaseModUI::CBaseModFooterPanel::FixLayout subsys=client_entities
extern "C" DECOMP_NOINLINE void LayoutItemLabels_14093E940(Layout* self)
{
    if (!self->active)
        return;

    char language[64];
    g_Engine_14D415040->methods->Language(g_Engine_14D415040, language, sizeof(language));
    bool english = !*language || !CompareLanguage((const byte*)"english", (const byte*)language);
    Item& item = self->items[self->selected];
    int x = item.x;
    int order[6] = {1};
    if (item.type != 2) {
        order[0] = 1;
        order[1] = 2;
        order[2] = 4;
        order[3] = 8;
        order[4] = 16;
        order[5] = 32;
    } else {
        order[0] = 1;
        order[1] = 2;
        order[2] = 8;
        order[3] = 4;
        order[4] = 16;
        order[5] = 32;
    }
    auto* button = order;
    auto** current = self->labels;
    unsigned i = 0;
    do
    {
        Label* label = *current;
        if (!label)
            continue;
        label->methods->Font(label, self->font);
        label->methods->Color(label, self->color);
        int bit = *button;

        label->methods->Visible(label, (item.mask & bit) != 0);
        if (!(item.mask & bit))
            continue;
        if (bit & 1) Update(label, item.text[0]);
        else if (bit & 2) Update(label, item.text[1]);
        else if (bit & 4) Update(label, item.text[2]);
        else if (bit & 8) Update(label, item.text[3]);
        else if (bit & 16) Update(label, item.text[4]);
        else if (bit & 32) Update(label, item.text[5]);
        int width, height;
        label->methods->Size(label, &width, &height);
        SetBounds_1404C3930(label, x, item.y, width + self->margin, height);
        label->methods->Align(label, 4);
        if (english)
        {
            label->english = true;
            label->text->flags |= 32;
            label->methods->Layout(label, false, false);
        }
        x += self->gap + self->margin + width;
    } while (++i, ++current, ++button, unsigned(_mm_cvtsi128_si32(_mm_cvtsi32_si128(i))) < 6u);
}
