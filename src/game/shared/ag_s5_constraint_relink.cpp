// @decomp-ltcg
// @decomp-flags /fp:fast
// Source Engine: Reattach physics constraint link between two rigid body nodes.
#include "tier0/platform.h"

namespace
{
struct PhysNode;

struct ConstraintHalf
{
    struct PhysConstraint* m_pConstraint; // 0x00
    PhysNode* m_pNode;                    // 0x08
    ConstraintHalf* m_pNext;              // 0x10
};

struct PhysNode
{
    uint8_t pad_0000[0x40];
    uint32_t m_flags;        // 0x40
    uint8_t pad_0044[0x4];
    ConstraintHalf* m_pHead; // 0x48
};

struct PhysConstraint
{
    uint8_t pad_0000[0x30];
    uint32_t m_flags;        // 0x30
    uint8_t pad_0034[0x4];
    ConstraintHalf m_half0;  // 0x38 (node @ 0x40, next @ 0x48)
    ConstraintHalf m_half1;  // 0x50 (node @ 0x58, next @ 0x60)
};

static FORCEINLINE void UnlinkConstraint(PhysNode* node, PhysConstraint* constraint)
{
    ConstraintHalf* prev = nullptr;
    for (ConstraintHalf* cur = node->m_pHead; cur != nullptr; cur = cur->m_pNext)
    {
        if (cur->m_pConstraint == constraint)
        {
            if (prev)
                prev->m_pNext = cur->m_pNext;
            else
                node->m_pHead = cur->m_pNext;
            break;
        }
        prev = cur;
    }
}
} // namespace

// Recursively clears active state bit 0x20 across connected physics nodes.
static DECOMP_NOINLINE void PhysNode_UpdateState_140AA6740(PhysNode* node)
{
    node->m_flags &= ~0x20u;
    for (ConstraintHalf* cur = node->m_pHead; cur != nullptr; cur = cur->m_pNext)
    {
        PhysNode* peer = cur->m_pNode;
        if (peer && (peer->m_flags & 0x20u))
            PhysNode_UpdateState_140AA6740(peer);
    }
}

// @decomp va=0x140aa6870 symbol=PhysConstraint_ReattachNodes_140AA6870 status=cleaned name=PhysConstraint_ReattachNodes subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void PhysConstraint_ReattachNodes_140AA6870(
    PhysConstraint* self,
    PhysNode* nodeA,
    PhysNode* nodeB)
{
    if (self->m_half0.m_pNode || self->m_half1.m_pNode)
    {
        PhysNode* n0 = self->m_half0.m_pNode;
        if (n0)
            UnlinkConstraint(n0, self);
        PhysNode* n1 = self->m_half1.m_pNode;
        if (n1)
            UnlinkConstraint(n1, self);

        self->m_half0.m_pNode = nullptr;
        self->m_half0.m_pNext = nullptr;
        self->m_half1.m_pNode = nullptr;
        self->m_half1.m_pNext = nullptr;
    }

    PhysNode* first = nodeA ? nodeA : nodeB;
    PhysNode* second = nodeA ? nodeB : nullptr;
    self->m_half0.m_pNode = first;
    self->m_half1.m_pNode = second;

    if (!nodeA)
        self->m_flags |= 2u;
    else
        self->m_flags &= ~2u;

    if (first)
    {
        self->m_half1.m_pNext = first->m_pHead;
        first->m_pHead = &self->m_half1;
    }
    else
    {
        self->m_half1.m_pNext = nullptr;
    }

    if (second)
    {
        self->m_half0.m_pNext = second->m_pHead;
        second->m_pHead = &self->m_half0;
    }
    else
    {
        self->m_half0.m_pNext = nullptr;
    }

    if (first && second)
    {
        if ((first->m_flags & 0x20u) && !(second->m_flags & 0x20u))
            PhysNode_UpdateState_140AA6740(first);
        if (!(first->m_flags & 0x20u) && (second->m_flags & 0x20u))
            PhysNode_UpdateState_140AA6740(second);
    }
}
