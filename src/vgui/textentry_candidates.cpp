// @decomp-flags /Od /fp:precise
// vgui::TextEntry IME candidate list creation and update helpers
#include "tier0/platform.h"


namespace
{
template<int N> struct MenuSlots : MenuSlots<N - 1>
{
    virtual void reserved(MenuSlots<N>*) = 0;
};
template<> struct MenuSlots<0> {};
struct Entry;
template<> struct MenuSlots<39> : MenuSlots<38> { virtual void setVisible(bool) = 0; };
template<> struct MenuSlots<43> : MenuSlots<42> { virtual void slot42(bool) = 0; };
template<> struct MenuSlots<50> : MenuSlots<49> { virtual void slot49(Entry*) = 0; };
template<> struct MenuSlots<55> : MenuSlots<54> { virtual void slot54(Entry*) = 0; };
template<> struct MenuSlots<73> : MenuSlots<72> { virtual void layout(bool, bool) = 0; };
template<> struct MenuSlots<143> : MenuSlots<142> { virtual void slot142(bool) = 0; };
template<> struct MenuSlots<144> : MenuSlots<143> { virtual void slot143(bool) = 0; };
template<> struct MenuSlots<245> : MenuSlots<244>
{
    virtual int addItem(const char*, const wchar_t*, void*, Entry*, void*) = 0;
};
template<> struct MenuSlots<275> : MenuSlots<274> { virtual void itemHeight(int) = 0; };
struct Menu : MenuSlots<282>
{
    virtual int count() = 0;
    virtual int idAt(int) = 0;
    virtual void slot284() = 0;
    virtual void slot285(wchar_t) = 0;
    virtual void slot286(int) = 0;
};
struct Entry;
struct Methods
{
    void* gap[273];
    void (*create)(Entry*);
    void (*hide)(Entry*);
    void* gap2[38];
    void (*coordinates)(Entry*, int, int*, int*);
};
struct Entry
{
    Methods* methods;
    u8 panel[0x480];
    int cursor;
    u8 gap1[0x34];
    wchar_t mask;
    u8 gap2[6];
    int spacing;
    u8 gap3[0x264];
    Menu* menu;
};
struct Input;
struct InputMethods
{
    void* gap[5];
    bool (*numbered)(Input*);
    bool (*oneBased)(Input*);
    void* reserved[5];
    u32 (*candidate)(Input*, int, int, wchar_t*);
    int (*selected)(Input*);
    int (*start)(Input*);
    int (*count)(Input*);
};
struct Input { InputMethods* methods; };
struct Surface;
struct SurfaceMethods
{
    void* gap[53];
    void (*screen)(Surface*, int*, int*);
    void* gap2[104];
    void (*convert)(Surface*, const wchar_t*, wchar_t*, size_t);
};
struct Surface { SurfaceMethods* methods; };
struct Item;
struct ItemMethods
{
    void* gap[38];
    void (*visible)(Item*, bool);
};
struct Item { ItemMethods* methods; };
}

extern "C" void* Allocate_1401B31C0(size_t);
extern "C" Menu* Construct_14050C1B0(void*, Entry*, const char*);
extern "C" const char MenuName_14138E6E8[];
extern "C" const char Candidate_14138E700[];
extern "C" void Size_1404C38E0(void*, int*, int*);
extern "C" int Height_1404C8D40(Entry*);
extern "C" void ToScreen_1404C8210(Entry*, int*, int*);
extern "C" void Position_1404C37E0(Menu*, int, int);
extern "C" Input* Input_14039E230();
extern "C" Item* Item_14050EE60(Menu*, int);
extern "C" Surface* Surface_1401FD8E0();
extern "C" void Label_1404AB7F0(Item*, const wchar_t*, int);
extern "C" const wchar_t Numbered_14138E710[];
extern "C" int Format_14047CAC0(wchar_t*, size_t, const wchar_t*, ...);
extern "C" void Highlight_140510DF0(Menu*, int);

// @decomp va=0x1404fd3b0 symbol=TextEntry_UpdateCandidates status=cleaned name=shared_vfunc_4fd3b0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_UpdateCandidates(Entry* self)
{
    Input* input = Input_14039E230();
    if (!input)
        return;
    int count = input->methods->count(input);
    int selected = input->methods->selected(input);
    int start = input->methods->start(input);
    if (count == 0)
    {
        self->methods->hide(self);
        return;
    }
    int items = self->menu ? self->menu->count() : 0;
    if (items != count)
    {
        self->methods->create(self);
        return;
    }
    int offset = input->methods->oneBased(input) ? 1 : 0;
    for (int i = start; i < start + count; ++i)
    {
        int id = self->menu->idAt(i - start);
        Item* item = Item_14050EE60(self->menu, id);
        if (!item)
            continue;
        item->methods->visible(item, true);
        bool active = i == selected ? true : false;
        wchar_t candidate[32];
        u32 length = input->methods->candidate(input, i, 32, candidate);
        candidate[length] = 0;
        Surface* surface = Surface_1401FD8E0();
        wchar_t text[32];
        surface->methods->convert(surface, candidate, text, 32);
        if (!input->methods->numbered(input))
            Label_1404AB7F0(item, text, 0);
        else
        {
            wchar_t numbered[64];
            Format_14047CAC0(numbered, 63, Numbered_14138E710, i - start + offset, text);
            numbered[63] = 0;
            Label_1404AB7F0(item, numbered, 0);
        }
        if (active)
            Highlight_140510DF0(self->menu, id);
    }
}

// @decomp va=0x1404fcc60 symbol=TextEntry_CreateCandidates status=cleaned name=shared_vfunc_4fcc60 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_CreateCandidates(Entry* self)
{
    self->methods->hide(self);
    Input* input = Input_14039E230();
    if (!input)
        return;
    void* storage = Allocate_1401B31C0(0x598);
    self->menu = storage ? Construct_14050C1B0(storage, self, MenuName_14138E6E8) : nullptr;
    self->menu->slot285(self->mask);
    self->menu->slot286(self->spacing);
    int width, height;
    Size_1404C38E0(self, &width, &height);
    self->menu->itemHeight(height);
    int start = input->methods->start(input);
    int count = input->methods->count(input);
    int selected = input->methods->selected(input);
    if (count == 0)
        return;
    int offset = input->methods->oneBased(input) ? 1 : 0;
    for (int i = start; i < start + count; ++i)
    {
        bool active = i == selected ? true : false;
        wchar_t candidate[32];
        u32 length = input->methods->candidate(input, i, 32, candidate);
        candidate[length] = 0;
        Surface* surface = Surface_1401FD8E0();
        wchar_t text[32];
        surface->methods->convert(surface, candidate, text, 32);
        int id;
        if (!input->methods->numbered(input))
            id = self->menu->addItem(Candidate_14138E700, text, nullptr, self, nullptr);
        else
        {
            wchar_t numbered[64];
            Format_14047CAC0(numbered, 63, Numbered_14138E710, i - start + offset, text);
            numbered[63] = 0;
            id = self->menu->addItem(Candidate_14138E700, numbered, nullptr, self, nullptr);
        }
        if (active)
            Highlight_140510DF0(self->menu, id);
    }
    self->menu->slot142(false);
    self->menu->setVisible(true);
    self->menu->slot49(self);
    self->menu->slot54(self);
    self->menu->slot143(false);
    self->menu->slot42(true);
    int x, y;
    self->methods->coordinates(self, self->cursor, &x, &y);
    y = Height_1404C8D40(self);
    ToScreen_1404C8210(self, &x, &y);
    self->menu->layout(true, false);
    int menuWidth, menuHeight;
    Size_1404C38E0(self->menu, &menuWidth, &menuHeight);
    Surface* surface = Surface_1401FD8E0();
    int screenWidth, screenHeight;
    surface->methods->screen(surface, &screenWidth, &screenHeight);
    if (screenWidth - menuWidth > x)
    {
        if (screenHeight - menuHeight > y)
            Position_1404C37E0(self->menu, x, y);
        else
            Position_1404C37E0(self->menu, x, y - menuHeight - Height_1404C8D40(self));
    }
    else if (screenHeight - menuHeight > y)
        Position_1404C37E0(self->menu, x - menuWidth, y);
    else
        Position_1404C37E0(self->menu, x - menuWidth, y - menuHeight - Height_1404C8D40(self));
}
