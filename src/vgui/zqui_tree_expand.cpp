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
};
extern "C" void SetText_1404FEE10(void*, const char*, const char**, int);
extern "C" void Update_140505C90(Node*);
}

// @decomp va=0x140505a20 symbol=Tree_Expand_140505A20 status=cleaned name=vgui::TreeNode::SetExpanded subsys=vgui_and_input
extern "C" void Tree_Expand_140505A20(Node* self, bool expanded)
{
    self->expanded = expanded;
    if (expanded)
    {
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
    }
    else
    {
        SetText_1404FEE10(self->image, "+", nullptr, 0);
        if ((self->flags & 1) && self->children > 0)
            self->tree->methods->ClearChildren(self->tree, self->id);
        int selected = self->tree->methods->FirstSelected(self->tree);
        if (selected != -1)
        {
            auto tree = self->tree;
            auto node = tree->entries[selected].node;
            {
                Tree* owner = node->tree;
                int index = node->parent;
                if (unsigned(index) >= owner->limit || index > owner->last)
                    goto update;
                s64 slot = index;
                if (owner->entries[_mm_cvtsi128_si64(_mm_cvtsi64_si128(index))].prev == index &&
                    owner->entries[_mm_cvtsi128_si64(_mm_cvtsi64_si128(index))].next != index)
                    goto update;
                node = owner->entries[slot].node;
            }
            while (node)
            {
                if (node == self)
                {
                    tree->methods->Select(tree, self->id, true, true, true);
                    break;
                }
                Tree* owner = node->tree;
                int index = node->parent;
                if (unsigned(index) >= owner->limit || index > owner->last)
                    goto update;
                if (owner->entries[_mm_cvtsi128_si64(_mm_cvtsi64_si128(index))].prev == index &&
                    owner->entries[_mm_cvtsi128_si64(_mm_cvtsi64_si128(index))].next != index)
                    goto update;
                node = owner->entries[index].node;
            }
        }
    }
update:
    Update_140505C90(self);
layout:
    self->tree->methods->Layout(self->tree, false, false);
}
