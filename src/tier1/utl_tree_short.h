#pragma once

#include "tier1/utl_tree_ops.h"
#include <intrin.h>

namespace UtlTree
{
// Keep the 16-bit indices distinct at the join of the two recolor paths.
static FORCEINLINE u16 RecolorIndex(u16 index)
{
    return static_cast<u16>(_mm_cvtsi128_si32(_mm_cvtsi32_si128(index)));
}

template <typename TreeT, typename NodeT, typename IdxT,
    NodeT* (*LinksFn)(TreeT*, IdxT),
    void (*RotL)(TreeT*, IdxT),
    void (*RotR)(TreeT*, IdxT)>
static FORCEINLINE void InsertRebalanceShort(TreeT* self, IdxT elem)
{
    while (elem != self->m_Root && LinksFn(self, LinksFn(self, elem)->m_Parent)->m_Tag == 0)
    {
        IdxT parent = LinksFn(self, elem)->m_Parent;
        IdxT grandparent = LinksFn(self, parent)->m_Parent;
        IdxT uncle;
        IdxT gpLeft = LinksFn(self, LinksFn(self, parent)->m_Parent)->m_Left;
        NodeT* gpNode = LinksFn(self, grandparent);
        if (gpLeft == parent)
        {
            uncle = gpNode->m_Right;
            if (LinksFn(self, uncle)->m_Tag == 0)
            {
                parent = RecolorIndex(parent);
                grandparent = RecolorIndex(grandparent);
                goto recolor;
            }
            else
            {
                if (LinksFn(self, LinksFn(self, elem)->m_Parent)->m_Right == elem)
                {
                    elem = parent;
                    RotL(self, elem);
                    parent = static_cast<volatile NodeT*>(LinksFn(self, elem))->m_Parent;
                    grandparent = LinksFn(self, parent)->m_Parent;
                }
                self->m_pElements[parent].m_Tag = 1;
                self->m_pElements[grandparent].m_Tag = 0;
                RotR(self, grandparent);
            }
        }
        else
        {
            uncle = gpNode->m_Left;
            if (LinksFn(self, uncle)->m_Tag == 0)
            {
            recolor:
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
                    parent = static_cast<volatile NodeT*>(LinksFn(self, elem))->m_Parent;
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
}
