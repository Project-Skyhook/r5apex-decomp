// @decomp-ltcg
// @decomp-flags /fp:fast
// Source Engine: Client combat target comparator (same-owner priority and distance order).
#include "tier0/platform.h"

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
