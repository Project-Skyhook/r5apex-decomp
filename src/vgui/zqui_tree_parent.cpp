#include <intrin.h>
#include "tier0/platform.h"

namespace {
struct Node;
struct Entry {
    Node* node;
    int prev, next;
};
struct Tree {
    struct Methods {
        void* slots[72];
        void (*Layout)(Tree*, bool, bool);
        void* slots73[179];
        void (*Select)(Tree*, int, bool, bool, bool);
        void* slots253[6];
        int (*FirstSelected)(Tree*);
        void* slots260[35];
        void (*Expand)(Tree*, int);
        void* slots296[3];
        void (*ClearChildren)(Tree*, int);
    }* methods;
    byte pad[0x278];
    Entry* entries;
    unsigned limit;
    byte gap[32];
    int last;
    FORCEINLINE Node* Get(int index)
    {
        if (unsigned(index) >= limit || index > last)
            return nullptr;
        s64 slot = _mm_cvtsi128_si64(_mm_cvtsi64_si128(index));
        if (entries[index].prev == index && entries[index].next != index)
            return nullptr;
        return entries[slot].node;
    }
    FORCEINLINE Node* Lookup(int index)
    {
        if (unsigned(index) >= limit || index > last)
            return nullptr;
        if (entries[index].prev == index && entries[index].next != index)
            return nullptr;
        return entries[_mm_cvtsi128_si64(_mm_cvtsi64_si128(index))].node;
    }
};
struct Node {
    struct Methods {
        void* slots[239];
        void (*Navigate)(Node*, Node*);
    }* methods;
    byte pad[0x274];
    int id, parent;
    byte unused[0x24];
    int children;
    int reserved;
    bool expanded;
    byte pad2[0x17];
    void* image;
    byte pad3[16];
    Tree* tree;
    int spare;
    byte flags;
    FORCEINLINE Node* Parent()
    {
        return tree->Get(parent);
    }
};
extern "C" void SetText_1404FEE10(void*, const char*, const char**, int);
extern "C" void Update_140505C90(Node*);
extern "C" void Reveal_140506180(Node*, Node*);
}

// @decomp va=0x140506610 symbol=Tree_Parent_140506610 status=cleaned name=vgui::TreeNode::SelectParent subsys=vgui_and_input
extern "C" void Tree_Parent_140506610(Node* node, bool navigate)
{
    auto self = node->Parent();
    if (!self)
        return;
    node->tree->methods->Select(node->tree, self->id, true, true, true);
    if (self->tree->Lookup(self->parent))
        Reveal_140506180(self->tree->Lookup(self->parent), self);
    if (navigate)
        node->methods->Navigate(node, self);
    else
    {
        self->expanded = true;
        if (self->children < 1)
        {
            self->tree->methods->Expand(self->tree, self->id);
            if (self->children < 1)
            {
                self->flags &= ~1;
                self->expanded = false;
                goto layout;
            }
        }
        SetText_1404FEE10(self->image, "-", nullptr, 0);
        Update_140505C90(self);
    layout:
        self->tree->methods->Layout(self->tree, false, false);
    }
}
