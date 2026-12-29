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
struct Node;
struct Slot
{
    Node* node;
    int prev, next;
};
struct Tree
{
    void** methods;
    byte pad[0x280 - 8];
    Slot* slots;
    unsigned capacity;
    byte gap[0x2ac - 0x28c];
    int last;
};
struct Node
{
    void** methods;
    byte pad[0x27c - 8];
    int id;
    int parent;
    byte spare[12];
    Node** children;
    byte gap[16];
    int count;
    int reserved;
    bool expanded;
    byte padding[0x2c8 - 0x2b1];
    void* marker;
    byte rest[16];
    Tree* tree;
    int item;
    byte flags;
};
extern "C" Object* Input_14D40B3B8;
extern "C" void BaseKey_1404C76A0(Node*, int);
extern "C" void SetExpanded_140505A20(Node*, bool);
extern "C" void SetMarker_1404FEE10(void*, const char*, int, int);
extern "C" void Update_140505C90(Node*);
extern "C" void Next_140506180(Node*, Node*);

static DECOMP_NOINLINE Node* Parent_1405058A0(Node* self)
{
    Tree* tree = self->tree;
    int id = self->parent;
    if (unsigned(id) >= tree->capacity || id > tree->last)
        return nullptr;
    Slot& slot = tree->slots[id];
    if (slot.prev == id && slot.next != id)
        return nullptr;
    return tree->slots[id].node;
}

static FORCEINLINE bool Down(int code)
{
    return Call<0x90, bool>(Input_14D40B3B8, code);
}
}

// @decomp va=0x140506890 symbol=TreeKey_140506890 status=cleaned name=TreeViewItem::OnKeyCodeTyped subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeKey_140506890(Node* self, int key)
{
    switch (key)
    {
    case 89:
        if (self->expanded && self->count > 0)
            SetExpanded_140505A20(self, false);
        else if (Parent_1405058A0(self))
        {
            Tree* tree = self->tree;
            auto** methods = tree->methods;
            using Select = void (*)(Tree*, int, bool, bool, bool);
            reinterpret_cast<Select>(methods[0x7e0/8])(tree, Parent_1405058A0(self)->id, true, true, true);
        }
        break;
    case 91:
        if (!self->expanded)
        {
            self->expanded = true;
            if (self->count < 1)
            {
                Call<0x938, void>(self->tree, self->id);
                if (self->count < 1)
                {
                    self->flags &= ~1;
                    self->expanded = false;
                    Call<0x240, void>(self->tree, false, false);
                    return;
                }
            }
            SetMarker_1404FEE10(self->marker, "-", 0, 0);
            Update_140505C90(self);
            Call<0x240, void>(self->tree, false, false);
        }
        else if (self->count > 0)
            Call<0x7e0, void>(self->tree, self->children[0]->id, true, true, true);
        break;
    case 88:
        if (Parent_1405058A0(self))
        {
            Node* parent = Parent_1405058A0(self);
            int i = 0;
            while (i < parent->count && parent->children[i] != self)
                ++i;
            if (i == parent->count)
                return;
            if (!i)
                Call<0x7e0, void>(parent->tree, parent->id, true, true, true);
            else
            {
                Node* previous = parent->children[i - 1];
                while (previous->expanded && previous->count > 0)
                    previous = previous->children[previous->count - 1];
                Call<0x7e0, void>(parent->tree, previous->id, true, true, true);
            }
        }
        break;
    case 90:
        if (self->count > 0 && self->expanded)
            Call<0x7e0, void>(self->tree, self->children[0]->id, true, true, true);
        else if (Parent_1405058A0(self))
            Next_140506180(Parent_1405058A0(self), self);
        break;
    case 65:
    {
        bool shift = Down(79) || Down(80);
        bool ctrl = Down(83) || Down(84);
        bool alt = Down(81) || Down(82);
        if (shift)
            Call<0x788, void>(self, !ctrl);
        else if (alt)
            Call<0x790, void>(self, !ctrl);
        else
            Call<0x780, void>(self, !ctrl);
        break;
    }
    case 19:
        Call<0x780, void>(self, true);
        break;
    case 31:
        Call<0x788, void>(self, true);
        break;
    case 25:
        Call<0x790, void>(self, true);
        break;
    case 70:
        if (Call<0x810, int>(self->tree) > 0)
            Call<0x7d8, void>(self->tree);
        else
            BaseKey_1404C76A0(self, key);
        break;
    case 11:
        if (Down(83) || Down(84))
            Call<0x7f0, void>(self->tree);
        else
            BaseKey_1404C76A0(self, key);
        break;
    default:
        BaseKey_1404C76A0(self, key);
        break;
    }
}
