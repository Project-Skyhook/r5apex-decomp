// vgui::TreeNode virtual forwarders and background-color setter
#include "tier0/platform.h"

namespace TreeItems
{
struct Tree;
struct Node;
struct Editor
{
    void** methods;
    byte panel[0x764];
    bool editing;
    byte state[35];
    bool editable;
};
struct Node
{
    void** methods;
    byte panel[0xd8];
    u32 foreground, background;
    byte state[0x194];
    int index;
    int parent;
    byte layout[12];
    Node** children;
    s64 capacity, grow;
    int count;
    int reserved;
    bool expanded;
    byte gap[15];
    Editor* editor;
    byte rest[24];
    Tree* owner;
};
struct Slot
{
    Node* item;
    int previous, next;
};
struct Tree
{
    void** methods;
    byte panel[0x274];
    byte flags;
    byte pad[3];
    Slot* slots;
    unsigned capacity;
    byte list[32];
    int last;
    byte state[32];
    void* images;

};

extern void DestroyImages_1404AFBB0(void*);
}
using namespace TreeItems;

// @decomp va=0x140505070 symbol=TreeNode_Forward167 status=cleaned name=vgui::TreeNode::vfunc_167 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeNode_Forward167(Node* self, void* arg)
{
    using Forward = void (*)(Tree*, int, void*, void*);
    reinterpret_cast<Forward>(self->owner->methods[286])(self->owner, self->index, nullptr, arg);
}

// @decomp va=0x1405050a0 symbol=TreeNode_Forward170 status=cleaned name=vgui::TreeNode::vfunc_170 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeNode_Forward170(Node* self, void* arg)
{
    using Forward = void (*)(Tree*, int, void*, void*);
    reinterpret_cast<Forward>(self->owner->methods[287])(self->owner, self->index, nullptr, arg);
}

// @decomp va=0x1405050d0 symbol=TreeNode_Forward176 status=cleaned name=vgui::TreeNode::vfunc_176 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeNode_Forward176(Node* self, void* arg)
{
    using Forward = void (*)(Tree*, int, void*);
    reinterpret_cast<Forward>(self->owner->methods[289])(self->owner, self->index, arg);
}

// @decomp va=0x140506130 symbol=TreeNode_SetBackground status=cleaned name=vgui::TreeNode::vfunc_66 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeNode_SetBackground(Node* self, u32 color)
{
    self->background = color;
    if (self->editor)
    {
        using SetColor = void (*)(Editor*, u32);
        reinterpret_cast<SetColor>(self->editor->methods[66])(self->editor, color);
    }
}

// @decomp va=0x140506150 symbol=TreeNode_SetForeground status=cleaned name=vgui::TreeNode::vfunc_67 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeNode_SetForeground(Node* self, u32 color)
{
    self->foreground = color;
    if (self->editor)
    {
        using SetColor = void (*)(Editor*, u32);
        reinterpret_cast<SetColor>(self->editor->methods[67])(self->editor, color);
    }
}

// @decomp va=0x140506170 symbol=TreeNode_FocusEditor status=cleaned name=vgui::TreeNode::vfunc_103 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeNode_FocusEditor(Node* self)
{
    using Focus = void (*)(Editor*, int);
    reinterpret_cast<Focus>(self->editor->methods[15])(self->editor, 0);
}

// @decomp va=0x140508770 symbol=Tree_SetImages status=cleaned name=CVGuiTree::vfunc_250 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Tree_SetImages(Tree* self, void* images, bool owned)
{
    if (self->images)
    {
        if (self->flags & 4)
            DestroyImages_1404AFBB0(self->images);
        self->images = nullptr;
    }
    self->images = images;
    self->flags = (self->flags & ~4) | (owned << 2);
}
