// Source Engine: CUtlRBTree<s16, 24> left and right tree rotation helpers.

#include <intrin.h>
#include "tier1/utl_tree_short.h"

using namespace UtlTree;
using Tree = CUtlRBTree<s16, 24>;
using Node = RBNode<s16, 24>;

extern "C" Node* TreeLinks_1401EEC70(Tree*, s16);

// @decomp va=0x1401ef1e0 symbol=RotateLeft_1401EF1E0 status=cleaned name=RotateLeft_1401EF1E0 subsys=engine_core
extern "C" DECOMP_NOINLINE void RotateLeft_1401EF1E0(Tree* self, s16 elem)
{
    u16 child = static_cast<u16>(TreeLinks_1401EEC70(self, elem)->m_Right);
    s16 inside = TreeLinks_1401EEC70(self, child)->m_Left;
    self->m_pElements[elem].m_Right = inside;
    if (TreeLinks_1401EEC70(self, child)->m_Left != -1)
    {
        self->m_pElements[TreeLinks_1401EEC70(self, child)->m_Left].m_Parent = elem;
    }

    s64 pivot;
    if (static_cast<s16>(child) != -1)
    {
        s16 oldParent = TreeLinks_1401EEC70(self, elem)->m_Parent;
        pivot = static_cast<s16>(child);
        self->m_pElements[pivot].m_Parent = oldParent;
    }
    else
        pivot = -1;

    if (elem != self->m_Root)
    {
        s16 opposite = TreeLinks_1401EEC70(self, TreeLinks_1401EEC70(self, elem)->m_Parent)->m_Left;
        Node* node = TreeLinks_1401EEC70(self, elem);
        Node* elements = self->m_pElements;
        u16 parent = static_cast<u16>(node->m_Parent);
        // Preserve the unsigned link bits until the signed array access.
        u32 index;
        _addcarry_u32(0, parent, 0, &index);
        if (opposite == elem)
            elements[static_cast<s16>(index)].m_Left = child;
        else
            elements[static_cast<s16>(index)].m_Right = child;
    }
    else
        self->m_Root = child;
    self->m_pElements[pivot].m_Left = elem;
    if (elem != -1)
        self->m_pElements[elem].m_Parent = child;
}

// @decomp va=0x1401ef320 symbol=RotateRight_1401EF320 status=cleaned name=RotateRight_1401EF320 subsys=engine_core
extern "C" DECOMP_NOINLINE void RotateRight_1401EF320(Tree* self, s16 elem)
{
    u16 child = static_cast<u16>(TreeLinks_1401EEC70(self, elem)->m_Left);
    s16 inside = TreeLinks_1401EEC70(self, child)->m_Right;
    self->m_pElements[elem].m_Left = inside;
    if (TreeLinks_1401EEC70(self, child)->m_Right != -1)
    {
        s16 childIndex = TreeLinks_1401EEC70(self, child)->m_Right;
        self->m_pElements[childIndex].m_Parent = elem;
    }

    s64 pivot;
    if (static_cast<s16>(child) != -1)
    {
        s16 oldParent = TreeLinks_1401EEC70(self, elem)->m_Parent;
        pivot = static_cast<s16>(child);
        self->m_pElements[pivot].m_Parent = oldParent;
    }
    else
        pivot = -1;

    if (elem != self->m_Root)
    {
        s16 opposite = TreeLinks_1401EEC70(self, TreeLinks_1401EEC70(self, elem)->m_Parent)->m_Right;
        Node* node = TreeLinks_1401EEC70(self, elem);
        Node* elements = self->m_pElements;
        u16 parent = static_cast<u16>(node->m_Parent);
        // Preserve the unsigned link bits until the signed array access.
        u32 index;
        _addcarry_u32(0, parent, 0, &index);
        if (opposite == elem)
            elements[static_cast<s16>(index)].m_Right = child;
        else
            elements[static_cast<s16>(index)].m_Left = child;
    }
    else
        self->m_Root = child;
    self->m_pElements[pivot].m_Right = elem;
    if (elem != -1)
        self->m_pElements[elem].m_Parent = child;
}
