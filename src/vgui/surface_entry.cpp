#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Entry { int key, x, y; };
struct Node { u16 left, right, parent, color; Entry entry; };
struct Tree
{
    bool (*less)(const Entry*, const Entry*);
    Node* nodes;
    u64 capacity;
    s64 grow;
    u16 root, count, free, last;
};
struct Surface { byte state[0x10298]; Tree tree; };
extern "C" Node* GetNode_14054C540(Tree*, u16);
extern "C" u16 Allocate_14052E0E0(Tree*);
extern "C" u16 FindEntry_140549E60(Tree*, const Entry*);
extern "C" void Tree_InsertRebalanceShort_14054C5F0(Tree*, u16);
struct Win32Surface { byte state[0x1d0]; Tree tree; };
extern "C" Node* GetNode_14052E2C0(Tree*, u16);
extern "C" u16 FindEntry_14052D0C0(Tree*, const Entry*);
extern "C" void Tree_InsertRebalanceShort_14052F750(Tree*, u16);

template<class Owner, u16 (*Find)(Tree*, const Entry*), Node* (*Get)(Tree*, u16), void (*Rebalance)(Tree*, u16)>
static FORCEINLINE void StoreEntry(Owner* self, int key, int x, int y)
{
    Tree* tree = &self->tree;
    constexpr u16 invalid = 0xffff;
    Entry entry = { key, 0, 0 };
    u32 index = Find(tree, &entry);
    if (index == invalid)
    {
        u16 parent = invalid;
        bool left = false;
        u16 i = tree->root;
        unsigned iBits;
        _addcarry_u32(0, static_cast<unsigned>(i), 0, &iBits);
        i = static_cast<u16>(iBits);
        while (i != invalid)
        {
            parent = i;
            const bool less = tree->less(&entry, &tree->nodes[i].entry);
            Node* links = Get(tree, i);
            if (less)
            {
                i = links->left;
                left = true;
            }
            else
            {
                i = links->right;
                left = false;
            }
        }
        i = Allocate_14052E0E0(tree);
        Node& node = tree->nodes[i];
        node.parent = parent;
        node.left = node.right = invalid;
        node.color = 0;
        if (parent != invalid)
        {
            if (left)
                tree->nodes[parent].left = i;
            else
                tree->nodes[parent].right = i;
        }
        else
            tree->root = i;
        Rebalance(tree, i);
        ++tree->count;
        tree->nodes[i].entry = entry;
        index = i;
    }
    Entry& result = self->tree.nodes[index].entry;
    result.x = x;
    result.y = y;
}
}

// @decomp va=0x1405497c0 symbol=SetSurfaceEntry_1405497C0 status=cleaned name=SetSurfaceEntry subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SetSurfaceEntry_1405497C0(Surface* self, int key, int x, int y)
{
    StoreEntry<Surface, FindEntry_140549E60, GetNode_14054C540, Tree_InsertRebalanceShort_14054C5F0>(self, key, x, y);
}

// @decomp va=0x140518b50 symbol=SetWin32SurfaceEntry_140518B50 status=cleaned name=SetWin32SurfaceEntry subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SetWin32SurfaceEntry_140518B50(Win32Surface* self, int key, int x, int y)
{
    StoreEntry<Win32Surface, FindEntry_14052D0C0, GetNode_14052E2C0, Tree_InsertRebalanceShort_14052F750>(self, key, x, y);
}
