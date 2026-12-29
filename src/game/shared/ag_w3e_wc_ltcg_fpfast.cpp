// @decomp-ltcg
// @decomp-flags /fp:fast
// Server combat target comparator (same-owner priority and distance order).

#include <stddef.h>
#include <stdint.h>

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
