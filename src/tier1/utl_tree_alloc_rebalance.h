#pragma once
#include "tier1/utl_tree_ops.h"

namespace UtlTree
{
// Fix the black height after unlinking a node. LinksFn also resolves the
// sentinel, whose color is black. Only real nodes are recolored.
template <typename TreeT, typename NodeT, typename IdxT,
    NodeT* (*LinksFn)(TreeT*, IdxT),
    void (*RotL)(TreeT*, IdxT),
    void (*RotR)(TreeT*, IdxT)>
static DECOMP_FORCEINLINE void RemoveRebalance(TreeT* self, IdxT elem)
{
    const IdxT invalid = static_cast<IdxT>(-1);
    while (elem != self->m_Root && LinksFn(self, elem)->m_Tag == 1)
    {
        IdxT parent = LinksFn(self, elem)->m_Parent;
        IdxT left = LinksFn(self, parent)->m_Left;
        NodeT* links = LinksFn(self, parent);
        if (elem == left)
        {
            IdxT sibling = links->m_Right;
            if (LinksFn(self, sibling)->m_Tag == 0)
            {
                self->m_pElements[sibling].m_Tag = 1;
                self->m_pElements[parent].m_Tag = 0;
                RotL(self, parent);
                parent = LinksFn(self, elem)->m_Parent;
                sibling = LinksFn(self, parent)->m_Right;
            }

            if (LinksFn(self, LinksFn(self, sibling)->m_Left)->m_Tag == 1 &&
                LinksFn(self, LinksFn(self, sibling)->m_Right)->m_Tag == 1)
            {
                if (sibling != invalid)
                    self->m_pElements[sibling].m_Tag = 0;
                elem = parent;
            }
            else
            {
                if (LinksFn(self, LinksFn(self, sibling)->m_Right)->m_Tag == 1)
                {
                    IdxT inner = LinksFn(self, sibling)->m_Left;
                    static_cast<volatile TreeT*>(self)->m_pElements[inner].m_Tag = 1;
                    self->m_pElements[sibling].m_Tag = 0;
                    RotR(self, sibling);
                    parent = LinksFn(self, elem)->m_Parent;
                    sibling = LinksFn(self, parent)->m_Right;
                }

                IdxT color = LinksFn(self, parent)->m_Tag;
                self->m_pElements[sibling].m_Tag = color;
                self->m_pElements[parent].m_Tag = 1;
                IdxT outer = LinksFn(self, sibling)->m_Right;
                self->m_pElements[outer].m_Tag = 1;
                RotL(self, parent);
                elem = static_cast<volatile TreeT*>(self)->m_Root;
            }
        }
        else
        {
            IdxT sibling = links->m_Left;
            if (LinksFn(self, sibling)->m_Tag == 0)
            {
                self->m_pElements[sibling].m_Tag = 1;
                self->m_pElements[parent].m_Tag = 0;
                RotR(self, parent);
                parent = LinksFn(self, elem)->m_Parent;
                sibling = LinksFn(self, parent)->m_Left;
            }

            if (LinksFn(self, LinksFn(self, sibling)->m_Right)->m_Tag == 1 &&
                LinksFn(self, LinksFn(self, sibling)->m_Left)->m_Tag == 1)
            {
                if (sibling != invalid)
                    self->m_pElements[sibling].m_Tag = 0;
                elem = parent;
            }
            else
            {
                if (LinksFn(self, LinksFn(self, sibling)->m_Left)->m_Tag == 1)
                {
                    IdxT inner = LinksFn(self, sibling)->m_Right;
                    static_cast<volatile TreeT*>(self)->m_pElements[inner].m_Tag = 1;
                    self->m_pElements[sibling].m_Tag = 0;
                    RotL(self, sibling);
                    parent = LinksFn(self, elem)->m_Parent;
                    sibling = LinksFn(self, parent)->m_Left;
                }

                IdxT color = LinksFn(self, parent)->m_Tag;
                self->m_pElements[sibling].m_Tag = color;
                self->m_pElements[parent].m_Tag = 1;
                self->m_pElements[LinksFn(self, sibling)->m_Left].m_Tag = 1;
                RotR(self, parent);
                elem = static_cast<volatile TreeT*>(self)->m_Root;
            }
        }
    }
    self->m_pElements[elem].m_Tag = 1;
}
} // namespace UtlTree
