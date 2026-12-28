#pragma once
#include "tier0/platform.h"

namespace UtlTree
{
template <typename IdxT, size_t NodeSize>
struct RBNode
{
    IdxT  m_Left;
    IdxT  m_Right;
    IdxT  m_Parent;
    IdxT  m_Tag;
    uint8 m_pad[NodeSize - 4 * sizeof(IdxT)];
};

template <typename IdxT, size_t NodeSize>
struct CUtlRBTree
{
    bool (*m_LessFunc)(const void*, const void*); // +0x00
    RBNode<IdxT, NodeSize>* m_pElements;       // +0x08
    int32                      m_nNumAllocated;   // +0x10
    uint8                      m_pad14[0x0C];
    IdxT                       m_Root;            // +0x20
    IdxT                       m_NumElements;     // +0x24
    IdxT                       m_FirstFree;       // +0x28
    IdxT                       m_LastAlloc;       // +0x2C
};

template <typename TreeT, typename NodeT, typename IdxT,
    NodeT* (*LinksFn)(TreeT*, IdxT),
    void (*RotL)(TreeT*, IdxT),
    void (*RotR)(TreeT*, IdxT)>
static DECOMP_FORCEINLINE void InsertRebalance(TreeT* self, IdxT elem)
{
    while (elem != self->m_Root && LinksFn(self, LinksFn(self, elem)->m_Parent)->m_Tag == 0)
    {
        IdxT parent = LinksFn(self, elem)->m_Parent;
        IdxT grandparent = LinksFn(self, parent)->m_Parent;
        IdxT gpLeft = LinksFn(self, LinksFn(self, parent)->m_Parent)->m_Left;
        NodeT* gpNode = LinksFn(self, grandparent);
        if (gpLeft == parent)
        {
            IdxT uncle = gpNode->m_Right;
            if (LinksFn(self, uncle)->m_Tag == 0)
            {
                self->m_pElements[parent].m_Tag = 1;
                self->m_pElements[uncle].m_Tag = 1;
                self->m_pElements[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (LinksFn(self, LinksFn(self, elem)->m_Parent)->m_Right == elem)
                {
                    elem = parent;
                    RotL(self, elem);
                    parent = LinksFn(self, elem)->m_Parent;
                    grandparent = LinksFn(self, parent)->m_Parent;
                }
                self->m_pElements[parent].m_Tag = 1;
                self->m_pElements[grandparent].m_Tag = 0;
                RotR(self, grandparent);
            }
        }
        else
        {
            IdxT uncle = gpNode->m_Left;
            if (LinksFn(self, uncle)->m_Tag == 0)
            {
                self->m_pElements[parent].m_Tag = 1;
                self->m_pElements[uncle].m_Tag = 1;
                self->m_pElements[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (LinksFn(self, LinksFn(self, elem)->m_Parent)->m_Left == elem)
                {
                    elem = parent;
                    RotR(self, elem);
                    parent = LinksFn(self, elem)->m_Parent;
                    grandparent = LinksFn(self, parent)->m_Parent;
                }
                self->m_pElements[parent].m_Tag = 1;
                self->m_pElements[grandparent].m_Tag = 0;
                RotL(self, grandparent);
            }
        }
    }
    self->m_pElements[self->m_Root].m_Tag = 1;
}


template<class Tree, class Node, Node* (*Links)(Tree*, int)>
static FORCEINLINE int NextInorder(Tree* tree, int index)
{
    int right = Links(tree, index)->m_Right;
    Node* node = Links(tree, index);
    if (right != -1)
    {
        int current = node->m_Right;
        while (Links(tree, current)->m_Left != -1)
            current = Links(tree, current)->m_Left;
        return current;
    }

    int parent = node->m_Parent;
    while (Links(tree, Links(tree, index)->m_Parent)->m_Right == index)
    {
        index = parent;
        if (parent == -1)
            break;
        parent = Links(tree, parent)->m_Parent;
    }
    return parent;
}
}
