// vgui::TreeView visible row list population and scheme application
#include "tier0/platform.h"

namespace TreeMethods
{
struct Object { void** methods; };
struct Slot { Object* item; int prev, next; };
struct ItemList { Object** items; s64 capacity, growth; int size; };
struct Tree : Object
{
    byte panel[0xdc];
    int background;
    byte state[0x198];
    Slot* slots;
    unsigned capacity;
    byte list[32];
    int last;
    byte layout[0x40];
    ItemList selection;
    Object* scrollbar;
    int lastSelected;
};
struct IndexList
{
    int* items;
    s64 capacity, growth;
    int size;
};
struct TreeList
{
    byte panel[0x280];
    Object* tree;
    byte state[40];
    IndexList rows;
};
extern void Grow_1401E9C50(IndexList*, s64);
extern void Apply_1404C98C0(Tree*, Object*);
template<int Index, class Ret, class...Args>
static FORCEINLINE Ret Call(Object* obj, Args...args)
{
    using Fn = Ret (*)(Object*, Args...);
    return reinterpret_cast<Fn>(obj->methods[Index])(obj, args...);
}
}
using namespace TreeMethods;

// @decomp va=0x14050b010 symbol=TreeList_AddVisibleRows status=cleaned name=TreeList_AddVisibleRows subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeList_AddVisibleRows(TreeList* self, int index)
{
    auto& rows = self->rows;
    int pos = rows.size;
    s64 extra = pos + 1 - rows.capacity;
    int total = pos;
    if (extra > 0)
    {
        Grow_1401E9C50(&rows, extra);
        total = rows.size;
    }
    rows.size = total + 1;
    rows.items[pos] = index;
    if (Call<272, bool>(self->tree, index))
    {
        int count = Call<241, int>(self->tree, index);
        for (int i = 0; i < count; ++i)
            TreeList_AddVisibleRows(self, Call<242, int>(self->tree, index, i));
    }
}

static FORCEINLINE void UpdateBackground(Tree* self, Object* scheme)
{
    auto methods = self->methods;
    int background, fallback;
    using Lookup = int* (*)(Tree*, int*, const char*, Object*);
    using Resolve = int* (*)(Tree*, int*, const char*, int, Object*);
    auto color = reinterpret_cast<Lookup>(methods[93])(self, &fallback, "WindowDisabledBgColor", scheme);
    color = reinterpret_cast<Resolve>(methods[92])(self, &background, "TreeView.BgColor", *color, scheme);
    reinterpret_cast<void (*)(Tree*, int)>(methods[66])(self, *color);
}

// @decomp va=0x1405092d0 symbol=Tree_ApplyScheme status=cleaned name=vgui::TreeView::vfunc_94 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Tree_ApplyScheme(Tree* self, Object* scheme)
{
    Apply_1404C98C0(self, scheme);
    auto methods = self->methods;
    auto border = Call<2, void*>(scheme, "ButtonDepressedBorder");
    reinterpret_cast<void (*)(Tree*, void*)>(methods[74])(self, border);
    UpdateBackground(self, scheme);
    methods = self->methods;
    auto fonts = scheme->methods;
    bool proportional = reinterpret_cast<bool (*)(Tree*)>(methods[27])(self);
    auto font = reinterpret_cast<int (*)(Object*, const char*, bool)>(fonts[3])(scheme, "Default", proportional);
    reinterpret_cast<void (*)(Tree*, int)>(methods[249])(self, font);
    Call<66, void>(self->scrollbar, self->background);
}
