#include "particles/particle_tree_byte.h"

namespace
{
using Tree = UtlTree::CUtlRBTree<u8, 24>;
using Node = UtlTree::RBNode<u8, 24>;
}

// @decomp va=0x140f35b90 size=167 symbol=ClearEnemyContacts_140F35B90 status=cleaned name=ClearEnemyContacts subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ClearEnemyContacts_140F35B90(Tree* contacts)
{
    if (contacts->m_LastAlloc == 0xff)
        return;

    u8 index = u8(contacts->m_nNumAllocated) == 0 ? u8(0xff) : u8(0);
    while (index != 0xff)
    {
        // A free node points its left link back to itself.
        if (index < u8(contacts->m_nNumAllocated) && index <= contacts->m_LastAlloc
            && TreeLinks_140F3F8A0(contacts, index)->m_Left != index)
        {
            const u8 free = contacts->m_FirstFree;
            const auto offset = int(index) * int(sizeof(Node));
            (contacts->m_pElements + offset / int(sizeof(Node)))->m_Right = free;
            contacts->m_pElements[index].m_Left = index;
            contacts->m_FirstFree = index;
        }
        if (index == contacts->m_LastAlloc)
            break;
        const u8 candidate = static_cast<u8>(index + 1);
        unsigned next = candidate < u8(contacts->m_nNumAllocated) ? candidate : 0xffu;
        index = static_cast<u8>(next);
    }
    contacts->m_Root = 0xff;
    contacts->m_NumElements = 0;
}
