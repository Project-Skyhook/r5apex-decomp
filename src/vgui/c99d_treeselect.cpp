#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct Node;
struct Tree
{
    void** methods;
    byte pad[0x2b8 - 8];
    Object* horizontal;
    Object* vertical;
    byte gap[16];
    Node* root;
};
struct Node
{
    void** methods;
    byte pad[0x27c - 8];
    int id;
    byte gap[16];
    Node** children;
    byte data[16];
    int count, reserved;
    bool expanded;
    byte spare[0x2e0 - 0x2b1];
    Tree* tree;
};
extern "C" Object* Input_14D40B3B8;
extern "C" Object* Manager_14D40B358;
extern "C" Node* Hit_140507480(Node*, int*, int*, int, int*, int, int);

static DECOMP_NOINLINE int Visible_140505BF0(Node* node)
{
    int rows = 1;
    if (node->expanded)
    {
        for (int i = 0; i < node->count; ++i)
            rows += Visible_140505BF0(node->children[i]);
    }
    return rows;
}

static FORCEINLINE bool Down(int code)
{
    return Call<0x90, bool>(Input_14D40B3B8, code);
}
}

// @decomp va=0x140509420 symbol=TreeSelect_140509420 status=cleaned name=TreeView::OnMousePressed subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeSelect_140509420(Tree* self, int key)
{
    bool ctrl = Down(83) || Down(84);
    bool shift = Down(79) || Down(80);
    if (key != 108 || !self->root)
        return;
    int x, y, left, top;
    Call<0x40, void>(Input_14D40B3B8, &x, &y);
    {
        Object* manager = Manager_14D40B358;
        auto** methods = manager->methods;
        using GetPos = void (*)(Object*, void*, int*, int*);
        reinterpret_cast<GetPos>(methods[0x98 / 8])(manager, Call<0, void*>(self), &left, &top);
        x -= left;
        y -= top;
    }
    if (x < 20)
        return;

    int dy = Call<0x138, bool>(self->vertical) ? Call<0x780, int>(self->vertical) : 0;
    int dx = Call<0x138, bool>(self->horizontal) ? Call<0x780, int>(self->horizontal) : 0;
    top = Visible_140505BF0(self->root);
    int first;
    left = -dy;
    first = 0;
    Node* item = Hit_140507480(self->root, &first, &top, -dx, &left, x, y);
    if (item)
    {
        if (!Call<0x7f8, bool>(item->tree, item->id))
            reinterpret_cast<void(*)(Tree*, int, bool, bool, bool)>(self->methods[0x7e0/8])(self, item->id, !ctrl && !shift, true, true);
    }
    else
        Call<0x7d8, void>(self);
}
