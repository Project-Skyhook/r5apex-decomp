#include "tier0/platform.h"

namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct Tree
{
    void** methods;
    byte pad[0x27c - 8];
    byte flags;
};
struct Node
{
    void** methods;
    byte pad[0x27c - 8];
    int id;
    byte gap[0x2b0 - 0x280];
    bool expanded;
    byte spare[0x2e0 - 0x2b1];
    Tree* tree;
    int pending;
};
extern "C" Object* Input_14D40B3B8;
extern "C" Object* Manager_14D40B358;
extern "C" void SetExpanded_140505A20(Node*, bool);

static FORCEINLINE bool Down(int code)
{
    return Call<0x90, bool>(Input_14D40B3B8, code);
}
}

// @decomp va=0x140506f60 symbol=TreeMouse_140506F60 status=cleaned name=TreeViewItem::OnMousePressed subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeMouse_140506F60(Node* self, int key)
{
    self->pending = 0;
    bool ctrl = Down(83) || Down(84);
    bool shift = Down(79) || Down(80);
    int x, y;
    Call<0x40, void>(Input_14D40B3B8, &x, &y);
    byte flags = self->tree->flags;
    if (key == 108)
    {
        int left, top;
        Object* manager = Manager_14D40B358;
        auto** methods = manager->methods;
        using GetPos = void (*)(Object*, void*, int*, int*);
        reinterpret_cast<GetPos>(methods[0x98 / 8])(manager, Call<0, void*>(self), &left, &top);
        x -= left;
        y -= top;
        if (x < 20)
        {
            if (flags & 8)
                SetExpanded_140505A20(self, !self->expanded);
        }
        else if (shift)
            Call<0x800, void>(self->tree, self->id);
        else if (Call<0x7f8, bool>(self->tree, self->id))
            self->pending = ctrl ? 1 : 2;
        else
            Call<0x7e0, void>(self->tree, self->id, !ctrl, true, true);
    }
    else if (key == 109)
    {
        Call<0x948, void>(self->tree, self->id);
        Call<0x940, void>(self->tree, self->id, x, y);
    }
}
