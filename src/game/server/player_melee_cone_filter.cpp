// @decomp-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ServerEnt
{
    void** vtable;
    uint8_t pad_0008[0x308];
    uint32_t m_hOwnerEntity; // 0x310
};

struct ServerOwnerState
{
    uint8_t pad_0000[0x5f08];
    uint8_t* m_stateTable; // 0x5f08
};

struct ServerMeleeFilter
{
    uint8_t pad_0000[0xd0];
    ServerOwnerState* m_ownerState; // 0xd0
    ServerEnt* m_passEntity;        // 0xd8
};

struct ServerEntInfo
{
    ServerEnt* m_pEntity;
    int32_t m_SerialNumber;
    uint8_t pad_000c[0x24];
};
static_assert(sizeof(ServerEntInfo) == 0x30, "ServerEntInfo size");

} // namespace

extern "C" uint32_t g_MeleeStateOffset_1423880E0;
extern "C" ServerEntInfo g_ServerEntityList_14241F1A8[];
extern "C" bool CTraceFilterSimple_ShouldHitEntity_Server_140C41580(ServerMeleeFilter* self, ServerEnt* entity, int contentsMask);

static FORCEINLINE ServerEnt* GetOwner_Server(u32 h)
{
    ServerEntInfo* info = &g_ServerEntityList_14241F1A8[static_cast<u16>(h)];
    if (info->m_SerialNumber == static_cast<int32_t>(h >> 16))
        return info->m_pEntity;
    return nullptr;
}

// @decomp va=0x140fa4950 size=207 symbol=PlayerMelee_ConeTraceFilter_ShouldHitEntity_140FA4950 status=cleaned name=PlayerMelee_ConeTraceFilter_ShouldHitEntity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool PlayerMelee_ConeTraceFilter_ShouldHitEntity_140FA4950(
    ServerMeleeFilter* self,
    ServerEnt* entity,
    int contentsMask)
{
    ServerEnt* passEnt = self->m_passEntity;
    if (passEnt != nullptr)
    {
        uint8_t* stateBase = self->m_ownerState->m_stateTable;
        int32_t state = *reinterpret_cast<const int32_t*>(stateBase + g_MeleeStateOffset_1423880E0);
        if ((state & ~6) == 0 && state != 6)
        {
            if (reinterpret_cast<bool(*)(ServerEnt*)>(passEnt->vtable[0x300 / 8])(passEnt) && entity != nullptr)
            {
                ServerEnt* cur = self->m_passEntity;
                do
                {
                    if (cur == entity)
                        return false;
                    u32 handle = cur->m_hOwnerEntity;
                    if (handle == ~0u)
                        break;
                    cur = GetOwner_Server(handle);
                    _ReadWriteBarrier();
                } while (cur);
            }
        }
    }
    return CTraceFilterSimple_ShouldHitEntity_Server_140C41580(self, entity, contentsMask);
}
