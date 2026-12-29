#include <intrin.h>
#include "tier0/platform.h"

namespace {
struct Node;
struct Entry {
    Node* node;
    int prev, next;
};
struct Scroll {
    struct Methods {
        void* a[39];
        bool (*Visible)(Scroll*);
        void* b[199];
        void (*Set)(Scroll*, int);
        int (*Position)(Scroll*);
        void* c[3];
        int (*Window)(Scroll*);
    }* methods;
};
struct Tree {
    struct Methods {
        void* slots[72];
        void (*Layout)(Tree*, bool, bool);
        void* slots73[66];
        void (*Refresh)(Tree*);
        void* slots140[112];
        void (*Select)(Tree*, int, bool, bool, bool);
        void* slots253[6];
        int (*FirstSelected)(Tree*);
        void* slots260[23];
        int (*Height)(Tree*, int);
        void* slots284[8];
        int (*First)(Tree*);
        int (*Next)(Tree*, int);
        void* slots294[1];
        void (*Expand)(Tree*, int);
        void* slots296[3];
        void (*ClearChildren)(Tree*, int);
    }* methods;
    byte pad[0x278];
    Entry* entries;
    unsigned limit;
    byte gap[32];
    int last;
    byte unused[16];
    Scroll* scroll;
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
static FORCEINLINE void Expand(Node* self)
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
static FORCEINLINE int Height(Node* node)
{
    return node->tree->methods->Height(node->tree, node->id);
}
}

// @decomp va=0x140508fe0 symbol=Tree_Reveal_140508FE0 status=cleaned name=vgui::TreeView::MakeItemVisible subsys=vgui_and_input
extern "C" void Tree_Reveal_140508FE0(Tree* tree, int id)
{
    auto parent = tree->entries[id].node;
    {
        auto owner = parent->tree;
        int index = parent->parent;
        if (unsigned(index) >= owner->limit || index > owner->last)
            goto layout;
        s64 slot = index;
        if (owner->entries[_mm_cvtsi128_si64(_mm_cvtsi64_si128(index))].prev == index &&
            owner->entries[_mm_cvtsi128_si64(_mm_cvtsi64_si128(index))].next != index)
            goto layout;
        parent = owner->entries[slot].node;
    }
    while (parent)
    {
        if (!parent->expanded)
            Expand(parent);
        auto owner = parent->tree;
        int index = parent->parent;
        if (unsigned(index) >= owner->limit || index > owner->last)
            goto layout;
        s64 slot = index;
        if (owner->entries[_mm_cvtsi128_si64(_mm_cvtsi64_si128(index))].prev == index &&
            owner->entries[_mm_cvtsi128_si64(_mm_cvtsi64_si128(index))].next != index)
            goto layout;
        parent = owner->entries[slot].node;
    }
layout:
    tree->methods->Refresh(tree);
    if (tree->scroll->methods->Visible(tree->scroll))
    {
        int top = 0;
        for (int i = tree->methods->First(tree); i != id; i = tree->methods->Next(tree, i))
            top += Height(tree->entries[i].node);
        int bottom = top + Height(tree->entries[id].node);
        int position = tree->scroll->methods->Position(tree->scroll);
        int window = tree->scroll->methods->Window(tree->scroll);
        if (top < position)
            tree->scroll->methods->Set(tree->scroll, top);
        else if (bottom > position + window)
            tree->scroll->methods->Set(tree->scroll, bottom - window);
        tree->methods->Layout(tree, false, false);
    }
}
