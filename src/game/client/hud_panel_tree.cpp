#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Node;
struct Panel
{
    struct Methods
    {
        void* reserved[0x170 / 8];
        Panel* (*GetParent)(Panel*);
    }* methods;
    byte reserved[0x148];
    Node* nodes[1];
};

struct Tree
{
    Panel* root;
    byte reserved[0xfa20];
    int index;
};

struct Node
{
    byte reserved[0x38];
    Tree* tree;
    Node* parent;
    Node* firstChild;
    Node* prev;
    Node* next;
};

struct Base { byte reserved[0x50]; };
struct RootPanel : Base, Panel {};
extern "C" RootPanel* g_Root_1693C2A98;
extern "C" Node* CreateNode_14098DBA0(Tree*, Panel*);
}

// @decomp va=0x14098e380 symbol=EnsurePanelNode_14098E380 status=cleaned name=EnsurePanelNode subsys=hud_and_rui
extern "C" DECOMP_NOINLINE Node* EnsurePanelNode_14098E380(Tree* tree, Panel* panel)
{
    if (Node* node = panel->nodes[tree->index])
        return node;
    Panel* root = tree->root;
    if (!root)
    {
        RootPanel* fallback = g_Root_1693C2A98;
        _ReadBarrier();
        root = fallback;
    }
    if (panel == root)
        return CreateNode_14098DBA0(tree, panel);
    if (!panel->methods->GetParent(panel))
        return nullptr;
    Node* parent = EnsurePanelNode_14098E380(tree, panel->methods->GetParent(panel));
    if (!parent)
        return nullptr;

    Node* node = CreateNode_14098DBA0(parent->tree, panel);
    Node* result = nullptr;
    if (node)
    {
        if (!node->parent)
        {
            node->parent = parent;
            if (parent->firstChild)
                parent->firstChild->prev = node;
            node->next = parent->firstChild;
            parent->firstChild = node;
        }
        result = node;
    }
    return result;
}
