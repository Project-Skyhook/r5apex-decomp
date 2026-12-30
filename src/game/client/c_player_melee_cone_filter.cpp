#include "game/shared/entity_handle.h"
// @decomp-flags /fp:fast

namespace
{
struct ClientEnt
{
    void** vtable;
    uint8_t pad_0008[0x110];
    uint32_t m_hOwnerEntity; // 0x118
};

struct ClientOwnerState
{
    uint8_t pad_0000[0x2240];
    uint8_t* m_stateTable; // 0x2240
};

struct ClientMeleeFilter
{
    uint8_t pad_0000[0xd0];
    ClientOwnerState* m_ownerState; // 0xd0
    ClientEnt* m_passEntity;        // 0xd8
};

struct ClientEntInfo
{
    ClientEnt* m_pEntity;
    int32_t m_SerialNumber;
    uint8_t pad_000c[0x14];
};
static_assert(sizeof(ClientEntInfo) == 0x20, "ClientEntInfo size");
} // namespace

extern "C" uint32_t g_MeleeStateOffset_1423880E0;
extern "C" ClientEntInfo g_ClientEntityList_141F33F58[];
extern "C" bool CTraceFilterSimple_ShouldHitEntity_Client_1408AE210(ClientMeleeFilter* self, ClientEnt* entity, int contentsMask);

static FORCEINLINE ClientEnt* GetOwner_Client(const u32& h)
{
    ClientEntInfo* info = &g_ClientEntityList_141F33F58[u16(h)];
    if (info->m_SerialNumber == static_cast<int32_t>(h >> 16))
        return info->m_pEntity;
    return nullptr;
}

// @decomp va=0x1409dc6c0 size=223 symbol=PlayerMelee_ConeTraceFilter_Client_ShouldHitEntity_1409DC6C0 status=cleaned name=PlayerMelee_ConeTraceFilter_Client_ShouldHitEntity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool PlayerMelee_ConeTraceFilter_Client_ShouldHitEntity_1409DC6C0(
    ClientMeleeFilter* self,
    ClientEnt* entity,
    int contentsMask)
{
    ClientEnt* passEnt = self->m_passEntity;
    if (passEnt != nullptr)
    {
        uint8_t* stateBase = self->m_ownerState->m_stateTable;
        int32_t state = *reinterpret_cast<const int32_t*>(stateBase + g_MeleeStateOffset_1423880E0);
        if ((state & ~6) == 0 && state != 6)
        {
            if (reinterpret_cast<bool(*)(ClientEnt*)>(passEnt->vtable[0x4d8 / 8])(passEnt))
            {
                ClientEnt* targetEnt = reinterpret_cast<ClientEnt*(*)(ClientEnt*)>(entity->vtable[0x30 / 8])(entity);
                if (targetEnt != nullptr)
                {
                    ClientEnt* cur = self->m_passEntity;
                    do
                    {
                        if (cur == targetEnt)
                            return false;
                        u32 handle = cur->m_hOwnerEntity;
                        if (!EntityHandles::IsAssigned(handle))
                            break;
                        cur = GetOwner_Client(handle);
                        _ReadWriteBarrier();
                    } while (cur);
                }
            }
        }
    }
    return CTraceFilterSimple_ShouldHitEntity_Client_1408AE210(self, entity, contentsMask);
}
