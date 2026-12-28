// @decomp-flags /d2ssaopt-local-copy-prop-
#include "tier1/utl_tree_ops.h"

using namespace UtlTree;
using TreeType = CUtlRBTree<s64, 48>;
using Node = RBNode<s64, 48>;

extern "C" Node* TreeLinks_1403631E0(TreeType*, s64);
extern "C" void RotateLeft_140363A70(TreeType*, s64);
extern "C" void RotateRight_140363BA0(TreeType*, s64);

// @decomp va=0x1403633b0 symbol=Tree_InsertRebalance_1403633B0 status=cleaned name=sub_1403633b0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Tree_InsertRebalance_1403633B0(TreeType* self, s64 elem)
{
    // The loop tests the parent color as an int even with 64-bit indices.
    while (elem != self->m_Root &&
           static_cast<int>(TreeLinks_1403631E0(self, TreeLinks_1403631E0(self, elem)->m_Parent)->m_Tag) == 0)
    {
        s64 parent = TreeLinks_1403631E0(self, elem)->m_Parent;
        s64 grandparent = TreeLinks_1403631E0(self, parent)->m_Parent;
        s64 gpLeft = TreeLinks_1403631E0(self, TreeLinks_1403631E0(self, parent)->m_Parent)->m_Left;
        Node* gpNode = TreeLinks_1403631E0(self, grandparent);
        if (gpLeft == parent)
        {
            s64 uncle = gpNode->m_Right;
            if (TreeLinks_1403631E0(self, uncle)->m_Tag == 0)
            {
                self->m_pElements[parent].m_Tag = 1;
                self->m_pElements[uncle].m_Tag = 1;
                self->m_pElements[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (TreeLinks_1403631E0(self, TreeLinks_1403631E0(self, elem)->m_Parent)->m_Right == elem)
                {
                    elem = parent;
                    RotateLeft_140363A70(self, elem);
                    parent = TreeLinks_1403631E0(self, elem)->m_Parent;
                    grandparent = TreeLinks_1403631E0(self, parent)->m_Parent;
                }
                self->m_pElements[parent].m_Tag = 1;
                self->m_pElements[grandparent].m_Tag = 0;
                RotateRight_140363BA0(self, grandparent);
            }
        }
        else
        {
            s64 uncle = gpNode->m_Left;
            if (TreeLinks_1403631E0(self, uncle)->m_Tag == 0)
            {
                self->m_pElements[parent].m_Tag = 1;
                self->m_pElements[uncle].m_Tag = 1;
                self->m_pElements[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (TreeLinks_1403631E0(self, TreeLinks_1403631E0(self, elem)->m_Parent)->m_Left == elem)
                {
                    elem = parent;
                    RotateRight_140363BA0(self, elem);
                    parent = TreeLinks_1403631E0(self, elem)->m_Parent;
                    grandparent = TreeLinks_1403631E0(self, parent)->m_Parent;
                }
                self->m_pElements[parent].m_Tag = 1;
                self->m_pElements[grandparent].m_Tag = 0;
                RotateLeft_140363A70(self, grandparent);
            }
        }
    }
    self->m_pElements[self->m_Root].m_Tag = 1;
}
