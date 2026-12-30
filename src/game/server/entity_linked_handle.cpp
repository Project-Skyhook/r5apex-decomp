#include "tier0/platform.h"
#include "tier0/pointer_bits.h"

namespace
{
struct CBaseEnt
{
    byte base[0x594];
    int m_iTeamNum;
    byte pad[0x1719 - 0x598];
    u8 m_bFlag1719;
    u8 m_bFlag171A;
};
struct CEntWithHandle
{
    byte base[8];
    int m_iHandle;
};
struct CNetworkArray
{
    void (**vtable)(CNetworkArray*, const void*);
    int m_handles[128];
};
extern "C" bool SetEntityTeam_140CFC820(CEntWithHandle*, int);
extern "C" void NotifyLink_141000CA0(CEntWithHandle*, CBaseEnt*, bool);

}

// @decomp va=0x140cd9b40 symbol=SetLinkedHandle_140CD9B40 status=cleaned name=SetLinkedHandle subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetLinkedHandle_140CD9B40(CBaseEnt* owner, CNetworkArray* arr, s8 slot, CEntWithHandle* target, bool flag)
{
    CBaseEnt* self = PointerOps::ThroughSimd(PointerOps::ThroughSimd(owner));
    target = PointerOps::ThroughCarry(target);
    s32 h = target ? target->m_iHandle : -1;
    s32* dst = &arr->m_handles[slot];
    if (*dst != h)
    {
        arr = PointerOps::ThroughSimd(arr);
        arr->vtable[0](arr, dst);
        *dst = h;
    }
    SetEntityTeam_140CFC820(target, self->m_iTeamNum);
    NotifyLink_141000CA0(target, self, flag);
    self->m_bFlag171A = self->m_bFlag1719;
}
