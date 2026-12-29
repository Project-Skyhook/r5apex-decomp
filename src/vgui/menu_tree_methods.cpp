// VGUI URLLabel, Menu, and CTreeViewListControl virtual method helpers
#include "tier0/platform.h"

namespace MenuMethods
{
struct Object { void** methods; };
struct Label : Object
{
    byte state[0x318];
    const char* url;
};
struct Menu : Object
{
    byte panel[0x288];
    Object* scroll;
};
struct TreeList : Object
{
    byte panel[0x2a0];
    int first, second;
};
struct Tree : Object
{
    byte panel[0xdc];
    int color;
    byte state[0x228];
    Object* scroll;
};
extern Object* schemes_14D40B3A8;
extern Object* system_14D40B370;
template<int Index, class Ret, class...Args>
static FORCEINLINE Ret Call(Object* obj, Args...args)
{
    using Fn = Ret (*)(Object*, Args...);
    return reinterpret_cast<Fn>(obj->methods[Index])(obj, args...);
}
}
using namespace MenuMethods;

// @decomp va=0x14050ba60 symbol=Label_OpenLink status=cleaned name=vgui::URLLabel::vfunc_110 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Label_OpenLink(Label* self, int key)
{
    if (key == 108 && self->url)
        Call<3, void>(system_14D40B370, "open", self->url);
}

// @decomp va=0x14050ec60 symbol=Menu_SetBorder status=cleaned name=vgui::Menu::vfunc_291 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Menu_SetBorder(Menu* self)
{
    auto schemes = schemes_14D40B3A8;
    auto methods = schemes->methods;
    using Lookup = Object* (*)(Object*, int);
    auto scheme = reinterpret_cast<Lookup>(methods[9])(schemes, Call<26, int>(self));
    auto border = Call<2, void*>(scheme, "MenuBorder");
    if (border)
        Call<74, void>(self, border);
}

// @decomp va=0x14050ab00 symbol=TreeList_SetLayout status=cleaned name=vgui::CTreeViewListControl::vfunc_240 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeList_SetLayout(TreeList* self, int first, int second)
{
    auto methods = self->methods;
    self->first = first;
    self->second = second;
    reinterpret_cast<void (*)(TreeList*, bool, bool)>(methods[72])(self, false, false);
}

// @decomp va=0x1405093a0 symbol=Tree_SetBackground status=cleaned name=CVGuiTree::vfunc_66 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Tree_SetBackground(Tree* self, int color)
{
    self->color = color;
    Call<66, void>(self->scroll, color);
}
