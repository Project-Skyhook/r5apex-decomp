// @decomp-flags /fp:fast
// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <stddef.h>
#include <stdint.h>

// --- Merged from sh_combat_ops_ltcg.cpp ---
namespace ag_u0 {
// Source Engine: Reattach physics constraint link between two rigid body nodes.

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
} // namespace ag_u0

// --- Merged from sh_combat_ops_ltcg_2.cpp ---
namespace ag_u1 {
// Source Engine: Client combat target comparator (same-owner priority and distance order).

namespace
{
struct TargetVec3
{
    float x;
    float y;
    float z;
};

struct ClientTargetInfo
{
    uint8_t pad_0000[0x1764];
    int32_t m_priority;
};

struct ClientTargetEnt
{
    void** vtable;
    uint8_t pad_0008[0x110];
    uint32_t m_hOwnerEntity; // 0x118
};

struct ClientEntInfo
{
    ClientTargetEnt* m_pEntity;
    int32_t m_SerialNumber;
    uint8_t pad_000c[0x14];
};
static_assert(sizeof(ClientEntInfo) == 0x20, "ClientEntInfo size");
} // namespace

extern "C" ClientEntInfo g_ClientEntityList_141F33F58[];

// Resolves an entity's root owner by walking m_hOwnerEntity handles in the client entity list.
static DECOMP_NOINLINE ClientTargetEnt* Entity_GetRootOwner_Client(ClientTargetEnt* ent)
{
    uint32_t h = ent->m_hOwnerEntity;
    if (h == 0xFFFFFFFFu)
        return ent;
    ClientEntInfo* info = &g_ClientEntityList_141F33F58[h & 0xFFFFu];
    ClientTargetEnt* next = (info->m_SerialNumber == static_cast<int32_t>(h >> 16)) ? info->m_pEntity : nullptr;
    if (!next)
        return ent;
    ClientTargetEnt* cur;
    do
    {
        cur = next;
        uint32_t h2 = cur->m_hOwnerEntity;
        if (h2 == 0xFFFFFFFFu)
            return cur;
        ClientEntInfo* info2 = &g_ClientEntityList_141F33F58[h2 & 0xFFFFu];
        next = (info2->m_SerialNumber == static_cast<int32_t>(h2 >> 16)) ? info2->m_pEntity : nullptr;
    } while (next);
    return cur;
}

// @decomp va=0x140a20b50 symbol=Combat_CompareTargets_Client_140A20B50 status=cleaned name=Combat_CompareTargets_Client subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Combat_CompareTargets_Client_140A20B50(
    const TargetVec3* const* pOrigin,
    ClientTargetEnt* const* pA,
    ClientTargetEnt* const* pB)
{
    const TargetVec3* origin = *pOrigin;
    ClientTargetEnt* entA = *pA;
    ClientTargetEnt* entB = *pB;

    ClientTargetEnt* ownerA = Entity_GetRootOwner_Client(entA);
    if (ownerA != nullptr && ownerA == Entity_GetRootOwner_Client(entB))
    {
        ClientTargetInfo* infoA = reinterpret_cast<ClientTargetInfo*(*)(ClientTargetEnt*)>(entA->vtable[0x548 / 8])(entA);
        if (infoA != nullptr && infoA->m_priority == 2)
            return true;

        ClientTargetInfo* infoB = reinterpret_cast<ClientTargetInfo*(*)(ClientTargetEnt*)>(entB->vtable[0x548 / 8])(entB);
        if (infoB != nullptr && infoB->m_priority == 2)
            return false;
    }

    TargetVec3 pos[2];
    TargetVec3* pPosA = reinterpret_cast<TargetVec3*(*)(ClientTargetEnt*, TargetVec3*)>(entA->vtable[0x270 / 8])(entA, &pos[0]);
    float dxA = pPosA->x - origin->x;
    float dyA = pPosA->y - origin->y;
    float dzA = pPosA->z - origin->z;

    TargetVec3* pPosB = reinterpret_cast<TargetVec3*(*)(ClientTargetEnt*, TargetVec3*)>(entB->vtable[0x270 / 8])(entB, &pos[1]);
    float dxB = pPosB->x - origin->x;
    float dyB = pPosB->y - origin->y;
    float dzB = pPosB->z - origin->z;

    float distA = (dyA * dyA + dxA * dxA) + dzA * dzA;
    float distB = (dyB * dyB + dxB * dxB) + dzB * dzB;
    return distB > distA;
}
} // namespace ag_u1

// --- Merged from sh_combat_ops_ltcg_3.cpp ---
namespace ag_u2 {
// Server combat target comparator (same-owner priority and distance order).


#define DECOMP_NOINLINE __declspec(noinline)

namespace {

struct TargetVec3_w3e_tc {
    float x;
    float y;
    float z;
};

struct TargetInfo_w3e_tc {
    uint8_t pad_0000[0x17fc];
    int32_t m_priority;
};

struct TargetEnt_w3e_tc {
    void** vtable;
    uint8_t pad_0008[0x308];
    uint32_t m_hOwnerEntity; // +0x310
};

struct ServerEntInfo_w3e_tc {
    TargetEnt_w3e_tc* m_pEntity;
    int32_t m_SerialNumber;
    uint8_t pad_000c[0x24];
};
static_assert(sizeof(ServerEntInfo_w3e_tc) == 0x30, "ServerEntInfo size");

} // namespace

extern "C" ServerEntInfo_w3e_tc g_ServerEntityList_w3e_tc[];

static __forceinline TargetEnt_w3e_tc* ResolveServerEnt_w3e(uint32_t h) {
    if (h == 0xFFFFFFFFu) {
        return nullptr;
    }
    ServerEntInfo_w3e_tc* info = &g_ServerEntityList_w3e_tc[static_cast<uint16_t>(h)];
    if (info->m_SerialNumber == static_cast<int32_t>(h >> 16)) {
        return info->m_pEntity;
    }
    return nullptr;
}

static DECOMP_NOINLINE TargetEnt_w3e_tc* Entity_GetRootOwner_Server_w3e(TargetEnt_w3e_tc* ent) {
    TargetEnt_w3e_tc* next = ResolveServerEnt_w3e(ent->m_hOwnerEntity);
    if (!next) {
        return ent;
    }
    TargetEnt_w3e_tc* cur;
    do {
        cur = next;
        next = ResolveServerEnt_w3e(cur->m_hOwnerEntity);
    } while (next);
    return cur;
}

// @decomp va=0x140fe7180 size=337 status=cleaned symbol=Combat_CompareTargets_Server_w3e
extern "C" DECOMP_NOINLINE bool Combat_CompareTargets_Server_w3e(
    const TargetVec3_w3e_tc* const* pOrigin,
    TargetEnt_w3e_tc* const* pA,
    TargetEnt_w3e_tc* const* pB) {
    const TargetVec3_w3e_tc* origin = *pOrigin;
    TargetEnt_w3e_tc* entA = *pA;
    TargetEnt_w3e_tc* entB = *pB;

    TargetEnt_w3e_tc* ownerA = Entity_GetRootOwner_Server_w3e(entA);
    if (ownerA != nullptr && ownerA == Entity_GetRootOwner_Server_w3e(entB)) {
        TargetInfo_w3e_tc* infoA = reinterpret_cast<TargetInfo_w3e_tc*(*)(TargetEnt_w3e_tc*)>(entA->vtable[0x240 / 8])(entA);
        if (infoA != nullptr && infoA->m_priority == 2) {
            return true;
        }
        TargetInfo_w3e_tc* infoB = reinterpret_cast<TargetInfo_w3e_tc*(*)(TargetEnt_w3e_tc*)>(entB->vtable[0x240 / 8])(entB);
        if (infoB != nullptr && infoB->m_priority == 2) {
            return false;
        }
    }

    TargetVec3_w3e_tc pos[2];
    TargetVec3_w3e_tc* pPosA = reinterpret_cast<TargetVec3_w3e_tc*(*)(TargetEnt_w3e_tc*, TargetVec3_w3e_tc*)>(entA->vtable[0x540 / 8])(entA, &pos[0]);
    float dxA = pPosA->x - origin->x;
    float dyA = pPosA->y - origin->y;
    float dzA = pPosA->z - origin->z;

    TargetVec3_w3e_tc* pPosB = reinterpret_cast<TargetVec3_w3e_tc*(*)(TargetEnt_w3e_tc*, TargetVec3_w3e_tc*)>(entB->vtable[0x540 / 8])(entB, &pos[1]);
    float dxB = pPosB->x - origin->x;
    float dyB = pPosB->y - origin->y;
    float dzB = pPosB->z - origin->z;

    float distA = (dyA * dyA + dxA * dxA) + dzA * dzA;
    float distB = (dyB * dyB + dxB * dxB) + dzB * dzB;
    return distB > distA;
}
} // namespace ag_u2
