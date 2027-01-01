#include "tier0/pointer_bits.h"
#include "tier0/platform.h"

namespace TreeViewLayout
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
    int unused, inset;
    byte gap[8];
    Node* root;
    byte data[0x30];
    Object* viewport;
    int spare;
    bool externalV, externalH;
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
    byte spare[7];
    int width;
    Tree* tree;
};
static_assert(offsetof(Tree, root) == 0x2d8, "Tree root offset");
static_assert(offsetof(Tree, externalV) == 0x31c, "Tree scrollbar flag offset");
static_assert(offsetof(Node, width) == 0x2b8, "Node width offset");

extern "C" Object* Manager_14D40B358;
extern "C" int Height_140505DC0(Node*);
extern "C" void Position_1404C37E0(Object*, int, int);
extern "C" void Size_1404C3890(Object*, int, int);
extern "C" void LayoutNode_140507290(Node*, int*, int*, int, int*);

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

template<int Offset, class T, class A, class B>
static FORCEINLINE void Manage(T* self, A first, B second)
{
    Object* manager = Manager_14D40B358;
    auto** methods = manager->methods;
    using Method = void (*)(Object*, void*, A, B);
    reinterpret_cast<Method>(methods[Offset / 8])(manager, Call<0, void*>(self), first, second);
}

static FORCEINLINE void Arrange(Tree* self, int& rows, int dx, int dy)
{
    // Pixel scrolling keeps every visible row in the layout pass.
    int skip = 0;
    dy = -dy;
    LayoutNode_140507290(self->root, &skip, &rows, -dx, &dy);
}

// @decomp va=0x140508bd0 symbol=TreeView_PerformLayout_140508BD0 status=cleaned name=TreeView::PerformLayout subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeView_PerformLayout_140508BD0(Tree* self)
{
    int w, h;
    Manage<0x60>(self, &w, &h);
    if (!self->root)
    {
        Manage<0x58>(self->viewport, w - self->inset, h);
        return;
    }

    int hw, hh, vw, vh;
    if (self->externalH)
        hw = hh = 0;
    else
        Manage<0x60>(self->horizontal, &hw, &hh);
    if (self->externalV)
        vw = vh = 0;
    else
        Manage<0x60>(self->vertical, &vw, &vh);

    // Each scrollbar reduces the space available on the other axis.
    bool horizontal = false;
    Node* root = self->root;
    int rows;
    const int visible = Visible_140505BF0(root);
    int range = h;
    int width = static_cast<const volatile int&>(root->width) + 10;
    rows = visible;
    int height = Height_140505DC0(PointerOps::ThroughSimd(root));
    bool vertical = height > range;
    if (!vertical)
    {
        if (width > w)
        {
            horizontal = true;
            range -= hh;
            vertical = height > range;
        }
    }
    else
    {
        horizontal = width > w - vw - 2;
        if (horizontal)
            range -= hh;
    }

    int viewW = w - self->inset;
    int viewH = h;
    int dy = 0;
    if (vertical)
    {
        viewW -= vw + 2;
        int extent = h;
        if (horizontal)
            extent -= hh;
        Call<0x130, void>(self->vertical, true);
        Call<0x1f0, void>(self->vertical, false);
        Call<0x798, void>(self->vertical, range);
        Call<0x788, void>(self->vertical, 0, height);
        Call<0x7d8, void>(self->vertical, 20);
        if (!self->externalV)
        {
            Position_1404C37E0(self->vertical, w - vw - 2, 0);
            Size_1404C3890(self->vertical, vw, extent - 2);
        }
        dy = Call<0x780, int>(self->vertical);
    }
    else
    {
        Call<0x130, void>(self->vertical, false);
        Call<0x778, void>(self->vertical, 0);
    }

    int dx = 0;
    if (horizontal)
    {
        viewH -= hh + 2;
        int extent = w;
        if (vertical)
            extent -= vw;
        Call<0x130, void>(self->horizontal, true);
        Call<0x1f0, void>(self->horizontal, false);
        Call<0x798, void>(self->horizontal, extent);
        Call<0x788, void>(self->horizontal, 0, width);
        Call<0x7d8, void>(self->horizontal, 10);
        if (!self->externalH)
        {
            Position_1404C37E0(self->horizontal, 0, h - hh - 2);
            Size_1404C3890(self->horizontal, extent - 2, hh);
        }
        dx = Call<0x780, int>(self->horizontal);
    }
    else
    {
        Call<0x130, void>(self->horizontal, false);
        Call<0x778, void>(self->horizontal, 0);
    }

    Manage<0x10>(self->viewport, self->inset, 0);
    Manage<0x58>(self->viewport, viewW, viewH);
    Arrange(self, rows, dx, dy);
    Call<0x28, void>(self);
}

}
